/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <memory>

#include "GESpMatParPvMarkoFast.h"

using namespace MbD;

std::shared_ptr<GESpMatParPvMarkoFast> GESpMatParPvMarkoFast::With()
{
    auto inst = std::make_shared<GESpMatParPvMarkoFast>();
    inst->initialize();
    return inst;
}

void GESpMatParPvMarkoFast::preSolvewithsaveOriginal(SpMatDsptr spMat, FColDsptr fullCol, bool saveOriginal)
{
    //throw SimulationStoppingError("To be implemented.");
    //"Optimized for speed."
    if (m != spMat->nrow() || n != spMat->ncol()) {
        m = spMat->nrow();
        n = spMat->ncol();
        matrixA = std::make_shared<SparseMatrix<double>>(m);
        rowPositionsOfNonZerosInPivotColumn = std::make_shared<std::vector<size_t>>();
    }
    prepareRightHandSide(fullCol, saveOriginal);
    for (size_t i = 0; i < m; i++)
    {
        auto spRowi = spMat->at(i);
        double maxRowMagnitude = spRowi->maxMagnitude();
        if (maxRowMagnitude == 0) throwSingularMatrixError("GESpMatParPvMarkoFast::preSolvewithsaveOriginal");
        if (normalizeExtremeRow(i, spRowi, maxRowMagnitude)) continue;
        auto scaling = 1.0 / maxRowMagnitude;
        matrixA->at(i) = spRowi->timesconditionedWithTol(scaling, singularPivotTolerance);
        rightHandSideB->atitimes(i, scaling);
    }
}

void GESpMatParPvMarkoFast::doPivoting(size_t p)
{
    // The matrix and right-hand side were scaled together in preSolve.
    selectPivot(p, pivotThreshold, nullptr);
}
