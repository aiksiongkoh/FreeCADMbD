#include "OmeTotalIeJeO.h"

using namespace MbD;

OmeTotalIeJeO::OmeTotalIeJeO(EndFrmsptr i, EndFrmsptr j )
    : KinematicVectorRateIeJe(i,j), differential_(i,j ) {}

std::shared_ptr<OmeTotalIeJeO> OmeTotalIeJeO::With(EndFrmsptr i, EndFrmsptr j )
{
    auto result=std::make_shared<OmeTotalIeJeO>(i,j );
    result->initialize();
    return result;
}

void OmeTotalIeJeO::calcVector() { differential_.updateOrientation(); }