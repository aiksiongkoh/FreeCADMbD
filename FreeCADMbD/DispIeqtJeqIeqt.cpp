/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIeqtJeqIeqt.h"
#include "EndFrameq.h"
#include "SimulationStoppingError.h"
#include <typeinfo>

using namespace MbD;

std::shared_ptr<DispIeqtJeqIeqt> DispIeqtJeqIeqt::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = DispIeJeIe::With(frmi, frmj);
    if (typeid(*inst) != typeid(DispIeqtJeqIeqt))
        throw SimulationStoppingError("DispIeqtJeqIeqt received incompatible end frames.");
    return std::static_pointer_cast<DispIeqtJeqIeqt>(inst);
}

void DispIeqtJeqIeqt::simUpdateAll()
{
    DispIeqJeqIeq::simUpdateAll();
    calcPrescribedTimeDerivatives();
}
