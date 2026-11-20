#pragma once
#include <memory>
#include <vector>
#include "enum.h"

namespace MbD {
    class IntermittentCVCVContact;

    // The joint owns its state. States do not own or replace the joint.
    class CVCVContactState {
    public:
        virtual ~CVCVContactState() = default;
        virtual bool enforcesContact() const = 0;
        virtual bool isCollision() const { return false; }
        virtual double checkStep(IntermittentCVCVContact& joint, double previous, double limit) const = 0;
        virtual void checkInitialConditions(IntermittentCVCVContact& joint,
            std::shared_ptr<std::vector<DiscontinuityType>> types) const = 0;
    };

    class CVCVInContactState : public CVCVContactState {
    public:
        bool enforcesContact() const override { return true; }
        double checkStep(IntermittentCVCVContact& joint, double previous, double limit) const override;
        void checkInitialConditions(IntermittentCVCVContact& joint,
            std::shared_ptr<std::vector<DiscontinuityType>> types) const override;
    };

    class CVCVSeparatedState : public CVCVContactState {
    public:
        bool enforcesContact() const override { return false; }
        double checkStep(IntermittentCVCVContact& joint, double previous, double limit) const override;
        void checkInitialConditions(IntermittentCVCVContact& joint,
            std::shared_ptr<std::vector<DiscontinuityType>> types) const override;
    };

    class CVCVInCollisionState : public CVCVContactState {
    public:
        bool enforcesContact() const override { return false; }
        bool isCollision() const override { return true; }
        double checkStep(IntermittentCVCVContact&, double, double limit) const override { return limit; }
        void checkInitialConditions(IntermittentCVCVContact&,
            std::shared_ptr<std::vector<DiscontinuityType>> types) const override { types->push_back(REBOUND); }
    };
}
