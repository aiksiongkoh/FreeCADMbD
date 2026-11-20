#include "DirectionCosineIeqsJes.h"

using namespace MbD;

std::shared_ptr<DirectionCosineIeqsJes> DirectionCosineIeqsJes::With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
{
    auto result = std::make_shared<DirectionCosineIeqsJes>(i,j,axisI,axisJ);
    result->initialize();
    return result;
}

void DirectionCosineIeqsJes::initialize()
{
    if (axisI > 2 || axisJ > 2)
        throw SimulationStoppingError("Direction-cosine axes must be 0, 1, or 2.");
    derivatives_.frames(eFrmI,eFrmJ,true,false);
    DirectionCosineIeqJe::initialize();
}

void DirectionCosineIeqsJes::simUpdateAll()
{
    DirectionCosineIeJe::simUpdateAll();
    // Contact axes are unit directions, including during off-manifold Newton trials.
    aAijIeJe /= aAjOIe->length()*aAjOJe->length();
    derivatives_.update(axisI,axisJ);
    if (!derivatives_.numbered()) return;
    aAijIeJe = component().value;
    pAijIeJepEI = pvaluepEI();
    ppAijIeJepEIpEI = ppvaluepEIpEI();
}
