/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "KinematicScalarIeJe.h"
#include "DirectionCosineIeJe.h"

namespace MbD {
    class AngleZIeJe : public KinematicScalarIeJe
    {
        //thez aA00IeJe aA10IeJe cosOverSSq sinOverSSq twoCosSinOverSSqSq dSqOverSSqSq 
    public:
        AngleZIeJe() {}
        AngleZIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarIeJe(frmi, frmj) {}
        static std::shared_ptr<AngleZIeJe> With();
        static std::shared_ptr<AngleZIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void initialize() override;

        void simUpdateAll() override;
        void init_aAijIeJe();
        void initializeGlobally() override;
        void initializeLocally() override;
        void postInput() override;
        void postPosICIteration() override;
        void preAccIC() override;
        void prePosIC() override;
        void preStatic() override;
        void preVelIC() override;
        double value() override;
        FRowDsptr pvaluepEI() override;
        FRowDsptr pvaluepEJ() override;
        FMatDsptr ppvaluepEIpEI() override;
        FMatDsptr ppvaluepEIpEJ() override;
        FMatDsptr ppvaluepEJpEJ() override;
        void postDynPredictor() override;
        void postDynCorrectorIteration() override;
        void preDynOutput() override;
        void postDynOutput() override;
        void postStaticIteration() override;

        double thez = std::numeric_limits<double>::min();
        double cosOverSSq = 0.0, sinOverSSq = 0.0, twoCosSinOverSSqSq = 0.0, dSqOverSSqSq = 0.0;
        // Owned collaborators; lifecycle messages update these before the angle.
        std::shared_ptr<DirectionCosineIeJe> aA00IeJe, aA10IeJe;

    private:
        void calcGradient(FRowDsptr result, FRowDsptr dc, FRowDsptr ds);
        void calcHessian(FMatDsptr result, FRowDsptr dcU, FRowDsptr dsU,
            FRowDsptr dcV, FRowDsptr dsV, FMatDsptr ddc, FMatDsptr dds);
        FRowDsptr pthezpEI, pthezpEJ;
        FMatDsptr ppthezpEIpEI, ppthezpEIpEJ, ppthezpEJpEJ;
    };
}

