/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <string>
#include <cassert>
#include <algorithm>
#include <cmath>
#include <limits>

#include "DynIntegrator.h"
#include "MovementLimits.h"
#include "MotionEvaluation.h"
#include "AccICNewtonRaphson.h"
#include "AccKineNewtonRaphson.h"
#include "PosKineNewtonRaphson.h"
#include "VelKineSolver.h"
#include "VelICSolver.h"
#include "BasicIntegrator.h"
#include "SystemSolver.h"
#include "System.h"
#include "PhysicalTime.h"
#include "Solver.h"
#include "Item.h"
#include "SingularMatrixError.h"
#include "SimulationStoppingError.h"
#include "TooSmallStepSizeError.h"
#include "TooManyTriesError.h"
#include "Constraint.h"
#include "EndFrames.h"
#include "Part.h"
#include "DiscontinuityError.h"
#include "BasicDAEIntegrator.h"

using namespace MbD;

std::shared_ptr<DynIntegrator> DynIntegrator::With()
{
    auto inst = std::make_shared<DynIntegrator>();
    inst->initialize();
    return inst;
}

void DynIntegrator::assignEquationNumbers()
{
    //"Equation order is p,q,s,u,w,mubar,mu."

    auto parts = system->parts();
    //auto uHolders = system->uHolders();
    auto constraints = system->allConstraints();
    ncon = constraints->size();
    size_t eqnNo = 0;
    for (auto part : *parts) {
        part->ipX = eqnNo;
        eqnNo = eqnNo + 3;
        part->ipE = eqnNo;
        eqnNo = eqnNo + 4;
    }
    const size_t firstCoordinate = eqnNo;
    for (auto part : *parts) {
        part->iqX(eqnNo);
        eqnNo = eqnNo + 3;
        part->iqE(eqnNo);
        eqnNo = eqnNo + 4;
    }

    eqnNo = system->numberContactParameters(eqnNo);
    //for (auto uHolder : *uHolders) {
    //    uHolder->iu(eqnNo);
    //    eqnNo += 1;
    //}
    // Count positions and contact parameters, excluding the momentum block.
    // The kinematic solvers still have to check for singularity.
    squareKinematics = eqnNo - firstCoordinate == ncon;
    for (auto con : *constraints) {
        con->iG = eqnNo;
        eqnNo += 1;
    }
    neqn = eqnNo;
}

FColDsptr DynIntegrator::integrationRelativeTolerance()
{
    auto result = DAEIntegrator::integrationRelativeTolerance();
    for (const auto& frame : system->system->contactEndFrames())
        for (size_t i = 0; i < frame->sSize(); ++i)
            result->atiput(frame->parameterIndex()+i,std::numeric_limits<double>::min());
    return result;
}

FColDsptr DynIntegrator::integrationAbsoluteTolerance()
{
    auto result = DAEIntegrator::integrationAbsoluteTolerance();
    for (const auto& frame : system->system->contactEndFrames())
        for (size_t i = 0; i < frame->sSize(); ++i)
            result->atiput(frame->parameterIndex()+i,std::numeric_limits<double>::min());
    return result;
}

// Propagate coordinate uncertainty through the current mass blocks. The
// caller supplies both difference gains and applies the common RMS divisor.
double DynIntegrator::momentumRoundoffNorm(const std::vector<double>& error,
    const std::vector<double>& weight, double gain) const
{
    double norm = 0.0;
    for (const auto& part : *system->parts()) {
        for (size_t i = 0; i < 3; ++i) {
            const double w = weight.at(part->ipX + i);
            if (w > 0.0)
                norm = std::hypot(norm, gain * part->mX->at(i) * error.at(part->iqX() + i) / w);
        }
        for (size_t i = 0; i < 4; ++i) {
            const double w = weight.at(part->ipE + i);
            if (w == 0.0) continue;
            double bound = 0.0;
            for (size_t j = 0; j < 4; ++j)
                bound += std::abs(part->mE->atij(i, j)) * error.at(part->iqE() + j);
            norm = std::hypot(norm, gain * bound / w);
        }
    }
    return norm;
}

void DynIntegrator::preFirstStep()
{
    DAEIntegrator::preFirstStep();
    // A failed corrector may leave trial rates in the part frames. All
    // attempts, including the growth check, share the accepted start state.
    startupMovementLimit = detail::initialMovementLimit(*system);
    startupCorrectionActive = false;
    rotationalStartupRetry = false;
    const auto& model = *system->system;
    // Fully prescribed systems already have a kinematic solution path.
    startupPositionConsistent = !squareKinematics
        && ncon > 0 && model.limits->empty() && model.contactEndFrames().empty();
    if (!startupPositionConsistent) return;
    const auto constraints = system->allConstraints();
    for (const auto& constraint : *constraints) {
        if (!constraint->supportsConstraintRate() ||
            !(std::abs(constraint->aG) <= system->errorTolPosKine)) {
            startupPositionConsistent = false;
            break;
        }
    }
}

double DynIntegrator::startupConstraintBlend(const BasicDAEIntegrator& step, double coefficient)
{
    const bool measuredRetry = rotationalStartupRetry;
    rotationalStartupRetry = false;
    if (!startupPositionConsistent ||
        (!startupCorrectionActive && (step.istep != 1 || step.iTry <= 1
            || (system->system->motions->empty() && !measuredRetry)
            || (step.corOK && step.truncError <= 1.0))))
        return 0.0;

    // Estimate how coordinate rounding propagates through qdot and p = M qdot.
    // Use the previous accepted state and the predictor mass. Freeze this
    // estimate for the entire Newton solve, including its convergence checks.
    const auto& reference = step.ypast->at(0);
    std::vector<double> error(reference->size()), weight(reference->size());
    size_t count = 0;
    constexpr double u = std::numeric_limits<double>::epsilon() / 2.0;
    for (size_t i = 0; i < reference->size(); ++i) {
        const double relative = step.integRelTol->at(i);
        if (relative == std::numeric_limits<double>::min()) continue;
        const double magnitude = std::abs(reference->at(i));
        weight[i] = step.integAbsTol->at(i) + relative * magnitude;
        if (!(weight[i] > 0.0) || !std::isfinite(weight[i])) return 0.0;
        error[i] = u * std::max(1.0, magnitude);
        ++count;
    }
    if (!count) return 0.0;
    const double noise = momentumRoundoffNorm(error, weight, 1.0)
        / std::sqrt(static_cast<double>(count)) * std::abs(coefficient);
    if (!std::isfinite(noise) || !(noise > 0.0)) return 0.0;
    if (!startupCorrectionActive && noise < 1.0) return 0.0;
    startupCorrectionActive = true;

    // Fade back to position equations as steps grow. A hard switch at
    // the end of startup can reintroduce the same momentum error.
    if (noise >= 1.0) {
        const double inverse = 1.0 / noise;
        return 1.0 / (1.0 + inverse * inverse);
    }
    return noise * noise / (1.0 + noise * noise);
}

bool DynIntegrator::rotationalMomentumExceedsTolerance(const BasicDAEIntegrator& step) const
{
    // Part::fillDynError stores pE - mE*qEdot in the momentum rows.
    // Measure their contribution to the full RMS before the next predictor
    // replaces the corrected state. Use the original integration weights.
    size_t count = 0;
    constexpr double excluded = std::numeric_limits<double>::min();
    for (double relative : *step.integRelTol)
        if (relative != excluded) ++count;
    if (!count) return false;

    double norm = 0.0;
    for (const auto& part : *system->parts()) {
        for (size_t k = 0; k < 4; ++k) {
            const auto i = part->ipE + k;
            const double relative = step.integRelTol->at(i);
            if (relative == excluded) continue;
            const double weight = step.integAbsTol->at(i) + relative * std::abs(step.y->at(i));
            if (!(weight > 0.0) || !std::isfinite(weight)) return false;
            norm = std::hypot(norm, step.aF->at(i) / weight);
        }
    }
    return std::isfinite(norm) && norm >= std::sqrt(static_cast<double>(count));
}

bool DynIntegrator::activateIntegrationRoundoffAllowance()
{
    if (startupCorrectionActive || !system || !system->system)
        return false;
    const auto& model = *system->system;
    // calcTruncError calls here only after a corrected trial exceeds tolerance.
    // A rotational inconsistency requires a retry with unchanged tolerances.
    if (startupPositionConsistent && model.motions->empty() && integrator->istep == 1) {
        const auto& step = static_cast<const BasicDAEIntegrator&>(*integrator);
        if (step.corOK && rotationalMomentumExceedsTolerance(step)) {
            rotationalStartupRetry = true;
            return false;
        }
    }
    if (translationalMomentumRoundoffActive) return false;
    // Identity runs finalize the clock without selecting characteristic units.
    model.requireUsablePreparation();
    if (!model.physicalTime()->isFinalized()) return false;
    translationalMomentumRoundoffActive = true;
    return true;
}

FColDsptr DynIntegrator::effectiveIntegrationAbsoluteTolerance(
    const FColDsptr& absolute, const FColDsptr& relative,
    const FColDsptr& reference, double derivativeCoefficient) const
{
    if (startupCorrectionActive || !translationalMomentumRoundoffActive || derivativeCoefficient == 0.0)
        return absolute;

    // With BDF history fixed, delta pX = m * a0 * delta qX. One solver
    // length accounts for cancellation near the coordinate origin.
    constexpr double unitRoundoff = std::numeric_limits<double>::epsilon() / 2.0;
    auto effective = absolute;
    for (const auto& part : *system->parts()) {
        const double scale = part->m * std::abs(derivativeCoefficient) * unitRoundoff;
        for (size_t i = 0; i < 3; ++i) {
            const auto j = part->ipX + i;
            if (relative->at(j) == std::numeric_limits<double>::min()) continue;
            const double position = reference->at(part->iqX() + i);
            const double allowance = scale * std::max(1.0, std::abs(position));
            const double rel = relative->at(j) * std::abs(reference->at(j));
            if (!std::isfinite(position) || !std::isfinite(allowance))
                throw SimulationStoppingError("Nonfinite translational momentum roundoff estimate.");
            if (allowance > absolute->at(j) + rel) {
                if (effective == absolute) effective = absolute->copyComponents();
                // The RMS calculation adds the relative contribution itself.
                effective->at(j) = allowance - rel;
            }
        }
    }
    return effective;
}

FColDsptr DynIntegrator::correctorRelativeTolerance()
{
    auto result = DAEIntegrator::correctorRelativeTolerance();
    for (const auto& frame : system->system->contactEndFrames())
        for (size_t i = 0; i < frame->sSize(); ++i) result->atiput(frame->parameterIndex()+i,0.0);
    return result;
}

FColDsptr DynIntegrator::correctorAbsoluteTolerance()
{
    auto result = DAEIntegrator::correctorAbsoluteTolerance();
    for (const auto& frame : system->system->contactEndFrames()) {
        const auto scales = frame->parameterScales();
        for (size_t i = 0; i < frame->sSize(); ++i)
            result->atiput(frame->parameterIndex()+i,result->at(frame->parameterIndex()+i)/scales[i]);
    }
    return result;
}

void DynIntegrator::checkForDiscontinuity()
{
    //"Check for discontinuity in (tpast,t] or [t,tpast) if integrating 
    //backward."

    auto t = integrator->t;
    auto tprevious = integrator->tprevious();
    double tstartNew = std::nextafter(t, direction > 0 ? std::numeric_limits<double>::infinity()
                                                     : -std::numeric_limits<double>::infinity());
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        tstartNew = item->checkForDynDiscontinuityBetweenand(tprevious, tstartNew); 
        });
    // A contact strictly before the knot still takes precedence.
    if (motionBoundary == t && direction * tstartNew > direction * t) tstartNew = t;
    if ((direction * tstartNew) > (direction * t)) {
        //"No discontinuity in step"
        return;
    }
    else {
        checkForOutputThrough(tstartNew);
        if (motionBoundary != tstartNew) interpolateAt(tstartNew);
        system->tstartPastsAddFirst(tstart);
        system->tstart = tstartNew;
        system->toutFirst = tout;
        auto discontinuityTypes = std::make_shared<std::vector<DiscontinuityType>>();
        system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
            item->discontinuityAtaddTypeTo(tstartNew, discontinuityTypes); 
            });
        if (motionBoundary == tstartNew) discontinuityTypes->push_back(MOTION_KNOT);
        throwDiscontinuityError("", discontinuityTypes);
    }
}

void DynIntegrator::recoverOutput()
{
    auto solve = [this](const auto& solver) {
        solver->setSystem(system);
        solver->run();
    };
    if (squareKinematics) {
        solve(PosKineNewtonRaphson::With());
        solve(VelKineSolver::With());
        solve(AccKineNewtonRaphson::With());
    } else {
        if (!system->system->motions->empty()) {
            auto velocity = VelICSolver::With();
            velocity->setSystem(system);
            velocity->recoverPrescribedRates();
        }
        solve(AccICNewtonRaphson::With());
    }
}

void DynIntegrator::checkForOutputThrough(double t)
{
    //"Inclusive of t."

    auto tlimit = t;
    const bool atKnot = motionBoundary == t;
    if (!atKnot && direction * tend <= (direction * tlimit)) {
        integrator->_continue = false;
        tlimit = tend;
    }
    // Reserve a coincident sample for the outgoing IC solution. Recover the
    // grid from its origin to account for separate scaling of the knot
    // and its sample. Off-grid events never consume an output slot.
    auto reserveKnotOutput = [&]() {
        if (!atKnot || !hasScheduledOutput() || std::abs(tout - t) >= 0.5 * hout) return false;
        const double origin = system->tstartPasts->empty() ? tstart : system->tstartPasts->back();
        // Scaling the event and interval separately can move their
        // product by two ulps even when the grid index is adjacent to
        // the exact integer (e.g. Fourbot at 4.1 seconds).
        const double index = (t - origin) / hout;
        const double steps = std::round(index);
        const double grid = std::fma(steps, hout, origin);
        if (t != tout && (!std::isfinite(index) ||
            (std::nextafter(index, steps) != steps && std::nextafter(grid, t) != t)))
            return false;
        outputAtMotionBoundary = true;
        tout = t;
        if (t != tend) advanceOutputTime();
        return true;
    };
    if (reserveKnotOutput() || direction * tout > direction * tlimit) return;

    // Live body and contact accelerations can differ from the polynomial
    // derivative. Save them once per accepted step for exception recovery.
    FColDsptr acceptedAcceleration;
    if (neqn != SIZE_MAX) {
        acceptedAcceleration = FullColumn<double>::With(neqn, 0);
        system->partsJointsMotionsLimitsDo([&](const auto& item) {
            item->fillqsuddotlam(acceptedAcceleration);
        });
    }

    // Recovery equations omit the DAE momentum block. Restore both the
    // indices and their cached copies before unpacking another DAE vector.
    auto restoreNumbering = [&] {
        assignEquationNumbers();
        system->partsJointsMotionsLimitsForcesTorquesDo([](const auto& item) {
            item->useEquationNumbers();
        });
    };
    auto restoreStep = [&](bool failed) {
        system->time(integrator->t);
        auto integ = std::static_pointer_cast<BasicDAEIntegrator>(integrator);
        auto y = integ->y;
        auto ydot = integ->ydot;
        auto yddot = failed && acceptedAcceleration
            ? acceptedAcceleration : integrator->yDerivat(2, integrator->t);
        system->partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) {
            item->setpqsumu(y);
            item->setpqsumudot(ydot);
            item->setpqsumuddot(yddot);
            });
        // Rebuild residual and Jacobian caches at the accepted pose on failure.
        if (failed && acceptedAcceleration) preDAEOutput();
        postDAEOutput();
    };
    bool recoveryLayout = false;
    try {
        while (direction * tout <= direction * tlimit) {
            {
                detail::MotionEvaluation output;
                interpolateAt(tout);
                // Dense-output-only callers may have no initialized DAE system.
                if (neqn != SIZE_MAX) {
                    recoveryLayout = true;
                    recoverOutput();
                    restoreNumbering();
                    recoveryLayout = false;
                    system->verifyAcceptedState(true);
                }
            }
            system->output();
            advanceOutputTime();
            if (reserveKnotOutput()) break;
        }
    } catch (...) {
        if (recoveryLayout) restoreNumbering();
        restoreStep(true);
        throw;
    }
    restoreStep(false);
}

void DynIntegrator::fillF(FColDsptr col)
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->fillDynError(col); 
        });
}

void DynIntegrator::fillpFpy(SpMatDsptr mat)
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->fillpFpy(mat); 
        });
}

void DynIntegrator::fillpFpydot(SpMatDsptr mat)
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->fillpFpydot(mat); 
        });
}

void DynIntegrator::preRun()
{
    translationalMomentumRoundoffActive = false;
    const std::string& str("MbD: Starting dynamic analysis.");
    system->logString(str);
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->preDyn(); 
        });
}

void DynIntegrator::run()
{
    try {
        try {
            try {
                DAEIntegrator::run();
            }
            catch (const SingularMatrixError& ex) {
                std::stringstream ss;
                ss << "MbD: Solver has encountered a singular matrix." << std::endl;
                ss << "MbD: Check to see if a massless or a very low mass part is under constrained." << std::endl;
                ss << "MbD: Check to see if the system is in a locked position." << std::endl;
                ss << "MbD: Check to see if the error tolerance is too demanding." << std::endl;
                ss << "MbD: Check to see if a curve-curve is about to have multiple contact points." << std::endl;
                auto str = ss.str();
                logString(str);
                throw SimulationStoppingError(str);
            }
        }
        catch (TooSmallStepSizeError ex) {
            std::stringstream ss;
            ss << "MbD: Step size is prevented from going below the user specified minimum." << std::endl;
            ss << "MbD: Check to see if the system is in a locked position." << std::endl;
            ss << "MbD: Check to see if a curve-curve is about to have multiple contact points." << std::endl;
            ss << "MbD: If they are not, lower the permitted minimum step size." << std::endl;
            auto str = ss.str();
            logString(str);
            throw SimulationStoppingError(str);
        }
    }
    catch (TooManyTriesError ex) {
        std::stringstream ss;
        ss << "MbD: Check to see if the error tolerance is too demanding." << std::endl;
        auto str = ss.str();
        logString(str);
        throw SimulationStoppingError(str);
    }
}

void DynIntegrator::fillY(FColDsptr y)
{
    system->partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) { 
        item->fillpqsumu(y); 
        });
}

void DynIntegrator::fillYdot(FColDsptr ydot)
{
    system->partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) { 
        item->fillpqsumudot(ydot); 
        });
}

void DynIntegrator::incrementTime(double aDouble)
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->storeDynState(); 
        });
    system->time(aDouble);
}

void DynIntegrator::interpolateAt(double t)
{
    const auto value = integrator->yDerivat(0,t);
    const auto rate = integrator->yDerivat(1,t);
    const auto acceleration = integrator->yDerivat(2,t);
    system->time(t);
    system->partsJointsMotionsLimitsDo([&](auto item) {
        item->setpqsumu(value);
        item->setpqsumudot(rate);
        item->setpqsumuddot(acceleration);
    });
    // Refresh body, marker, displacement and constraint caches in normal order.
    preDAEOutput();
}

void DynIntegrator::withInterpolatedState(double t, const std::function<void()>& query)
{
    const double savedTime = system->system->mbdTimeValue();
    auto savedValue = FullColumn<double>::With(neqn,0);
    auto savedRate = FullColumn<double>::With(neqn,0);
    fillY(savedValue); fillYdot(savedRate);
    auto restore = [&]() {
        system->time(savedTime);
        y(savedValue); ydot(savedRate);
        preDAEOutput();
    };
    try {
        system->time(t);
        y(integrator->yDerivat(0,t));
        ydot(integrator->yDerivat(1,t));
        preDAEOutput();
        query();
    } catch (...) {
        restore();
        throw;
    }
    restore();
}

size_t DynIntegrator::iterMax()
{
    return system->iterMaxDyn;
}

void DynIntegrator::postDAECorrector()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->postDynCorrector(); 
        });
}

void DynIntegrator::postDAECorrectorIteration()
{
    throw SimulationStoppingError("To be implemented.");
}

void DynIntegrator::postDAEFirstStep()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->postDynFirstStep(); 
        });
    if (integrator->istep >= 0) {
        //"Noise make checking at the start unreliable."
        checkForDiscontinuity();
    }
    if (direction * (integrator->t - tend) <= 0.0)
        system->verifyAcceptedState(false);
    checkForOutputThrough(integrator->t);
}

void DynIntegrator::postDAEOutput()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->postDynOutput(); 
        });
}

double DynIntegrator::suggestSmallerOrAcceptFirstStepSize(double hnew)
{
    const double limit = startupMovementLimit ? *startupMovementLimit : detail::initialMovementLimit(*system);
    auto hnew2 = std::min(hnew, limit);
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        hnew2 = item->suggestSmallerOrAcceptDynFirstStepSize(hnew2); 
        });
    hnew2 = detail::prescribedStep(*this, hnew2, false);
    if (limit < hmin || (hnew2 < hnew && hnew2 < hmin)) throw TooSmallStepSizeError("");
    return hnew2;
}

double DynIntegrator::suggestSmallerOrAcceptStepSize(double hnew)
{
    auto hnew2 = hnew;
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        hnew2 = item->suggestSmallerOrAcceptDynStepSize(hnew2); 
        });
    if (hnew2 > hmax) {
        hnew2 = hmax;
        system->logString("MbD: Step size is at user specified maximum.");
    }
    hnew2 = detail::prescribedStep(*this, hnew2, false);
    if (hnew2 < hmin) {
        std::stringstream ss;
        ss << "MbD: Step size " << hnew2 << " < " << hmin << "  user specified minimum.";
        auto str = ss.str();
        system->logString(str);
        throw TooSmallStepSizeError("");
    }
    return hnew2;
}

void DynIntegrator::updateForDAECorrector()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->postDynCorrectorIteration(); 
        });
}

void DynIntegrator::y(FColDsptr col)
{
    system->partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) { 
        item->setpqsumu(col); 
        });
}

void DynIntegrator::ydot(FColDsptr col)
{
    system->partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) { 
        item->setpqsumudot(col); 
        });
}

void DynIntegrator::throwDiscontinuityError(const std::string& str, std::shared_ptr<std::vector<DiscontinuityType>> discontinuityTypes)
{
    throw DiscontinuityError(str, discontinuityTypes);
}

void DynIntegrator::useTrialStepStats(std::shared_ptr<SolverStatistics> stats)
{
    system->useDynTrialStepStats(stats);
}

void DynIntegrator::useDAEStepStats(std::shared_ptr<SolverStatistics> stats)
{
    //Do nothing.
}

void DynIntegrator::reportStats()
{
    //Do nothing.
}

void DynIntegrator::postDAEPredictor()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->postDynPredictor(); 
        });
}

void DynIntegrator::postDAEStep()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->postDynStep(); 
        });
    if (integrator->istep >= 0) {
        //"Noise make checking at the start unreliable."
        checkForDiscontinuity();
    }
    if (direction * (integrator->t - tend) <= 0.0)
        system->verifyAcceptedState(false);
    checkForOutputThrough(integrator->t);
}

void DynIntegrator::postRun()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->postDyn(); 
        });
}

void DynIntegrator::preDAECorrector()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->preDynCorrector(); 
        });
}

void DynIntegrator::preDAECorrectorIteration()
{
    throw SimulationStoppingError("To be implemented.");
}

void DynIntegrator::preDAEFirstStep()
{
    throw SimulationStoppingError("To be implemented.");
}

void DynIntegrator::preDAEOutput()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->preDynOutput(); 
        });
}

void DynIntegrator::preDAEPredictor()
{
    system->partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) { 
        item->preDynPredictor(); 
        });
}

void DynIntegrator::preDAEStep()
{
    throw SimulationStoppingError("To be implemented.");
}
