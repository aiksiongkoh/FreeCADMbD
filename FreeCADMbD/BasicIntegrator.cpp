/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cmath>
#include "BasicIntegrator.h"
#include "StableBackwardDifference.h"
#include "IntegratorInterface.h"
#include "SimulationStoppingError.h"
#include "TooSmallStepSizeError.h"

using namespace MbD;

std::shared_ptr<BasicIntegrator> BasicIntegrator::With()
{
    auto inst = std::make_shared<BasicIntegrator>();
    inst->initialize();
    return inst;
}

void BasicIntegrator::initialize()
{
    Solver::initialize();
    //statistics = IdentityDictionary new.
    tpast = std::make_shared<std::vector<double>>();
    opBDF = StableBackwardDifference::With();
    opBDF->timeNodes = tpast;
}

void BasicIntegrator::initializeLocally()
{
    _continue = true;
}

void BasicIntegrator::iStep(size_t integer)
{
    istep = integer;
    opBDF->setiStep(integer);
}

void BasicIntegrator::postFirstStep()
{
    t = tnew;
    system->postFirstStep();
}

void BasicIntegrator::postRun()
{
    //Do nothing.
}

void BasicIntegrator::postStep()
{
    t = tnew;
    system->postStep();
}

void BasicIntegrator::initializeGlobally()
{
    //"Get info from system and prepare for start of simulation."
    //"Integrator asks system for info. Not system setting integrator."

    sett(system->tstart);
    direction = system->direction;
    orderMax = system->orderMax();
}

void BasicIntegrator::setSystem(Solver* sys)
{
    system = static_cast<IntegratorInterface*>(sys);
}

void BasicIntegrator::calcOperatorMatrix()
{
    opBDF->calcOperatorMatrix();
}

double BasicIntegrator::checkedStepTime(double start, std::optional<double> target)
{
    double next = target ? *target : start + direction * hnew;
    // A step selected as the full distance to an output can lose the
    // target in the subtraction/addition round trip, especially across zero.
    if (!target && system && hnew == direction * (system->tout - start))
        next = system->tout;
    // The transition out of startup can reuse hnew without selecting a
    // step. Limit here so that inherited steps and retries also land exactly.
    if (system && system->motionBoundary) {
        const double boundary = *system->motionBoundary;
        if (direction * (next - boundary) >= 0.0) {
            hnew = direction * (boundary - start);
            if (hnew < system->hmin) throw TooSmallStepSizeError("");
            next = boundary;
        }
    }
    if (!std::isfinite(next) || !(direction * (next - start) > 0.0))
        throw SimulationStoppingError("Integration step cannot advance time in the requested direction.");
    if (system) system->validatePhysicalTimeAdvance(start, next);
    return next;
}

void BasicIntegrator::incrementTime()
{
    incrementTimeTo(std::nullopt);
}

void BasicIntegrator::incrementTimeTo(std::optional<double> target)
{
    const double next = checkedStepTime(t, target);
    tpast->insert(tpast->begin(), t);

    if (tpast->size() > (orderMax + 1)) { tpast->pop_back(); }
    auto istepNew = istep + 1;
    iStep(istepNew);
    setorder(orderNew);
    h = hnew;
    settnew(next);
    calcOperatorMatrix();
    system->incrementTime(tnew);
}

void BasicIntegrator::incrementTry()
{
    iTry++;
}

void BasicIntegrator::logString(const std::string& str)
{
    system->logString(str);
}

void BasicIntegrator::run()
{
    preRun();
    initializeLocally();
    initializeGlobally();
    firstStep();
    subsequentSteps();
    finalize();
    reportStats();
    postRun();
}

void BasicIntegrator::selectOrder()
{
    //"Increase order consecutively with step."
    if (iTry == 1) orderNew = std::min(istep + 1, orderMax);
}

void BasicIntegrator::preFirstStep()
{
    system->preFirstStep();
}

void BasicIntegrator::preRun()
{
    //Do nothing.
}

void BasicIntegrator::preStep()
{
    system->preStep();
}

void BasicIntegrator::reportStats()
{
    //Do nothing.
}

void BasicIntegrator::setorder(size_t o)
{
    order = o;
    opBDF->setorder(o);
}

void BasicIntegrator::settnew(double t)
{
    tnew = t;
    settime(t);
}

void BasicIntegrator::sett(double tt)
{
    t = tt;
    opBDF->settime(tt);
}

void BasicIntegrator::settime(double tt)
{
    opBDF->settime(tt);
}

double BasicIntegrator::tprevious() const
{
    return tpast->at(0);
}

FColDsptr BasicIntegrator::yDerivat(size_t n, double time)
{
    throw SimulationStoppingError("To be implemented.");
}

void BasicIntegrator::subsequentSteps()
{
    while (_continue) { nextStep(); }
}
