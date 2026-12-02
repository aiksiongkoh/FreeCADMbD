/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIeJeIe.h"
#include "DispIeqJeIeq.h"
#include "DispIeqJeqIeq.h"
#include "DispIeqtJeqIeqt.h"
#include "DispIeJeqIe.h"
#include "DispIetJeqIet.h"
#include "DispIeqsJeqsIeqs.h"
#include "DispIeqsJesIeqs.h"
#include "DispIesJeqsIes.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<DispIeJeIe> DispIeJeIe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("I-frame displacement requires two end frames.");
    if (frmi->has_s() || frmj->has_s()) {
        std::shared_ptr<DispIeJeIe> parameterized;
        if (!frmi->has_qX() && frmj->has_qX()) parameterized = std::make_shared<DispIesJeqsIes>(frmi,frmj);
        else if (frmi->has_qX() && !frmj->has_qX()) parameterized = std::make_shared<DispIeqsJesIeqs>(frmi,frmj);
        else parameterized = std::make_shared<DispIeqsJeqsIeqs>(frmi,frmj);
        parameterized->initialize();
        return parameterized;
    }
    if (std::dynamic_pointer_cast<EndFrameqt>(frmj) || std::dynamic_pointer_cast<EndFramet>(frmj))
        throwUnsupportedFrameCombination("DispIeJeIe::With");
    std::shared_ptr<DispIeJeIe> inst;
    if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmi)) inst = std::make_shared<DispIeqtJeqIeqt>(frmi, frmj);
        else if (std::dynamic_pointer_cast<EndFrameq>(frmi)) inst = std::make_shared<DispIeqJeqIeq>(frmi, frmj);
        else if (std::dynamic_pointer_cast<EndFramet>(frmi)) inst = std::make_shared<DispIetJeqIet>(frmi, frmj);
        else inst = std::make_shared<DispIeJeqIe>(frmi, frmj);
    }
    else if (std::dynamic_pointer_cast<EndFrameq>(frmi) && !std::dynamic_pointer_cast<EndFrameqt>(frmi))
        inst = std::make_shared<DispIeqJeIeq>(frmi, frmj);
    if (!inst) throwUnsupportedFrameCombination("DispIeJeIe::With");
    inst->initialize();
    return inst;
}

void DispIeJeIe::initialize()
{
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s())
        throw SimulationStoppingError("I-frame displacement requires two non-contact end frames.");
    initializeWorldDisplacement();
}

void DispIeJeIe::initializeWorldDisplacement()
{
    Kinematic::initialize();
    dispIeJeO = DispIeJeO::With(eFrmI, eFrmJ);
    dispIeJeO->owner = this;
    prIeJeIept = FullColumn<double>::With(3, 0.0);
    pprIeJeIeptpt = FullColumn<double>::With(3, 0.0);
}

void DispIeJeIe::initializeGlobally()
{
    // Allocate only existing coordinate blocks. Shared dependencies are initialized by System.
    const auto zero = [](size_t rows, size_t cols) {
        auto result = FullMatrix<FColDsptr>::With(rows, cols);
        for (size_t a = 0; a < rows; ++a)
            for (size_t b = 0; b < cols; ++b)
                result->atijput(a, b, FullColumn<double>::With(3, 0.0));
        return result;
    };
    const bool hasI = eFrmI->has_qX(), hasJ = eFrmJ->has_qX();
    pprIeJeIepXIpXI = hasI ? zero(3, 3) : nullptr;
    pprIeJeIepXIpEI = hasI ? zero(3, 4) : nullptr;
    pprIeJeIepEIpEI = hasI ? zero(4, 4) : nullptr;
    pprIeJeIepXIpXJ = hasI && hasJ ? zero(3, 3) : nullptr;
    pprIeJeIepXIpEJ = hasI && hasJ ? zero(3, 4) : nullptr;
    pprIeJeIepEIpXJ = hasI && hasJ ? zero(4, 3) : nullptr;
    pprIeJeIepEIpEJ = hasI && hasJ ? zero(4, 4) : nullptr;
    pprIeJeIepXJpXJ = hasJ ? zero(3, 3) : nullptr;
    pprIeJeIepXJpEJ = hasJ ? zero(3, 4) : nullptr;
    pprIeJeIepEJpEJ = hasJ ? zero(4, 4) : nullptr;
    pprIeJeIepXIpt = hasI ? FullMatrix<double>::With(3, 3) : nullptr;
    pprIeJeIepEIpt = hasI ? FullMatrix<double>::With(3, 4) : nullptr;
    pprIeJeIepXJpt = hasJ ? FullMatrix<double>::With(3, 3) : nullptr;
    pprIeJeIepEJpt = hasJ ? FullMatrix<double>::With(3, 4) : nullptr;
}

void DispIeJeIe::useUniqueDispIeJeO()
{
    auto system = root();
    auto& worlds = *system->dispIeJeOs;
    auto it = std::find_if(worlds.begin(), worlds.end(), [&](auto disp) { return disp->hasSameEndFrms(dispIeJeO); });
    if (it == worlds.end()) worlds.push_back(dispIeJeO);
    else dispIeJeO = *it;
    dispIeJeO->owner = system;
}

void DispIeJeIe::simUpdateAll()
{
    calcVector();
}

void DispIeJeIe::calcVector()
{
    if (!dispIeJeO->getVector())
        throw SimulationStoppingError("Update the shared world displacement before its I-frame projection.");
    aAOIe = eFrmI->aAOe;
    rIeJeO = dispIeJeO->getVector();
    rIeJeIe = aAOIe->transposeTimesFullColumn(rIeJeO);
}

FColDsptr DispIeJeIe::getVector() { return rIeJeIe; }

bool DispIeJeIe::hasSameEndFrms(const std::shared_ptr<KinematicVectorIeJe> other) const
{
    return std::dynamic_pointer_cast<DispIeJeIe>(other) && eFrmI == other->eFrmI && eFrmJ == other->eFrmJ;
}

FMatFColDsptr DispIeJeIe::projectHessian(FMatFColDsptr world) const
{
    if (!world) return nullptr;
    auto answer = FullMatrix<FColDsptr>::With(world->nrow(), world->ncol());
    for (size_t a = 0; a < world->nrow(); ++a)
        for (size_t b = 0; b < world->ncol(); ++b)
            answer->atijput(a, b, aAOIe->transposeTimesFullColumn(world->at(a)->at(b)));
    return answer;
}

FMatDsptr DispIeJeIe::componentHessian(FMatFColDsptr hessian, size_t axis) const
{
    if (!hessian) return nullptr;
    auto answer = FullMatrix<double>::With(hessian->nrow(), hessian->ncol());
    for (size_t a = 0; a < hessian->nrow(); ++a)
        for (size_t b = 0; b < hessian->ncol(); ++b)
            answer->atijput(a, b, hessian->at(a)->at(b)->at(axis));
    return answer;
}

FMatDsptr DispIeJeIe::mixedTimeJacobian(FMatDsptr world, FMatDsptr worldTime) const
{
    if (!world) return nullptr;
    auto answer = eFrmI->getpAOept()->transposeTimesFullMatrix(world);
    if (worldTime) answer->equalSelfPlus(aAOIe->transposeTimesFullMatrix(worldTime));
    return answer;
}

void DispIeJeIe::calcPrescribedTimeDerivatives()
{
    auto at = eFrmI->getpAOept();
    auto rt = dispIeJeO->getpVectorpt();
    prIeJeIept = at->transposeTimesFullColumn(rIeJeO)->plusFullColumn(aAOIe->transposeTimesFullColumn(rt));
    pprIeJeIeptpt = eFrmI->getppAOeptpt()->transposeTimesFullColumn(rIeJeO);
    pprIeJeIeptpt->equalSelfPlus(at->transposeTimesFullColumn(rt)->times(2.0));
    pprIeJeIeptpt->equalSelfPlus(aAOIe->transposeTimesFullColumn(dispIeJeO->getppVectorptpt()));
    pprIeJeIepXIpt = mixedTimeJacobian(dispIeJeO->getpVectorpXI(), dispIeJeO->getppVectorpXIpt());
    pprIeJeIepEIpt = mixedTimeJacobian(dispIeJeO->getpVectorpEI(), dispIeJeO->getppVectorpEIpt());
    pprIeJeIepXJpt = mixedTimeJacobian(dispIeJeO->getpVectorpXJ(), dispIeJeO->getppVectorpXJpt());
    pprIeJeIepEJpt = mixedTimeJacobian(dispIeJeO->getpVectorpEJ(), dispIeJeO->getppVectorpEJpt());
    if (eFrmI->has_qX()) {
        // Differentiate both I's endpoint contribution and its changing basis.
        pprIeJeIepEIpt->equalSelfPlus(eFrmI->ppAOeTpEpttimesFullColumn(rIeJeO));
        pprIeJeIepEIpt->equalSelfPlus(eFrmI->pAOeTpEtimesFullColumn(rt));
    }
}

FMatDsptr DispIeJeIe::getpVectorpXI() { return prIeJeIepXI; }
FMatDsptr DispIeJeIe::getpVectorpEI() { return prIeJeIepEI; }
FMatDsptr DispIeJeIe::getpVectorpXJ() { return prIeJeIepXJ; }
FMatDsptr DispIeJeIe::getpVectorpEJ() { return prIeJeIepEJ; }
FMatFColDsptr DispIeJeIe::getppVectorpXIpXI() { return pprIeJeIepXIpXI; }
FMatFColDsptr DispIeJeIe::getppVectorpXIpEI() { return pprIeJeIepXIpEI; }
FMatFColDsptr DispIeJeIe::getppVectorpEIpEI() { return pprIeJeIepEIpEI; }
FMatFColDsptr DispIeJeIe::getppVectorpXIpXJ() { return pprIeJeIepXIpXJ; }
FMatFColDsptr DispIeJeIe::getppVectorpXIpEJ() { return pprIeJeIepXIpEJ; }
FMatFColDsptr DispIeJeIe::getppVectorpEIpXJ() { return pprIeJeIepEIpXJ; }
FMatFColDsptr DispIeJeIe::getppVectorpEIpEJ() { return pprIeJeIepEIpEJ; }
FMatFColDsptr DispIeJeIe::getppVectorpXJpXJ() { return pprIeJeIepXJpXJ; }
FMatFColDsptr DispIeJeIe::getppVectorpXJpEJ() { return pprIeJeIepXJpEJ; }
FMatFColDsptr DispIeJeIe::getppVectorpEJpEJ() { return pprIeJeIepEJpEJ; }
FMatDsptr DispIeJeIe::getpVectorpEK() { return nullptr; }
FMatDsptr DispIeJeIe::getppVectorpEKpt() { return nullptr; }
FMatFColDsptr DispIeJeIe::getppVectorpXIpEK() { return nullptr; }
FMatFColDsptr DispIeJeIe::getppVectorpEIpEK() { return nullptr; }
FMatFColDsptr DispIeJeIe::getppVectorpXJpEK() { return nullptr; }
FMatFColDsptr DispIeJeIe::getppVectorpEJpEK() { return nullptr; }
FMatFColDsptr DispIeJeIe::getppVectorpEKpEK() { return nullptr; }
FColDsptr DispIeJeIe::getpVectorpt() { return prIeJeIept; }
FColDsptr DispIeJeIe::getppVectorptpt() { return pprIeJeIeptpt; }
FMatDsptr DispIeJeIe::getppVectorpXIpt() { return pprIeJeIepXIpt; }
FMatDsptr DispIeJeIe::getppVectorpEIpt() { return pprIeJeIepEIpt; }
FMatDsptr DispIeJeIe::getppVectorpXJpt() { return pprIeJeIepXJpt; }
FMatDsptr DispIeJeIe::getppVectorpEJpt() { return pprIeJeIepEJpt; }
FMatDsptr DispIeJeIe::getppCompipEIpEI(size_t axis) { return componentHessian(pprIeJeIepEIpEI, axis); }
FMatDsptr DispIeJeIe::getppCompipEJpEJ(size_t axis) { return componentHessian(pprIeJeIepEJpEJ, axis); }
