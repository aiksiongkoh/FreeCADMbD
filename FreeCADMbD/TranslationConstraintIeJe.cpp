/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <algorithm>

#include "TranslationConstraintIeJe.h"
#include "ConstraintRate.h"
#include "DispCompiIeJeIe.h"
#include "System.h"
#include "EndFrameqt.h"
#include "EndFrameq.h"
#include "EndFramet.h"
#include "EndFrame.h"
#include "SimulationStoppingError.h"
#include "EndFrames.h"
#include "EndFrameqs.h"
#include "DispIeqsJeqsIeqs.h"
#include "DispIeqsJesIeqs.h"
#include "DispIesJeqsIes.h"

using namespace MbD;

void TranslationConstraintIeJe::postStaticIteration()
{
    riIeJeIe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void TranslationConstraintIeJe::preStatic()
{
    riIeJeIe->preStatic();
    ConstraintIeJe::preStatic();
}

std::shared_ptr<TranslationConstraintIeJe> TranslationConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi)
{
    const auto factoryName = "TranslationConstraintIeJe::With";
    if (!frmi || !frmj) throw SimulationStoppingError("Translation constraint requires two end frames.");
    if (frmi->has_s() || frmj->has_s()) {
        auto inst = std::make_shared<TranslationConstraintIeJe>(frmi,frmj,axisi);
        inst->initialize();
        return inst;
    }
    std::shared_ptr<TranslationConstraintIeJe> inst;
    if (std::dynamic_pointer_cast<EndFrameqt>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeJe>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    else if (std::dynamic_pointer_cast<EndFrameq>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeJe>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeJe>(frmi, frmj, axisi);
        }
    }
    else if (std::dynamic_pointer_cast<EndFramet>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeJe>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    else if (std::dynamic_pointer_cast<EndFrame>(frmi))
    {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj))
        {
            inst = std::make_shared<TranslationConstraintIeJe>(frmi, frmj, axisi);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj))
        {
            throwUnsupportedFrameCombination(factoryName);
        }
    }
    assert(inst);
    inst->initialize();
    return inst;
}

void TranslationConstraintIeJe::simUpdateAll()
{
    if (hasContactParameters() && !updateContactParameters()) {
        // Retired contacts retain values without querying numbered derivatives.
        ConstraintIeJe::simUpdateAll();
        return;
    }
    ConstraintIeJe::simUpdateAll();
    if (eFrmI->has_qX()) {
        calcpGpXI();
        calcpGpEI();
        calcppGpXIpEI();
        calcppGpEIpEI();
    }
    if (eFrmJ->has_qX()) {
        calcpGpXJ();
        calcpGpEJ();
        calcppGpEJpEJ();
    }
    if (eFrmI->has_qX() && eFrmJ->has_qX()) {
        calcppGpEIpXJ();
        calcppGpEIpEJ();
    }
}

void TranslationConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || axisI > 2)
        throw SimulationStoppingError("Translation constraint requires two end frames and axis 0, 1, or 2.");
    if (hasContactParameters()) {
        const auto supported = [](const EndFrmsptr& frame) {
            return frame->has_s() && (frame->has_qX()
                ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
                : bool(std::dynamic_pointer_cast<EndFrames>(frame)));
        };
        if (!supported(eFrmI) || !supported(eFrmJ) ||
            (!eFrmI->has_qX() && !eFrmJ->has_qX()))
            throw SimulationStoppingError("Unsupported parameterized translation-constraint frames.");
    }
    ConstraintIeJe::initialize();
    initriIeJeIe();
    if (hasContactParameters()) parameters_.frames(eFrmI,eFrmJ);
}

void TranslationConstraintIeJe::initializeLocally()
{
    riIeJeIe->initializeLocally();
}

void TranslationConstraintIeJe::initializeGlobally()
{
    riIeJeIe->initializeGlobally();
    if (hasContactParameters()) simUpdateAll();
}

void TranslationConstraintIeJe::useUniqueDispIeJeO()
{
    ConstraintIeJe::useUniqueDispIeJeO();
    riIeJeIe->useUniqueDispIeJeO();
}

void MbD::TranslationConstraintIeJe::useUniqueDispIeJeKe()
{
    ConstraintIeJe::useUniqueDispIeJeKe();
    riIeJeIe->useUniqueDispIeJeKe();
}

void TranslationConstraintIeJe::initriIeJeIe()
{
    riIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, axisI);
    riIeJeIe->owner = this;
}

void TranslationConstraintIeJe::postInput()
{
    riIeJeIe->postInput();
    ConstraintIeJe::postInput();
}

void TranslationConstraintIeJe::calcG()
{
    aG = riIeJeIe->value() - aConstant;
}

void TranslationConstraintIeJe::prePosIC()
{
    riIeJeIe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void TranslationConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, true, false);
}

void TranslationConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    if (hasContactParameters()) parameters_.addAccelerationError(col,iG,lam);
    addBodyResidual(col);
    const bool prescribed = hasPrescribedTime();
    double sum = 0.0;
    if (eFrmI->has_qX()) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmI);
        const auto xd = frame->qXdot();
        const auto ed = frame->qEdot();
        sum += pGpXI->timesFullColumn(frame->qXddot());
        sum += pGpEI->timesFullColumn(frame->qEddot());
        sum += 2.0 * xd->transposeTimesFullColumn(ppGpXIpEI->timesFullColumn(ed));
        sum += ed->transposeTimesFullColumn(ppGpEIpEI->timesFullColumn(ed));
        if (prescribed) {
            sum += 2.0 * ppGpXIpt->timesFullColumn(xd);
            sum += 2.0 * ppGpEIpt->timesFullColumn(ed);
        }
    }
    if (eFrmJ->has_qX()) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmJ);
        const auto xd = frame->qXdot();
        const auto ed = frame->qEdot();
        sum += pGpXJ->timesFullColumn(frame->qXddot());
        sum += pGpEJ->timesFullColumn(frame->qEddot());
        sum += ed->transposeTimesFullColumn(ppGpEJpEJ->timesFullColumn(ed));
        if (prescribed) {
            sum += 2.0 * ppGpXJpt->timesFullColumn(xd);
            sum += 2.0 * ppGpEJpt->timesFullColumn(ed);
        }
        if (eFrmI->has_qX()) {
            const auto edi = std::static_pointer_cast<EndFrameq>(eFrmI)->qEdot();
            sum += 2.0 * edi->transposeTimesFullColumn(ppGpEIpXJ->timesFullColumn(xd));
            sum += 2.0 * edi->transposeTimesFullColumn(ppGpEIpEJ->timesFullColumn(ed));
        }
    }
    if (prescribed) sum += ppGptpt;
    col->atiplusNumber(iG, sum);
}

ConstraintType TranslationConstraintIeJe::type()
{
    return hasContactParameters() || hasPrescribedTime() ? essential : displacement;
}

bool TranslationConstraintIeJe::hasPrescribedTime() const
{
    // The supported prescribed cases have time dependence on I only. Classify
    // from the frame configuration, including instants where G_t is zero.
    return bool(std::dynamic_pointer_cast<EndFrameqt>(eFrmI)) ||
           bool(std::dynamic_pointer_cast<EndFramet>(eFrmI));
}

void TranslationConstraintIeJe::postDynPredictor()
{
    riIeJeIe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void TranslationConstraintIeJe::postDynCorrectorIteration()
{
    riIeJeIe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void TranslationConstraintIeJe::preDynOutput()
{
    riIeJeIe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void TranslationConstraintIeJe::preDyn()
{
    // Do nothing.
}

void TranslationConstraintIeJe::postDynOutput()
{
    riIeJeIe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void TranslationConstraintIeJe::postPosICIteration()
{
    riIeJeIe->postPosICIteration();
    Item::postPosICIteration();
}

void TranslationConstraintIeJe::preVelIC()
{
    riIeJeIe->preVelIC();
    Item::preVelIC();
    pGpt = hasPrescribedTime() ? riIeJeIe->pvaluept() : 0.0;
}

void TranslationConstraintIeJe::fillVelICError(FColDsptr col)
{
    if (hasPrescribedTime()) col->atiminusNumber(iG, pGpt);
}

void TranslationConstraintIeJe::preAccIC()
{
    riIeJeIe->preAccIC();
    ConstraintIeJe::preAccIC();
    if (hasPrescribedTime()) {
        ppGpXIpt = eFrmI->has_qX() ? riIeJeIe->ppvaluepXIpt() : nullptr;
        ppGpEIpt = eFrmI->has_qX() ? riIeJeIe->ppvaluepEIpt() : nullptr;
        ppGpXJpt = eFrmJ->has_qX() ? riIeJeIe->ppvaluepXJpt() : nullptr;
        ppGpEJpt = eFrmJ->has_qX() ? riIeJeIe->ppvaluepEJpt() : nullptr;
        ppGptpt = riIeJeIe->ppvalueptpt();
    }
}

void TranslationConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat, true, false, true);
}

void TranslationConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat, false, true, false);
}

void TranslationConstraintIeJe::addToJointForceI(FColDsptr col)
{
    if (eFrmI->has_qX()) {
        //aFIeO = lam * pGpXI
        col->equalSelfPlusFullVectortimes(pGpXI, lam);
    }
    else if (eFrmJ->has_qX()) {
        //aFIeO = lam * pGpXI
        //frmIe does not have q, we use eFrmJeq
        //aFJeO = lam * pGpXJ
        //aFIeO = -aFJeO
        auto aFJeO = pGpXJ->transpose()->times(lam);
        col->equalSelfMinus(aFJeO);
    }
}

void TranslationConstraintIeJe::addToJointTorqueI(FColDsptr col)
{
    if (eFrmI->has_qX()) {
        //aTIeO = 0.5 * aBOIp * (lam * pGpEI - prOIeOpEIT * aFIeO)
        auto aFIeOT = pGpXI->times(lam);
        auto rIpIeIp = eFrmI->rpep();
        auto pAOIppEI = eFrmI->pAOppE();
        auto aBOIp = eFrmI->aBOp();
        auto prOIeOpEITaFIeO = std::make_shared<FullColumn<double>>(4, 0.0);    //prOIeOpEIT * aFIeO
        for (size_t i = 0; i < 4; i++)
        {
            auto prOIeOpEIi = pAOIppEI->at(i)->timesFullColumn(rIpIeIp);
            auto prOIeOpEITaFIeOi = aFIeOT->timesFullColumn(prOIeOpEIi);
            prOIeOpEITaFIeO->atiput(i, prOIeOpEITaFIeOi);
        }
        auto lampGpEI = pGpEI->transpose()->times(lam);  //lam * pGpEI
        auto aTIeO = aBOIp->timesFullColumn(lampGpEI->minusFullColumn(prOIeOpEITaFIeO))->times(0.5);
        col->equalSelfPlus(aTIeO);
    }
    else if (eFrmJ->has_qX()) {
        //aTIeO = 0.5 * aBOIp * (lam * pGpEI - prOIeOpEIT * aFIeO)
        //frmIe does not have q, we use eFrmJeq
        //aFJeO = lam * pGpXJ
        //aTJeO = 0.5 * aBOJp * (lam * pGpEJ - prOJeOpEJT * aFJeO)
        //aTJeO = 0.5 * aBOJp * (lam * pGpEJ - p(aAOJp * rJpJeJp)pEJT * aFJeO)
        //aTJeO = 0.5 * aBOJp * (lam * pGpEJ - (pAOJppEJ * rJpJeJp)T * aFJeO)
        //aTJeO = rIeJeO cross aFIeO - aTIeO
        //aTIeO = rJeIeO cross aFJeO - aTJeO

        auto aFJeOT = pGpXJ->times(lam);
        auto rJpJeJp = eFrmJ->rpep();
        auto pAOJppEJ = eFrmJ->pAOppE();
        auto aBOJp = eFrmJ->aBOp();
        auto prOJeOpEJTaFJeO = std::make_shared<FullColumn<double>>(4, 0.0);    //prOJeOpEJT * aFJeO
        for (size_t i = 0; i < 4; i++)
        {
            auto prOJeOpEJTaFJeOi = aFJeOT->timesFullColumn(pAOJppEJ->at(i)->timesFullColumn(rJpJeJp));
            prOJeOpEJTaFJeO->atiput(i, prOJeOpEJTaFJeOi);
        }
        auto lampGpEJ = pGpEJ->transpose()->times(lam);  //lam * pGpEJ
        auto aTJeO = aBOJp->timesFullColumn(lampGpEJ->minusFullColumn(prOJeOpEJTaFJeO))->times(0.5);
        auto rJeIeO = rIeJeO->negated();
        auto aFJeO = aFJeOT->transpose();
        auto aTIeO = rJeIeO->cross(aFJeO)->minusFullColumn(aTJeO);
        col->equalSelfPlus(aTIeO);
    }
}

void TranslationConstraintIeJe::addToJointForceJ(FColDsptr col)
{
    if (!hasContactParameters()) return;
    auto forceI = FullColumn<double>::With(3,0);
    TranslationConstraintIeJe::addToJointForceI(forceI);
    col->equalSelfMinus(forceI);
}

void TranslationConstraintIeJe::addToJointTorqueJ(FColDsptr col)
{
    if (!hasContactParameters()) return;
    if (eFrmJ->has_qX()) {
        auto force = FullColumn<double>::With(3,0);
        addToJointForceJ(force);
        const auto generalized = pGpEJ->transpose()->times(lam);
        const auto forceMoment = eFrmJ->getprOeOpE()->transposeTimesFullColumn(force);
        col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(
            generalized->minusFullColumn(forceMoment))->times(0.5));
    }
    else {
        auto forceI = FullColumn<double>::With(3,0), torqueI = FullColumn<double>::With(3,0);
        TranslationConstraintIeJe::addToJointForceI(forceI);
        TranslationConstraintIeJe::addToJointTorqueI(torqueI);
        col->equalSelfPlus(rIeJeO->cross(forceI)->minusFullColumn(torqueI));
    }
}

std::string TranslationConstraintIeJe::constraintSpec()
{
    if (hasContactParameters()) {
        if (!eFrmI->has_qX()) return "TranslationConstraintIesJeqs";
        return eFrmJ->has_qX() ? "TranslationConstraintIeqsJeqs" : "TranslationConstraintIeqsJes";
    }
    return "TranslationConstraintIeJe";
}

void TranslationConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, true, true);
}

void TranslationConstraintIeJe::calcpGpXI()
{
    pGpXI = riIeJeIe->pvaluepXI();
}

void TranslationConstraintIeJe::calcpGpEI()
{
    // DispCompiIeJeIe already combines the marker-I and measuring-frame terms.
    pGpEI = riIeJeIe->pvaluepEI();
}

void TranslationConstraintIeJe::calcppGpXIpEI()
{
    ppGpXIpEI = riIeJeIe->ppvaluepXIpEI();
}

void TranslationConstraintIeJe::calcppGpEIpEI()
{
    ppGpEIpEI = riIeJeIe->ppvaluepEIpEI();
}

void TranslationConstraintIeJe::calcppGpEJpEJ()
{
    ppGpEJpEJ = riIeJeIe->ppvaluepEJpEJ();
}

void TranslationConstraintIeJe::calcpGpXJ()
{
    pGpXJ = riIeJeIe->pvaluepXJ();
}

void TranslationConstraintIeJe::calcpGpEJ()
{
    pGpEJ = riIeJeIe->pvaluepEJ();
}

void TranslationConstraintIeJe::calcppGpEIpXJ()
{
    ppGpEIpXJ = riIeJeIe->ppvaluepEIpXJ();
}

void TranslationConstraintIeJe::calcppGpEIpEJ()
{
    ppGpEIpEJ = riIeJeIe->ppvaluepEIpEJ();
}

void TranslationConstraintIeJe::fillPosICError(FColDsptr col)
{
    if (hasContactParameters()) parameters_.addResidual(col,lam);
    ConstraintIeJe::fillPosICError(col);
    addBodyResidual(col);
}

void TranslationConstraintIeJe::fillConstraintRate(ConstraintRate& rate) const
{
    rate.block(iqXI, iqEI, ppGpXIpEI, true);
    rate.block(iqEI, iqEI, ppGpEIpEI);
    rate.block(iqEI, iqXJ, ppGpEIpXJ, true);
    rate.block(iqEI, iqEJ, ppGpEIpEJ, true);
    rate.block(iqEJ, iqEJ, ppGpEJpEJ);
    if (!hasPrescribedTime()) return;
    rate.explicitRate = riIeJeIe->pvaluept();
    if (iqXI != SIZE_MAX) {
        rate.timePartial(iqXI, riIeJeIe->ppvaluepXIpt());
        rate.timePartial(iqEI, riIeJeIe->ppvaluepEIpt());
    }
    if (iqXJ != SIZE_MAX) {
        rate.timePartial(iqXJ, riIeJeIe->ppvaluepXJpt());
        rate.timePartial(iqEJ, riIeJeIe->ppvaluepEJpt());
    }
}

void TranslationConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, false, false);
}

void TranslationConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqXI = eFrmI->has_qX() ? eFrmI->iqX() : SIZE_MAX;
    iqEI = eFrmI->has_qX() ? eFrmI->iqE() : SIZE_MAX;
    iqXJ = eFrmJ->has_qX() ? eFrmJ->iqX() : SIZE_MAX;
    iqEJ = eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
    if (hasContactParameters()) simUpdateAll();
}

void TranslationConstraintIeJe::addBodyResidual(FColDsptr col)
{
    if (eFrmI->has_qX()) {
        col->atiplusFullVectortimes(iqXI, pGpXI, lam);
        col->atiplusFullVectortimes(iqEI, pGpEI, lam);
    }
    if (eFrmJ->has_qX()) {
        col->atiplusFullVectortimes(iqXJ, pGpXJ, lam);
        col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
    }
}

void TranslationConstraintIeJe::assembleJacobian(SpMatDsptr mat,
    bool row, bool transpose, bool hessian)
{
    if (hasContactParameters()) parameters_.addJacobian(mat,iG,lam,row,transpose,hessian);
    const auto gradient = [&](size_t index, const FRowDsptr& block) {
        if (row) mat->atijplusFullRow(iG, index, block);
        if (transpose) mat->atijplusFullColumn(index, iG, block->transpose());
    };
    const auto mixed = [&](size_t a, size_t b, const FMatDsptr& block) {
        const auto scaled = block->times(lam);
        mat->atijplusFullMatrix(a, b, scaled);
        mat->atijplusTransposeFullMatrix(b, a, scaled);
    };
    if (eFrmI->has_qX()) {
        gradient(iqXI, pGpXI);
        gradient(iqEI, pGpEI);
        if (hessian) {
            mixed(iqXI, iqEI, ppGpXIpEI);
            mat->atijplusFullMatrixtimes(iqEI, iqEI, ppGpEIpEI, lam);
        }
    }
    if (eFrmJ->has_qX()) {
        gradient(iqXJ, pGpXJ);
        gradient(iqEJ, pGpEJ);
        if (hessian) {
            mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
            if (eFrmI->has_qX()) {
                mixed(iqEI, iqXJ, ppGpEIpXJ);
                mixed(iqEI, iqEJ, ppGpEIpEJ);
            }
        }
    }
}

bool TranslationConstraintIeJe::hasContactParameters() const
{
    return (eFrmI && eFrmI->has_s()) || (eFrmJ && eFrmJ->has_s());
}

bool TranslationConstraintIeJe::updateContactParameters()
{
    if (!parameters_.useEquationNumbers()) return false;
    const auto update = [&](const auto& displacement) {
        if (!displacement || displacement->coordinateIndices() != parameters_.coordinateIndices())
            throw SimulationStoppingError("Translation constraint requires a matching parameterized displacement.");
        // I's endpoint and reference-basis terms already share physical columns.
        parameters_.update(displacement->component(axisI));
    };
    const auto& displacement = riIeJeIe->dispIeJeIe;
    if (!eFrmI->has_qX()) update(std::dynamic_pointer_cast<DispIesJeqsIes>(displacement));
    else if (!eFrmJ->has_qX()) update(std::dynamic_pointer_cast<DispIeqsJesIeqs>(displacement));
    else update(std::dynamic_pointer_cast<DispIeqsJeqsIeqs>(displacement));
    return true;
}
