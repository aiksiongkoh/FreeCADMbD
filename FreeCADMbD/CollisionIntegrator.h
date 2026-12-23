#pragma once
#include "DAEIntegrator.h"
#include "CollisionResult.h"

namespace MbD {
    class IntermittentCVCVContact;
    // Fixed configuration, instantaneous frictionless impact. Integrates body
    // velocities and bilateral constraint impulses with respect to normal impulse.
    class CollisionIntegrator : public DAEIntegrator {
    public:
        static std::shared_ptr<CollisionIntegrator> With(std::shared_ptr<IntermittentCVCVContact> contact);
        void prepare();
        void run() override;
        void assignEquationNumbers() override;
        void initializeGlobally() override;
        void preRun() override {}
        void postRun() override {}
        void reportStats() override {}
        void preFirstStep() override {}
        void preStep() override {}
        void changeTime(double) override {} // Physical time is frozen.
        void validatePhysicalTimeAdvance(double, double) const override {} // Steps advance normal impulse.
        void incrementTime(double) override {}
        void checkForOutputThrough(double) override {}
        void fillY(FColDsptr col) override;
        void fillYdot(FColDsptr col) override;
        void y(FColDsptr col) override;
        void ydot(FColDsptr col) override;
        void fillF(FColDsptr col) override;
        void fillpFpy(SpMatDsptr) override {} // No state-dependent force law in this model.
        void fillpFpydot(SpMatDsptr mat) override;
        void updateForDAECorrector() override {}
        size_t iterMax() override { return 8; }
        void checkForDiscontinuity() override;
        void postDAEFirstStep() override;
        void postDAEStep() override;
        double suggestSmallerOrAcceptFirstStepSize(double step) override;
        double suggestSmallerOrAcceptStepSize(double step) override;
        FColDsptr integrationAbsoluteTolerance() override { return correctorAbsoluteTolerance(); }
        FColDsptr integrationRelativeTolerance() override { return correctorRelativeTolerance(); }
        void useTrialStepStats(std::shared_ptr<SolverStatistics>) override {}
        void useDAEStepStats(std::shared_ptr<SolverStatistics>) override {}
        FColDsptr unitContactImpulse() const;
        const CollisionResult& result() const { return result_; }
    private:
        double normalVelocityAt(double impulse);
        std::shared_ptr<IntermittentCVCVContact> contact_;
        FColDsptr state_, derivative_, incomingState_;
        CollisionResult result_;
        double terminalImpulse_ = std::numeric_limits<double>::quiet_NaN();
    };
}
