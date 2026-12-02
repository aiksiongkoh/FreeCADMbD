/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once
#include "KinematicScalarRateIeJe.h"
#include "OmeIeJeKe.h"

namespace MbD {
    // One component of relative material angular velocity expressed in K.
    // Owns its vector and updates it after the endpoint frame caches are current.
    // Role derivatives remain independent; body getters include all shared roles.
    class OmeCompiIeJeKe : public KinematicScalarRateIeJe
    {
    public:
        OmeCompiIeJeKe() {}
        OmeCompiIeJeKe(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk) : KinematicScalarRateIeJe(frmi, frmj), eFrmK(frmk ? frmk : frmi), axisK(axisk) {}
        static std::shared_ptr<OmeCompiIeJeKe> With();
        static std::shared_ptr<OmeCompiIeJeKe> With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk);

        void initialize() override;
        EndFrmsptr geteFrmK() override { return eFrmK; }
        double value() override;
        void simUpdateAll() override;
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

        std::shared_ptr<OmeIeJeKe> omeIeJeKe;
        EndFrmsptr eFrmK;
        size_t axisK = SIZE_MAX;

    private:
        FRowDsptr componentRowFrom(FMatDsptr matrix) const;
    };
}
