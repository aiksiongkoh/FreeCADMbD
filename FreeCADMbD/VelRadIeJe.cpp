#include "VelRadIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "VelRadIeqJeq.h"
#include "VelRadIeqJe.h"
#include "VelRadIeJeq.h"
#include "VelRadIeqtJeq.h"
#include "SimulationStoppingError.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<VelRadIeJe> VelRadIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if ((frmi && frmi->has_s()) || (frmj && frmj->has_s()))
        throw SimulationStoppingError("This kinematic quantity does not support contact parameters. Use a parameterized displacement.");

    std::shared_ptr<VelRadIeJe> inst;
    if (std::dynamic_pointer_cast<EndFrameqt>(frmj) ||
        std::dynamic_pointer_cast<EndFramet>(frmj) ||
        std::dynamic_pointer_cast<EndFramet>(frmi)) {
        throwUnsupportedFrameCombination("VelRadIeJe::With");
    }
    if (std::dynamic_pointer_cast<EndFrameqt>(frmi)) {
        if (!std::dynamic_pointer_cast<EndFrameq>(frmj))
            throwUnsupportedFrameCombination("VelRadIeJe::With");
        inst = std::make_shared<VelRadIeqtJeq>(frmi, frmj);
    }
    else if (std::dynamic_pointer_cast<EndFrameq>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameq>(frmj))
            inst = std::make_shared<VelRadIeqJeq>(frmi, frmj);
        else inst = std::make_shared<VelRadIeqJe>(frmi, frmj);
    }
    else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        inst = std::make_shared<VelRadIeJeq>(frmi, frmj);
    else inst = std::make_shared<VelRadIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void MbD::VelRadIeJe::initialize()
{
    dispIeJeO = DispIeJeO::With(eFrmI, eFrmJ);
    dispIeJeO->owner = this;
}

void MbD::VelRadIeJe::useUniqueDispIeJeO()
{
    auto dispIeJeOs = root()->dispIeJeOs;
    auto it = std::find_if(dispIeJeOs->begin(), dispIeJeOs->end(), [&](auto disp) {return disp->hasSameEndFrms(dispIeJeO); });
    if (it == dispIeJeOs->end()) {
        dispIeJeOs->push_back(dispIeJeO);
    }
    else {
        dispIeJeO = *it;
    }
}

void MbD::VelRadIeJe::useUniqueDispIeJeKe()
{
}

void VelRadIeJe::simUpdateAll()
{
    rIeJeO = dispIeJeO->rIeJeO;
    rIeJe = rIeJeO->length();
    if (rIeJe == 0.0) return;
    uIeJeO = rIeJeO->times(1.0 / rIeJe);
    vIeJeO = eFrmJ->vOeO()->minusFullColumn(eFrmI->vOeO());
    vIeJe = vIeJeO->dot(uIeJeO);
}

double VelRadIeJe::value()
{
    return vIeJe;
}
