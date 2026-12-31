#include "MovementLimits.h"
#include "BasicIntegrator.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "EulerAnglesDot.h"
#include "EulerParametersDot.h"
#include "GearJoint.h"
#include "Part.h"
#include "PartFrame.h"
#include "PrescribedMotion.h"
#include "SimulationStoppingError.h"
#include "SystemSolver.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numbers>
#include <numeric>
#include <unordered_map>

namespace MbD::detail {
namespace {
    double magnitude(const FColDsptr& v)
    {
        const double speed = std::hypot(v->at(0), v->at(1), v->at(2));
        if (!std::isfinite(speed)) throw SimulationStoppingError("Nonfinite movement rate.");
        return speed;
    }

    // Follow fixed-axis gear trains from the driven shaft. Use the largest
    // cumulative speed ratio, visiting each shaft once even in closed loops.
    double gearGain(const System& model, const PrescribedMotion& motion)
    {
        using Shaft = const SpatialContainerFrame*;
        Shaft driven = motion.eFrmJ->getPartFrame();
        std::unordered_map<Shaft, double> gain{{driven, 1.0}};
        double largest = 1.0;
        bool changed;
        do {
            changed = false;
            for (const auto& joint : *model.joints) {
                const auto* gear = dynamic_cast<const GearJoint*>(joint.get());
                if (!gear) continue;
                Shaft i = gear->eFrmI->getPartFrame(), j = gear->eFrmJ->getPartFrame();
                if (gain.contains(i) == gain.contains(j)) continue;
                const bool forward = gain.contains(i);
                const double ratio = forward ? gear->radiusI / gear->radiusJ : gear->radiusJ / gear->radiusI;
                const double next = gain.at(forward ? i : j) * std::abs(ratio);
                if (!(next > 0.0) || !std::isfinite(next))
                    throw SimulationStoppingError("Unrepresentable gear speed ratio.");
                gain.emplace(forward ? j : i, next);
                largest = std::max(largest, next);
                changed = true;
            }
        } while (changed);
        return largest;
    }

    struct RestoreClock {
        const System& model;
        double saved;
        ~RestoreClock() { model.mbdTimeValue(saved); }
    };

    // Bound the quadratic through the start, middle and end rates using
    // its Bernstein coefficients. This covers cubic drives, including a
    // speed maximum between samples. For general expressions it is an
    // estimate, supplemented by two additional interior samples.
    double rateBound(const std::array<double, 5>& values)
    {
        const auto [lo, hi] = std::minmax_element(values.begin(), values.end());
        const double middle = values[2] + (values[2] - std::midpoint(values[0], values[4]));
        return std::max({std::abs(*lo), std::abs(*hi), std::abs(middle)});
    }

    template<class Frame>
    double driveLimit(const Frame& frame, const System& model, double start, double end,
                      double angle, bool quasiStatic)
    {
        if (!frame.eulerAnglesDotBlks && !(quasiStatic && frame.prmemptBlks))
            return std::numeric_limits<double>::infinity();
        std::array<std::array<double, 5>, 3> rates{};
        double translation = 0.0;
        for (int i = 0; i <= 4; ++i) {
            model.mbdTimeValue(std::lerp(start, end, 0.25 * i));
            if (frame.eulerAnglesDotBlks) {
                for (size_t axis = 0; axis < rates.size(); ++axis) {
                    rates[axis][i] = frame.eulerAnglesDotBlks->at(axis)->getValue();
                    if (!std::isfinite(rates[axis][i]))
                        throw SimulationStoppingError("Nonfinite prescribed angular rate.");
                }
            }
            double speed = 0.0;
            if (quasiStatic && frame.prmemptBlks) {
                for (const auto& derivative : *frame.prmemptBlks)
                    speed = std::hypot(speed, derivative->getValue());
            }
            if (!std::isfinite(speed))
                throw SimulationStoppingError("Nonfinite prescribed movement rate.");
            translation = std::max(translation, speed);
        }
        // Sum of absolute Euler rates bounds angular speed in any axis order.
        double rotation = 0.0;
        for (const auto& component : rates) rotation += rateBound(component);
        double limit = std::numeric_limits<double>::infinity();
        if (rotation > 0.0) limit = angle / rotation;
        if (translation > 0.0) limit = std::min(limit, model.translationLimit() / translation);
        return limit;
    }
}

void checkMotionTarget(const System& model, double target)
{
    // A pole at the requested sample can otherwise lead to ever shorter
    // internal steps and mask the expression's original domain diagnostic.
    if (model.motions->empty()) return;
    RestoreClock restore{model, model.mbdTimeValue()};
    model.mbdTimeValue(target);
    for (const auto& motion : *model.motions) {
        if (!motion->eulerAngleIJJBlks) continue;
        for (const auto& angle : *motion->eulerAngleIJJBlks) {
            if (!std::isfinite(angle->getValue()))
                throw SimulationStoppingError("Nonfinite prescribed angle at scheduled output.");
        }
    }
}

double angularStepLimit(PartFrame& frame, double speed, double limit)
{
    // Local constant-acceleration estimate. The initial acceleration alone
    // cannot bound a nonlinear drive, so also check the prescribed interval.
    const double acceleration = magnitude(frame.alpOpO());
    if (acceleration == 0.0)
        return speed == 0.0 ? std::numeric_limits<double>::infinity() : limit / speed;
    const double half = 0.5 * speed;
    const double scale = std::sqrt(0.5) * std::sqrt(limit) * std::sqrt(acceleration);
    return limit / (half + std::hypot(half, scale));
}

double initialMovementLimit(const SystemSolver& solver)
{
    double limit = std::numeric_limits<double>::infinity();
    for (const auto& part : *solver.system->parts) {
        auto& frame = *part->partFrame;
        const double speed = magnitude(frame.qXdotState);
        if (speed > 0.0) limit = std::min(limit, solver.translationLimit / speed);
        const double omega = magnitude(frame.qEdotState->omeOpO());
        limit = std::min(limit, angularStepLimit(frame, omega, solver.rotationLimit));
    }
    return limit;
}

double prescribedStep(const IntegratorInterface& integrator, double proposal, bool quasiStatic)
{
    const auto& solver = *integrator.system;
    const auto& model = *solver.system;
    if (model.motions->empty() || !integrator.integrator) return proposal;
    const double start = integrator.integrator->t;
    const double boundary = integrator.motionBoundary.value_or(integrator.tend);
    const double remaining = integrator.direction * (boundary - start);
    if (!(remaining > 0.0)) return proposal;
    const double end = proposal >= remaining ? boundary : start + integrator.direction * proposal;
    RestoreClock restore{model, model.mbdTimeValue()};
    for (const auto& motion : *model.motions) {
        // Relative direction cosine loses its scalar slope at pi/2. Leave
        // a margin even when a user permits larger absolute body rotations.
        const double gain = model.joints->empty() ? 1.0 : gearGain(model, *motion);
        const double angle = std::min(std::numbers::pi / 3.0, solver.rotationLimit / gain);
        const auto* frame = motion->eFrmI.get();
        if (auto* moving = dynamic_cast<const EndFrameqt*>(frame))
            proposal = std::min(proposal, driveLimit(*moving, model, start, end, angle, quasiStatic));
        else if (auto* fixed = dynamic_cast<const EndFramet*>(frame))
            proposal = std::min(proposal, driveLimit(*fixed, model, start, end, angle, quasiStatic));
    }
    return proposal;
}
}
