/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicScalarRateIeJe.h"
#include "OmeIeJeO.h"

namespace MbD {
    // One component of relative material angular velocity expressed in O.
    // Owns the vector selected by OmeIeJeO's endpoint-coordinate factory.
    // Update after endpoint caches; body derivatives sum shared I/J roles.
    class OmeCompiIeJeO : public KinematicScalarRateIeJe
    {
    public:
        OmeCompiIeJeO() {}
        OmeCompiIeJeO(EndFrmsptr frmi, EndFrmsptr frmj, size_t axis) : KinematicScalarRateIeJe(frmi, frmj), axis(axis) {}
        static std::shared_ptr<OmeCompiIeJeO> With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axis);

        void initialize() override;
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
        FRowDsptr pvaluepEK() override;
        FRowDsptr pvaluepXdotI() override;
        FRowDsptr pvaluepXdotJ() override;
        FRowDsptr pvaluepEdotI() override;
        FRowDsptr pvaluepEdotJ() override;
        FRowDsptr pvaluepEdotK() override;

        std::shared_ptr<OmeIeJeO> omeIeJeO;
        size_t axis = SIZE_MAX;

    private:
        FRowDsptr componentRowFrom(FMatDsptr matrix) const;
    };
}
