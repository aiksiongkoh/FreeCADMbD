#include "IntermittentCVCVContact.h"
#include "Constraint.h"
#include "System.h"
#include "SystemSolver.h"
#include "DynIntegrator.h"
#include "BasicIntegrator.h"
#include "AssemblyFrame.h"
#include "PartFrame.h"
#include "NormalBasicDAEIntegrator.h"
#include "StableBackwardDifference.h"
#include <array>
#include <typeinfo>
#include "CurveCurveSeparation.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <numeric>
#include <vector>

using namespace MbD;

namespace {
    double finiteSample(double value) {
        if (!std::isfinite(value))
            throw SimulationStoppingError("Nonfinite contact event sample or interpolation coefficient.");
        return value;
    }

    // The interval is ordered in the direction of integration. Return the
    // nonpositive side, even when the two times are adjacent doubles.
    template<class Signal>
    double locateCrossing(double before, double after, const Signal& signal) {
        const double resolution = 1e-12 * std::abs(after - before);
        while (std::abs(after - before) > resolution) {
            const double mid = std::midpoint(before, after);
            if (mid == before || mid == after) break;
            if (finiteSample(signal(mid)) > 0.0) before = mid;
            else after = mid;
        }
        return after;
    }

    // Ascending powers of s = (time - current)/(current - previous).
    // s advances from -1 to 0 in either integration direction.
    using Polynomial = std::vector<double>;

    double evaluate(const Polynomial& p, double s) {
        double value = 0.0;
        for (auto i = p.rbegin(); i != p.rend(); ++i)
            value = std::fma(value, s, *i);
        return finiteSample(value);
    }

    // Derivative roots partition a polynomial into monotone intervals.
    // A repeated root without a sign change need not split a monotone span.
    std::vector<double> interiorRoots(Polynomial p) {
        while (!p.empty() && p.back() == 0.0) p.pop_back();
        if (p.size() < 2) return {};
        Polynomial derivative;
        for (size_t i = 1; i < p.size(); ++i)
            derivative.push_back(finiteSample(i * p[i]));
        auto cuts = interiorRoots(std::move(derivative));
        cuts.push_back(0.0);
        std::vector<double> roots;
        double left = -1.0, f = evaluate(p, left);
        for (double right : cuts) {
            const double g = evaluate(p, right);
            if (g == 0.0 && right < 0.0) roots.push_back(right);
            else if (f != 0.0 && g != 0.0 && std::signbit(f) != std::signbit(g)) {
                double a = left, b = right;
                for (int i = 0; i < std::numeric_limits<double>::digits; ++i) {
                    const double mid = std::midpoint(a, b);
                    if (mid == a || mid == b) break;
                    const double value = evaluate(p, mid);
                    if (value == 0.0) { a = b = mid; break; }
                    if (std::signbit(value) == std::signbit(f)) a = mid;
                    else b = mid;
                }
                roots.push_back(std::midpoint(a, b));
            }
            left = right;
            f = g;
        }
        return roots;
    }

    using GapSample = CurveCurveSeparationResult;

    double profileReach(const EndFrmsptr& frame, double parameter) {
        const auto p = frame->contactGeometry()->evaluate({parameter}).position;
        return finiteSample(std::hypot(p[0],p[1],p[2]));
    }

    // Bound the entire moving circle against the stationary line. Only the
    // normal BDF interpolant supplies the full Taylor polynomial used below.
    // Other profiles, moving lines and startup use the geometric search.
    bool clearOfLine(BasicIntegrator& integrator, double previous,
                     const EndFrmsptr& circle, const EndFrmsptr& line, double tolerance) {
        if (typeid(integrator) != typeid(NormalBasicDAEIntegrator)) return false;
        const auto& step = static_cast<const NormalBasicDAEIntegrator&>(integrator);
        constexpr size_t maxOrder = 8;
        const size_t order = step.order;
        if (!order || order > maxOrder || !step.opBDF || step.opBDF->time != step.t ||
            step.opBDF->order != order) return false;
        const auto& bdf = *step.opBDF;
        if (!step.y || typeid(bdf) != typeid(StableBackwardDifference)) return false;
        const auto moving = circle->getMarkerFrame(), fixed = line->getMarkerFrame();
        if (!dynamic_cast<AssemblyFrame*>(fixed->partFrame) ||
            !dynamic_cast<PartFrame*>(moving->partFrame)) return false;
        const auto& profile = *circle->contactGeometry();
        const auto& track = *line->contactGeometry();
        if (typeid(profile) != typeid(CircleContactGeometry) ||
            typeid(track) != typeid(LineContactGeometry)) return false;

        const auto geometry = track.evaluate({0});
        auto world = [&](const ContactVector& v) {
            return fixed->aAOm->timesFullColumn(std::make_shared<FullColumn<double>>(
                std::vector<double>{v[0],v[1],v[2]}));
        };
        const auto origin = fixed->rOmO->plusFullColumn(world(geometry.position));
        const auto normal = world(geometry.first.at(0))->cross(fixed->aAOm->column(2));
        const double length = normal->length();
        if (!(length > 0) || !std::isfinite(length)) return false;

        // Bound marker stretch by the maximum absolute row sum of the
        // two profile axes' Gram matrix. The quaternion rotation has norm q.q.
        const auto x = moving->aApm->column(0), y = moving->aApm->column(1);
        const double stretch = std::sqrt(std::max(x->dot(x),y->dot(y)) + std::abs(x->dot(y)));
        const double reach = moving->rpmp->length() + stretch * profileReach(circle,0);
        const size_t ix = moving->iqX(), iq = moving->iqE();
        std::array<double,2*maxOrder+1> clearance{};
        std::array<std::array<double,4>,maxOrder+1> q{};
        double magnitude = 1 + reach;
        double factor = 1;
        // u runs from zero at the current state to one at the previous state.
        for (size_t i = 0; i <= order; ++i) {
            if (i) factor *= (previous - step.t) / i;
            const auto derivative = i ? integrator.yDerivat(i,step.t) : step.y;
            for (size_t k = 0; k < 3; ++k) {
                const double position = factor * derivative->at(ix+k);
                magnitude += std::abs(position) + std::abs(origin->at(k));
                clearance[i] += (normal->at(k)/length) * (position - (i ? 0 : origin->at(k)));
            }
            for (size_t k = 0; k < 4; ++k)
                q[i][k] = factor * derivative->at(iq+k);
        }
        for (size_t i = 0; i <= order; ++i)
            for (size_t j = 0; j <= order; ++j)
                for (size_t k = 0; k < 4; ++k) {
                    const double term = reach * q[i][k] * q[j][k];
                    clearance[i+j] -= term;
                    magnitude += std::abs(term);
                }

        // Each u^i lies in [0,1]. Discard positive terms and take negative
        // ones in full. Fall back on any numerical uncertainty in the bound.
        double lower = clearance[0];
        for (size_t i = 1; i <= 2*order; ++i)
            lower += std::min(0.0,clearance[i]);
        return std::isfinite(magnitude) && std::isfinite(lower) &&
            lower > tolerance + 512*std::numeric_limits<double>::epsilon()*magnitude;
    }

    // Search two Hermite spans in integration order. The interpolants only
    // suggest probes. Every confirmation and root uses the original geometry.
    template<class Sample>
    std::optional<double> interiorTouchdown(double previous, double current,
            const GapSample& start, const GapSample& end, const Sample& sample,
            double tolerance, double velocityTolerance, SystemSolver& solver) {
        const double mid = std::midpoint(previous,current);
        if (mid == previous || mid == current) return {};
        const double direction = current > previous ? 1.0 : -1.0;
        const auto middle = sample(mid);
        std::optional<double> positive;
        if (start.gap > 0) positive = previous;
        bool ambiguous = false;
        auto check = [&](double time, const GapSample& value) -> std::optional<double> {
            if (value.gap > tolerance) positive = time;
            if (!positive) return {};
            if (std::abs(value.gap) <= tolerance && time != current) ambiguous = true;
            if (value.gap >= -tolerance) return {};
            const auto hit = locateCrossing(*positive,time,[&](double t) { return sample(t).gap; });
            if (direction*sample(hit).normalVelocity > velocityTolerance) return {};
            return hit;
        };

        for (int half = 0; half < 2; ++half) {
            const double left = half ? mid : previous, right = half ? current : mid;
            const auto& first = half ? middle : start;
            const auto& last = half ? end : middle;
            const double h = right - left;
            const double a = h*first.normalVelocity, b = h*last.normalVelocity;
            const double delta = last.gap - first.gap;
            // Derivative of the cubic in s=(t-right)/h, -1 <= s <= 0.
            auto cuts = interiorRoots({finiteSample(b), finiteSample(2*(a+2*b-3*delta)),
                                       finiteSample(3*(a+b-2*delta))});
            cuts.push_back(0);
            double before = left;
            double rate = first.normalVelocity;
            for (double s : cuts) {
                const double time = s == 0 ? right : std::fma(h,s,right);
                if (direction*(time-before) <= 0) continue;
                const auto value = time == right ? last : sample(time);
                // A curved profile can shift the actual minimum away from
                // the cubic's stationary point. Check the closing/opening turn.
                if (value.gap >= -tolerance && direction*rate < 0 && direction*value.normalVelocity > 0) {
                    const double minimum = locateCrossing(before,time,[&](double t) {
                        return -direction*sample(t).normalVelocity;
                    });
                    if (auto hit = check(minimum,sample(minimum))) return hit;
                }
                if (auto hit = check(time,value)) return hit;
                before = time;
                rate = value.normalVelocity;
            }
        }
        if (ambiguous && direction*start.normalVelocity < 0 && direction*end.normalVelocity > 0)
            solver.logString("MbD: Interior touchdown unresolved within gap tolerance. No impact applied.");
        return {};
    }


    double eventValueSI(double value, double scale) {
        const double physical = value * scale;
        if (!std::isfinite(physical) || (physical == 0.0 && value != 0.0))
            throw SimulationStoppingError("Contact event value cannot be represented in SI units.");
        return physical;
    }
}

std::optional<CVCVTouchdown> IntermittentCVCVContact::touchdownSI() {
    if (!touchdown_) return std::nullopt;
    auto system = root();
    system->requireUsablePreparation();
    const auto& units = *system->mbdUnits;
    auto event = *touchdown_;
    event.time = eventValueSI(event.time, units.time);
    event.normalVelocity = eventValueSI(event.normalVelocity, units.velocity);
    return event;
}

std::optional<CollisionResult> IntermittentCVCVContact::collisionSI() {
    if (!collision_) return std::nullopt;
    auto system = root();
    system->requireUsablePreparation();
    const auto& units = *system->mbdUnits;
    auto result = *collision_;
    result.compressionImpulse = eventValueSI(result.compressionImpulse, units.impulse);
    result.normalImpulse = eventValueSI(result.normalImpulse, units.impulse);
    result.incomingNormalVelocity = eventValueSI(result.incomingNormalVelocity, units.velocity);
    result.outgoingNormalVelocity = eventValueSI(result.outgoingNormalVelocity, units.velocity);
    return result;
}

std::shared_ptr<IntermittentCVCVContact> IntermittentCVCVContact::With(EndFrmsptr i, EndFrmsptr j) {
    auto joint = std::make_shared<IntermittentCVCVContact>();
    joint->initialize();
    joint->connectsItoJ(i,j);
    return joint;
}

std::shared_ptr<IntermittentCVCVContact> IntermittentCVCVContact::WithSeparated(EndFrmsptr i, EndFrmsptr j) {
    auto joint = With(i,j);
    joint->state_ = std::make_shared<CVCVSeparatedState>();
    return joint;
}

void IntermittentCVCVContact::initialize() {
    CVCVContact::initialize();
    state_ = std::make_shared<CVCVInContactState>();
    parkedConstraints_ = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
}

void IntermittentCVCVContact::coefficientOfRestitution(double value) {
    if (!std::isfinite(value) || value < 0 || value > 1)
        throw SimulationStoppingError("Coefficient of restitution must be finite and between zero and one.");
    restitution_ = value;
}

double IntermittentCVCVContact::materialNormalVelocity() const {
    return eFrmJ->vOeO()->minusFullColumn(eFrmI->vOeO())->dot(eFrmI->keO());
}

void IntermittentCVCVContact::connectsItoJ(EndFrmsptr i, EndFrmsptr j) {
    if (!parkedConstraints_->empty() && (i != eFrmI || j != eFrmJ))
        throw SimulationStoppingError("Create a new intermittent contact to change initialized frames.");
    CVCVContact::connectsItoJ(i,j);
}

void IntermittentCVCVContact::initializeGlobally() {
    // Parameters belong to a contact, rather than a body. Sharing them with
    // another joint would give the inactive geometry dynamic unknowns again.
    root()->jointsMotionsLimitsDo([&](const auto& joint) {
        if (joint.get() == this) return;
        for (const auto& frame : {joint->geteFrmI(),joint->geteFrmJ()})
            if (frame == eFrmI || frame == eFrmJ)
                throw SimulationStoppingError("Intermittent contacts require dedicated curve end frames.");
    });
    if (state_->enforcesContact()) CVCVContact::initializeGlobally();
}

void IntermittentCVCVContact::prePosIC() {
    if (state_->enforcesContact()) CVCVContact::prePosIC();
    else ContactIJ::prePosIC();
}

void IntermittentCVCVContact::storeDynState() {
    // Advance the local branch seed at an accepted state, before changing time.
    // Dense-output probes within the next step remain read-only.
    if (!isInContact()) CurveCurveSeparation(eFrmI,eFrmJ).calculate();
}

void IntermittentCVCVContact::discontinuityAtICAddTo(std::shared_ptr<std::vector<DiscontinuityType>> types) {
    // Retain the state while its method may replace the joint's collaborator.
    auto state = state_;
    state->checkInitialConditions(*this,types);
}

double IntermittentCVCVContact::checkForDynDiscontinuityBetweenand(double previous, double limit) {
    return state_->checkStep(*this,previous,limit);
}

double IntermittentCVCVContact::locateLiftOff(double previous, double limit) {
    pendingLiftOff_ = std::numeric_limits<double>::quiet_NaN();
    auto dynamics = std::dynamic_pointer_cast<DynIntegrator>(root()->systemSolver->basicIntegrator);
    if (!dynamics) throw SimulationStoppingError("Lift-off event location requires the dynamic integrator.");
    const auto integrator = dynamics->integrator;
    const double current = integrator->t;
    const double direction = current > previous ? 1.0 : -1.0;
    // For unit contact axes the normal translation multiplier is exactly the
    // compression-positive normal force. Dense output avoids mutating the
    // physical state while locating the zero inside the accepted step.
    const size_t row = constraints->at(1)->iG;
    auto forceAt = [&](double time) { return finiteSample(integrator->yDerivat(1,time)->at(row)); };
    // F = y' has degree at most order-1 for both dense BDF formulas.
    // Form dF/ds directly. Its coefficient of s^(j-1) is h^j y^(j+1)/(j-1)!.
    const double h = current - previous;
    Polynomial slope;
    double factor = h;
    for (size_t j = 1; j < integrator->order; ++j) {
        slope.push_back(finiteSample(factor * integrator->yDerivat(j+1,current)->at(row)));
        factor *= h / j;
    }
    auto candidates = interiorRoots(std::move(slope));
    candidates.push_back(0.0);
    double lo = previous;
    double force = forceAt(lo);
    if (force < -forceTolerance_) {
        pendingLiftOff_ = std::nextafter(previous,current);
        return direction*(pendingLiftOff_-limit) <= 0 ? pendingLiftOff_ : limit;
    }
    for (double s : candidates) {
        const double time = std::fma(s, h, current);
        if (direction*(time-lo) <= 0.0) continue;
        // Confirm tension with the original interpolant. The tolerance
        // triggers release, but the event is the zero of the reaction.
        const double value = forceAt(time);
        if (value < -forceTolerance_) {
            pendingLiftOff_ = force <= 0.0 ? std::nextafter(lo,time) : locateCrossing(lo,time,forceAt);
            return direction*(pendingLiftOff_-limit) <= 0 ? pendingLiftOff_ : limit;
        }
        if (value > 0.0) {
            lo = time;
            force = value;
        }
    }
    return limit;
}

void IntermittentCVCVContact::discontinuityAtaddTypeTo(double time,
    std::shared_ptr<std::vector<DiscontinuityType>> types) {
    if (isInContact() && time == pendingLiftOff_) {
        releaseContact();
        types->push_back(LIFTOFF);
    }
    else if (!isInContact() && time == pendingTouchdown_) reportTouchdown(types);
}

double IntermittentCVCVContact::locateTouchdown(double previous, double limit) {
    pendingTouchdown_ = std::numeric_limits<double>::quiet_NaN();
    auto dynamics = std::dynamic_pointer_cast<DynIntegrator>(root()->systemSolver->basicIntegrator);
    if (!dynamics) throw SimulationStoppingError("Touchdown event location requires the dynamic integrator.");
    const double current = dynamics->integrator->t;
    const double direction = current > previous ? 1.0 : -1.0;
    auto sample = [&](double time) {
        CurveCurveSeparationResult result{};
        dynamics->withInterpolatedState(time,[&]() {
            result = CurveCurveSeparation(eFrmI,eFrmJ).evaluate();
        });
        finiteSample(result.gap);
        finiteSample(result.normalVelocity);
        return result;
    };
    // Bracket a crossing on the local branch. A fresh geometric solve is
    // necessary at every trial time; interpolating stored gaps is insufficient.
    const auto end = sample(current);
    if (end.gap > 0) {
        auto& solver = *root()->systemSolver;
        const auto uncertainty = [&](double scale) {
            return std::max({separationTolerance_, 2*(solver.corAbsTol + solver.corRelTol*scale),
                             64*std::numeric_limits<double>::epsilon()*scale});
        };
        const auto scaleAt = [&](const GapSample& value) {
            return std::max({1.0, profileReach(eFrmI,value.parameterI),
                             profileReach(eFrmJ,value.parameterJ), std::abs(value.gap),
                             std::abs((current-previous)*value.normalVelocity)});
        };
        const double scale = scaleAt(end);
        if (clearOfLine(*dynamics->integrator,previous,eFrmI,eFrmJ,uncertainty(scale)))
            return limit;
        const auto first = sample(previous);
        const auto hit = interiorTouchdown(previous,current,first,end,sample,
            uncertainty(std::max(scale,scaleAt(first))),velocityTolerance_,solver);
        if (!hit) return limit;
        pendingTouchdown_ = *hit;
        return direction*(*hit-limit) <= 0 ? *hit : limit;
    }
    const auto start = sample(previous);
    if (start.gap < -separationTolerance_)
        throw SimulationStoppingError("Separated contact is already penetrating; reduce the maximum time step or check the contact branch.");
    // Immediately after lift-off, both the free-motion gap and velocity can
    // round to zero during the integrator's tiny starting steps. This is not
    // a return encounter: require resolved penetration or closing velocity.
    if (end.gap >= -separationTolerance_ && start.gap <= separationTolerance_
        && std::abs(start.normalVelocity) <= velocityTolerance_
        && direction*end.normalVelocity >= -velocityTolerance_)
        return limit;
    if (direction*end.normalVelocity > velocityTolerance_ && start.gap <= 0)
        return limit; // Opening from zero gap is not touchdown.
    const double hi = start.gap <= 0 ? std::nextafter(previous,current)
        : locateCrossing(previous,current,[&](double time) { return sample(time).gap; });
    const auto encounter = sample(hi);
    if (direction*encounter.normalVelocity > velocityTolerance_) return limit;
    pendingTouchdown_ = hi;
    return direction*(hi-limit) <= 0 ? hi : limit;
}

void IntermittentCVCVContact::checkSeparatedInitialConditions(std::shared_ptr<std::vector<DiscontinuityType>> types) {
    const auto gap = CurveCurveSeparation(eFrmI,eFrmJ).evaluate();
    if (gap.gap < -separationTolerance_)
        throw SimulationStoppingError("Initially separated contact has negative gap.");
    if (gap.gap > separationTolerance_ || gap.normalVelocity > velocityTolerance_) return;
    // A newly released contact has zero gap and velocity while starting to
    // open. Do not immediately misclassify that release as a new touchdown.
    if (std::isfinite(liftOffTime_) && std::abs(root()->mbdTimeValue()-liftOffTime_) <= 1e-10
        && std::abs(gap.normalVelocity) <= velocityTolerance_) return;
    reportTouchdown(types);
}

void IntermittentCVCVContact::reportTouchdown(std::shared_ptr<std::vector<DiscontinuityType>> types) {
    const auto result = CurveCurveSeparation(eFrmI,eFrmJ).evaluate();
    eFrmI->setParameters({result.parameterI});
    eFrmJ->setParameters({result.parameterJ});
    touchdown_ = CVCVTouchdown{root()->mbdTimeValue(),result.normalVelocity,
        std::abs(result.normalVelocity) > velocityTolerance_};
    if (restitution_) {
        pendingTouchdown_ = std::numeric_limits<double>::quiet_NaN();
        if (touchdown_->impactRequired) {
            state_ = std::make_shared<CVCVInCollisionState>();
            types->push_back(REBOUND);
        } else {
            reactivateContact();
            types->push_back(TOUCHDOWN);
        }
        return;
    }
    const auto event = touchdownSI().value();
    std::ostringstream message;
    message << std::showpoint << std::setprecision(16) << "Curve-curve touchdown at t=" << event.time
        << " s, material normal velocity=" << event.normalVelocity << " m/s. ";
    if (event.impactRequired) message << "Impact response required. ";
    else message << "Contact admissibility assessment required. ";
    message << "The coefficient of restitution is unset.";
    throw SimulationStoppingError(message.str());
}

void IntermittentCVCVContact::reactivateContact() {
    state_ = std::make_shared<CVCVInContactState>();
    if (!parkedConstraints_->empty()) constraints.swap(parkedConstraints_);
    if (constraints->empty()) {
        CVCVContact::initializeGlobally();
        CVCVContact::initializeLocally();
        // Creating the constraints registered new world/local displacements.
        // System must initialize those dependencies before the new consumers.
        root()->initializeGlobally();
    }
    for (auto constraint : *constraints) {
        constraint->lam = constraint->mu = 0;
        constraint->iG = SIZE_MAX;
    }
    root()->hasChanged = true;
}

void IntermittentCVCVContact::finishCollision(const CollisionResult& result) {
    collision_ = result;
    state_ = std::make_shared<CVCVSeparatedState>();
    if (std::abs(result.outgoingNormalVelocity) <= velocityTolerance_) reactivateContact();
}

void IntermittentCVCVContact::releaseContact() {
    auto separated = std::make_shared<CVCVSeparatedState>();
    constraints.swap(parkedConstraints_);
    for (auto constraint : *parkedConstraints_) {
        constraint->lam = 0;
        constraint->mu = 0;
        constraint->iG = SIZE_MAX;
    }
    for (const auto& frame : {eFrmI,eFrmJ}) {
        frame->parameterIndex(SIZE_MAX);
        frame->setParameterRates({0});
        frame->setParameterAccelerations({0});
    }
    state_ = std::move(separated);
    liftOffTime_ = root()->mbdTimeValue();
    pendingLiftOff_ = std::numeric_limits<double>::quiet_NaN();
    root()->hasChanged = true;
}

void IntermittentCVCVContact::removeRedundantConstraints(std::shared_ptr<std::vector<size_t>> equations) {
    for (auto constraint : *constraints)
        if (std::find(equations->begin(),equations->end(),constraint->iG) != equations->end())
            throw SimulationStoppingError("Redundant intermittent contact equations are unsupported.");
}

double IntermittentCVCVContact::separation() {
    if (isInContact()) return 0;
    return CurveCurveSeparation(eFrmI,eFrmJ).calculate();
}

double CVCVInContactState::checkStep(IntermittentCVCVContact& joint, double previous, double limit) const {
    return joint.locateLiftOff(previous,limit);
}

void CVCVInContactState::checkInitialConditions(IntermittentCVCVContact& joint,
    std::shared_ptr<std::vector<DiscontinuityType>> types) const {
    if (joint.contactForce() < -joint.forceTolerance_) {
        joint.releaseContact();
        types->push_back(LIFTOFF);
    }
}

double CVCVSeparatedState::checkStep(IntermittentCVCVContact& joint, double previous, double limit) const {
    return joint.locateTouchdown(previous,limit);
}

void CVCVSeparatedState::checkInitialConditions(IntermittentCVCVContact& joint,
    std::shared_ptr<std::vector<DiscontinuityType>> types) const {
    joint.checkSeparatedInitialConditions(types);
}
