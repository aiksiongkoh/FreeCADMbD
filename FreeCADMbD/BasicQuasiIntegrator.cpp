/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>

#include "BasicQuasiIntegrator.h"
#include "IntegratorInterface.h"
#include "MovementLimits.h"
#include "SimulationStoppingError.h"
#include "SystemSolver.h"

using namespace MbD;

std::shared_ptr<BasicQuasiIntegrator> BasicQuasiIntegrator::With()
{
    auto inst = std::make_shared<BasicQuasiIntegrator>();
    inst->initialize();
    return inst;
}

void BasicQuasiIntegrator::firstStep()
{
    istep = 0;
    preFirstStep();
    iTry = 1;
    orderNew = 1;
    selectFirstStepSize();
    incrementTime();
    runInitialConditionTypeSolution();
    reportTrialStepStats();
    while (isRedoingFirstStep())
    {
        incrementTry();
        orderNew = 1;
        selectFirstStepSize();
        runInitialConditionTypeSolution();
        reportTrialStepStats();
    }
    postFirstStep();
    reportStepStats();
}

bool BasicQuasiIntegrator::isRedoingFirstStep()
{
    return false;
}

void BasicQuasiIntegrator::nextStep()
{
    preStep();
    iTry = 1;
    selectOrder();
    selectStepSize();
    incrementTime();
    runInitialConditionTypeSolution();
    reportTrialStepStats();
    postStep();
    reportStepStats();
}

void BasicQuasiIntegrator::reportStepStats()
{
    system->useQuasiStepStats(statistics);
}

void BasicQuasiIntegrator::reportTrialStepStats()
{
    statistics->istep = istep;
    statistics->t = t;
    statistics->h = direction * h;
    system->useTrialStepStats(statistics);
}

void BasicQuasiIntegrator::runInitialConditionTypeSolution()
{
    system->runInitialConditionTypeSolution();
}

void BasicQuasiIntegrator::selectFirstStepSize()
{
    selectQuasiStep(true);
}

void BasicQuasiIntegrator::selectStepSize()
{
    selectQuasiStep(false);
}

double BasicQuasiIntegrator::StepPlan::timeAt(size_t index, double direction) const
{
    if (index == count) return target;
    return std::fma(direction * static_cast<double>(index), step, origin) / secondsPerUnit;
}

void BasicQuasiIntegrator::selectQuasiStep(bool first)
{
    auto permitted = [&](double proposal) {
        return first ? system->suggestSmallerOrAcceptFirstStepSize(proposal)
                     : system->suggestSmallerOrAcceptStepSize(proposal);
    };
    if (first || iTry != 1 || (plan && (plan->target != system->tout ||
                                       plan->timeAt(plan->accepted, direction) != t))) {
        plan.reset();
    }
    if (iTry != 1) {
        hnew = permitted(0.25 * h);
        return;
    }

    // A full scheduled interval has a known duration. Differencing its
    // rounded endpoints can change the count by one, even at fixed hmin=hmax.
    const auto* solver = system->system;
    const size_t index = system->outputIndex;
    const bool scheduled = !plan && solver && index && system->hout == solver->hout &&
        t == solver->scheduledOutputTime(index - 1) && system->tout == solver->scheduledOutputTime(index);
    if (scheduled && solver->system) detail::checkMotionTarget(*solver->system, system->tout);
    const double remaining = direction * (system->tout - t);
    const double proposed = plan ? plan->step / plan->secondsPerUnit : scheduled ? system->hout : remaining;
    const double limit = permitted(proposed);
    if (!(limit > 0.0) || !std::isfinite(limit))
        throw SimulationStoppingError("Invalid kinematic step limit.");
    if (plan && limit == proposed) {
        hnew = proposed;
        return;
    }

    // A tighter movement limit or a restart partitions only the unsolved
    // remainder in solver coordinates. Never move the scheduled output.
    plan.reset();
    SystemSolver::OutputInterval interval{t, remaining, system->hmin, system->hmax, 1.0};
    if (scheduled) interval = solver->scheduledInterval(index);
    const double span = interval.duration;
    const double cap = scheduled && limit == solver->hmax ? interval.maximum :
        limit == proposed && scheduled ? span : limit * interval.secondsPerUnit;
    if (!(span > 0.0 && cap > 0.0) || !std::isfinite(span) || !std::isfinite(cap))
        throw SimulationStoppingError("Invalid kinematic interval or step limit.");
    double n = span <= cap ? 1.0 : std::ceil(span / cap);
    // Check adjacent representable counts when division rounds at an integer.
    if (n > 1.0 && (n - 1.0) * cap >= span && span / (n - 1.0) <= cap) n -= 1.0;
    if (n * cap < span || span / n > cap) n += 1.0;
    if (!(n >= 1.0 && n < 0x1p53 && n <= static_cast<double>(std::numeric_limits<size_t>::max())))
        throw SimulationStoppingError("Kinematic subdivision count cannot be represented.");
    const double step = span / n;
    hnew = step / interval.secondsPerUnit;
    if (step < interval.minimum || step > cap || hnew < system->hmin || hnew > limit || !(hnew > 0.0)) {
        std::ostringstream message;
        message << std::setprecision(17) << "Cannot partition interval to output " << index
                << " with duration " << span << ", minimum step " << interval.minimum
                << " and current maximum step " << cap << (scheduled ? " s." : " in solver units.");
        throw SimulationStoppingError(message.str());
    }
    plan = StepPlan{interval.origin, step, interval.secondsPerUnit, system->tout, static_cast<size_t>(n), 0};
}

void BasicQuasiIntegrator::incrementTime()
{
    if (!plan) return BasicIntegrator::incrementTime();
    const double next = plan->timeAt(plan->accepted + 1, direction);
    if (plan->accepted + 1 < plan->count && !(direction * (plan->target - next) > 0.0))
        throw SimulationStoppingError("Kinematic subdivision cannot resolve distinct time points.");
    incrementTimeTo(next);
}

void BasicQuasiIntegrator::acceptQuasiStep()
{
    if (!plan) return;
    ++plan->accepted;
    if (plan->accepted == plan->count || t != plan->timeAt(plan->accepted, direction))
        plan.reset();
}

void BasicQuasiIntegrator::postFirstStep()
{
    t = tnew;
    system->postFirstStep();
    acceptQuasiStep();
}

void BasicQuasiIntegrator::postStep()
{
    t = tnew;
    system->postStep();
    acceptQuasiStep();
}
