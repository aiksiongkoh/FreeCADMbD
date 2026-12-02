/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "DispIeJeKe.h"
#include "EndFrame.h"
#include "EndFramet.h"
#include "EndFrameqt.h"
#include "DispIeqJeKeq.h"
#include "DispIeqJeqKe.h"
#include "DispIeqJeqKeq.h"
#include "DispIeqtJeqKeqt.h"
#include "DispIeJeqKe.h"
#include "DispIetJeqKet.h"
#include "DispIeqsJeqsKeqs.h"
#include "DispIesJeqsKes.h"
#include "SimulationStoppingError.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<DispIeJeKe> DispIeJeKe::With(EndFrmsptr frmi, EndFrmsptr frmj, EndFrmsptr frmk)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Displacement requires two end frames.");
    if (!frmk) frmk = frmi;
    if ((frmi && frmi->has_s()) || (frmj && frmj->has_s()) || (frmk && frmk->has_s())) {
        auto reference = frmk ? frmk : frmi;
        if (frmi && frmj && reference && !frmi->has_qX() && frmj->has_qX() && !reference->has_qX())
            return DispIesJeqsKes::With(frmi,frmj,reference);
        return DispIeqsJeqsKeqs::With(frmi,frmj,frmk);
    }
    const auto factoryName = "DispIeJeKe::With";
    std::shared_ptr<DispIeJeKe> inst;
    if (std::dynamic_pointer_cast<EndFrameqt>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            if (!std::dynamic_pointer_cast<EndFrameqt>(frmk))
                throwUnsupportedFrameCombination(factoryName);
            inst = std::make_shared<DispIeqtJeqKeqt>(frmi, frmj, frmk);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    else if (std::dynamic_pointer_cast<EndFrameq>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            if (std::dynamic_pointer_cast<EndFrameqt>(frmk) || std::dynamic_pointer_cast<EndFramet>(frmk))
                throwUnsupportedFrameCombination(factoryName);
            if (frmk->has_qX()) inst = std::make_shared<DispIeqJeqKeq>(frmi, frmj, frmk);
            else inst = std::make_shared<DispIeqJeqKe>(frmi, frmj, frmk);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            if (std::dynamic_pointer_cast<EndFrameqt>(frmk) || std::dynamic_pointer_cast<EndFramet>(frmk))
                throwUnsupportedFrameCombination(factoryName);
            if (frmk->has_qX()) inst = std::make_shared<DispIeqJeKeq>(frmi, frmj, frmk);
            else inst = std::make_shared<DispIeqJeKe>(frmi, frmj, frmk);
        }
    }
    else if (std::dynamic_pointer_cast<EndFramet>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            if (!std::dynamic_pointer_cast<EndFramet>(frmk))
                throwUnsupportedFrameCombination(factoryName);
            inst = std::make_shared<DispIetJeqKet>(frmi, frmj, frmk);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    else if (std::dynamic_pointer_cast<EndFrame>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            if (frmk->has_qX() || std::dynamic_pointer_cast<EndFramet>(frmk))
                throwUnsupportedFrameCombination(factoryName);
            inst = std::make_shared<DispIeJeqKe>(frmi, frmj, frmk);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    if (!inst) throwUnsupportedFrameCombination(factoryName);
    inst->initialize();
    return inst;
}

void DispIeJeKe::initialize()
{
    Kinematic::initialize();
    if (!eFrmI || !eFrmJ || !eFrmK)
        throw SimulationStoppingError("Displacement requires end frames I, J, and K.");
    dispIeJeO = DispIeJeO::With(geteFrmI(), geteFrmJ());
    dispIeJeO->owner = this;
}

void DispIeJeKe::initializeGlobally()
{
    // System initializes the registered world displacement in the preceding phase.
}

void DispIeJeKe::simUpdateAll()
{
    calcVector();
}

void DispIeJeKe::calcVector()
{
    //rIeJeO = rOJeO - rOIeO
    //rIeJeKe = aAKeO * rIeJeO
    //prIeJeKepXI = aAOKeT * prIeJeOpXI
    //prIeJeKepEI = aAOKeT * prIeJeOpEI
    //prIeJeKepXJ = aAOKeT * prIeJeOpXJ
    //prIeJeKepEJ = aAOKeT * prIeJeOpEJ
    //prIeJeKepEK = pAOKeTpEK * rIeJeO
    //pprIeJeKepXIpEK = pAOKeTpEK * prIeJeOpXI
    //pprIeJeKepEIpEI = aAOKeT * pprIeJeOpEIpEI
    //pprIeJeKepEIpEK = pAOKeTpEK * prIeJeOpEI
    //pprIeJeKepXJpEK = pAOKeTpEK * prIeJeOpXJ
    //pprIeJeKepEJpEK = pAOKeTpEK * prIeJeOpEJ
    //pprIeJeKepEKpEK = ppAOKeTpEKpEK * rIeJeO

    aAOKe = eFrmK->aAOe;
    rIeJeO = dispIeJeO->rIeJeO;
    rIeJeKe = aAOKe->transposeTimesFullColumn(rIeJeO);
}

FColDsptr DispIeJeKe::getVector()
{
    return rIeJeKe;
}

FMatDsptr DispIeJeKe::getpVectorpXI()
{
    return FMatDsptr();
}

FMatDsptr DispIeJeKe::getpVectorpEI()
{
    return FMatDsptr();
}

FMatDsptr DispIeJeKe::getpVectorpXJ()
{
    return FMatDsptr();
}

FMatDsptr DispIeJeKe::getpVectorpEJ()
{
    return FMatDsptr();
}

FMatDsptr DispIeJeKe::getppCompipEIpEI(size_t axis)
{
    return FMatDsptr();
}

FMatDsptr DispIeJeKe::getppCompipEJpEJ(size_t axis)
{
    return FMatDsptr();
}

FColDsptr DispIeJeKe::getpVectorpt()
{
    return FullColumn<double>::With(3, 0.0);
}

FColDsptr DispIeJeKe::getppVectorptpt()
{
    return FullColumn<double>::With(3, 0.0);
}

bool DispIeJeKe::hasSameEndFrms(const std::shared_ptr<KinematicVectorIeJe> other) const
{
    auto disp = std::dynamic_pointer_cast<DispIeJeKe>(other);
    if (disp) {
        return eFrmI == disp->eFrmI && eFrmJ == disp->eFrmJ && eFrmK == disp->eFrmK;
    }
    return false;
}

void DispIeJeKe::useUniqueDispIeJeO()
{
    auto system = root();
    auto dispIeJeOs = system->dispIeJeOs;
    auto it = std::find_if(dispIeJeOs->begin(), dispIeJeOs->end(), [&](auto disp) {return disp->hasSameEndFrms(dispIeJeO); });
    if (it == dispIeJeOs->end()) {
        dispIeJeOs->push_back(dispIeJeO);
    }
    else {
        dispIeJeO = *it;
    }
    // Registered displacements outlive the client that first created them.
    dispIeJeO->owner = system;
}

FMatFColDsptr DispIeJeKe::getppVectorpXIpXI()
{
    return dispIeJeO->getppVectorpXIpXI();
}

FMatFColDsptr DispIeJeKe::getppVectorpXIpEI()
{
    return dispIeJeO->getppVectorpXIpEI();
}

FMatFColDsptr DispIeJeKe::getppVectorpEIpEI()
{
    return dispIeJeO->getppVectorpEIpEI();
}

FMatFColDsptr DispIeJeKe::getppVectorpXIpXJ()
{
    return dispIeJeO->getppVectorpXIpXJ();
}

FMatFColDsptr DispIeJeKe::getppVectorpXIpEJ()
{
    return dispIeJeO->getppVectorpXIpEJ();
}

FMatFColDsptr DispIeJeKe::getppVectorpEIpXJ()
{
    return dispIeJeO->getppVectorpEIpXJ();
}

FMatFColDsptr DispIeJeKe::getppVectorpEIpEJ()
{
    return dispIeJeO->getppVectorpEIpEJ();
}

FMatFColDsptr DispIeJeKe::getppVectorpXJpXJ()
{
    return dispIeJeO->getppVectorpXJpXJ();
}

FMatFColDsptr DispIeJeKe::getppVectorpXJpEJ()
{
    return dispIeJeO->getppVectorpXJpEJ();
}

FMatFColDsptr DispIeJeKe::getppVectorpEJpEJ()
{
    return dispIeJeO->getppVectorpEJpEJ();
}

FMatDsptr DispIeJeKe::getpVectorpEK()
{
    return nullptr; // Fixed K; moving-K subclasses supply this derivative.
}

FMatFColDsptr DispIeJeKe::getppVectorpXIpEK()
{
    return nullptr; // Fixed K.
}

FMatFColDsptr DispIeJeKe::getppVectorpEIpEK()
{
    return nullptr; // Fixed K.
}

FMatFColDsptr DispIeJeKe::getppVectorpXJpEK()
{
    return nullptr; // Fixed K.
}

FMatFColDsptr DispIeJeKe::getppVectorpEJpEK()
{
    return nullptr; // Fixed K.
}

FMatFColDsptr DispIeJeKe::getppVectorpEKpEK()
{
    return nullptr; // Fixed K.
}

FMatDsptr DispIeJeKe::getppVectorpXIpt()
{
    return eFrmI->has_qX() ? FullMatrix<double>::With(3, 3) : nullptr;
}

FMatDsptr DispIeJeKe::getppVectorpEIpt()
{
    return eFrmI->has_qX() ? FullMatrix<double>::With(3, 4) : nullptr;
}

FMatDsptr DispIeJeKe::getppVectorpXJpt()
{
    return eFrmJ->has_qX() ? FullMatrix<double>::With(3, 3) : nullptr;
}

FMatDsptr DispIeJeKe::getppVectorpEJpt()
{
    return eFrmJ->has_qX() ? FullMatrix<double>::With(3, 4) : nullptr;
}

FMatDsptr DispIeJeKe::getppVectorpEKpt()
{
    return eFrmK->has_qX() ? FullMatrix<double>::With(3, 4) : nullptr;
}
