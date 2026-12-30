/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cmath>
#include <fstream>
#include <limits>

#include "DAECorrector.h"
#include "BasicDAEIntegrator.h"
#include "ConstantGravity.h"
#include "Constraint.h"
#include "ConstraintRate.h"
#include "LinearMultiStepMethod.h"
#include "DynIntegrator.h"
#include "ForceTorqueIJ.h"
#include "GESpMatParPvMarkoFast.h"
#include "GESpMatParPvPrecise.h"
#include "Part.h"
#include "System.h"
#include "SystemSolver.h"
#include "SingularMatrixError.h"
#include "SimulationStoppingError.h"

using namespace MbD;

namespace {
    // The BDF state stores momentum and integrated multipliers. Their rates
    // can balance large opposing forces even when the state is near zero.
    double translationalForceScale(const BasicDAEIntegrator& step, size_t row, size_t size)
    {
        const auto* dynamics = dynamic_cast<const DynIntegrator*>(step.system);
        if (!dynamics || !dynamics->system || !dynamics->system->system) return 0.0;
        const auto& model = *dynamics->system->system;
        for (const auto& part : *model.parts) {
            const auto first = part->iqX();
            if (row < first || row - first >= 3) continue;

            double scale = std::abs(part->pXdot->at(row - first));
            // Isolate each contribution before cancellation. Only this row
            // is read, and the corrector's residual must remain untouched.
            auto terms = FullColumn<double>::With(size, 0.0);
            auto include = [&](const auto& item) {
                terms->at(row) = 0.0;
                item->fillDynError(terms);
                scale += std::abs(terms->at(row));
            };
            const auto constraints = model.allConstraints();
            for (const auto& constraint : *constraints) include(constraint);
            for (const auto& load : *model.forcesTorques) include(load);
            for (const auto& field : *model.fields) include(field);
            return scale;
        }
        return 0.0;
    }
}

std::shared_ptr<DAECorrector> DAECorrector::With()
{
    auto inst = std::make_shared<DAECorrector>();
    inst->initialize();
    return inst;
}

void DAECorrector::iterate()
{
    //VectorNewtonRaphson::iterate();    //Inlined to help debugging
    iterNo = SIZE_MAX;
    fillY();
    calcyNorm();
    yNorms->push_back(yNorm);

    while (true) {
        incrementIterNo();
        fillPyPx();
        //outputSpreadsheet();
        solveEquations();
        calcDXNormImproveRootCalcYNorm();
        if (isConverged()) {
            //std::cout << "iterNo = " << iterNo << std::endl;
            break;
        }
    }
}

void DAECorrector::prepareConstraintCorrection()
{
    constraintBlend = 0.0;
    positionSatisfied = true;
    auto dynamics = dynamic_cast<DynIntegrator*>(daeSystem->system);
    if (!dynamics) return;
    constraintBlend = dynamics->startupConstraintBlend(*daeSystem,
        daeSystem->correctorBDF()->pvdotpv());
}

void DAECorrector::fillPyPx()
{
    // With blended rows fillY has already assembled the matching Jacobian
    // at the current iterate, including after each in-place linear solve.
    if (constraintBlend == 0.0) pypx = daeSystem->calcG();
}

void DAECorrector::fillY()
{
    y = daeSystem->fillF();
    if (constraintBlend == 0.0) return;
    pypx = daeSystem->calcG();
    const auto solver = daeSystem->system->system;
    positionSatisfied = true;
    const auto constraints = solver->allConstraints();
    for (const auto& constraint : *constraints) {
        const auto i = constraint->iG;
        const double position = y->at(i);
        if (!(std::abs(position) <= solver->errorTolPosKine)) positionSatisfied = false;
        ConstraintRate rate(pypx, i, daeSystem->ydot, constraintBlend / daeSystem->alp);
        constraint->fillConstraintRate(rate);
        y->at(i) = rate.residual(position, constraintBlend);
    }
}

void DAECorrector::passRootToSystem()
{
    daeSystem->y = x;
}

void DAECorrector::calcdxNorm()
{
    dxNorm = daeSystem->corErrorNormFromwrt(dx, x);
    std::stringstream ss;
    ss << std::setprecision(std::numeric_limits<double>::max_digits10);
    ss << "          ";
    ss << "MbD: Convergence = " << dxNorm;
    auto str = ss.str();
    daeSystem->logString(str);
}

void DAECorrector::basicSolveEquations()
{
    dx = matrixSolver->solvewithsaveOriginal(pypx, y->negated(), false);
}

void DAECorrector::solveEquations()
{
    try {
        basicSolveEquations();
    }
    catch (const SingularMatrixError& ex) {
        handleSingularMatrix();
    }
}

std::shared_ptr<MatrixSolver> DAECorrector::matrixSolverClassNew()
{
    return GESpMatParPvMarkoFast::With();
}

void DAECorrector::handleSingularMatrix()
{
    const auto solverName = std::string(typeid(*matrixSolver).name());
    if (solverName.find("GESpMatParPvMarkoFast") != std::string::npos) {
        matrixSolver = GESpMatParPvPrecise::With();
        solveEquations();
        return;
    }

    if (solverName.find("GESpMatParPvPrecise") != std::string::npos) {
        matrixSolver->throwSingularMatrixError("DAECorrector::handleSingularMatrix");
    }

    throw SimulationStoppingError("Unhandled matrix solver in DAECorrector::handleSingularMatrix.");
}

void DAECorrector::initializeGlobally()
{
    iterMax = daeSystem->iterMax();
    x = daeSystem->y;
    matrixSolver = matrixSolverClassNew();
}

void DAECorrector::run()
{
    preRun();
    initializeLocally();
    initializeGlobally();
    iterate();
    finalize();
    reportStats();
    postRun();
}

void DAECorrector::preRun()
{
    // Inspect the previous trial before clearing its status. A retry solely
    // to grow an already acceptable first step must not activate the guard.
    prepareConstraintCorrection();
    daeSystem->preDAECorrector();
}

void DAECorrector::askSystemToUpdate()
{
    daeSystem->updateForDAECorrector();
}

bool DAECorrector::isConverged()
{
    // The blended residual alone cannot certify the original position constraints.
    if (!positionSatisfied) return false;
    if (daeSystem->isConvergedForand(iterNo, dxNorms)) return true;
    if (iterNo == 0 || !std::isfinite(dxNorm) || dxNorm < 0.5 * dxNorms->at(iterNo - 1)) return false;

    // A BDF Jacobian contains coefficients proportional to 1/h. At small
    // steps, position roundoff can therefore produce momentum corrections
    // above the requested tolerance. Reducing h makes this worse. Once the
    // corrections stall, also allow convergence at the numerical limit, but
    // only if EVERY residual has a small componentwise backward error.
    // Use the Jacobian scale first. Only a failed translational balance
    // can also qualify using the magnitudes of its actual force terms.
    // Refresh J at the corrected state; do not use a factored/scaled matrix.
    fillPyPx();
    constexpr double factor = 8.0 * std::numeric_limits<double>::epsilon();
    for (size_t i = 0; i < y->size(); ++i) {
        double scale = 0.0;
        for (const auto& entry : *pypx->at(i)) {
            scale += std::abs(entry.second) * std::max(std::abs(x->at(entry.first)), daeSystem->corAbsTol->at(entry.first));
        }
        const double residual = std::abs(y->at(i));
        if (!std::isfinite(scale) || !std::isfinite(residual)) return false;
        if (residual <= factor * scale) continue;
        const double forces = translationalForceScale(*daeSystem, i, y->size());
        if (!std::isfinite(forces) || residual > factor * forces) return false;
    }
    return true;
}

void DAECorrector::postRun()
{
    daeSystem->postDAECorrector();
}

void DAECorrector::setSystem(Solver* sys)
{
    daeSystem = static_cast<BasicDAEIntegrator*>(sys);
}

void DAECorrector::reportStats()
{
    statistics->iterNo = iterNo;
    daeSystem->useDAECorrectorStats(statistics);
}

void DAECorrector::outputSpreadsheet()
{
    std::ofstream os("../testapp/spreadsheetcpp.csv");
    os << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (size_t i = 0; i < pypx->nrow(); i++)
    {
        auto rowi = pypx->at(i);
        for (size_t j = 0; j < pypx->ncol(); j++)
        {
            if (rowi->find(j) == rowi->end()) {
                os << 0.0;
            }
            else {
                os << rowi->at(j);
            }
            os << '\t';
        }
        os << "\t" << y->at(i) << std::endl;
    }
}
