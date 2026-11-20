/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC                                      *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "DispIeqJeKe.h"
#include <typeinfo>
#include "EndFrameq.h"

using namespace MbD;

std::shared_ptr<DispIeqJeKe> DispIeqJeKe::With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk)
{
    auto inst = DispIeJeKe::With(frmi, frmj, frmk);
    if (typeid(*inst) != typeid(DispIeqJeKe))
        throw SimulationStoppingError("DispIeqJeKe received an incompatible end-frame combination.");
    return std::static_pointer_cast<DispIeqJeKe>(inst);
}

void DispIeqJeKe::simUpdateAll()
{
    DispIeJeKe::simUpdateAll();
    calcpVectorpXI();
    calcpVectorpEI();
    calcppVectorpEIpEI();
}

void DispIeqJeKe::calcpVectorpXI()
{
    //prIeJeKepXI = aAOKeT * prIeJeOpXI
    auto prIeJeOpXI = dispIeJeO->getpVectorpXI();
    prIeJeKepXI = eFrmK->aAOe->transposeTimesFullMatrix(prIeJeOpXI);
}

void DispIeqJeKe::calcpVectorpEI()
{
    //prIeJeKepEI = aAOKeT * prIeJeOpEI
    auto prIeJeOpEI = dispIeJeO->getpVectorpEI();
    prIeJeKepEI = eFrmK->aAOe->transposeTimesFullMatrix(prIeJeOpEI);
}

void DispIeqJeKe::calcppVectorpEIpEI()
{
    //pprIeJeKepEIpEI = aAOKeT * pprIeJeOpEIpEI
    auto pprIeJeOpEIpEI = dispIeJeO->getppVectorpEIpEI();
    pprIeJeKepEIpEI = FullMatrix<FColDsptr>::With(4, 4);
    for (size_t i = 0; i < 4; i++) {
        for (size_t j = 0; j < 4; j++) {
            pprIeJeKepEIpEI->atijput(i, j, aAOKe->transposeTimesFullColumn(pprIeJeOpEIpEI->at(i)->at(j)));
        }
    }
}

FMatDsptr DispIeqJeKe::getpVectorpXI()
{
    return prIeJeKepXI;
}

FMatDsptr DispIeqJeKe::getpVectorpEI()
{
    return prIeJeKepEI;
}

FMatFColDsptr DispIeqJeKe::getppVectorpEIpEI()
{
    return pprIeJeKepEIpEI;
}

FMatDsptr DispIeqJeKe::getppCompipEIpEI(size_t axis)
{
    auto answer = FullMatrix<double>::With(4, 4);
    for (size_t i = 0; i < 4; i++) {
        auto answeri = answer->at(i);
        auto pprIeJeKepEipE = pprIeJeKepEIpEI->at(i);
        for (size_t j = 0; j < 4; j++) {
            answeri->at(j) = pprIeJeKepEipE->at(j)->at(axis);
        }
    }
    return answer;
}
