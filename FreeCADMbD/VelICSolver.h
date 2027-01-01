/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "VelSolver.h"

namespace MbD {
    class Constraint;
    class VelICSolver : public VelSolver
    {
      //IC with fully or under constrained system
      //nqsu
    public:
        static std::shared_ptr<VelICSolver> With();

        void assignEquationNumbers() override;
        void run() override;
        void runBasic();
        void recoverPrescribedRates();
        void recoverOutputRates();

        size_t nqsu = SIZE_MAX;

    private:
        void recoverRates(const std::vector<std::shared_ptr<Constraint>>& constraints);
        FColDsptr assembleVelocitySystem(bool initialConditions);
    };
}

