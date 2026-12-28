/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <cassert>

#include "GESpMatParPvMarko.h"
#include "SingularMatrixError.h"

using namespace MbD;

std::shared_ptr<GESpMatParPvMarko> GESpMatParPvMarko::With()
{
    auto inst = std::make_shared<GESpMatParPvMarko>();
    inst->initialize();
    return inst;
}

void GESpMatParPvMarko::doPivoting(size_t p)
{
    //"Search from bottom to top."
    //"Check for singular pivot."
    //"Do scaling. Do partial pivoting."
    //"criterion := mag / (2.0d raisedTo: rowiCount)."
    //| lookForFirstNonZeroInPivotCol i rowi aip criterionMax rowPivoti criterion max |
    int i;    //Use int because of decrement
    size_t rowPivoti;
    double aip, mag, max, criterion, criterionMax;
    rowPositionsOfNonZerosInPivotColumn->clear();
    auto lookForFirstNonZeroInPivotCol = true;
    i = (int)m - 1;
    while (lookForFirstNonZeroInPivotCol) {
        const auto& spRowi = matrixA->at(i);
        if (const auto it = spRowi->find(p); it == spRowi->end()) {
            if (i <= (int)p) throwSingularMatrixError("GESpMatParPvMarko::doPivoting"); //Use int because i can be negative
        }
        else {
            markowitzPivotColCount = 0;
            aip = it->second;
            mag = aip * rowScalings->at(i);
            if (mag < 0) mag = -mag;
            max = mag;
            criterionMax = mag / std::pow(2.0, spRowi->size());
            rowPivoti = (size_t)i;
            lookForFirstNonZeroInPivotCol = false;
        }
        i--;
    }
    while (i >= (int)p) { //Use int because i can be negative
        const auto& spRowi = matrixA->at(i);
        if (const auto it = spRowi->find(p); it == spRowi->end()) {
            aip = std::numeric_limits<double>::min();
        }
        else {
            aip = it->second;
            markowitzPivotColCount++;
            mag = aip * rowScalings->at(i);
            if (mag < 0) mag = -mag;
            criterion = mag / std::pow(2.0, spRowi->size());
            if (criterion > criterionMax) {
                max = mag;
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
        rowScalings->swapElems(p, rowPivoti);
        if (aip != std::numeric_limits<double>::min()) rowPositionsOfNonZerosInPivotColumn->at(markowitzPivotColCount - 1) = rowPivoti;
    }
    if (max < singularPivotTolerance) throwSingularMatrixError("GESpMatParPvMarko::doPivoting");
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
        if (maxRowMagnitude == 0) {
            throwSingularMatrixError("GESpMatParPvMarko::preSolvewithsaveOriginal");
        }
        rowScalings->atiput(i, 1.0 / maxRowMagnitude);
        matrixA->atiput(i, spRowi->conditionedWithTol(singularPivotTolerance * maxRowMagnitude));
    }
}
