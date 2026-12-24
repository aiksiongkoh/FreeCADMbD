#include "PositionAssemblyObservation.h"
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

#include <cmath>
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

std::vector<PositionAssemblyObservation::Slot> PositionAssemblyObservation::inventory() const
{
    std::vector<Slot> slots;
    auto add = [&](const Item* owner, size_t index, const std::shared_ptr<Constraint>& c) {
        if (auto wrapper = std::dynamic_pointer_cast<RedundantConstraint>(c))
            slots.push_back({owner, index, wrapper->constraint,
                wrapper->releasedAfterPosition ? PositionRole::Released : PositionRole::Removed});
        else
            slots.push_back({owner, index, c, PositionRole::Active});
    };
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
        if (length && system.preparationState() != System::PreparationState::Prepared)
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
