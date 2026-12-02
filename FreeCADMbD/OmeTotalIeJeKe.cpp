#include "OmeTotalIeJeKe.h"

using namespace MbD;

OmeTotalIeJeKe::OmeTotalIeJeKe(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
    : KinematicVectorRateIeJe(i,j), differential_(i,j, k ? k : i) {}

std::shared_ptr<OmeTotalIeJeKe> OmeTotalIeJeKe::With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
{
    auto result=std::make_shared<OmeTotalIeJeKe>(i,j,k);
    result->initialize();
    return result;
}

void OmeTotalIeJeKe::calcVector() { differential_.updateOrientation(); }