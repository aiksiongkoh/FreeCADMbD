/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

//#include <vector>

#include "DAEIntegrator.h"
#include "FullMatrix.h"
#include "enum.h"
#include <functional>
#include <optional>

namespace MbD {
    class BasicDAEIntegrator;
    class DynIntegrator : public DAEIntegrator
    {
        //
    public:
        static std::shared_ptr<DynIntegrator> With();
        
        void assignEquationNumbers() override;
        FColDsptr integrationRelativeTolerance() override;
        FColDsptr integrationAbsoluteTolerance() override;
        bool activateIntegrationRoundoffAllowance() override;
        double startupConstraintBlend(const BasicDAEIntegrator& step, double coefficient);
        double momentumRoundoffNorm(const std::vector<double>& error,
            const std::vector<double>& weight, double gain) const;
        FColDsptr effectiveIntegrationAbsoluteTolerance(
            const FColDsptr& absolute, const FColDsptr& relative,
            const FColDsptr& reference, double derivativeCoefficient) const override;
        FColDsptr correctorRelativeTolerance() override;
        FColDsptr correctorAbsoluteTolerance() override;
        void checkForDiscontinuity() override;
        void checkForOutputThrough(double t) override;
        void fillF(FColDsptr vecF) override;
        void fillpFpy(SpMatDsptr mat) override;
        void fillpFpydot(SpMatDsptr mat) override;
        void fillY(FColDsptr y);
        void fillYdot(FColDsptr ydot);
        void incrementTime(double t) override;
        void interpolateAt(double t) override;
        // Query dense position/velocity output, restoring the accepted state
        // and caches even when the query fails. Does not commit accelerations.
        void withInterpolatedState(double t, const std::function<void()>& query);
        size_t iterMax() override;
        void postDAECorrector();
        void postDAECorrectorIteration();
        void postDAEFirstStep();
        void postDAEOutput() override;
        void postDAEPredictor();
        void postDAEStep();
        void postRun() override;
        void preDAECorrector();
        void preDAECorrectorIteration();
        void preDAEFirstStep();
        void preDAEOutput() override;
        void preDAEPredictor();
        void preDAEStep();
        void preFirstStep() override;
        void preRun() override;
        void run() override;
        double suggestSmallerOrAcceptFirstStepSize(double hnew) override;
        double suggestSmallerOrAcceptStepSize(double hnew) override;
        void updateForDAECorrector();
        void y(FColDsptr col) override;
        void ydot(FColDsptr col) override;
        void throwDiscontinuityError(const std::string& str, std::shared_ptr<std::vector<DiscontinuityType>> discontinuityTypes);
        void useTrialStepStats(std::shared_ptr<SolverStatistics> stats);
        void useDAEStepStats(std::shared_ptr<SolverStatistics> stats);
        void reportStats() override;

        bool outputAtMotionBoundary = false;

    private:
        std::optional<double> startupMovementLimit;
        void recoverOutput();
        void projectOutputPositions();
        bool rotationalMomentumExceedsTolerance(const BasicDAEIntegrator& step) const;
        bool rotationalStartupRetry = false;
        bool squareKinematics = false;
        bool translationalMomentumRoundoffActive = false;
        bool startupCorrectionActive = false;
        bool startupPositionConsistent = false;
    };
}

