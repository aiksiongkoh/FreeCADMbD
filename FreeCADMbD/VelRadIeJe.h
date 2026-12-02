/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicScalarRateIeJe.h"
#include "DispIeJeO.h"
#include "VelIeJeO.h"

namespace MbD {
    class VelRadIeJe : public KinematicScalarRateIeJe
    {
        // Radial material velocity: unit(displacement) dot relative velocity.
    public:
        VelRadIeJe() {}
        VelRadIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarRateIeJe(frmi, frmj) {}
        static std::shared_ptr<VelRadIeJe> With();
        static std::shared_ptr<VelRadIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);

        void initialize() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void simUpdateAll() override;
        double value() override;
        FRowDsptr pvaluepX(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepE(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepXdot(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepEdot(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepXI() override;
        FRowDsptr pvaluepEI() override;
        FRowDsptr pvaluepXJ() override;
        FRowDsptr pvaluepEJ() override;
        FRowDsptr pvaluepXdotI() override;
        FRowDsptr pvaluepXdotJ() override;
        FRowDsptr pvaluepEdotI() override;
        FRowDsptr pvaluepEdotJ() override;


        std::shared_ptr<VelIeJeO> velIeJeO;
        std::shared_ptr<DispIeJeO> dispIeJeO; 
        double rIeJe = 0.0, vIeJe = 0.0;
        FColDsptr rIeJeO;
        FColDsptr uIeJeO;
        FColDsptr vIeJeO;

    private:
        void requireCurrentResult() const;
        FRowDsptr coordinateDerivative(FMatDsptr displacement, FMatDsptr velocity) const;
        FRowDsptr rateDerivative(FMatDsptr velocity) const;
        FRowDsptr derivativeForBody(SpatialContainerFrame* partFrame,
                                   FRowDsptr (VelRadIeJe::*first)(),
                                   FRowDsptr (VelRadIeJe::*second)());
        FColDsptr directionGradient_;
        bool hasCurrentResult_ = false;
    };
}

