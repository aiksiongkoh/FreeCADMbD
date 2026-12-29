/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "GESpMat.h"
#include <limits>
#include <vector>

namespace MbD {
    class GESpMatParPv : public GESpMat
    {
        //
    public:
        static std::shared_ptr<GESpMatParPv> With();

        void forwardEliminateWithPivot(size_t p) override;
        void backSubstituteIntoDU() override;
        void postSolve() override;

    protected:
        // SparseRow keeps magnitudes >= the cutoff. Exclude only exact zeros:
        // even a poor pivot can multiply a large unknown in another equation.
        static constexpr double smallestCoefficient = std::numeric_limits<double>::denorm_min();

        void prepareRightHandSide(const FColDsptr& column, bool saveOriginal);
        void swapRightHandSide(size_t i, size_t j);
        bool normalizeExtremeRow(size_t i, const SpRowDsptr& row, double maximum);

    private:
        // Empty for ordinary solves. Otherwise B[i] represents B[i] * 2^exponent[i].
        std::vector<int> rhsExponents;
        void backSubstituteScaled();
    };
}

