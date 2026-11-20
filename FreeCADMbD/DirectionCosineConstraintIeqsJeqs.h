#pragma once

#include "DirectionCosineConstraintIeqJeq.h"
#include "ContactParameterConstraint.h"

namespace MbD {
    class DirectionCosineConstraintIeqsJeqs : public DirectionCosineConstraintIeqJeq {
    public:
        DirectionCosineConstraintIeqsJeqs(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
            : DirectionCosineConstraintIeqJeq(i,j,axisI,axisJ) {}
        static std::shared_ptr<DirectionCosineConstraintIeqsJeqs> With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ);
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
        std::string constraintSpec() override { return "DirectionCosineConstraintIeqsJeqs"; }
    private:
        ContactParameterConstraint parameters_;
    };
}
