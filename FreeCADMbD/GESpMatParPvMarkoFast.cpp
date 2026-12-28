/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <cassert>
#include <memory>
#include <iostream>

#include "GESpMatParPvMarkoFast.h"
#include "SingularMatrixError.h"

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
    if (saveOriginal) {
        rightHandSideB = fullCol->copy();
    }
    else {
        rightHandSideB = fullCol;
    }
    for (size_t i = 0; i < m; i++)
    {
        auto spRowi = spMat->at(i);
        double maxRowMagnitude = spRowi->maxMagnitude();
        if (maxRowMagnitude == 0) throwSingularMatrixError("GESpMatParPvMarkoFast::preSolvewithsaveOriginal");
        auto scaling = 1.0 / maxRowMagnitude;
        matrixA->at(i) = spRowi->timesconditionedWithTol(scaling, singularPivotTolerance);
        rightHandSideB->atitimes(i, scaling);
    }
}

void GESpMatParPvMarkoFast::doPivoting(size_t p)
{
    //"Search from bottom to top."
    //"Optimized for speed. No check for singular pivot."
    //"Do partial pivoting."
    //"criterion := mag / (2.0d raisedTo: rowiCount)."
    //"Rows are explicitly scaled in preSolve:."
    //"Pivot size are nieither checked nor stored."

    //| lookForFirstNonZeroInPivotCol i rowi aip criterionMax rowPivoti criterion max |
    int i;    //Use int because of decrement
    size_t rowPivoti;
    double aip, max, criterion, criterionMax;
    rowPositionsOfNonZerosInPivotColumn->clear();
    auto lookForFirstNonZeroInPivotCol = true;
    i = (int)m - 1;
    while (lookForFirstNonZeroInPivotCol) {
        const auto& spRowi = matrixA->at(i);
        if (const auto it = spRowi->find(p); it == spRowi->end()) {
            if (i <= (int)p) throwSingularMatrixError("GESpMatParPvMarkoFast::doPivoting");    //Use int because i can be negative
        }
        else {
            markowitzPivotColCount = 0;
            aip = it->second;
            if (aip < 0) aip = -aip;
            max = aip;
            criterionMax = aip / std::pow(2.0, spRowi->size());
            rowPivoti = (size_t)i;
            lookForFirstNonZeroInPivotCol = false;
        }
        i--;
    }
    while (i >= (int)p) {    //Use int because i can be negative
        const auto& spRowi = matrixA->at(i);
        if (const auto it = spRowi->find(p); it == spRowi->end()) {
            aip = std::numeric_limits<double>::min();
        }
        else {
            aip = it->second;
            markowitzPivotColCount++;
            if (aip < 0) aip = -aip;
            criterion = aip / std::pow(2.0, spRowi->size());
            if (criterion > criterionMax) {
                max = aip;
                criterionMax = criterion;
                rowPositionsOfNonZerosInPivotColumn->push_back(rowPivoti);
                rowPivoti = (size_t)i;
            }
            else {
                rowPositionsOfNonZerosInPivotColumn->push_back(i);
            }
        }
        i--;
    }
    if (p != rowPivoti) {
        matrixA->swapElems(p, rowPivoti);
        rightHandSideB->swapElems(p, rowPivoti);
        if (aip != std::numeric_limits<double>::min()) rowPositionsOfNonZerosInPivotColumn->at(markowitzPivotColCount - 1) = rowPivoti;
    }
    if (max < singularPivotTolerance) throwSingularMatrixError("GESpMatParPvMarkoFast::doPivoting");
}
