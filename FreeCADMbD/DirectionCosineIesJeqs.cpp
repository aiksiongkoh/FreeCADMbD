#include "DirectionCosineIesJeqs.h"

using namespace MbD;

std::shared_ptr<DirectionCosineIesJeqs> DirectionCosineIesJeqs::With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
{
    auto result = std::make_shared<DirectionCosineIesJeqs>(i,j,axisI,axisJ);
    result->initialize();
    return result;
}

void DirectionCosineIesJeqs::initialize()
{
    if (axisI > 2 || axisJ > 2)
        throw SimulationStoppingError("Direction-cosine axes must be 0, 1, or 2.");
    derivatives_.frames(eFrmI,eFrmJ,false,true);
    DirectionCosineIeJeq::initialize();
}

void DirectionCosineIesJeqs::simUpdateAll()
{
    DirectionCosineIeJe::simUpdateAll();
    // Contact axes are unit directions, including during off-manifold Newton trials.
    aAijIeJe /= aAjOIe->length()*aAjOJe->length();
    derivatives_.update(axisI,axisJ);
    if (!derivatives_.numbered()) return;
    aAijIeJe = component().value;
    pAijIeJepEJ = pvaluepEJ();
    ppAijIeJepEJpEJ = ppvaluepEJpEJ();
}
