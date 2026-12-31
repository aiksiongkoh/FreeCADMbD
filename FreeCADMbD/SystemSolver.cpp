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
#include <cmath>
#include <limits>
#include <string>

#include "SystemSolver.h"
#include "PositionAssemblyObservation.h"
#include "PhysicalTime.h"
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
#include "MotionSplineEvents.h"
#include "PosICDragNewtonRaphson.h"
#include "PosICDragLimitNewtonRaphson.h"
#include "LimitIJ.h"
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

static void validateSchedule(double tstart, double tend, double hout)
{
    if (!std::isfinite(tstart) || !std::isfinite(tend))
        throw SimulationStoppingError("Simulation times tstart and tend must be finite.");
    if (tstart == tend) return; // Initial conditions only.
    if (!std::isfinite(hout) || hout <= 0.0)
        throw SimulationStoppingError("Output interval hout must be finite and positive.");
    const double first = tstart < tend ? tstart + hout : tstart - hout;
    if (!std::isfinite(first) || first == tstart)
        throw SimulationStoppingError("Output interval hout cannot advance tstart to a finite first output time.");
}

static void validateStepBounds(double tstart, double tend, double hmin, double hmax)
{
    if (tstart == tend) return; // No integration steps for initial conditions alone.
    // Zero removes the user minimum. Each step must still advance time.
    if (!std::isfinite(hmin) || hmin < 0.0)
        throw SimulationStoppingError("Minimum step size hmin must be finite and nonnegative.");
    if (!std::isfinite(hmax) || hmax <= 0.0)
        throw SimulationStoppingError("Maximum step size hmax must be finite and positive.");
    if (hmin > hmax)
        throw SimulationStoppingError("Minimum step size hmin must not exceed maximum step size hmax.");
}

void SystemSolver::validateSimulationTimes() const
{
    validateSchedule(tstart, tend, hout);
}

void SystemSolver::validateStepSizeLimits() const
{
    validateStepBounds(tstart, tend, hmin, hmax);
}

void SystemSolver::nondimensionalizeTimes(const std::shared_ptr<Units>& units)
{
    if (timeConversionClosed)
        throw SimulationStoppingError("Convert simulation times once before local initialization.");
    if (!units || !std::isfinite(units->time) || units->time <= 0.0)
        throw SimulationStoppingError("Simulation times require a finite positive time scale.");
    validateSimulationTimes();
    validateStepSizeLimits();

    const double scale = units->time;
    const auto convert = [scale](double seconds, const char* parameter) {
        const double value = seconds / scale;
        if (!std::isfinite(value) || (seconds != 0.0 && value == 0.0))
            throw SimulationStoppingError(std::string("Unrepresentable scaled time parameter ") + parameter + ".");
        return value;
    };
    const double start = convert(tstart, "tstart");
    const double end = convert(tend, "tend");
    const double recoveredStart = start * scale;
    const double recoveredEnd = end * scale;
    if (!std::isfinite(recoveredStart) || !std::isfinite(recoveredEnd))
        throw SimulationStoppingError("Scaled simulation endpoints cannot be recovered in seconds.");

    // Initial conditions alone do not consume or require valid integration intervals.
    if (tstart != tend) {
        const double sign = tstart < tend ? 1.0 : -1.0;
        if (sign * end <= sign * start || sign * recoveredEnd <= sign * recoveredStart)
            throw SimulationStoppingError("Time scaling collapses distinct simulation endpoints.");
        const double output = convert(hout, "hout");
        const double minimum = convert(hmin, "hmin");
        const double maximum = convert(hmax, "hmax");
        validateSchedule(start, end, output);
        validateStepBounds(start, end, minimum, maximum);

        // A step can advance solver time yet round back to the same SI timestamp.
        const double stepSeconds = (start + sign * output) * scale;
        const double firstSeconds = ((tstart + sign * hout) / scale) * scale;
        if (!std::isfinite(stepSeconds) || sign * stepSeconds <= sign * recoveredStart ||
            !std::isfinite(firstSeconds) || sign * firstSeconds <= sign * recoveredStart)
            throw SimulationStoppingError("Scaled output interval hout cannot advance physical time.");
        startSeconds = tstart;
        endSeconds = tend;
        intervalSeconds = hout;
        minStepSeconds = hmin;
        maxStepSeconds = hmax;
        hout = output;
        hmin = minimum;
        hmax = maximum;
    }
    tstart = start;
    tend = end;
    scheduleTimeScale = scale;
    timeConversionClosed = true;
}

double SystemSolver::secondsPerTimeUnit() const
{
    // A standalone solver can drive an output schedule without a System clock.
    return system ? system->physicalTime()->secondsPerUnit() : scheduleTimeScale;
}

void SystemSolver::nondimensionalizeMovementLimits(const std::shared_ptr<Units>& units)
{
    if (movementLimitsClosed)
        throw SimulationStoppingError("Convert movement limits once before local initialization.");
    if (!units || !std::isfinite(units->length) || units->length <= 0.0 ||
        !std::isfinite(units->time) || units->time <= 0.0 || units->angle != 1.0 ||
        !std::isfinite(units->velocity) || units->velocity <= 0.0 ||
        !std::isfinite(units->omega) || units->omega <= 0.0 ||
        units->velocity != units->length / units->time || units->omega != units->angle / units->time)
        throw SimulationStoppingError("Movement limits require consistent length, time and angular units.");

    const auto scaled = [](double value, double scale) {
        if (!std::isfinite(value) || value <= 0.0 || !std::isfinite(scale) || scale <= 0.0)
            throw SimulationStoppingError("Movement limits and scales must be finite and positive.");
        const double result = value / scale;
        if (!std::isfinite(result) || result == 0.0)
            throw SimulationStoppingError("Unrepresentable movement limit.");
        return result;
    };
    const double translation = scaled(translationLimit, units->length);
    const double rotation = scaled(rotationLimit, units->angle);
    translationLimit = translation;
    rotationLimit = rotation;
    movementLimitsClosed = true;
}

void SystemSolver::initializeLocally()
{
    if (system) system->requireUsablePreparation();
    timeConversionClosed = true;
    movementLimitsClosed = true;
    setsOfRedundantConstraints = std::make_shared<std::vector<std::shared_ptr<std::set<std::string>>>>();
    direction = (tstart < tend) ? 1.0 : -1.0;
    firstOutputIndex = 1;
    toutFirst = tstart == tend ? tstart : scheduledOutputTime(firstOutputIndex);
}

void SystemSolver::initializeGlobally()
{
    //Do nothing.
}

void SystemSolver::verifyAcceptedState(bool solvedDerivatives)
{
    verifyRemovedConstraints(solvedDerivatives);
    // A zero-duration assembly can represent a pre-drag pose outside its stops.
    if ((intervalSeconds == 0.0 && tstart == tend) || system->limits->empty()) return;
    const auto& units = *system->mbdUnits;
    const double seconds = system->mbdTimeValue() * units.time;
    for (const auto& limit : *system->limits)
        limit->verifyTravel(units, seconds);
}

void SystemSolver::runAllIC(PositionAssemblyAttempt* initial, bool verifyRestart)
{
    using Outcome = PositionAssemblyAttempt::Outcome;
    const bool verify = initial || verifyRestart;
    while (true)
    {
        // Consume the initial phase before any contact can change topology.
        auto* phase = initial;
        initial = nullptr;
        if (phase) phase->outcome = Outcome::Stopped;
        positionReport.reset();
        initializeLocally();
        initializeGlobally();

        const PositionAssemblyObservation observation(*system);
        do {
            runPositionPass(phase);
            if (phase && phase->outcome == Outcome::IterationLimit) {
                // No converged candidate. Check coverage without publishing a report.
                if (!observation.measure().complete) phase->outcome = Outcome::Incomplete;
                return;
            }
        } while (needToRedoPosIC());
        positionReport = observation.measure();
        if (phase) {
            phase->report = positionReport;
            phase->removed = std::ranges::count(positionReport->equations,
                                                PositionRole::Removed, &PositionEquation::role);
            if (!positionReport->complete) phase->outcome = Outcome::Incomplete;
            else if (!positionReport->withinTolerance()) phase->outcome = Outcome::ExcessResidual;
            else phase->outcome = Outcome::Accepted;
            if (phase->outcome != Outcome::Accepted) return;
        }
        else if (verify && !positionReport->withinTolerance()) {
            throw SimulationStoppingError("Position verification failed after a topology change.");
        }
        runVelIC();
        runAccIC();

        auto discontinuities = system->discontinuitiesAtIC();
        if (discontinuities->empty())
        {
            verifyAcceptedState(true);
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
    runPositionPass(nullptr);
}

void SystemSolver::runPositionPass(PositionAssemblyAttempt* initial)
{
    if (system) system->requireUsablePreparation();
    auto solver = PosICNewtonRaphson::With();
    icTypeSolver = solver;
    solver->setSystem(this);
    if (!initial) {
        solver->run();
        return;
    }
    try {
        solver->run();
    }
    catch (const PositionIterationLimit&) {
        if (!solver->finiteIterate()) throw;
        initial->outcome = PositionAssemblyAttempt::Outcome::IterationLimit;
        initial->removed = allRedundantConstraints()->size();
    }
    initial->updates += solver->updateCount();
    initial->limitedUpdates += std::ranges::count_if(solver->corrections(),
        [](const auto& step) { return step.scale < 1.0; });
    if (!solver->finiteIterate())
        throw SimulationStoppingError("Nonfinite initial position iterate.");
}

void SystemSolver::runVelIC()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = VelICSolver::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runAccIC()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = AccICNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void MbD::SystemSolver::runStaticIC()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = StaticICNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
    verifyAcceptedState(false);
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
    if (system) system->requireUsablePreparation();
    auto solver = std::make_shared<CollisionDerivativeICSolver>(collisionIntegrator);
    icTypeSolver = solver;
    solver->run();
}

void SystemSolver::runBasicCollision()
{
    if (system) system->requireUsablePreparation();
    basicIntegrator = collisionIntegrator;
    collisionIntegrator->run();
    if (!(collisionIntegrator->result().normalImpulse > 0))
        throw SimulationStoppingError("Collision integration ended before locating the terminal impulse.");
    collisionJoint->finishCollision(collisionIntegrator->result());
}

void SystemSolver::runBasicKinematic()
{
    if (system) system->requireUsablePreparation();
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
    if (system) system->requireUsablePreparation();
    runPosICDrag(dragParts);
    runPosICDragLimit();
}

void SystemSolver::runQuasiKinematic()
{
    if (system) system->requireUsablePreparation();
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
    if (system) system->requireUsablePreparation();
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

void SystemSolver::runBasicDynamic(bool verifyRestarts)
{
    if (system) system->requireUsablePreparation();
    const double integrationDirection = tstart <= tend ? 1.0 : -1.0;
    if (tstart == tend) return;
    MotionSplineEvents events(*system);
    while (integrationDirection*(tend-tstart) > 0) {
        auto dynamics = DynIntegrator::With();
        dynamics->motionBoundary = events.select(tstart, tend);
        try {
            basicIntegrator = dynamics;
            basicIntegrator->setSystem(this);
            basicIntegrator->run();
            return;
        }
        catch (const DiscontinuityError& ex) {
            if (ex.types().empty() || !std::ranges::all_of(ex.types(), [](auto type) {
                return type == LIFTOFF || type == TOUCHDOWN || type == REBOUND || type == MOTION_KNOT;
            })) throw SimulationStoppingError("Unsupported dynamic discontinuity.");
            // Never carry BDF history across a contact or a velocity jump.
            if (std::ranges::find(ex.types(), MOTION_KNOT) != ex.types().end())
                events.switchToOutgoing();
            const double nextOutput = toutFirst;
            runAllIC(nullptr, verifyRestarts);
            toutFirst = nextOutput;
            firstOutputIndex = dynamics->outputIndex;
            if (dynamics->outputAtMotionBoundary) output();
        }
    }
}

void SystemSolver::runPosKine()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = PosKineNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runVelKine()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = VelKineSolver::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runAccKine()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = AccKineNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runPosICDrag(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts)
{
    if (system) system->requireUsablePreparation();
    auto newtonRaphson = PosICDragNewtonRaphson::With();
    newtonRaphson->setdragParts(dragParts);
    icTypeSolver = newtonRaphson;
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runPosICDragLimit()
{
    if (system) system->requireUsablePreparation();
    auto newtonRaphson = PosICDragLimitNewtonRaphson::With();
    icTypeSolver = newtonRaphson;
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runPosICKine()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = PosICKineNewtonRaphson::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runVelICKine()
{
    if (system) system->requireUsablePreparation();
    icTypeSolver = VelICKineSolver::With();
    icTypeSolver->setSystem(this);
    icTypeSolver->run();
}

void SystemSolver::runAccICKine()
{
    if (system) system->requireUsablePreparation();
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

SystemSolver::OutputInterval SystemSolver::scheduledInterval(size_t index) const
{
    if (!index) throw SimulationStoppingError("Output intervals are numbered from one.");
    // Preserve the nominal SI bounds even when scaled timestamps round in
    // opposite directions. A standalone solver already works in seconds.
    if (intervalSeconds > 0.0) {
        const double sign = startSeconds < endSeconds ? 1.0 : -1.0;
        return {std::fma(static_cast<double>(index - 1), sign * intervalSeconds, startSeconds),
                intervalSeconds, minStepSeconds, maxStepSeconds, scheduleTimeScale};
    }
    return {scheduledOutputTime(index - 1), hout, hmin, hmax, 1.0};
}

double SystemSolver::scheduledOutputTime(size_t index) const
{
    // Form each sample once in the original SI coordinates. A restart
    // changes tstart but must never shift the output grid.
    const double origin = intervalSeconds > 0.0 ? startSeconds :
        (tstartPasts->empty() ? tstart : tstartPasts->back());
    const double end = intervalSeconds > 0.0 ? endSeconds : tend;
    const double step = intervalSeconds > 0.0 ? intervalSeconds : hout;
    const double sign = origin < end ? 1.0 : -1.0;
    const double seconds = std::fma(static_cast<double>(index), sign * step, origin);
    // Allow rounding of the interval and duration, never a fraction of
    // the absolute epoch. Cap the error below half a sample.
    const double span = std::abs(end - origin);
    const double tolerance = std::min(0.25 * step, 2 * std::numeric_limits<double>::epsilon() * span);
    if (std::abs(seconds - end) <= tolerance) return tend;
    return seconds / scheduleTimeScale;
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
