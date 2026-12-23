/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ForceTorqueItem.h"

namespace MbD {
    class Units;

    class ConstantGravity : public ForceTorqueItem
    {
        //
    public:
        static std::shared_ptr<ConstantGravity> With();
        void nondimensionalize(const std::shared_ptr<Units>& units);
        void initializeLocally() override;
        
        void fillAccICIterError(FColDsptr col) override;
        void fillDynError(FColDsptr col) override;
        void fillStaticError(FColDsptr col) override;
        void fillStaticJacob(SpMatDsptr mat) override;
        void postAccICIteration() override;
        void postDynCorrectorIteration() override;
        void postDynOutput() override;
        void postDynPredictor() override;
        void postInput() override;
        void postStaticIteration() override;
        void preAccIC() override;
        void preDynOutput() override;
        void preStatic() override;

        FColDsptr gXYZ;

    private:
        bool conversionClosed = false;
    };
}

