#include "ASMTOmegaIJ.h"
#include "SimulationStoppingError.h"
#include "KinematicMagnitudeRateIeJe.h"
#include "OmeIeJeO.h"

using namespace MbD;

std::shared_ptr<ASMTOmegaIJ> ASMTOmegaIJ::With()
{
    auto inst = std::make_shared<ASMTOmegaIJ>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> ASMTOmegaIJ::mbdClassNew()
{
    return std::shared_ptr<KinematicScalarIeJe>();
}

void ASMTOmegaIJ::createMbD()
{
    ASMTSymbolicFunctionIJ::createMbD();
}

std::shared_ptr<KinematicScalarIeJe> ASMTOmegaIJ::mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj)
{
    return KinematicMagnitudeRateIeJe::With(OmeIeJeO::With(frmi, frmj));
}
