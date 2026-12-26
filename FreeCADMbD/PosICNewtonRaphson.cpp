/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <assert.h>

#include "PosICNewtonRaphson.h"
#include "SingularMatrixError.h"
#include "SystemSolver.h"
#include "Part.h"
#include "Constraint.h"
#include "GESpMatParPvPrecise.h"
#include "GESpMatFullPvPosIC.h"
#include "SimulationStoppingError.h"
#include "ScaledSumOfSquares.h"
#include "SparseMatrix.h"
#include <algorithm>
#include <cmath>
#include <numeric>

using namespace MbD;

namespace {
// Unwind the partial-pivot retry before changing equation numbers.
struct RebuildForQR final : std::runtime_error {
    RebuildForQR() : std::runtime_error("Full pivoting left excess position constraints.") {}
};

// Householder QR with column pivoting on G transpose. Each column is one
// constraint gradient, stored contiguously. Only the fallback needs this copy.
std::shared_ptr<std::vector<size_t>> redundantRowsByQR(
    const SparseMatrix<double>& jacobian, size_t coordinates, size_t essentialEnd, double cutoff)
{
    const size_t count = jacobian.size() - coordinates;
    std::vector<std::vector<double>> columns(count, std::vector<double>(coordinates));
    std::vector<size_t> rows(count);
    std::iota(rows.begin(), rows.end(), coordinates);
    for (size_t j = 0; j < count; ++j) {
        for (const auto& [i, value] : *jacobian.at(rows[j]))
            if (i < coordinates) columns[j][i] = value;
    }

    // Keep essential directions first. Then let translations and rotations
    // compete on the magnitude left after projecting out earlier directions.
    size_t rank = 0;
    for (const size_t end : {essentialEnd, jacobian.size()}) {
        while (rank < coordinates && rank < count) {
            size_t pivot = rank;
            double largest = 0.0;
            for (size_t j = rank; j < count; ++j) {
                if (rows[j] >= end) continue;
                detail::ScaledSumOfSquares sum;
                for (size_t i = rank; i < coordinates; ++i) sum.add(columns[j][i]);
                const double norm = sum.norm();
                if (!std::isfinite(norm))
                    throw SimulationStoppingError("Nonfinite position constraint gradient.");
                if (norm > largest) {
                    largest = norm;
                    pivot = j;
                }
            }
            if (largest < cutoff) break;
            std::swap(rows[rank], rows[pivot]);
            std::swap(columns[rank], columns[pivot]);

            // Scale the reflector by the pivot norm before forming its product.
            auto& u = columns[rank];
            for (size_t i = rank; i < coordinates; ++i) u[i] /= largest;
            u[rank] += std::copysign(1.0, u[rank]);
            for (size_t j = rank + 1; j < count; ++j) {
                auto& column = columns[j];
                double dot = 0.0;
                for (size_t i = rank; i < coordinates; ++i) dot += u[i] * column[i];
                const double factor = dot / std::abs(u[rank]);
                for (size_t i = rank; i < coordinates; ++i) column[i] -= factor * u[i];
            }
            ++rank;
        }
    }
    if (rank == count)
        throw SimulationStoppingError("QR found no redundant position constraints.");
    return std::make_shared<std::vector<size_t>>(rows.begin() + rank, rows.end());
}
}

std::shared_ptr<PosICNewtonRaphson> PosICNewtonRaphson::With()
{
    auto inst = std::make_shared<PosICNewtonRaphson>();
    inst->initialize();
    return inst;
}

std::shared_ptr<PosICNewtonRaphson> PosICNewtonRaphson::WithSafeguard()
{
    return With();
}

void PosICNewtonRaphson::run()
{
    updates.clear();
    completedUpdates = 0;
    bool usedQR = false;
    const auto prepare = [this] {
        preRun();
        initializeLocally();
        initializeGlobally();
    };
    while (true)
    {
        std::shared_ptr<std::vector<size_t>> redundantEqnNos;
        try
        {
            prepare();
            iterate();
            postRun();
            break;
        }
        catch (const RebuildForQR&)
        {
            if (usedQR)
                throw SimulationStoppingError("Excess position constraints remain after QR recovery.");
            usedQR = true;
            // Previous removals may have discarded the best orientation rows.
            // Restore the saved pose and rebuild all gradients at that pose.
            system->partsJointsMotionsLimitsDo([&](auto item) { item->setqsu(qsuOld); });
            system->partsJointsMotionsLimitsDo([](auto item) { item->reactivateRedundantConstraints(); });
            prepare();
            fillY();
            fillPyPx();
            redundantEqnNos = redundantRowsByQR(*pypx, nqsu, pivotRowLimits->front(),
                                                matrixSolver->singularPivotTolerance);
            nSingularMatrixError = 0;
        }
        catch (const SingularMatrixError& ex)
        {
            redundantEqnNos = ex.getRedundantEqnNos();
        }
        system->partsJointsMotionsLimitsDo([&](auto item) { item->removeRedundantConstraints(redundantEqnNos); });
        system->partsJointsMotionsLimitsDo([](auto item) { item->constraintsReport(); });
        system->partsJointsMotionsLimitsDo([&](auto item) { item->setqsu(qsuOld); });
    }
}

void PosICNewtonRaphson::iterate()
{
    // VectorNewtonRaphson::iterate();    //Inlined to help debugging
    iterNo = SIZE_MAX;
    fillY();
    calcyNorm();
    yNorms->push_back(yNorm);

    while (true)
    {
        incrementIterNo();
        fillPyPx();
        //outputSpreadsheet();
        solveEquations();
        calcDXNormImproveRootCalcYNorm();
        ++completedUpdates;
        if (isConverged())
        {
            // std::cout << "iterNo = " << iterNo << std::endl;
            break;
        }
    }
}

void PosICNewtonRaphson::preRun()
{
    const std::string &str("MbD: Assembling system. ");
    system->logString(str);
    PosNewtonRaphson::preRun();
}

void PosICNewtonRaphson::assignEquationNumbers()
{
    auto parts = system->parts();
    // auto uHolders = system->uHolders();
    auto essentialConstraints = system->essentialConstraints();
    auto displacementConstraints = system->displacementConstraints();
    auto perpendicularConstraints = system->perpendicularConstraints();
    size_t eqnNo = 0;
    for (auto part : *parts)
    {
        part->iqX(eqnNo);
        eqnNo = eqnNo + 3;
        part->iqE(eqnNo);
        eqnNo = eqnNo + 4;
    }

    eqnNo = system->numberContactParameters(eqnNo);
    // for (auto uHolder : *uHolders) {
    //     uHolder->iu(eqnNo);
    //     eqnNo += 1;
    // }
    auto nEqns = eqnNo; // C++ uses index 0.
    nqsu = nEqns;
    for (auto con : *essentialConstraints)
    {
        con->iG = eqnNo;
        eqnNo += 1;
    }
    auto lastEssenConEqnNo = eqnNo - 1;
    for (auto con : *displacementConstraints)
    {
        con->iG = eqnNo;
        eqnNo += 1;
    }
    auto lastDispConEqnNo = eqnNo - 1;
    for (auto con : *perpendicularConstraints)
    {
        con->iG = eqnNo;
        eqnNo += 1;
    }
    auto lastEqnNo = eqnNo - 1;
    nEqns = eqnNo; // C++ uses index 0.
    n = nEqns;
    auto rangelimits = {lastEssenConEqnNo + 1, lastDispConEqnNo + 1, lastEqnNo + 1};
    pivotRowLimits = std::make_shared<std::vector<size_t>>(rangelimits);
}

bool PosICNewtonRaphson::finiteIterate() const
{
    const auto finite = [](const auto& column) {
        return column && std::ranges::all_of(*column, [](double v) { return std::isfinite(v); });
    };
    return finite(x) && finite(dx) && finite(y) && std::isfinite(dxNorm) && std::isfinite(yNorm);
}

double PosICNewtonRaphson::correctionScale() const
{
    if (!system || !system->system)
        throw SimulationStoppingError("Position correction requires an attached system.");
    if (!std::ranges::all_of(*dx, [](double v) { return std::isfinite(v); }))
        throw SimulationStoppingError("Nonfinite position correction.");

    // Four-component RMS is half the quaternion increment norm. This keeps
    // even the norm of four maximum finite components representable here.
    constexpr double halfLimit = 0.25 / 2.0;
    double largest = 0.0;
    const auto parts = system->parts();
    for (const auto& part : *parts) {
        const size_t first = part->iqE();
        if (first > nqsu || nqsu - first < 4 || nqsu > dx->size())
            throw SimulationStoppingError("Invalid quaternion indices in position correction.");
        detail::ScaledSumOfSquares sum;
        for (size_t k = 0; k < 4; ++k) sum.add(dx->at(first + k));
        largest = std::max(largest, sum.rootMeanSquare(4));
    }
    return largest > halfLimit ? halfLimit / largest : 1.0;
}

void PosICNewtonRaphson::xEqualxoldPlusdx()
{
    // Keep dx and its convergence history intact. Apply one common fraction
    // to every coordinate, contact parameter and Lagrange multiplier.
    const double scale = correctionScale();
    const auto applied = scale == 1.0 ? dx : dx->times(scale);
    const auto candidate = xold->plusFullColumn(applied);
    for (size_t i = 0; i < dx->size(); ++i) {
        if (!std::isfinite(candidate->at(i)) || (dx->at(i) != 0.0 && applied->at(i) == 0.0))
            throw SimulationStoppingError("Unrepresentable position correction.");
    }
    updates.push_back({scale, dxNorm, scale == 1.0 ? dxNorm : applied->rootMeanSquare()});
    x = candidate;
}

bool PosICNewtonRaphson::isConverged()
{
    // This check updates nDivergence even when a shortened step must continue.
    const bool converged = isConvergedToNumericalLimit();
    return converged && !updates.empty() && updates.back().scale == 1.0;
}

void PosICNewtonRaphson::handleSingularMatrix()
{
    nSingularMatrixError++;
    if (nSingularMatrixError == 1)
    {
        lookForRedundantConstraintsWillThrow();
        throw SimulationStoppingError("Should not reach here.");
    }

    const auto solverName = std::string(typeid(*matrixSolver).name());
    if (solverName.find("GESpMatParPvMarkoFast") != std::string::npos)
    {
        matrixSolver = GESpMatParPvPrecise::With();
        solveEquations();
        return;
    }

    if (solverName.find("GESpMatParPvPrecise") != std::string::npos)
    {
        lookForRedundantConstraintsWillThrow();
        throw SimulationStoppingError("Should not reach here.");
    }

    throw SimulationStoppingError("Unhandled matrix solver in PosICNewtonRaphson::handleSingularMatrix.");
}

void PosICNewtonRaphson::lookForRedundantConstraintsWillThrow()
{
    const std::string &str("MbD: Checking for redundant constraints.");
    system->logString(str);
    auto posICsolver = GESpMatFullPvPosIC::With();
    posICsolver->system = this;
    dx = posICsolver->solvewithsaveOriginal(pypx, y->negated(), false);
    // A returned correction cannot establish row independence when there
    // are more constraints than coordinates, even if every pivot passed.
    if (n - nqsu > nqsu) throw RebuildForQR();
}
