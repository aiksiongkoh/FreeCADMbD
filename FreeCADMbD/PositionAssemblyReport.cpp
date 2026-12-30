#include "PositionAssemblyObservation.h"
#include "SystemSolver.h"
#include "SimulationStoppingError.h"
#include "System.h"
#include "Part.h"
#include "PartFrame.h"
#include "ConstraintSet.h"
#include "Units.h"
#include "RedundantConstraint.h"
#include "EulerConstraint.h"
#include "AngleZConstraintIeJe.h"
#include "AtPointConstraintIeJe.h"
#include "ConstVelConstraintIeJe.h"
#include "DirectionCosineConstraintIeJe.h"
#include "DistanceConstraintIeJe.h"
#include "DistancexyConstraintIeJe.h"
#include "GearConstraintIeJe.h"
#include "RackPinConstraintIeJe.h"
#include "ScrewConstraintIeJe.h"
#include "TranslationConstraintIeJe.h"
#include "AngleZIeJe.h"
#include "OrbitAnglezIeJe.h"

#include <array>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <numbers>
#include <unordered_set>

using namespace MbD;

namespace {
constexpr double unavailable = std::numeric_limits<double>::quiet_NaN();
constexpr double turn = 2.0 * std::numbers::pi;

// Read the final frames directly. Removed equations may have stopped updating
// both aG and the intermediate kinematic functions during Newton iteration.
double worldOffset(const ConstraintIeJe& c, size_t k)
{
    if (k >= 3 || !c.eFrmI || !c.eFrmJ || !c.eFrmI->rOeO || !c.eFrmJ->rOeO)
        return unavailable;
    return c.eFrmJ->rOeO->at(k) - c.eFrmI->rOeO->at(k);
}

double direction(const ConstraintIeJe& c, size_t i, size_t j)
{
    if (i >= 3 || j >= 3 || !c.eFrmI || !c.eFrmJ || !c.eFrmI->aAOe || !c.eFrmJ->aAOe)
        return unavailable;
    double result = 0.0;
    for (size_t k = 0; k < 3; ++k)
        result += c.eFrmI->aAOe->atij(k, i) * c.eFrmJ->aAOe->atij(k, j);
    return result;
}

double translation(const ConstraintIeJe& c, size_t axis, bool reverse = false)
{
    const auto& frame = reverse ? c.eFrmJ : c.eFrmI;
    if (axis >= 3 || !frame || !frame->aAOe) return unavailable;
    double result = 0.0;
    for (size_t k = 0; k < 3; ++k)
        result += worldOffset(c, k) * frame->aAOe->atij(k, axis);
    return reverse ? -result : result;
}

// Only the winding comes from the previous angle. Never advance its branch.
double angle(double y, double x, double previous)
{
    if (!std::isfinite(x) || !std::isfinite(y) || (x == 0.0 && y == 0.0) ||
        previous == std::numeric_limits<double>::min()) return unavailable;
    double a = std::atan2(y, x);
    if (a < 0.0) a += turn;
    return a + turn * std::round((previous - a) / turn);
}

double rotation(const ConstraintIeJe& c, const std::shared_ptr<AngleZIeJe>& z)
{
    return z ? angle(direction(c, 1, 0), direction(c, 0, 0), z->thez) : unavailable;
}
}

PositionResidual EulerConstraint::positionResidual() const
{
    const auto frame = dynamic_cast<const PartFrame*>(owner);
    return {"Euler", PositionUnit::Scalar, frame && frame->qEState && frame->qEState->size() == 4
        ? frame->qEState->sumOfSquares() - 1.0 : unavailable};
}

PositionResidual AtPointConstraintIeJe::positionResidual() const
{
    return {"AtPoint", PositionUnit::Metre, worldOffset(*this, axis) - aConstant, axis};
}

PositionResidual TranslationConstraintIeJe::positionResidual() const
{
    return {"Translation", PositionUnit::Metre, translation(*this, axisI) - aConstant, axisI};
}

PositionResidual DirectionCosineConstraintIeJe::positionResidual() const
{
    return {"DirectionCosine", PositionUnit::Scalar, direction(*this, axisI, axisJ) - aConstant, axisI, axisJ};
}

PositionResidual ConstVelConstraintIeJe::positionResidual() const
{
    return {"ConstVel", PositionUnit::Scalar, direction(*this, 0, 1) + direction(*this, 1, 0) - aConstant};
}

PositionResidual DistanceConstraintIeJe::positionResidual() const
{
    return {"Distance", PositionUnit::Metre,
        std::hypot(worldOffset(*this, 0), worldOffset(*this, 1), worldOffset(*this, 2)) - aConstant};
}

PositionResidual DistancexyConstraintIeJe::positionResidual() const
{
    // A radial mismatch remains a length even at zero target radius.
    return {"Distancexy", PositionUnit::Metre,
        std::hypot(translation(*this, 0), translation(*this, 1)) - std::abs(aConstant)};
}

PositionResidual AngleZConstraintIeJe::positionResidual() const
{
    return {"AngleZ", PositionUnit::Radian, rotation(*this, thezIeJe) - aConstant};
}

PositionResidual RackPinConstraintIeJe::positionResidual() const
{
    return {"RackPin", PositionUnit::Metre,
        translation(*this, 0) + pitchRadius * rotation(*this, thezIeJe) - aConstant};
}

PositionResidual ScrewConstraintIeJe::positionResidual() const
{
    return {"Screw", PositionUnit::Metre,
        turn * translation(*this, 2) - pitch * rotation(*this, thezIeJe) - aConstant};
}

PositionResidual GearConstraintIeJe::positionResidual() const
{
    if (!orbitIeJe || !orbitJeIe || radiusJ == 0.0) return {"Gear", PositionUnit::Radian};
    const double ij = angle(translation(*this, 1), translation(*this, 0), orbitIeJe->thez);
    const double ji = angle(translation(*this, 1, true), translation(*this, 0, true), orbitJeIe->thez);
    return {"Gear", PositionUnit::Radian, ji + (radiusI / radiusJ) * ij - aConstant};
}

PositionResidual RedundantConstraint::positionResidual() const
{
    if (!constraint || dynamic_cast<RedundantConstraint*>(constraint.get())) return {};
    return constraint->positionResidual();
}

namespace {
// Revisit the current graph after each topology change. No equation or owner
// references from an earlier assembly survive in the accepted-state check.
template<class Visitor>
void visitPositionSlots(const System& system, const Visitor& add)
{
    for (const auto& part : *system.parts) {
        const auto& frame = part->partFrame;
        add(part.get(), 0, frame->aGeu);
        size_t slot = 1;
        frame->aGabsDo([&](auto c) { add(part.get(), slot++, c); });
    }
    system.jointsMotionsLimitsDo([&](const auto& set) {
        if (!set->participatesInEquations()) return;
        size_t slot = 0;
        for (const auto& c : *set->constraints) add(set.get(), slot++, c);
    });
}
}

std::vector<PositionAssemblyObservation::Slot> PositionAssemblyObservation::inventory() const
{
    std::vector<Slot> slots;
    visitPositionSlots(system, [&](const Item* owner, size_t index, const std::shared_ptr<Constraint>& c) {
        if (auto wrapper = std::dynamic_pointer_cast<RedundantConstraint>(c))
            slots.push_back({owner, index, wrapper->constraint,
                wrapper->releasedAfterPosition ? PositionRole::Released : PositionRole::Removed});
        else
            slots.push_back({owner, index, c, PositionRole::Active});
    });
    return slots;
}

PositionAssemblyObservation::PositionAssemblyObservation(const System& system)
    : system(system), original(inventory())
{
    try {
        referenceLength = system.positionReferenceLength();
    }
    catch (const std::exception&) {
        // A missing diagnostic scale cannot invalidate an identity simulation.
    }
}

PositionAssemblyReport PositionAssemblyObservation::measure() const
{
    PositionAssemblyReport report;
    report.referenceLength = referenceLength;
    report.seconds = system.mbdTimeValue() * system.mbdUnits->time;
    const auto final = inventory();
    report.complete = std::isfinite(report.seconds) && std::isfinite(referenceLength)
        && referenceLength > 0.0 && original.size() == final.size();
    std::unordered_set<const Constraint*> seen;
    for (size_t i = 0; i < final.size(); ++i) {
        const auto& slot = final[i];
        if (i >= original.size() || original[i].owner != slot.owner || original[i].index != slot.index
            || original[i].equation != slot.equation || !slot.equation || !seen.insert(slot.equation.get()).second) {
            report.complete = false;
            continue;
        }
        PositionResidual residual;
        try {
            residual = slot.equation->positionResidual();
        }
        catch (const std::exception&) {
            // Keep unavailable measurements in the report. Never retry the solve here.
        }
        const bool length = residual.unit == PositionUnit::Metre;
        const double si = length ? residual.value * system.mbdUnits->length : residual.value;
        double normalized = residual.value;
        if (length)
            normalized = referenceLength > 0.0 ? si / referenceLength : unavailable;
        report.equations.push_back({slot.owner->name, slot.index, slot.role, residual, si, normalized});
        if (!std::isfinite(si) || !std::isfinite(normalized)) {
            report.complete = false;
            continue;
        }
        if (std::abs(normalized) > report.tolerance) ++report.violations;
        if (!report.worst || std::abs(normalized) > std::abs(report.equations[*report.worst].normalizedError))
            report.worst = report.equations.size() - 1;
    }
    return report;
}

namespace {
struct Component {
    double value = 0.0, rate = 0.0, acceleration = 0.0;
};
using VectorState = std::array<Component, 3>;

// Differentiate AOp * Apm * Ame including explicit prescribed motion.
// Removed constraints no longer receive Newton cache updates.
VectorState axisState(const EndFrmsptr& end, size_t column)
{
    VectorState result;
    auto* part = dynamic_cast<PartFrame*>(end->getPartFrame());
    const auto velocity = part ? part->aAdotOp() : nullptr;
    const auto acceleration = part ? part->aAddotOp() : nullptr;
    const auto explicitRate = end->getpAOept();
    const auto explicitAcceleration = end->getppAOeptpt();
    const auto mixed = part && explicitRate ? end->getppAOepEpt() : nullptr;
    for (size_t i = 0; i < 3; ++i) {
        auto& component = result[i];
        component.value = end->aAOe->atij(i, column);
        if (explicitRate) component.rate = explicitRate->atij(i, column);
        if (explicitAcceleration) component.acceleration = explicitAcceleration->atij(i, column);
        if (mixed) {
            for (size_t k = 0; k < 4; ++k)
                component.acceleration += 2 * mixed->at(k)->atij(i, column) * part->qEdotState->at(k);
        }
        if (!part) continue;
        for (size_t k = 0; k < 3; ++k) {
            for (size_t l = 0; l < 3; ++l) {
                const double local = end->getMarkerFrame()->aApm->atij(k, l) * end->aAme->atij(l, column);
                component.rate += velocity->atij(i, k) * local;
                component.acceleration += acceleration->atij(i, k) * local;
            }
        }
    }
    return result;
}

struct Derivatives {
    double rate = unavailable, acceleration = unavailable;
};

Derivatives removedDerivatives(const Constraint& equation, const PositionResidual& residual)
{
    const auto* pair = dynamic_cast<const ConstraintIeJe*>(&equation);
    if (!pair || !residual.axisI) return {};
    const auto& i = pair->eFrmI;
    const auto& j = pair->eFrmJ;
    if (!i || !j || !i->getMarkerFrame() || !j->getMarkerFrame() || i->has_s() || j->has_s())
        return {};
    VectorState x{}, y{};
    if (residual.kind == "DirectionCosine" && residual.axisJ) {
        x = axisState(i, *residual.axisI);
        y = axisState(j, *residual.axisJ);
    }
    else if (residual.kind == "Translation" || residual.kind == "AtPoint") {
        if (residual.kind == "AtPoint") x.at(*residual.axisI).value = 1.0;
        else x = axisState(i, *residual.axisI);
        const auto vi = i->vOeO(), vj = j->vOeO();
        const auto ai = i->aOeO(), aj = j->aOeO();
        for (size_t k = 0; k < 3; ++k)
            y[k] = {worldOffset(*pair, k), vj->at(k) - vi->at(k), aj->at(k) - ai->at(k)};
    }
    else return {};

    Derivatives result{0.0, 0.0};
    for (size_t k = 0; k < 3; ++k) {
        result.rate += x[k].rate * y[k].value + x[k].value * y[k].rate;
        result.acceleration += x[k].acceleration * y[k].value + 2 * x[k].rate * y[k].rate
                             + x[k].value * y[k].acceleration;
    }
    return result;
}
}

void SystemSolver::verifyRemovedConstraints(bool solvedDerivatives)
{
    visitPositionSlots(*system, [&](const Item* owner, size_t index, const std::shared_ptr<Constraint>& row) {
        const auto* wrapper = dynamic_cast<RedundantConstraint*>(row.get());
        if (!wrapper || wrapper->releasedAfterPosition) return;
        PositionResidual residual;
        try {
            residual = wrapper->positionResidual();
        }
        catch (const std::exception&) {
            // An unreadable equation cannot certify an accepted state.
        }
        const auto& units = *system->mbdUnits;
        const double seconds = system->mbdTimeValue() * units.time;
        const bool length = residual.unit == PositionUnit::Metre;
        const double si = length ? residual.value * units.length : residual.value;
        const double reference = length ? system->positionReferenceLength() : 1.0;
        const double normalized = reference > 0.0 ? si / reference : unavailable;
        auto label = [&]() {
            std::ostringstream out;
            out << std::setprecision(17) << "Removed constraint " << owner->name << " slot " << index
                << " (" << residual.kind << ") at " << seconds << " s";
            return out.str();
        };
        if (!std::isfinite(seconds) || !std::isfinite(reference) || !std::isfinite(normalized)
            || std::abs(normalized) > PositionAssemblyReport::tolerance) {
            std::ostringstream out;
            out << std::setprecision(17) << label() << " failed position verification, residual = " << si
                << (length ? " m" : residual.unit == PositionUnit::Radian ? " rad" : "")
                << ", normalized = " << normalized << ", tolerance = " << PositionAssemblyReport::tolerance;
            throw SimulationStoppingError(out.str());
        }
        if (!solvedDerivatives || !diagnoseRemovedDerivatives) return;

        Derivatives d;
        try {
            if (diagnosticTimeScale > 0.0) d = removedDerivatives(*wrapper->constraint, residual);
        }
        catch (const std::exception&) {
            // Unsupported frame derivatives are diagnostic only.
        }
        const double clockRatio = diagnosticTimeScale / units.time;
        const double scale = length ? units.length / reference : 1.0;
        const double rate = d.rate * scale * clockRatio;
        const double acceleration = d.acceleration * scale * clockRatio * clockRatio;
        constexpr double warning = 1.0e-8;
        if (!std::isfinite(rate) || !std::isfinite(acceleration))
            logString(label() + " has unavailable or nonfinite derivative diagnostics.");
        else if (std::abs(rate) > warning || std::abs(acceleration) > warning) {
            std::ostringstream out;
            out << std::setprecision(17) << label() << " derivative warning, normalized velocity = "
                << rate << ", normalized acceleration = " << acceleration << ", threshold = " << warning;
            logString(out.str());
        }
    });
}
