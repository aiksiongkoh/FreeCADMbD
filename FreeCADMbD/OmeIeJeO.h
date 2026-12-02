#pragma once

#include "KinematicVectorRateIeJe.h"

namespace MbD {
    // omega_IJ^O = omega_OJ^O - omega_OI^O, in radians/time. Includes
    // prescribed rotation, but excludes rotation of the contact parameter basis.
    // Frames must be attached to the same system and updated before this object.
    // First coordinate/rate derivatives are supported at fixed time; higher
    // partial derivatives retain inherited unsupported-operation behavior.
    class OmeIeJeO : public KinematicVectorRateIeJe {
    public:
        OmeIeJeO(EndFrmsptr i, EndFrmsptr j);
        // Select the I/J coordinate specialization; calculation stays shared.
        static std::shared_ptr<OmeIeJeO> With(EndFrmsptr i, EndFrmsptr j);
        void simUpdateAll() override;
        void calcVector() override;
        FColDsptr getVector() override;
        void calcpVectorpXI() override;
        void calcpVectorpEI() override;
        void calcpVectorpXJ() override;
        void calcpVectorpEJ() override;
        FMatDsptr getpVectorpXI() override;
        FMatDsptr getpVectorpEI() override;
        FMatDsptr getpVectorpXJ() override;
        FMatDsptr getpVectorpEJ() override;
        FMatDsptr getpVectorpXdotI() override;
        FMatDsptr getpVectorpXdotJ() override;
        FMatDsptr getpVectorpEdotI() override;
        FMatDsptr getpVectorpEdotJ() override;
        FMatDsptr getpVectorpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpXIpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpEIpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpXJpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpEJpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpEKpEK() override { return nullptr; }
        FMatDsptr getppVectorpEKpt() override { return nullptr; }
        // Contact parameter positions and rates do not affect material spin.
        FMatDsptr getpVectorpSI();
        FMatDsptr getpVectorpSJ();
        FMatDsptr getpVectorpSdotI();
        FMatDsptr getpVectorpSdotJ();
    private:
        FColDsptr velocity_;
        FMatDsptr pXI_, pEI_, pXJ_, pEJ_;
    };
}
