/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "KinematicScalarIeJe.h"
#include "DispCompiIeJeIe.h"

namespace MbD {
    class OrbitAngleZIeJe : public KinematicScalarIeJe
    {
        //thez xIeJeIe yIeJeIe cosOverSSq sinOverSSq twoCosSinOverSSqSq dSqOverSSqSq 
    public:
        OrbitAngleZIeJe() {}
        OrbitAngleZIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarIeJe(frmi, frmj) {}
        static std::shared_ptr<OrbitAngleZIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void initialize() override;

        void simUpdateAll() override;
        void init_xyIeJeIe();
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
        double value() override;
        FRowDsptr pvaluepX(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepE(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepXI() override;
        FRowDsptr pvaluepEI() override;
        FRowDsptr pvaluepXJ() override;
        FRowDsptr pvaluepEJ() override;
        FMatDsptr ppvaluepXIpXI() override;
        FMatDsptr ppvaluepXIpEI() override;
        FMatDsptr ppvaluepEIpEI() override;
        FMatDsptr ppvaluepXIpXJ() override;
        FMatDsptr ppvaluepXIpEJ() override;
        FMatDsptr ppvaluepEIpXJ() override;
        FMatDsptr ppvaluepEIpEJ() override;
        FMatDsptr ppvaluepXJpXJ() override;
        FMatDsptr ppvaluepXJpEJ() override;
        FMatDsptr ppvaluepEJpEJ() override;
        void postDynPredictor() override;
        void postDynCorrectorIteration() override;
        void preDynOutput() override;
        void postDynOutput() override;
        void postStaticIteration() override;

        double thez = std::numeric_limits<double>::min();
        double cosOverSSq = 0.0, sinOverSSq = 0.0, twoCosSinOverSSqSq = 0.0, dSqOverSSqSq = 0.0;
        std::shared_ptr<DispCompiIeJeIe> xIeJeIe, yIeJeIe;

    private:
        double projectedRadius() const;
        void requireCurrentResult() const;
        FRowDsptr gradient(FRowDsptr dx, FRowDsptr dy) const;
        FMatDsptr hessian(FRowDsptr dxA, FRowDsptr dyA, FRowDsptr dxB, FRowDsptr dyB,
                         FMatDsptr ddx, FMatDsptr ddy) const;
        FRowDsptr derivativeForBody(SpatialContainerFrame* partFrame,
            FRowDsptr (OrbitAngleZIeJe::*first)(), FRowDsptr (OrbitAngleZIeJe::*second)());
        bool hasCurrentResult_ = false;
    };
}

