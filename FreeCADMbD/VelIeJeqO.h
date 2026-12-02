#pragma once

#include "VelIeJeO.h"

namespace MbD {
    // J has body coordinates. Material velocity and its derivatives are
    // implemented by VelIeJeO for the endpoint coordinate capabilities.
    class VelIeJeqO : public VelIeJeO {
    public:
        VelIeJeqO(EndFrmsptr i, EndFrmsptr j) : VelIeJeO(i,j) {}
        static std::shared_ptr<VelIeJeqO> With(EndFrmsptr i, EndFrmsptr j);
    };
}
