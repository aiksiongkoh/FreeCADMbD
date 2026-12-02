#include "VelTotalIeJeO.h"

using namespace MbD;

VelTotalIeJeO::VelTotalIeJeO(EndFrmsptr i, EndFrmsptr j )
    : KinematicVectorRateIeJe(i,j), differential_(i,j ) {}

std::shared_ptr<VelTotalIeJeO> VelTotalIeJeO::With(EndFrmsptr i, EndFrmsptr j )
{
    auto result=std::make_shared<VelTotalIeJeO>(i,j );
    result->initialize();
    return result;
}

void VelTotalIeJeO::calcVector() { differential_.updateDisplacement(); }