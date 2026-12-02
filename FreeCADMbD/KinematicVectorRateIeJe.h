#pragma once

#include "KinematicVectorIeJe.h"

namespace MbD {
    // A vector depending on coordinates and coordinate rates. Derivatives with
    // respect to a physical body sum the independent I/J role contributions.
    // Rate does not imply a total derivative of components in a moving frame.
    class KinematicVectorRateIeJe : public KinematicVectorIeJe {
    public:
        KinematicVectorRateIeJe(EndFrmsptr i, EndFrmsptr j) : KinematicVectorIeJe(i,j) {}
        bool isKineIJ() override;
        bool isKinedotIJ() override;

        virtual FMatDsptr getpVectorpX(SpatialContainerFrame* body);
        virtual FMatDsptr getpVectorpE(SpatialContainerFrame* body);
        virtual FMatDsptr getpVectorpXdot(SpatialContainerFrame* body);
        virtual FMatDsptr getpVectorpEdot(SpatialContainerFrame* body);
        virtual FMatDsptr getpVectorpXdotI() = 0;
        virtual FMatDsptr getpVectorpXdotJ() = 0;
        virtual FMatDsptr getpVectorpEdotI() = 0;
        virtual FMatDsptr getpVectorpEdotJ() = 0;
        virtual FMatDsptr getpVectorpEdotK() { return nullptr; }
    };
}
