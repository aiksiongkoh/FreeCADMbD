#include "OmeIeJeqO.h"

using namespace MbD;

std::shared_ptr<OmeIeJeqO> OmeIeJeqO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<OmeIeJeqO>(i,j);
    result->initialize();
    return result;
}
