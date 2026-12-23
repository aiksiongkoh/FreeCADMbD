#include "PhysicalTime.h"
#include "Constant.h"
#include "SimulationStoppingError.h"
#include "SymTime.h"

#include <cmath>

using namespace MbD;

static void validateTimeScale(double secondsPerUnit)
{
    if (!std::isfinite(secondsPerUnit) || secondsPerUnit <= 0.0)
        throw SimulationStoppingError("Physical time scale must be finite and positive.");
}

std::shared_ptr<PhysicalTime> PhysicalTime::With(const std::shared_ptr<SymTime>& clock)
{
    return With(clock, 1.0);
}

std::shared_ptr<PhysicalTime> PhysicalTime::With(const std::shared_ptr<SymTime>& clock, double provisionalSecondsPerUnit)
{
    if (!clock) throw SimulationStoppingError("Physical time requires a solver clock.");
    validateTimeScale(provisionalSecondsPerUnit);
    return std::shared_ptr<PhysicalTime>(new PhysicalTime(clock, provisionalSecondsPerUnit));
}

PhysicalTime::PhysicalTime(const std::shared_ptr<SymTime>& clock, double provisionalSecondsPerUnit)
    : solverClock(clock), scale(Constant::With(provisionalSecondsPerUnit)), boundProduct(Symbolic::times(scale, clock))
{
    xexpression(solverClock, boundProduct);
}

bool PhysicalTime::bindingIntact() const
{
    return xx == solverClock && expression == boundProduct;
}

void PhysicalTime::requireBinding() const
{
    if (!bindingIntact()) throw SimulationStoppingError("Physical time binding was replaced.");
}

void PhysicalTime::createMbD()
{
    // The parser receives System's existing node. Its clock is already bound.
    requireBinding();
}

void PhysicalTime::finalizeScale(double secondsPerUnit)
{
    requireBinding();
    if (finalized) throw SimulationStoppingError("Physical time scale is already final.");
    validateTimeScale(secondsPerUnit);
    auto newScale = Constant::With(secondsPerUnit);
    boundProduct = Symbolic::times(newScale, solverClock);
    scale = newScale;
    expression = boundProduct;
    finalized = true;
}

double PhysicalTime::secondsPerUnit() const
{
    requireBinding();
    return scale->getValue();
}

double PhysicalTime::solverTimeFor(double seconds) const
{
    requireBinding();
    if (!std::isfinite(seconds))
        throw SimulationStoppingError("Physical time assignment requires finite seconds.");
    const double tau = seconds / scale->getValue();
    if (!std::isfinite(tau) || (tau == 0.0 && seconds != 0.0))
        throw SimulationStoppingError("Physical time assignment is outside the solver time range.");
    return tau;
}

double PhysicalTime::getValue()
{
    requireBinding();
    const double seconds = ExpressionX::getValue();
    if (!std::isfinite(seconds) || (seconds == 0.0 && xx->getValue() != 0.0))
        throw SimulationStoppingError("Physical time is outside the representable range in seconds.");
    return seconds;
}

Symsptr PhysicalTime::differentiateWRT(Symsptr variable)
{
    requireBinding();
    return ExpressionX::differentiateWRT(variable);
}

void PhysicalTime::setValue(double)
{
    throw SimulationStoppingError("Physical time is read-only. Update the solver clock instead.");
}

bool PhysicalTime::isClock(const SymTime& clock) const
{
    return bindingIntact() && solverClock.get() == &clock;
}

void PhysicalTime::arguments(Symsptr)
{
    throw SimulationStoppingError("Physical time cannot be rebound to another clock.");
}

// Keep the live node in expressions built while the scale is provisional.
Symsptr PhysicalTime::expandUntil(Symsptr self, std::shared_ptr<std::unordered_set<Symsptr>>)
{
    return self;
}

Symsptr PhysicalTime::simplifyUntil(Symsptr self, std::shared_ptr<std::unordered_set<Symsptr>>)
{
    return self;
}
