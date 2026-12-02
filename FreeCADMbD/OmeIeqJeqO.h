#pragma once

#include "OmeIeqJeO.h"

namespace MbD {
    // Both I and J have body coordinates. Material spin and its derivatives are
    // implemented by OmeIeJeO for the endpoint coordinate capabilities.
    class OmeIeqJeqO : public OmeIeqJeO {
    public:
        OmeIeqJeqO(EndFrmsptr i, EndFrmsptr j) : OmeIeqJeO(i,j) {}
        static std::shared_ptr<OmeIeqJeqO> With(EndFrmsptr i, EndFrmsptr j);
    };
}
