#include "VelIeqJeqO.h"

using namespace MbD;

std::shared_ptr<VelIeqJeqO> VelIeqJeqO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<VelIeqJeqO>(i,j);
    result->initialize();
    return result;
}
