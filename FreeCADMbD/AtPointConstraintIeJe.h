/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ConstraintIeJe.h"
#include "ContactParameterConstraint.h"

namespace MbD {
    class AtPointConstraintIeJe : public ConstraintIeJe
    {
    public:
        PositionResidual positionResidual() const override;
        AtPointConstraintIeJe(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisO) : axis(axisO), ConstraintIeJe(frmi, frmj) {}
        static std::shared_ptr<AtPointConstraintIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisO);
        void initialize() override;
        void initializeGlobally() override;
        void useEquationNumbers() override;

        void simUpdateAll() override;
        void calcG() override;
        ConstraintType type() override;
        std::string constraintSpec() override;
        void fillPosICJacob(SpMatDsptr mat) override;
        void fillPosICError(FColDsptr col) override;
        bool supportsConstraintRate() const override { return true; }
        void fillConstraintRate(ConstraintRate& rate) const override;
        void fillPosKineJacob(SpMatDsptr mat) override;
        void preVelIC() override;
        void fillVelICError(FColDsptr col) override;
        void fillVelICJacob(SpMatDsptr mat) override;
        void preAccIC() override;
        void fillAccICIterError(FColDsptr col) override;
        void fillpFpy(SpMatDsptr mat) override;
        void fillpFpydot(SpMatDsptr mat) override;
        void addToJointForceI(FColDsptr col) override;
        void addToJointTorqueI(FColDsptr col) override;
        void addToJointForceJ(FColDsptr col) override;
        void addToJointTorqueJ(FColDsptr col) override;
        void calcpGpXI() override;
        void calcpGpEI() override;
        void calcpGpXJ() override;
        void calcpGpEJ() override;
        void calcppGpEIpEI() override;
        void calcppGpEJpEJ() override;

        size_t axis = SIZE_MAX;
        size_t iqXI = SIZE_MAX, iqEI = SIZE_MAX;
        size_t iqXJ = SIZE_MAX, iqEJ = SIZE_MAX;
        FRowDsptr pGpXI, pGpEI, pGpXJ, pGpEJ;
        FMatDsptr ppGpEIpEI, ppGpEJpEJ;
        double pGpt = 0.0, ppGptpt = 0.0;
        FRowDsptr ppGpEIpt;
    private:
        bool hasContactParameters() const;
        bool hasPrescribedTime() const;
        bool updateContactParameters();
        void addBodyResidual(FColDsptr col);
        void assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian);
        ContactParameterConstraint parameters_;
    };
}

