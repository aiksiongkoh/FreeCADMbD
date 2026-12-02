#include "OmeIeqJeO.h"

using namespace MbD;

std::shared_ptr<OmeIeqJeO> OmeIeqJeO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<OmeIeqJeO>(i,j);
    result->initialize();
    return result;
}
