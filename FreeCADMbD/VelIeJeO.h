#pragma once

#include "KinematicVectorRateIeJe.h"

namespace MbD {
    // v_IJ^O = v_OJ^O - v_OI^O, in length/time. Endpoint velocities include
    // prescribed motion, but exclude the motion of contact parameters.
    // Frames must belong to the same system; update their derivative caches
    // before updating this object. Frame ownership follows the existing Item model.
    // First coordinate/rate derivatives are supported, at fixed time. Higher
    // partial derivatives retain the inherited unsupported-operation behavior.
    class VelIeJeO : public KinematicVectorRateIeJe {
    public:
        VelIeJeO(EndFrmsptr i, EndFrmsptr j);
        // Select the I/J coordinate specialization; calculation stays shared.
        static std::shared_ptr<VelIeJeO> With(EndFrmsptr i, EndFrmsptr j);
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
        // Parameter-position derivatives may be nonzero, although parameter
        // rates never contribute to the material-point velocity.
        FMatDsptr getpVectorpSI();
        FMatDsptr getpVectorpSJ();
        FMatDsptr getpVectorpSdotI();
        FMatDsptr getpVectorpSdotJ();
    private:
        FColDsptr velocity_;
        FMatDsptr pXI_, pEI_, pXJ_, pEJ_;
    };
}
