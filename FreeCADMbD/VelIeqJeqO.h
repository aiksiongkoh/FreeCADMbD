#pragma once

#include "VelIeqJeO.h"

namespace MbD {
    // Both I and J have body coordinates. Material velocity and its derivatives are
    // implemented by VelIeJeO for the endpoint coordinate capabilities.
    class VelIeqJeqO : public VelIeqJeO {
    public:
        VelIeqJeqO(EndFrmsptr i, EndFrmsptr j) : VelIeqJeO(i,j) {}
        static std::shared_ptr<VelIeqJeqO> With(EndFrmsptr i, EndFrmsptr j);
    };
}
