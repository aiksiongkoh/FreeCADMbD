/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIeqJeIeq.h"
#include "EndFrameq.h"
#include "SimulationStoppingError.h"
#include <typeinfo>

using namespace MbD;

std::shared_ptr<DispIeqJeIeq> DispIeqJeIeq::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = DispIeJeIe::With(frmi, frmj);
    if (typeid(*inst) != typeid(DispIeqJeIeq))
        throw SimulationStoppingError("DispIeqJeIeq received incompatible end frames.");
    return std::static_pointer_cast<DispIeqJeIeq>(inst);
}

void DispIeqJeIeq::simUpdateAll()
{
    DispIeJeIe::simUpdateAll();
    calcpVectorpXI();
    calcpVectorpEI();
    calcppVectorpXIpEI();
    calcppVectorpEIpEI();
}

void DispIeqJeIeq::calcpVectorpXI()
{
    prIeJeIepXI = aAOIe->transposeTimesFullMatrix(dispIeJeO->getpVectorpXI());
}

void DispIeqJeIeq::calcpVectorpEI()
{
    prIeJeIepEI = aAOIe->transposeTimesFullMatrix(dispIeJeO->getpVectorpEI());
    prIeJeIepEI->equalSelfPlus(eFrmI->pAOeTpEtimesFullColumn(rIeJeO));
}

void DispIeqJeIeq::calcppVectorpXIpEI()
{
    pprIeJeIepXIpEI = eFrmI->pAOeTpEtimesFullMatrix(dispIeJeO->getpVectorpXI());
}

void DispIeqJeIeq::calcppVectorpEIpEI()
{
    // Direct product rule for A_I^T * r. No separate K derivative caches.
    auto frame = std::static_pointer_cast<EndFrameq>(eFrmI);
    auto first = frame->getpAOepE();
    auto worldFirst = dispIeJeO->getpVectorpEI();
    auto worldSecond = dispIeJeO->getppVectorpEIpEI();
    pprIeJeIepEIpEI = frame->ppAOeTpEpEtimesFullColumn(rIeJeO);
    for (size_t a = 0; a < 4; ++a) {
        for (size_t b = 0; b < 4; ++b) {
            auto element = pprIeJeIepEIpEI->at(a)->at(b);
            element->equalSelfPlus(first->at(a)->transposeTimesFullColumn(worldFirst->column(b)));
            element->equalSelfPlus(first->at(b)->transposeTimesFullColumn(worldFirst->column(a)));
            element->equalSelfPlus(aAOIe->transposeTimesFullColumn(worldSecond->at(a)->at(b)));
        }
    }
}
