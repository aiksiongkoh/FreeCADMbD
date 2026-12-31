/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

#include "DynIntegrator.h"
#include "SystemSolver.h"

#include "NormalBasicDAEIntegrator.h"
#include "LinearMultiStepMethod.h"
#include "StableBackwardDifference.h"
#include "StartingBasicDAEIntegrator.h"
#include "SimulationStoppingError.h"

using namespace MbD;

NormalBasicDAEIntegrator::NormalBasicDAEIntegrator(std::shared_ptr<StartingBasicDAEIntegrator> startingBasicDAEIntegrator)
{
    //system direction 
    //istep iTry maxTry tpast t tnew h hnew order orderNew orderMax opBDF continue 
    //y ydot dy ypast ydotpast aF pFpy pFpydot alp aG extrapolator newtonRaphson corAbsTol corRelTol corOK integAbsTol integRelTol truncError 
    system = startingBasicDAEIntegrator->system;
    direction = startingBasicDAEIntegrator->direction;
    istep = startingBasicDAEIntegrator->istep;
    iTry = startingBasicDAEIntegrator->iTry;
    maxTry = startingBasicDAEIntegrator->maxTry;
    tpast = startingBasicDAEIntegrator->tpast;
    t = startingBasicDAEIntegrator->t;
    tnew = startingBasicDAEIntegrator->tnew;
    h = startingBasicDAEIntegrator->h;
    hnew = startingBasicDAEIntegrator->hnew;
    order = startingBasicDAEIntegrator->order;
    orderNew = startingBasicDAEIntegrator->orderNew;
    orderMax = startingBasicDAEIntegrator->orderMax;
    opBDF = startingBasicDAEIntegrator->opBDF;
    _continue = startingBasicDAEIntegrator->_continue;
    y = startingBasicDAEIntegrator->y;
    ydot = startingBasicDAEIntegrator->ydot;
    dy = startingBasicDAEIntegrator->dy;
    ypast = startingBasicDAEIntegrator->ypast;
    ydotpast = startingBasicDAEIntegrator->ydotpast;
    aF = startingBasicDAEIntegrator->aF;
    pFpy = startingBasicDAEIntegrator->pFpy;
    pFpydot = startingBasicDAEIntegrator->pFpydot;
    alp = startingBasicDAEIntegrator->alp;
    matG = startingBasicDAEIntegrator->matG;
    extrapolator = startingBasicDAEIntegrator->extrapolator;
    newtonRaphson = startingBasicDAEIntegrator->newtonRaphson;
    newtonRaphson->setSystem(this);
    corAbsTol = startingBasicDAEIntegrator->corAbsTol;
    corRelTol = startingBasicDAEIntegrator->corRelTol;
    corOK = startingBasicDAEIntegrator->corOK;
    integAbsTol = startingBasicDAEIntegrator->integAbsTol;
    integRelTol = startingBasicDAEIntegrator->integRelTol;
    truncError = startingBasicDAEIntegrator->truncError;
    opBDFhigher = StableBackwardDifference::With();
    opBDFhigher->timeNodes = tpast;
    opBDFhigher->time = t;
    opBDFhigher->iStep = istep;
    opBDFhigher->order = order + 1;
    //calcOperatorMatrix();
}

std::shared_ptr<NormalBasicDAEIntegrator> NormalBasicDAEIntegrator::With()
{
    auto inst = std::make_shared<NormalBasicDAEIntegrator>();
    inst->initialize();
    return inst;
}

void NormalBasicDAEIntegrator::initialize()
{
    BasicDAEIntegrator::initialize();
    opBDFhigher = StableBackwardDifference::With();
    opBDFhigher->timeNodes = tpast;
}

void NormalBasicDAEIntegrator::initializeLocally()
{
    //"NormalBasicDAEIntegrator is not used for starting an integration."
    //"Change to StartingBasicDAEIntegrator."
    throw SimulationStoppingError("To be implemented.");
}

FColDsptr NormalBasicDAEIntegrator::yDerivat(size_t n, double time)
{
    return opBDF->derivativeatpresentpast(n, time, y, ypast);
}

std::shared_ptr<LinearMultiStepMethod> NormalBasicDAEIntegrator::correctorBDF()
{
    return opBDF;
}

void NormalBasicDAEIntegrator::calcOperatorMatrix()
{
    BasicDAEIntegrator::calcOperatorMatrix();
    opBDFhigher->calcOperatorMatrix();
}

void NormalBasicDAEIntegrator::settime(double t)
{
    BasicDAEIntegrator::settime(t);
    opBDFhigher->settime(t);
}

void NormalBasicDAEIntegrator::iStep(size_t i)
{
    BasicDAEIntegrator::iStep(i);
    opBDFhigher->setiStep(i);
}

void NormalBasicDAEIntegrator::setorder(size_t o)
{
    BasicDAEIntegrator::setorder(o);
    opBDFhigher->setorder(o + 1);
}

FColDsptr NormalBasicDAEIntegrator::yDeriv(size_t deriv)
{
    return opBDF->derivativepresentpast(deriv, y, ypast);
}

FColDsptr NormalBasicDAEIntegrator::dyOrderPlusOnedt()
{
    return opBDFhigher->derivativepresentpast(order + 1, y, ypast);
}

void NormalBasicDAEIntegrator::run()
{
    subsequentSteps();
    finalize();
    reportStats();
    postRun();
}

void NormalBasicDAEIntegrator::selectOrder()
{
    if (tpast->size() < order + 1) return;    //Needed to transition from Starting to Normal
    selectOrderNormal();
}

double NormalBasicDAEIntegrator::selectBasicStepSize()
{
    const double standard = BasicDAEIntegrator::selectBasicStepSize();
    if (!system || !system->system || !system->system->highAccuracy
        || istep <= orderMax || order < 3)
        return standard;
    auto dynamics = dynamic_cast<DynIntegrator*>(system);
    const size_t r = orderNew < order ? order : order + 1;
    if (!dynamics || !ypast || ypast->size() < r || !(h > 0.0))
        return standard;

    // The stored rows act on differences. Include the implicit current node.
    const auto rowNorm = [](const auto& row) {
        double sum = 0.0, norm = 0.0;
        for (double x : *row) {
            sum += x;
            norm += std::abs(x);
        }
        return norm + std::abs(sum);
    };
    const auto estimator = r == order ? opBDF->operatorMatrix : opBDFhigher->operatorMatrix;
    const double D = rowNorm(estimator->at(r - 1))
        * DifferenceOperator::OneOverFactorials->at(r) * std::pow(h, r);
    const double L = rowNorm(opBDF->operatorMatrix->at(0)) * h;
    if (!(D > 0.0 && L > 0.0) || !std::isfinite(D * L)) return standard;

    constexpr double unitRoundoff = std::numeric_limits<double>::epsilon() / 2;
    std::vector<double> error(y->size()), weight(y->size());
    size_t active = 0;
    double stateNorm = 0.0;
    for (size_t i = 0; i < y->size(); ++i) {
        const double relative = integRelTol->at(i);
        if (relative == std::numeric_limits<double>::min()) continue;
        double magnitude = std::abs(y->at(i));
        weight[i] = integAbsTol->at(i) + relative * magnitude;
        if (!(weight[i] > 0.0) || !std::isfinite(weight[i])) return standard;
        for (size_t j = 0; j < r; ++j)
            magnitude = std::max(magnitude, std::abs(ypast->at(j)->at(i)));
        error[i] = unitRoundoff * magnitude;
        stateNorm = std::hypot(stateNorm, D * error[i] / weight[i]);
        ++active;
    }
    if (!active) return standard;

    // For a locally fixed stencil and mass matrix, the estimated noise
    // at step H is A + B/H. Only spend the remaining error budget on B/H.
    constexpr double target = 0.005;
    const double divisor = std::sqrt(static_cast<double>(active));
    const double A = stateNorm / divisor;
    if (!(A < target)) return standard;
    const double B = dynamics->momentumRoundoffNorm(error, weight, D * L) / divisor;
    if (!std::isfinite(B)) return standard;
    const double candidate = standard * std::pow(target / 0.5, 1.0 / r);
    return std::min(standard, std::max(candidate, B / (target - A)));
}

double NormalBasicDAEIntegrator::heldStepSize(double proposal)
{
    if (!system || !system->system || !system->system->highAccuracy
        || istep <= orderMax || order < 3 || !dynamic_cast<DynIntegrator*>(system))
        return h;

    // Normally growth below a factor of two is suppressed. At a small
    // noise-limited step that can prevent growth indefinitely. After two
    // complete history windows of holds, allow the proposed smaller increase.
    if (heldSize != h || lastHeldStep + 1 != istep) heldCount = 0;
    heldSize = h;
    lastHeldStep = istep;
    if (++heldCount <= 2 * (orderMax + 1)) return h;
    heldCount = 0;
    return proposal;
}

void NormalBasicDAEIntegrator::selectStepSize()
{
    if (tpast->size() < order + 1) {
        // The startup estimate is inherited, but the accepted rates changed.
        hnew = system->suggestSmallerOrAcceptStepSize(hnew);
        return;
    }
    BasicDAEIntegrator::selectStepSize();
}

void NormalBasicDAEIntegrator::selectOrderNormal()
{
    //"Brenan's book pp. 126-7"
    //"Check last nterm of Taylor series plus first term of remainder."

    auto errorTrunc = std::make_shared<FullVector<double>>();
    auto nterm = 3;
    size_t istart;
    FColDsptr yndot;
    double yndotNorm, hpower;
    if (order > nterm) {
        istart = order - nterm + 1;
    }
    else {
        istart = 1;
    }
    for (size_t i = istart; i < order; i++)
    {
        yndot = yDeriv(i);
        yndotNorm = integErrorNormFromwrt(yndot, y);
        hpower = std::pow(h, i);
        errorTrunc->push_back(yndotNorm * hpower);
    }


    yndot = dyOrderPlusOnedt();
    yndotNorm = integErrorNormFromwrt(yndot, y);
    hpower = std::pow(h, order + 1);
    errorTrunc->push_back(yndotNorm * hpower);
    orderNew = order;
    if (errorTrunc->isIncreasing()) {
        if (order > 1) orderNew = order - 1;
    }
    if (errorTrunc->isDecreasingIfExceptionsAreLessThan(0.01)) {
        if (order < orderMax) orderNew = order + 1;
    }
}
