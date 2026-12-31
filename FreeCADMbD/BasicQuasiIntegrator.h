/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "BasicIntegrator.h"

namespace MbD {
    class BasicQuasiIntegrator : public BasicIntegrator
    {
        //
    public:
        static std::shared_ptr<BasicQuasiIntegrator> With();
        
        void firstStep() override;
        bool isRedoingFirstStep();
        void nextStep() override;
        void reportStepStats();
        void reportTrialStepStats();
        void runInitialConditionTypeSolution() override;
        void selectFirstStepSize();
        void selectStepSize() override;
        void incrementTime() override;
        void postFirstStep() override;
        void postStep() override;

    private:
        struct StepPlan {
            double origin, step, secondsPerUnit, target;
            size_t count, accepted;
            double timeAt(size_t index, double direction) const;
        };
        std::optional<StepPlan> plan;
        void selectQuasiStep(bool first);
        void acceptQuasiStep();
    
    };
}

