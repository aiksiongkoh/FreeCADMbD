#pragma once

#include "DirectionCosineConstraintIeqJe.h"
#include "ContactParameterConstraint.h"

namespace MbD {
    class DirectionCosineConstraintIeqsJes : public DirectionCosineConstraintIeqJe {
    public:
        DirectionCosineConstraintIeqsJes(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
            : DirectionCosineConstraintIeqJe(i,j,axisI,axisJ) {}
        static std::shared_ptr<DirectionCosineConstraintIeqsJes> With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ);
        void initaAijIeJe() override;
        void simUpdateAll() override;
        void useEquationNumbers() override;
        void fillPosICError(FColDsptr col) override;
        void fillPosICJacob(SpMatDsptr mat) override;
        void fillPosKineJacob(SpMatDsptr mat) override;
        void fillVelICJacob(SpMatDsptr mat) override;
        void fillAccICIterError(FColDsptr col) override;
        void fillpFpy(SpMatDsptr mat) override;
        void fillpFpydot(SpMatDsptr mat) override;
        void addToJointTorqueJ(FColDsptr col) override;
        ConstraintType type() override { return essential; }
        std::string constraintSpec() override { return "DirectionCosineConstraintIeqsJes"; }
    private:
        ContactParameterConstraint parameters_;
    };
}
