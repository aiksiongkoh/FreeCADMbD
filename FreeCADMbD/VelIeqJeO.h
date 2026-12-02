#pragma once

#include "VelIeJeO.h"

namespace MbD {
    // I has body coordinates. Material velocity and its derivatives are
    // implemented by VelIeJeO for the endpoint coordinate capabilities.
    class VelIeqJeO : public VelIeJeO {
    public:
        VelIeqJeO(EndFrmsptr i, EndFrmsptr j) : VelIeJeO(i,j) {}
        static std::shared_ptr<VelIeqJeO> With(EndFrmsptr i, EndFrmsptr j);
    };
}
