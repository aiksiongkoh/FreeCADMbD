#include "VelIeJeqO.h"

using namespace MbD;

std::shared_ptr<VelIeJeqO> VelIeJeqO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<VelIeJeqO>(i,j);
    result->initialize();
    return result;
}
