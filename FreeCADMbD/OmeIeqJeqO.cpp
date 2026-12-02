#include "OmeIeqJeqO.h"

using namespace MbD;

std::shared_ptr<OmeIeqJeqO> OmeIeqJeqO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<OmeIeqJeqO>(i,j);
    result->initialize();
    return result;
}
