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
#include "ContactParameterConstraint.h"

namespace MbD {
    class TranslationConstraintIeJe : public ConstraintIeJe
    {
    public:
        PositionResidual positionResidual() const override;
        TranslationConstraintIeJe(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi) : ConstraintIeJe(frmi, frmj), axisI(axisi) {}
        static std::shared_ptr<TranslationConstraintIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi);
        void initialize() override;
        void initializeLocally() override;
        void initializeGlobally() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;

        void simUpdateAll() override;
        void postInput() override;

        void prePosIC() override;
        void fillPosICJacob(SpMatDsptr mat) override;
        void postPosICIteration() override;

        void preVelIC() override;
        void fillVelICError(FColDsptr col) override;
        void fillVelICJacob(SpMatDsptr mat) override;

        void preAccIC() override;
        void preStatic() override;
        void fillAccICIterError(FColDsptr col) override;

        void preDyn() override;
        void preDynOutput() override;
        void fillpFpy(SpMatDsptr mat) override;
        void fillpFpydot(SpMatDsptr mat) override;
        void addToJointForceI(FColDsptr col) override;
        void addToJointTorqueI(FColDsptr col) override;
        void addToJointForceJ(FColDsptr col) override;
        void addToJointTorqueJ(FColDsptr col) override;

        void calcG() override;
        virtual void initriIeJeIe();
        ConstraintType type() override;
        void postDynPredictor() override;
        void postDynCorrectorIteration() override;
        void postDynOutput() override;
        void postStaticIteration() override;
        std::string constraintSpec() override;

        void useEquationNumbers() override;
        void fillPosICError(FColDsptr col) override;
        bool supportsConstraintRate() const override { return true; }
        void fillConstraintRate(ConstraintRate& rate) const override;
        void fillPosKineJacob(SpMatDsptr mat) override;
        void calcpGpXI() override;
        void calcpGpEI() override;
        void calcpGpXJ() override;
        void calcpGpEJ() override;
        void calcppGpXIpEI() override;
        void calcppGpEIpEI() override;
        void calcppGpEIpXJ() override;
        void calcppGpEIpEJ() override;
        void calcppGpEJpEJ() override;

        // Physical body-coordinate caches, shared by ordinary and specialized consumers.
        size_t iqXI = SIZE_MAX, iqEI = SIZE_MAX;
        size_t iqXJ = SIZE_MAX, iqEJ = SIZE_MAX;
        FRowDsptr pGpXI, pGpEI, pGpXJ, pGpEJ;
        FMatDsptr ppGpXIpEI, ppGpEIpEI;
        FMatDsptr ppGpEIpXJ, ppGpEIpEJ, ppGpEJpEJ;

        // Explicit-time partials, captured in the velocity/acceleration preparation phases.
        double pGpt = 0.0, ppGptpt = 0.0;
        FRowDsptr ppGpXIpt, ppGpEIpt, ppGpXJpt, ppGpEJpt;

        size_t axisI = SIZE_MAX;
        std::shared_ptr<DispCompiIeJeIe> riIeJeIe;
    private:
        bool hasContactParameters() const;
        bool updateContactParameters();
        bool hasPrescribedTime() const;
        ContactParameterConstraint parameters_;
        void addBodyResidual(FColDsptr col);
        void assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian);
    };
}

