#include "ASMTvIJ.h"
#include "SimulationStoppingError.h"
#include "KinematicMagnitudeRateIeJe.h"
#include "VelIeJeO.h"

using namespace MbD;

std::shared_ptr<ASMTvIJ> ASMTvIJ::With()
{
    auto inst = std::make_shared<ASMTvIJ>();
    inst->initialize();
    return inst;
}

std::shared_ptr<KinematicScalarIeJe> ASMTvIJ::mbdClassNew()
{
    return std::shared_ptr<KinematicScalarIeJe>();
}

void ASMTvIJ::createMbD()
{
    ASMTSymbolicFunctionIJ::createMbD();
}

std::shared_ptr<KinematicScalarIeJe> ASMTvIJ::mbdKineIeJeWith(EndFrmsptr frmi, EndFrmsptr frmj)
{
    return KinematicMagnitudeRateIeJe::With(VelIeJeO::With(frmi, frmj));
}
