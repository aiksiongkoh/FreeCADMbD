#pragma once
#include "CVCVContact.h"
#include "CVCVContactState.h"
#include <optional>
#include "CollisionResult.h"

namespace MbD {
    struct CVCVTouchdown {
        double time, normalVelocity;
        bool impactRequired;
    };
    // Lift-off, touchdown detection and optional frictionless impact response.
    // Each contact needs dedicated curve frames so releasing it cannot leave
    // shared parameter unknowns.
    class IntermittentCVCVContact : public CVCVContact {
    public:
        static std::shared_ptr<IntermittentCVCVContact> With(EndFrmsptr frameI, EndFrmsptr frameJ);
        static std::shared_ptr<IntermittentCVCVContact> WithSeparated(EndFrmsptr frameI, EndFrmsptr frameJ);
        void initialize() override;
        void initializeGlobally() override;
        void connectsItoJ(EndFrmsptr frameI, EndFrmsptr frameJ) override;
        void prePosIC() override;
        void storeDynState() override;
        bool usesContactParameters() const override { return state_->enforcesContact(); }
        bool isInContact() const { return state_->enforcesContact(); }
        bool isInCollision() const { return state_->isCollision(); }
        // Leaving restitution unset preserves detection-only operation.
        void coefficientOfRestitution(double value);
        double coefficientOfRestitution() const { return restitution_.value(); }
        double materialNormalVelocity() const;
        const std::optional<CollisionResult>& collision() const { return collision_; }
        void discontinuityAtICAddTo(std::shared_ptr<std::vector<DiscontinuityType>> types) override;
        double checkForDynDiscontinuityBetweenand(double previous, double limit) override;
        void discontinuityAtaddTypeTo(double time, std::shared_ptr<std::vector<DiscontinuityType>> types) override;
        void removeRedundantConstraints(std::shared_ptr<std::vector<size_t>> equations) override;
        // Local continuation of the opposing-normal branch for parallel profile
        // planes. Positive gap is along I's normal toward J. No global search.
        double separation();
        double liftOffTime() const { return liftOffTime_; }
        const std::optional<CVCVTouchdown>& touchdown() const { return touchdown_; }
        // The original getters retain solver units. These return independent SI copies.
        std::optional<CVCVTouchdown> touchdownSI();
        std::optional<CollisionResult> collisionSI();
    private:
        friend class CVCVInContactState;
        friend class CVCVSeparatedState;
        friend class SystemSolver;
        double locateLiftOff(double previous, double limit);
        double locateTouchdown(double previous, double limit);
        void checkSeparatedInitialConditions(std::shared_ptr<std::vector<DiscontinuityType>> types);
        void reportTouchdown(std::shared_ptr<std::vector<DiscontinuityType>> types);
        void reactivateContact();
        void finishCollision(const CollisionResult& result);
        void releaseContact();
        std::shared_ptr<const CVCVContactState> state_;
        std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> parkedConstraints_;
        double pendingLiftOff_ = std::numeric_limits<double>::quiet_NaN();
        double liftOffTime_ = std::numeric_limits<double>::quiet_NaN();
        double pendingTouchdown_ = std::numeric_limits<double>::quiet_NaN();
        std::optional<CVCVTouchdown> touchdown_;
        std::optional<double> restitution_;
        std::optional<CollisionResult> collision_;
        static constexpr double forceTolerance_ = 1e-7;
        static constexpr double separationTolerance_ = 1e-9;
        static constexpr double velocityTolerance_ = 1e-6;
    };
}
