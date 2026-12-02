#pragma once

#include "KinematicVectorRateIeJe.h"
#include "TotalVectorRateDifferential.h"

namespace MbD {
    // d(r_OJ-r_OI)/dt, in length/time; includes contact-location motion.
    // Includes prescribed time dependence and contact-parameter rates.
    // Update endpoint caches first; frames must be attached to the same System.
    // First coordinate/rate derivatives treat I/J/K as independent roles.
    // Body getters sum aliased body roles; sum S blocks when endpoint frames alias.
    // Higher partial derivatives retain inherited unsupported-operation behavior.
    class VelTotalIeJeO : public KinematicVectorRateIeJe {
    public:
        VelTotalIeJeO(EndFrmsptr i, EndFrmsptr j );
        static std::shared_ptr<VelTotalIeJeO> With(EndFrmsptr i, EndFrmsptr j );

        void simUpdateAll() override { calcVector(); }
        void calcVector() override;
        FColDsptr getVector() override { return differential_.value(); }
        void calcpVectorpXI() override { calcVector(); }
        void calcpVectorpEI() override { calcVector(); }
        void calcpVectorpXJ() override { calcVector(); }
        void calcpVectorpEJ() override { calcVector(); }

        FMatDsptr getpVectorpXI() override { return differential_.block(0,0); }
        FMatDsptr getpVectorpEI() override { return differential_.block(0,1); }
        FMatDsptr getpVectorpXJ() override { return differential_.block(1,0); }
        FMatDsptr getpVectorpEJ() override { return differential_.block(1,1); }
        FMatDsptr getpVectorpEK() override { return differential_.block(2,1); }
        FMatDsptr getpVectorpXdotI() override { return differential_.block(0,0,true); }
        FMatDsptr getpVectorpEdotI() override { return differential_.block(0,1,true); }
        FMatDsptr getpVectorpXdotJ() override { return differential_.block(1,0,true); }
        FMatDsptr getpVectorpEdotJ() override { return differential_.block(1,1,true); }
        FMatDsptr getpVectorpEdotK() override { return differential_.block(2,1,true); }
        FMatDsptr getpVectorpX(SpatialContainerFrame* body) override { return differential_.bodyBlock(body,0); }
        FMatDsptr getpVectorpE(SpatialContainerFrame* body) override { return differential_.bodyBlock(body,1); }
        FMatDsptr getpVectorpXdot(SpatialContainerFrame* body) override { return differential_.bodyBlock(body,0,true); }
        FMatDsptr getpVectorpEdot(SpatialContainerFrame* body) override { return differential_.bodyBlock(body,1,true); }
        FMatDsptr getpVectorpSI() { return differential_.block(0,2); }
        FMatDsptr getpVectorpSJ() { return differential_.block(1,2); }
        FMatDsptr getpVectorpSK() { return differential_.block(2,2); }
        FMatDsptr getpVectorpSdotI() { return differential_.block(0,2,true); }
        FMatDsptr getpVectorpSdotJ() { return differential_.block(1,2,true); }
        FMatDsptr getpVectorpSdotK() { return differential_.block(2,2,true); }
        FMatFColDsptr getppVectorpXIpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpEIpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpXJpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpEJpEK() override { return nullptr; }
        FMatFColDsptr getppVectorpEKpEK() override { return nullptr; }
        FMatDsptr getppVectorpEKpt() override { return nullptr; }
    private:
        TotalVectorRateDifferential differential_;
    };
}