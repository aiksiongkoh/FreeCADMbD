/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <vector>
#include <set>
#include <algorithm>
#include <string>

#include "SystemSolver.h"
#include "System.h"
#include "NewtonRaphson.h"
#include "PosICNewtonRaphson.h"
#include "RedundantConstraint.h"
#include "NotKinematicError.h"
#include "ICKineIntegrator.h"
#include "StaticICNewtonRaphson.h"
#include "QuasiStaticIntegrator.h"
#include "KineIntegrator.h"
#include "DiscontinuityError.h"
#include "PosICKineNewtonRaphson.h"
#include "PosKineNewtonRaphson.h"
#include "VelICSolver.h"
#include "AccICNewtonRaphson.h"
#include "VelKineSolver.h"
#include "AccKineNewtonRaphson.h"
#include "VelICKineSolver.h"
#include "AccICKineNewtonRaphson.h"
#include "DynIntegrator.h"
#include "PosICDragNewtonRaphson.h"
#include "PosICDragLimitNewtonRaphson.h"
#include "SimulationStoppingError.h"
#include "CollisionIntegrator.h"
#include "CollisionDerivativeICSolver.h"
#include "IntermittentCVCVContact.h"

using namespace MbD;

std::shared_ptr<SystemSolver> SystemSolver::With()
{
    auto inst = std::make_shared<SystemSolver>();
    inst->initialize();
    return inst;
}

void SystemSolver::initialize()
{
    tstartPasts = std::make_shared<std::vector<double>>();
}

void SystemSolver::run()
{
    throw SimulationStoppingError("To be implemented.");
}

void SystemSolver::setSystem(Solver*)
{
    //Do not use
    throw SimulationStoppingError("To be implemented.");
}

void SystemSolver::initializeLocally()
{
    setsOfRedundantConstraints = std::make_shared<std::vector<std::shared_ptr<std::set<std::string>>>>();
    direction = (tstart < tend) ? 1.0 : -1.0;
    toutFirst = tstart + (direction * hout);
}

void SystemSolver::initializeGlobally()
{
    //Do nothing.
}

void SystemSolver::runAllIC()
{
    while (true)
    {
        initializeLocally();
        initializeGlobally();

        runPosIC();
        while (needToRedoPosIC())
        {
            runPosIC();
        }

        runVelIC();
        runAccIC();

        auto discontinuities = system->discontinuitiesAtIC();
        if (discontinuities->empty())
        {
            break;
        }

        if (std::ranges::all_of(*discontinuities, [](const auto& type) { return type == "LIFTOFF" || type == "TOUCHDOWN"; }))
            continue; // The contact has released its equations; rebuild consistent ICs.

        if (std::ranges::find(*discontinuities, "REBOUND") == discontinuities->end())
        {
            std::string message = "Unhandled discontinuity at IC:";
            for (const auto& discontinuity : *discontinuities)
            {
                message += " " + discontinuity;
            }
            throw SimulationStoppingError(message);
        }

        preCollision();
        runCollisionDerivativeIC();
        runBasicCollision();
    }
}

size_t SystemSolver::numberContactParameters(size_t first) const
{
    return system->numberContactParameters(first);
}

void SystemSolver::runPosIC()
{
    icTypeSolver = PosICNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runVelIC()
{
    icTypeSolver = VelICSolver::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runAccIC()
{
    icTypeSolver = AccICNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void MbD::SystemSolver::runStaticIC()
{
    icTypeSolver = StaticICNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

bool SystemSolver::needToRedoPosIC()
{
    auto allRedunCons = allRedundantConstraints();
    auto newSet = std::make_shared<std::set<std::string>>();
    for (auto con : *allRedunCons) {
        auto aaa = std::static_pointer_cast<RedundantConstraint>(con);
        auto bbb = aaa->constraint->name;
        newSet->insert(bbb);
    }
    //std::transform(allRedunCons->begin(), allRedunCons->end(), newSet->begin(), [](auto con) {
    //    return std::static_pointer_cast<RedundantConstraint>(con)->constraint->name;
    //    });
    if (newSet->empty()) return false;
    auto itr = std::find_if(setsOfRedundantConstraints->begin(), setsOfRedundantConstraints->end(), [&](auto set) {
        for (auto name : *set) {
            if (newSet->find(name) == newSet->end()) return false;
        }
        return true;
        });
    if (itr != setsOfRedundantConstraints->end()) {
        //"Same set of redundant constraints found."
        setsOfRedundantConstraints->push_back(newSet);
        return false;
    }
    if (setsOfRedundantConstraints->size() >= 2) {
        auto it = std::find_if(setsOfRedundantConstraints->begin(), setsOfRedundantConstraints->end(), [&](auto set) {
            return set->size() == newSet->size();
            });
        if (it != setsOfRedundantConstraints->end()) {
            //"Equal number of redundant constraints found."
            setsOfRedundantConstraints->push_back(newSet);
            return false;
        }
    }
    setsOfRedundantConstraints->push_back(newSet);
    partsJointsMotionsLimitsDo([&](auto item) { item->reactivateRedundantConstraints(); });
    return true;
}

void SystemSolver::preCollision()
{
    if (direction < 0) throw SimulationStoppingError("Backward collision integration is not yet supported.");
    if (!std::isfinite(collisionMaxStep) || collisionMaxStep <= 0)
        throw SimulationStoppingError("Maximum impulse step must be positive and finite.");
    if (orderMax < 1 || !std::isfinite(corAbsTol) || corAbsTol <= 0
        || !std::isfinite(corRelTol) || corRelTol < 0)
        throw SimulationStoppingError("Configure a positive BDF order and absolute corrector tolerance before collision integration.");
    collisionJoint.reset();
    for (auto joint : *system->contacts) {
        auto contact = std::dynamic_pointer_cast<IntermittentCVCVContact>(joint);
        if (contact && contact->isInCollision()) {
            if (collisionJoint) throw SimulationStoppingError("Simultaneous impacts require a multiple-contact collision model.");
            collisionJoint = contact;
        }
    }
    if (!collisionJoint) throw SimulationStoppingError("No active collision contact was found.");
    for (auto joint : *system->contacts) {
        auto contact = std::dynamic_pointer_cast<IntermittentCVCVContact>(joint);
        if (contact && contact != collisionJoint && contact->isInContact()) contact->releaseContact();
    }
    collisionIntegrator = CollisionIntegrator::With(collisionJoint);
    collisionIntegrator->setSystem(this);
    collisionIntegrator->prepare();
}

void SystemSolver::runCollisionDerivativeIC()
{
    auto solver = std::make_shared<CollisionDerivativeICSolver>(collisionIntegrator);
    icTypeSolver = solver;
    solver->run();
}

void SystemSolver::runBasicCollision()
{
    basicIntegrator = collisionIntegrator;
    collisionIntegrator->run();
    if (!(collisionIntegrator->result().normalImpulse > 0))
        throw SimulationStoppingError("Collision integration ended before locating the terminal impulse.");
    collisionJoint->finishCollision(collisionIntegrator->result());
}

void SystemSolver::runBasicKinematic()
{
    if (tstart == tend) return;
    try {
        basicIntegrator = KineIntegrator::With();
        basicIntegrator->setSystem(this);
        basicIntegrator->run();
    }
    catch (const NotKinematicError& ex) {
        runQuasiKinematic();
    }
}

void SystemSolver::runPreDrag()
{
    initializeLocally();
    initializeGlobally();
    runPosIC();
}

void SystemSolver::runDragStep(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts)
{
    runPosICDrag(dragParts);
    runPosICDragLimit();
}

void SystemSolver::runQuasiKinematic()
{
    if (tstart == tend) return;
    try {
        basicIntegrator = ICKineIntegrator::With();
        basicIntegrator->setSystem(this);
        basicIntegrator->run();
    }
    catch (DiscontinuityError ex) {
        discontinuityBlock();
    }
}

void SystemSolver::runQuasiStatic()
{
    if (tstart == tend) return;
    try {
        basicIntegrator = QuasiStaticIntegrator::With();
        basicIntegrator->setSystem(this);
        basicIntegrator->run();
    }
    catch (DiscontinuityError ex) {
        discontinuityBlock();
    }
}

void SystemSolver::runBasicDynamic()
{
    const double integrationDirection = tstart <= tend ? 1.0 : -1.0;
    while (integrationDirection*(tend-tstart) > 0) {
        try {
            basicIntegrator = DynIntegrator::With();
            basicIntegrator->setSystem(this);
            basicIntegrator->run();
            return;
        }
        catch (const DiscontinuityError& ex) {
            if (ex.types().empty() || !std::ranges::all_of(ex.types(), [](auto type) {
                return type == LIFTOFF || type == TOUCHDOWN || type == REBOUND;
            })) throw SimulationStoppingError("Unsupported dynamic discontinuity.");
            // DynIntegrator has placed the physical state at the event and the
            // joints have changed their active equations. A fresh integrator
            // discards multistep history belonging to the former equation set.
            const double nextOutput = toutFirst;
            runAllIC();
            toutFirst = nextOutput;
        }
    }
}

void SystemSolver::runPosKine()
{
    icTypeSolver = PosKineNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runVelKine()
{
    icTypeSolver = VelKineSolver::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runAccKine()
{
    icTypeSolver = AccKineNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runPosICDrag(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts)
{
    auto newtonRaphson = PosICDragNewtonRaphson::With();
    newtonRaphson->setdragParts(dragParts);
    icTypeSolver = newtonRaphson;
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runPosICDragLimit()
{
    auto newtonRaphson = PosICDragLimitNewtonRaphson::With();
    icTypeSolver = newtonRaphson;
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runPosICKine()
{
    icTypeSolver = PosICKineNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runVelICKine()
{
    icTypeSolver = VelICKineSolver::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runAccICKine()
{
    icTypeSolver = AccICKineNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::partsJointsMotionsLimitsDo(const std::function<void(std::shared_ptr<Item>)>& f)
{
    system->partsJointsMotionsLimitsDo(f);
}

void SystemSolver::logString(const std::string& str)
{
    system->logString(str);
}

std::shared_ptr<std::vector<std::shared_ptr<Part>>> SystemSolver::parts()
{
    return system->parts;
}

std::shared_ptr<std::vector<std::shared_ptr<LimitIJ>>> SystemSolver::limits()
{
    return system->limits;
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> SystemSolver::essentialConstraints()
{
    return system->essentialConstraints();
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> SystemSolver::displacementConstraints()
{
    return system->displacementConstraints();
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> SystemSolver::perpendicularConstraints()
{
    return system->perpendicularConstraints();
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> SystemSolver::allRedundantConstraints()
{
    return system->allRedundantConstraints();
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> SystemSolver::allConstraints()
{
    return system->allConstraints();
}

void SystemSolver::postNewtonRaphson()
{
    throw SimulationStoppingError("To be implemented.");
}

void SystemSolver::partsJointsMotionsLimitsForcesTorquesDo(const std::function<void(std::shared_ptr<Item>)>& f)
{
    system->partsJointsMotionsLimitsForcesTorquesDo(f);
}

void SystemSolver::discontinuityBlock()
{
    throw SimulationStoppingError("To be implemented.");
}

double SystemSolver::startTime()
{
    return tstart;
}

double SystemSolver::outputStepSize()
{
    return hout;
}

double SystemSolver::maxStepSize()
{
    return hmax;
}

double SystemSolver::minStepSize()
{
    return hmin;
}

double SystemSolver::firstOutputTime()
{
    return toutFirst;
}

double SystemSolver::endTime()
{
    return tend;
}

void SystemSolver::settime(double tnew)
{
    system->mbdTimeValue(tnew);
}

void SystemSolver::errorTol(double tol)
{
    errorTolPosKine = tol;
    errorTolAccKine = tol;
    corAbsTol = tol;
    corRelTol = tol;
    intAbsTol = tol;
    intRelTol = tol;
}

double SystemSolver::integrationRelativeTolerance()
{
    if (intRelTol == 0.0) {
        return 1.0e-6;
    }
    else {
        return intRelTol;
    }
}

double SystemSolver::integrationAbsoluteTolerance()
{
    if (intAbsTol == 0.0) {
        return 1.0e-6;
    }
    else {
        return intAbsTol;
    }
}

double SystemSolver::correctorRelativeTolerance()
{
    if (corRelTol == 0.0) {
        return 1.0e-6;
    }
    else {
        return corRelTol;
    }
}

double SystemSolver::correctorAbsoluteTolerance()
{
    if (corAbsTol == 0.0) {
        return 1.0e-6;
    }
    else {
        return corAbsTol;
    }
}

void SystemSolver::tstartPastsAddFirst(double tstartPast)
{
    tstartPasts->insert(tstartPasts->begin(), tstartPast);
}

void SystemSolver::output()
{
    system->outputFor(DYNAMIC);
}

void SystemSolver::time(double t)
{
    system->mbdTimeValue(t);
}

bool SystemSolver::limitsSatisfied()
{
    return     system->limitsSatisfied();
}

void SystemSolver::deactivateLimits()
{
    system->deactivateLimits();
}

void SystemSolver::useKineTrialStepStats(std::shared_ptr<SolverStatistics> stats)
{
    system->useKineTrialStepStats(stats);
}

void SystemSolver::useDynTrialStepStats(std::shared_ptr<SolverStatistics> stats)
{
    system->useDynTrialStepStats(stats);
}

void SystemSolver::useDAEStepStats(std::shared_ptr<SolverStatistics> stats)
{
    throw SimulationStoppingError("To be implemented.");
}
