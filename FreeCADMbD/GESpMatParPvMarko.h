/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "GESpMatParPv.h"

namespace MbD {
    class GESpMatParPvMarko : public GESpMatParPv
    {
        //
    public:
        static std::shared_ptr<GESpMatParPvMarko> With();
        
        void doPivoting(size_t p) override;
        void preSolvewithsaveOriginal(SpMatDsptr spMat, FColDsptr fullCol, bool saveOriginal) override;

    protected:
        static constexpr double pivotThreshold = 0.1;
        void selectPivot(size_t p, double threshold, FullColumn<double>* scales);
    };
}

