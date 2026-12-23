/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ConstraintIeJe.h"

namespace MbD {
    class DirectionCosineIeJe;

    class ConstVelConstraintIeJe : public ConstraintIeJe
    {
        // Constrains A01 + A10 using two owned direction-cosine quantities.
    public:
        PositionResidual positionResidual() const override;
        ConstVelConstraintIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : ConstraintIeJe(frmi, frmj) {}
        static std::shared_ptr<ConstVelConstraintIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void initialize() override;

        void simUpdateAll() override;
        void calcG() override;
        virtual void initA01IeJe();
        virtual void initA10IeJe();
        void initializeGlobally() override;
        void initializeLocally() override;
        void postInput() override;
        void postPosICIteration() override;
        void preAccIC() override;
        void prePosIC() override;
        void preStatic() override;
        void preVelIC() override;
        void postDynPredictor() override;
        void postDynCorrectorIteration() override;
        void preDynOutput() override;
        void postDynOutput() override;
        void addToJointForceI(FColDsptr col) override;
        void addToJointTorqueI(FColDsptr col) override;
        void postStaticIteration() override;
        void useEquationNumbers() override;
        void fillPosICError(FColDsptr col) override;
        void fillPosICJacob(SpMatDsptr mat) override;
        void fillPosKineJacob(SpMatDsptr mat) override;
        void fillVelICJacob(SpMatDsptr mat) override;
        void fillAccICIterError(FColDsptr col) override;
        void fillpFpy(SpMatDsptr mat) override;
        void fillpFpydot(SpMatDsptr mat) override;
        std::string constraintSpec() override;

        std::shared_ptr<DirectionCosineIeJe> aA01IeJe, aA10IeJe;
    private:
        void addBodyResidual(FColDsptr col);
        void assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian);
        size_t iqEI = SIZE_MAX, iqEJ = SIZE_MAX;
        FRowDsptr pGpEI, pGpEJ;
        FMatDsptr ppGpEIpEI, ppGpEIpEJ, ppGpEJpEJ;
    };
}

