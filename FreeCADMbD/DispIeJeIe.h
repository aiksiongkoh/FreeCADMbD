/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicVectorIeJe.h"
#include "DispIeJeO.h"

namespace MbD {
    // Displacement expressed in I. I's endpoint and basis roles are differentiated
    // together, including off the unit-quaternion manifold. There is no independent K block.
    // System updates the shared world displacement before scheduling this projection.
    class DispIeJeIe : public KinematicVectorIeJe
    {
    public:
        DispIeJeIe() {}
        DispIeJeIe(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicVectorIeJe(frmi, frmj) {}
        static std::shared_ptr<DispIeJeIe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void initialize() override;
        void initializeGlobally() override;
        void useUniqueDispIeJeO() override;
        void simUpdateAll() override;
        void calcVector() override;
        FColDsptr getVector() override;
        // Reference-frame metadata; derivatives expose only the combined I and J blocks.
        EndFrmsptr geteFrmK() override { return eFrmI; }
        bool hasSameEndFrms(const std::shared_ptr<KinematicVectorIeJe> other) const override;
        FMatDsptr getpVectorpXI() override;
        FMatDsptr getpVectorpEI() override;
        FMatDsptr getpVectorpXJ() override;
        FMatDsptr getpVectorpEJ() override;
        FMatFColDsptr getppVectorpXIpXI() override;
        FMatFColDsptr getppVectorpXIpEI() override;
        FMatFColDsptr getppVectorpEIpEI() override;
        FMatFColDsptr getppVectorpXIpXJ() override;
        FMatFColDsptr getppVectorpXIpEJ() override;
        FMatFColDsptr getppVectorpEIpXJ() override;
        FMatFColDsptr getppVectorpEIpEJ() override;
        FMatFColDsptr getppVectorpXJpXJ() override;
        FMatFColDsptr getppVectorpXJpEJ() override;
        FMatFColDsptr getppVectorpEJpEJ() override;
        FMatDsptr getpVectorpEK() override;
        FMatDsptr getppVectorpEKpt() override;
        FMatFColDsptr getppVectorpXIpEK() override;
        FMatFColDsptr getppVectorpEIpEK() override;
        FMatFColDsptr getppVectorpXJpEK() override;
        FMatFColDsptr getppVectorpEJpEK() override;
        FMatFColDsptr getppVectorpEKpEK() override;
        FColDsptr getpVectorpt() override;
        FColDsptr getppVectorptpt() override;
        FMatDsptr getppVectorpXIpt() override;
        FMatDsptr getppVectorpEIpt() override;
        FMatDsptr getppVectorpXJpt() override;
        FMatDsptr getppVectorpEJpt() override;
        FMatDsptr getppCompipEIpEI(size_t axis) override;
        FMatDsptr getppCompipEJpEJ(size_t axis) override;

        std::shared_ptr<DispIeJeO> dispIeJeO;
        FColDsptr rIeJeIe;

    protected:
        void initializeWorldDisplacement();
        FMatFColDsptr projectHessian(FMatFColDsptr world) const;
        FMatDsptr componentHessian(FMatFColDsptr hessian, size_t axis) const;
        void calcPrescribedTimeDerivatives();
        FMatDsptr mixedTimeJacobian(FMatDsptr world, FMatDsptr worldTime) const;
        FMatDsptr aAOIe;
        FColDsptr rIeJeO;
        FColDsptr prIeJeIept, pprIeJeIeptpt;
        FMatDsptr prIeJeIepXI, pprIeJeIepXIpt;
        FMatDsptr prIeJeIepEI, pprIeJeIepEIpt;
        FMatDsptr prIeJeIepXJ, pprIeJeIepXJpt;
        FMatDsptr prIeJeIepEJ, pprIeJeIepEJpt;
        FMatFColDsptr pprIeJeIepXIpXI;
        FMatFColDsptr pprIeJeIepXIpEI;
        FMatFColDsptr pprIeJeIepEIpEI;
        FMatFColDsptr pprIeJeIepXIpXJ;
        FMatFColDsptr pprIeJeIepXIpEJ;
        FMatFColDsptr pprIeJeIepEIpXJ;
        FMatFColDsptr pprIeJeIepEIpEJ;
        FMatFColDsptr pprIeJeIepXJpXJ;
        FMatFColDsptr pprIeJeIepXJpEJ;
        FMatFColDsptr pprIeJeIepEJpEJ;
    };
}
