#pragma once

#include "OmeIeJeO.h"

namespace MbD {
    // J has body coordinates. Material spin and its derivatives are
    // implemented by OmeIeJeO for the endpoint coordinate capabilities.
    class OmeIeJeqO : public OmeIeJeO {
    public:
        OmeIeJeqO(EndFrmsptr i, EndFrmsptr j) : OmeIeJeO(i,j) {}
        static std::shared_ptr<OmeIeJeqO> With(EndFrmsptr i, EndFrmsptr j);
    };
}
