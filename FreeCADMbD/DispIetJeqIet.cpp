/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIetJeqIet.h"
#include "EndFrameq.h"
#include "SimulationStoppingError.h"
#include <typeinfo>

using namespace MbD;

std::shared_ptr<DispIetJeqIet> DispIetJeqIet::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = DispIeJeIe::With(frmi, frmj);
    if (typeid(*inst) != typeid(DispIetJeqIet))
        throw SimulationStoppingError("DispIetJeqIet received incompatible end frames.");
    return std::static_pointer_cast<DispIetJeqIet>(inst);
}

void DispIetJeqIet::simUpdateAll()
{
    DispIeJeqIe::simUpdateAll();
    calcPrescribedTimeDerivatives();
}
