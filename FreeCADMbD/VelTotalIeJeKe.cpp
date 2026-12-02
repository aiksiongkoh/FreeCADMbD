#include "VelTotalIeJeKe.h"

using namespace MbD;

VelTotalIeJeKe::VelTotalIeJeKe(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
    : KinematicVectorRateIeJe(i,j), differential_(i,j, k ? k : i) {}

std::shared_ptr<VelTotalIeJeKe> VelTotalIeJeKe::With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
{
    auto result=std::make_shared<VelTotalIeJeKe>(i,j,k);
    result->initialize();
    return result;
}

void VelTotalIeJeKe::calcVector() { differential_.updateDisplacement(); }