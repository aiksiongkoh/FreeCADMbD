#pragma once

#include "KinematicVectorRateIeJe.h"
#include "VelIeJeO.h"

namespace MbD {
    // Relative material-point velocity expressed in K: A_OK^T (v_OJ-v_OI).
    // K defaults to I. Uses the frame's aAOe, including for contact frames.
    // This is a projection; it does not add a rotating-frame transport term.
    // Update all endpoint caches before updating this object.
    // First coordinate/rate derivatives treat I/J/K as independent roles. Body-based
    // getters sum roles sharing that body; sum parameter roles when frames alias.
    // Higher partial derivatives retain the inherited unsupported behavior.
    class VelIeJeKe : public KinematicVectorRateIeJe {
    public:
        VelIeJeKe(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k = nullptr);
        static std::shared_ptr<VelIeJeKe> With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k = nullptr);
        EndFrmsptr geteFrmK() override { return eFrmK_; }
        void simUpdateAll() override;
        void calcVector() override;
        FColDsptr getVector() override;
        void calcpVectorpXI() override;
        void calcpVectorpEI() override;
        void calcpVectorpXJ() override;
        void calcpVectorpEJ() override;
        void calcpVectorpEK() override;
        FMatDsptr getpVectorpXI() override;
        FMatDsptr getpVectorpEI() override;
        FMatDsptr getpVectorpXJ() override;
        FMatDsptr getpVectorpEJ() override;
        FMatDsptr getpVectorpEK() override;
        FMatDsptr getpVectorpXdotI() override;
        FMatDsptr getpVectorpXdotJ() override;
        FMatDsptr getpVectorpEdotI() override;
        FMatDsptr getpVectorpEdotJ() override;
        FMatDsptr getpVectorpEdotK() override;
        FMatDsptr getpVectorpE(SpatialContainerFrame* body) override;
        FMatDsptr getpVectorpEdot(SpatialContainerFrame* body) override;
        FMatDsptr getpVectorpSI();
        FMatDsptr getpVectorpSJ();
        FMatDsptr getpVectorpSK();
        FMatDsptr getpVectorpSdotI();
        FMatDsptr getpVectorpSdotJ();
        FMatDsptr getpVectorpSdotK();
    private:
        FMatDsptr project(FMatDsptr matrix) const;
        EndFrmsptr eFrmK_;
        std::shared_ptr<VelIeJeO> worldVelocity_;
        FColDsptr velocity_;
        FMatDsptr pEK_;
    };
}
