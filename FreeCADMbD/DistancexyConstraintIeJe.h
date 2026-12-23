/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ConstraintIeJe.h"
#include "DispCompiIeJeIe.h"

namespace MbD {
    class DistancexyConstraintIeJe : public ConstraintIeJe
    {
        //xIeJeIe yIeJeIe 
    public:
        PositionResidual positionResidual() const override;
        DistancexyConstraintIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : ConstraintIeJe(frmi, frmj) {}
        static std::shared_ptr<DistancexyConstraintIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void initialize() override;
        void simUpdateAll() override;
        virtual void init_xyIeJeIe();
        void initializeGlobally() override;
        void initializeLocally() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void postInput() override;
        void postPosICIteration() override;
        void preAccIC() override;
        void prePosIC() override;
        void preStatic() override;
        void preVelIC() override;
        ConstraintType type() override;
        void postDynPredictor() override;
        void postDynCorrectorIteration() override;
        void preDynOutput() override;
        void postDynOutput() override;
        void postStaticIteration() override;
        void addToJointForceI(FColDsptr col) override;
        void addToJointTorqueI(FColDsptr col) override;
        void calcpGpEI() override;
        void calcpGpXI() override;
        void calcppGpEIpEI() override;
        void calcppGpXIpEI() override;
        void calcppGpXIpXI() override;
        void fillAccICIterError(FColDsptr col) override;
        void fillPosICError(FColDsptr col) override;
        void fillPosICJacob(SpMatDsptr mat) override;
        void fillPosKineJacob(SpMatDsptr mat) override;
        void fillVelICJacob(SpMatDsptr mat) override;
        void useEquationNumbers() override;
        void fillpFpy(SpMatDsptr mat) override;
        void fillpFpydot(SpMatDsptr mat) override;
        std::string constraintSpec() override;
        void calcpGpXJ() override;
        void calcpGpEJ() override;
        void calcppGpXIpXJ() override;
        void calcppGpEIpXJ() override;
        void calcppGpXJpXJ() override;
        void calcppGpXIpEJ() override;
        void calcppGpEIpEJ() override;
        void calcppGpXJpEJ() override;
        void calcppGpEJpEJ() override;

        std::shared_ptr<DispCompiIeJeIe> xIeJeIe, yIeJeIe;
        FRowDsptr pGpXI, pGpEI;
        FMatDsptr ppGpXIpXI, ppGpXIpEI, ppGpEIpEI;
        size_t iqXI = SIZE_MAX, iqEI = SIZE_MAX;
        FRowDsptr pGpXJ, pGpEJ;
        FMatDsptr ppGpXIpXJ, ppGpEIpXJ, ppGpXJpXJ, ppGpXIpEJ, ppGpEIpEJ, ppGpXJpEJ, ppGpEJpEJ;
        size_t iqXJ = SIZE_MAX, iqEJ = SIZE_MAX;
    private:
        void assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian);
    };
}

