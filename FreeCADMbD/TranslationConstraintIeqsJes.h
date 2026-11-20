#pragma once

#include "TranslationConstraintIeqJe.h"
#include "ContactParameterConstraint.h"

namespace MbD {
    class TranslationConstraintIeqsJes : public TranslationConstraintIeqJe {
    public:
        TranslationConstraintIeqsJes(EndFrmsptr i, EndFrmsptr j, size_t axis)
            : TranslationConstraintIeqJe(i,j,axis) {}
        static std::shared_ptr<TranslationConstraintIeqsJes> With(EndFrmsptr i, EndFrmsptr j, size_t axis);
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
        std::string constraintSpec() override { return "TranslationConstraintIeqsJes"; }
    private:
        ContactParameterConstraint parameters_;
    };
}
