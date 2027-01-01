/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "VelICSolver.h"
#include "SystemSolver.h"
#include "Part.h"
#include "Constraint.h"
#include "PrescribedMotion.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<VelICSolver> VelICSolver::With()
{
    auto inst = std::make_shared<VelICSolver>();
    inst->initialize();
    return inst;
}

void VelICSolver::assignEquationNumbers()
{
    auto parts = system->parts();
    //auto uHolders = system->uHolders();
    auto constraints = system->allConstraints();
    size_t eqnNo = 0;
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
    auto nEqns = eqnNo;    //C++ uses index 0.
    nqsu = nEqns;
    for (auto con : *constraints) {
        con->iG = eqnNo;
        eqnNo += 1;
    }
    //auto lastEqnNo = eqnNo - 1;
    nEqns = eqnNo;    //C++ uses index 0.
    n = nEqns;
}

void VelICSolver::run()
{
    const std::string& str = "MbD: Solving for velocity initial conditions.";
    system->logString(str);
    runBasic();
}

FColDsptr VelICSolver::assembleVelocitySystem(bool initialConditions)
{
    system->partsJointsMotionsLimitsDo([](const auto& item) { item->preVelIC(); });
    assignEquationNumbers();
    system->partsJointsMotionsLimitsDo([](const auto& item) { item->useEquationNumbers(); });

    auto rates = FullColumn<double>::With(nqsu, 0);
    auto weights = DiagonalMatrix<double>::With(nqsu);
    system->partsJointsMotionsLimitsDo([&](const auto& item) { item->fillqsudot(rates); });
    system->partsJointsMotionsLimitsDo([&](const auto& item) { item->fillqsudotWeights(weights); });

    errorVector = FullColumn<double>::With(n, 0);
    if (initialConditions) {
        errorVector->atiplusFullColumn(0, weights->timesFullColumn(rates));
        system->partsJointsMotionsLimitsDo([&](const auto& item) { item->fillVelICError(errorVector); });
    }
    jacobian = std::make_shared<SparseMatrix<double>>(n, n);
    jacobian->zeroSelf();
    jacobian->atijplusDiagonalMatrix(0, 0, weights);
    system->partsJointsMotionsLimitsDo([&](const auto& item) { item->fillVelICJacob(jacobian); });
    matrixSolver = matrixSolverClassNew();
    return rates;
}

void VelICSolver::runBasic()
{
    assembleVelocitySystem(true);
    solveEquations();
    system->partsJointsMotionsLimitsDo([&](const auto& item) { item->setqsudotlam(x); });
    system->partsJointsMotionsLimitsDo([](const auto& item) { item->postVelIC(); });
}

void VelICSolver::recoverPrescribedRates()
{
    auto prescribed = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
    for (const auto& motion : *system->system->motions)
        motion->fillConstraints(prescribed);
    recoverRates(*prescribed);
}

void VelICSolver::recoverOutputRates()
{
    recoverRates(*system->allConstraints());
}

void VelICSolver::recoverRates(const std::vector<std::shared_ptr<Constraint>>& constraints)
{
    if (constraints.empty()) return;

    // Solve for the minimum inertia-weighted change to the interpolated rates.
    // Unselected rows require J * delta = 0.
    const auto rates = assembleVelocitySystem(false);
    auto state = FullColumn<double>::With(n, 0);
    state->atiputFullColumn(0, rates);
    for (const auto& constraint : constraints) {
        const auto row = constraint->iG;
        constraint->fillVelICError(errorVector);
        errorVector->at(row) -= jacobian->at(row)->timesFullColumn(state);
    }
    solveEquations();
    for (size_t i = 0; i < nqsu; ++i)
        rates->at(i) += x->at(i);
    system->partsJointsMotionsLimitsDo([&](const auto& item) { item->setqsudot(rates); });
    system->partsJointsMotionsLimitsDo([](const auto& item) { item->postVelIC(); });
}
