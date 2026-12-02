#include "VelIeqJeO.h"

using namespace MbD;

std::shared_ptr<VelIeqJeO> VelIeqJeO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<VelIeqJeO>(i,j);
    result->initialize();
    return result;
}
