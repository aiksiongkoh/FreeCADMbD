#pragma once

#include "DirectionCosineConstraintIeJeq.h"
#include "ContactParameterConstraint.h"

namespace MbD {
    class DirectionCosineConstraintIesJeqs : public DirectionCosineConstraintIeJeq {
    public:
        DirectionCosineConstraintIesJeqs(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
            : DirectionCosineConstraintIeJeq(i,j,axisI,axisJ) {}
        static std::shared_ptr<DirectionCosineConstraintIesJeqs> With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ);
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
        std::string constraintSpec() override { return "DirectionCosineConstraintIesJeqs"; }
    private:
        ContactParameterConstraint parameters_;
    };
}
