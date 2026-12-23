#include "ASMTSymbolicFunctionIJKi.h"
#include "SimulationStoppingError.h"
#include "EndFrame.h"

using namespace MbD;

std::shared_ptr<ASMTSymbolicFunctionIJKi> ASMTSymbolicFunctionIJKi::With()
{
    auto inst = std::make_shared<ASMTSymbolicFunctionIJKi>();
    inst->initialize();
    return inst;
}

void ASMTSymbolicFunctionIJKi::createMbD()
{
    if (!owner || !geoIJ || !geoIJ->markerI || !geoIJ->markerJ)
        throw SimulationStoppingError("ASMT component binding requires an owner and both markers.");
    auto eFrmI = std::dynamic_pointer_cast<EndFrame>(geoIJ->markerI->mbdObject);
    auto eFrmJ = std::dynamic_pointer_cast<EndFrame>(geoIJ->markerJ->mbdObject);
    if (!eFrmI || !eFrmJ) throw SimulationStoppingError("ASMT component binding requires bound endpoint frames.");
    if ((markerKSign != "I" && markerKSign != "J") || axisK >= 3)
        throw SimulationStoppingError("ASMT component binding requires frame I or J and an axis from 0 to 2.");

    auto eFrmK = markerKSign == "J" ? eFrmJ : eFrmI;
    auto kineIJ = kinematicWith(eFrmI, eFrmJ, eFrmK, axisK);
    if (!kineIJ) throw SimulationStoppingError("ASMT component factory did not provide a kinematic quantity.");
    bindQuantity(kineIJ);
}

std::shared_ptr<KinematicScalarIeJe> ASMTSymbolicFunctionIJKi::kinematicWith(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk, size_t axisk)
{
    throw SimulationStoppingError("To be implemented.");
}
