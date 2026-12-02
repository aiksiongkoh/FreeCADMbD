/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicScalarIeJe.h"
#include "DispIeJeIe.h"

namespace MbD {
    class DistxyIeJe : public KinematicScalarIeJe
    {
    public:
        DistxyIeJe() {}
        DistxyIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarIeJe(frmi, frmj) {}
        static std::shared_ptr<DistxyIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void initialize() override;
        void initializeLocally() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void simUpdateAll() override;
        double value() override;
        FRowDsptr pvaluepX(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepE(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepXI() override;
        FRowDsptr ppvaluepXIpt() override;
        FRowDsptr pvaluepEI() override;
        FRowDsptr ppvaluepEIpt() override;
        FRowDsptr pvaluepXJ() override;
        FRowDsptr ppvaluepXJpt() override;
        FRowDsptr pvaluepEJ() override;
        FRowDsptr ppvaluepEJpt() override;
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
        double pvaluept() override;
        double ppvalueptpt() override;
        std::shared_ptr<DispIeJeIe> dispIeJeIe;
        double distxy = 0.0;

    private:
        void requireCurrentResult() const;
        FRowDsptr gradient(FMatDsptr jacobian) const;
        FMatDsptr hessian(FMatDsptr a, FMatDsptr b, FMatFColDsptr ab) const;
        FRowDsptr mixedTimeDerivative(FMatDsptr a, FMatDsptr at) const;
        FRowDsptr derivativeForBody(SpatialContainerFrame* partFrame,
                                   FRowDsptr (DistxyIeJe::*first)(), FRowDsptr (DistxyIeJe::*second)());
        FColDsptr planarUnit_;
        bool hasCurrentResult_ = false;
    };
}
