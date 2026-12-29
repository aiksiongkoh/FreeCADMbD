/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>

#include "GESpMatParPvMarko.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<GESpMatParPvMarko> GESpMatParPvMarko::With()
{
    auto inst = std::make_shared<GESpMatParPvMarko>();
    inst->initialize();
    return inst;
}

void GESpMatParPvMarko::doPivoting(size_t p)
{
    selectPivot(p, pivotThreshold, rowScalings.get());
}

void GESpMatParPvMarko::selectPivot(size_t p, double threshold, FullColumn<double>* scales)
{
    auto& rows = *rowPositionsOfNonZerosInPivotColumn;
    rows.clear();
    const auto magnitude = [scales](size_t i, double value) {
        return std::abs(scales ? value * scales->at(i) : value);
    };

    // Include stored zeros in the elimination list, even though they cannot pivot.
    double largest = 0.0;
    for (size_t i = m; i-- > p;) {
        const auto& row = *matrixA->at(i);
        const auto it = row.find(p);
        if (it == row.end()) continue;
        const double mag = magnitude(i, it->second);
        if (!std::isfinite(mag))
            throw SimulationStoppingError("Nonfinite scaled Markowitz pivot candidate.");
        largest = std::max(largest, mag);
        rows.push_back(i);
    }
    if (largest == 0.0 || largest < singularPivotTolerance)
        throwSingularMatrixError(scales ? "GESpMatParPvMarko::doPivoting" : "GESpMatParPvMarkoFast::doPivoting");

    // Apply both bounds before preferring sparse rows. Compare mag / 2^size
    // as exponent and significand so wide rows cannot underflow to tied zeros.
    const double cutoff = std::max(singularPivotTolerance, threshold * largest);
    size_t best = 0;
    std::int64_t bestExponent = std::numeric_limits<std::int64_t>::min();
    double bestFraction = 0.0;
    for (size_t k = 0; k < rows.size(); ++k) {
        const auto i = rows[k];
        const auto& row = *matrixA->at(i);
        const double mag = magnitude(i, row.at(p));
        if (mag < cutoff || mag == 0.0) continue;
        int exponent;
        const double fraction = std::frexp(mag, &exponent);
        const auto scoreExponent = exponent - static_cast<std::int64_t>(row.size());
        if (scoreExponent > bestExponent || (scoreExponent == bestExponent && fraction > bestFraction)) {
            best = k;
            bestExponent = scoreExponent;
            bestFraction = fraction;
        }
    }

    // If p occurs it is last. Replace it by the displaced row and remove
    // the pivot in one operation, including when the pivot was already p.
    const auto pivot = rows[best];
    if (pivot != p) {
        matrixA->swapElems(p, pivot);
        swapRightHandSide(p, pivot);
        if (scales) scales->swapElems(p, pivot);
    }
    rows[best] = rows.back() == p ? pivot : rows.back();
    rows.pop_back();
    markowitzPivotColCount = rows.size();
}

void GESpMatParPvMarko::preSolvewithsaveOriginal(SpMatDsptr spMat, FColDsptr fullCol, bool saveOriginal)
{
    //"Optimized for speed."
    if (m != spMat->nrow() || n != spMat->ncol()) {
        m = spMat->nrow();
        n = spMat->ncol();
        matrixA = std::make_shared<SparseMatrix<double>>(m);
        rowScalings = std::make_shared<FullColumn<double>>(m);
        rowPositionsOfNonZerosInPivotColumn = std::make_shared<std::vector<size_t>>();
    }
    prepareRightHandSide(fullCol, saveOriginal);
    for (size_t i = 0; i < m; i++)
    {
        auto spRowi = spMat->at(i);
        double maxRowMagnitude = spRowi->maxMagnitude();
        if (maxRowMagnitude == 0) {
            throwSingularMatrixError("GESpMatParPvMarko::preSolvewithsaveOriginal");
        }
        if (normalizeExtremeRow(i, spRowi, maxRowMagnitude)) {
            rowScalings->atiput(i, 1.0);
            continue;
        }
        rowScalings->atiput(i, 1.0 / maxRowMagnitude);
        matrixA->atiput(i, spRowi->conditionedWithTol(singularPivotTolerance * maxRowMagnitude));
    }
}
