/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ConstraintIeJe.h"
#include "AngleZIeJe.h"

namespace MbD {
    class AngleZConstraintIeJe : public ConstraintIeJe
    {
        //thezIeJe 
    public:
        PositionResidual positionResidual() const override;
        AngleZConstraintIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : ConstraintIeJe(frmi, frmj) {}

        static std::shared_ptr<AngleZConstraintIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);

        void simUpdateAll() override;
        void addToJointForceI(FColDsptr col) override;
        void addToJointTorqueI(FColDsptr col) override;
        virtual void initthezIeJe();
        void initialize() override;
        void initializeGlobally() override;
        void initializeLocally() override;
        void postInput() override;
        void postPosICIteration() override;
        void preAccIC() override;
        void prePosIC() override;
        void preStatic() override;
        void preVelIC() override;
        ConstraintType type() override;
        std::string constraintSpec() override;

        void calcpGpEI() override;
        void calcpGpEJ() override;
        void calcppGpEIpEI() override;
        void calcppGpEIpEJ() override;
        void calcppGpEJpEJ() override;
        void useEquationNumbers() override;
        void fillPosICError(FColDsptr col) override;
        void fillPosICJacob(SpMatDsptr mat) override;
        void fillPosKineJacob(SpMatDsptr mat) override;
        void fillVelICJacob(SpMatDsptr mat) override;
        void fillAccICIterError(FColDsptr col) override;
        void postDynPredictor() override;
        void postDynCorrectorIteration() override;
        void preDynOutput() override;
        void postDynOutput() override;
        void postStaticIteration() override;

        std::shared_ptr<AngleZIeJe> thezIeJe;

    private:
        void addBodyResidual(FColDsptr col);
        void assembleJacobian(SpMatDsptr mat, bool transpose, bool hessian);
        size_t iqEI = SIZE_MAX, iqEJ = SIZE_MAX;
        FRowDsptr pGpEI, pGpEJ;
        FMatDsptr ppGpEIpEI, ppGpEIpEJ, ppGpEJpEJ;
    };
}
