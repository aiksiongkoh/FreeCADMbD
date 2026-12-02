#pragma once

#include "OmeIeJeO.h"

namespace MbD {
    // I has body coordinates. Material spin and its derivatives are
    // implemented by OmeIeJeO for the endpoint coordinate capabilities.
    class OmeIeqJeO : public OmeIeJeO {
    public:
        OmeIeqJeO(EndFrmsptr i, EndFrmsptr j) : OmeIeJeO(i,j) {}
        static std::shared_ptr<OmeIeqJeO> With(EndFrmsptr i, EndFrmsptr j);
    };
}
