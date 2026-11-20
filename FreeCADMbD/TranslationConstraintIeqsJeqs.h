#pragma once

#include "TranslationConstraintIeqJeq.h"
#include "ContactParameterConstraint.h"

namespace MbD {
    class TranslationConstraintIeqsJeqs : public TranslationConstraintIeqJeq {
    public:
        TranslationConstraintIeqsJeqs(EndFrmsptr i, EndFrmsptr j, size_t axis)
            : TranslationConstraintIeqJeq(i,j,axis) {}
        static std::shared_ptr<TranslationConstraintIeqsJeqs> With(EndFrmsptr i, EndFrmsptr j, size_t axis);
        void initialize() override;
        void initializeGlobally() override;
        void simUpdateAll() override;
        void useEquationNumbers() override;
        void fillPosICError(FColDsptr col) override;
        void fillPosICJacob(SpMatDsptr mat) override;
        void fillPosKineJacob(SpMatDsptr mat) override;
        void fillVelICJacob(SpMatDsptr mat) override;
        void fillAccICIterError(FColDsptr col) override;
        void fillpFpy(SpMatDsptr mat) override;
        void fillpFpydot(SpMatDsptr mat) override;
        void addToJointForceJ(FColDsptr col) override;
        void addToJointTorqueJ(FColDsptr col) override;
        ConstraintType type() override { return essential; }
        std::string constraintSpec() override { return "TranslationConstraintIeqsJeqs"; }
    private:
        ContactParameterConstraint parameters_;
    };
}
