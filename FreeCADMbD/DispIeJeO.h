/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "KinematicVectorIeJe.h"

namespace MbD {
    // System schedules registered displacements after assembly/part frames and
    // before local displacements and their consumers. Calculation messages
    // require current endpoint caches; getters read the last scheduled result.
    // Consumers register/share this object and read it within that lifecycle.
    class DispIeJeO : public KinematicVectorIeJe
    {
        //rIeJeO = rOJeO - rOIeO
        //rIeJeO = (rOJpO(qXJ) + aAOJp(qEJ) * rJpJeJp) - (rOIpO(qXI) + aAOIp(qEI) * rIpIeIp)
        //rIeJeO = (rOJpO(qXJ) + aAOJp(qEJ) * (rJpJmJp + aAJpJm * rJmJeJm(t))) 
        //         - (rOIpO(qXI) + aAOIp(qEI) * (rIpImIp + aAIpIm * rImIeIm(t)))
    public:
        DispIeJeO() {}
        DispIeJeO(EndFrmsptr frmi, EndFrmsptr frmj) : KinematicVectorIeJe(frmi, frmj) {}
        static std::shared_ptr<DispIeJeO> With(EndFrmsptr frmi, EndFrmsptr frmj);

        void simUpdateAll() override;
        void calcVector() override;
        FColDsptr getVector() override;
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
        // A world displacement has no K coordinate block.
        FMatDsptr getpVectorpEK() override;
        FMatFColDsptr getppVectorpXIpEK() override;
        FMatFColDsptr getppVectorpEIpEK() override;
        FMatFColDsptr getppVectorpXJpEK() override;
        FMatFColDsptr getppVectorpEJpEK() override;
        FMatFColDsptr getppVectorpEKpEK() override;
        FMatDsptr getppVectorpEKpt() override;
        FMatDsptr getppCompipEIpEI(size_t axis) override;
        FMatDsptr getppCompipEJpEJ(size_t axis) override;
        FColDsptr getpVectorpt() override;
        FMatDsptr getppVectorpXIpt() override;
        FMatDsptr getppVectorpEIpt() override;
        FMatDsptr getppVectorpXJpt() override;
        FMatDsptr getppVectorpEJpt() override;
        FColDsptr getppVectorptpt() override;
        bool hasSameEndFrms(const std::shared_ptr<KinematicVectorIeJe> other) const override;

        FColDsptr rIeJeO;
    };
}

