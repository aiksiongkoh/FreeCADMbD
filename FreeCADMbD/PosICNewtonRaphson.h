/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "AnyPosICNewtonRaphson.h"

namespace MbD {
    class PosICNewtonRaphson : public AnyPosICNewtonRaphson
    {
      //IC with over, fully or under constrained system
      //Perform redundant constraint removal for over constrained system
      //pivotRowLimits
    public:
        PosICNewtonRaphson(){}
        static std::shared_ptr<PosICNewtonRaphson> With();
        // Explicit opt-in for one position solver. Scheduled analyses use With().
        static std::shared_ptr<PosICNewtonRaphson> WithSafeguard();

        struct Correction {
            double scale, fullRms, appliedRms;
        };
        // Guarded updates across all singular-matrix restarts of the current run.
        const std::vector<Correction>& corrections() const { return updates; }
        size_t updateCount() const { return completedUpdates; }
        bool finiteIterate() const;

        void run() override;
        void iterate() override;
        void preRun() override;
        void assignEquationNumbers() override;
        void xEqualxoldPlusdx() override;
        bool isConverged() override;
        void handleSingularMatrix() override;
        void lookForRedundantConstraintsWillThrow();

        std::shared_ptr<std::vector<size_t>> pivotRowLimits;

    private:
        double correctionScale() const;
        bool safeguarded = false;
        size_t completedUpdates = 0;
        std::vector<Correction> updates;
    };
}

