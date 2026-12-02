/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicScalarIeJe.h"
#include "DispIeJeO.h"

namespace MbD {
    // Norm of a shared, System-scheduled world displacement.
    // Endpoint specialization belongs to the DispIeJeO hierarchy.
    class DistIeJe : public KinematicScalarIeJe
    {
    public:
        DistIeJe() {}
        DistIeJe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicScalarIeJe(frmi, frmj) {}
        static std::shared_ptr<DistIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void initialize() override;
        void initializeLocally() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void simUpdateAll() override;
        virtual void calcPrivate();
        double value() override;
        FRowDsptr pvaluepX(SpatialContainerFrame* partFrame) override;
        FRowDsptr pvaluepE(SpatialContainerFrame* partFrame) override;
        virtual FMatDsptr puIeJeOpX(SpatialContainerFrame* partFrame);
        virtual FMatDsptr puIeJeOpE(SpatialContainerFrame* partFrame);
        FRowDsptr pvaluepXI() override;
        FMatDsptr puIeJeOpXI() override;
        FRowDsptr pvaluepEI() override;
        FMatDsptr puIeJeOpEI() override;
        FRowDsptr pvaluepXJ() override;
        FMatDsptr puIeJeOpXJ() override;
        FRowDsptr pvaluepEJ() override;
        FMatDsptr puIeJeOpEJ() override;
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
        FRowDsptr ppvaluepXIpt() override;
        FRowDsptr ppvaluepEIpt() override;
        FRowDsptr ppvaluepXJpt() override;
        FRowDsptr ppvaluepEJpt() override;

        // Registered displacements are owned and updated by System.
        std::shared_ptr<DispIeJeO> dispIeJeO;
        double rIeJe = 0.0;
        FColDsptr rIeJeO, uIeJeO, muIeJeO;

    private:
        void requireCurrentResult() const;
        FRowDsptr gradient(FMatDsptr jacobian) const;
        FMatDsptr directionDerivative(FMatDsptr jacobian) const;
        FMatDsptr hessian(FMatDsptr a, FMatDsptr b, FMatFColDsptr ab) const;
        FRowDsptr mixedTimeDerivative(FMatDsptr a, FMatDsptr at) const;
        FMatDsptr directionDerivativeForBody(SpatialContainerFrame* partFrame,
                                            FMatDsptr (DistIeJe::*first)(),
                                            FMatDsptr (DistIeJe::*second)());
        FRowDsptr derivativeForBody(SpatialContainerFrame* partFrame,
                                   FRowDsptr (DistIeJe::*first)(),
                                   FRowDsptr (DistIeJe::*second)());
        bool hasCurrentResult_ = false;
    };
}
