/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "EndFramet.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "DirectionCosineConstraintIeJe.h"
#include "ConstraintRate.h"
#include "SimulationStoppingError.h"

using namespace MbD;

void DirectionCosineConstraintIeJe::preStatic()
{
    aAijIeJe->preStatic();
    ConstraintIeJe::preStatic();
}

std::shared_ptr<DirectionCosineConstraintIeJe> DirectionCosineConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj)
{
    auto inst = std::make_shared<DirectionCosineConstraintIeJe>(frmi, frmj, axisi, axisj);
    inst->initialize();
    return inst;
}

void DirectionCosineConstraintIeJe::simUpdateAll()
{
    // Lifecycle forwarding has already updated the owned cosine.
    ConstraintIeJe::simUpdateAll();
    if (hasContactParameters()) {
        if (!parameters_.useEquationNumbers()) return; // Retired contacts retain values.
        parameters_.update(aAijIeJe->differential(parameters_.coordinateIndices()));
    }
    if (eFrmI->has_qX()) {
        calcpGpEI();
        calcppGpEIpEI();
    }
    if (eFrmJ->has_qX()) {
        calcpGpEJ();
        calcppGpEJpEJ();
    }
    if (eFrmI->has_qX() && eFrmJ->has_qX())
        calcppGpEIpEJ();
}

void DirectionCosineConstraintIeJe::calcG()
{
    // aG = aAijIeJe - aConstant;
    aG = aAijIeJe->value() - aConstant;
}

void DirectionCosineConstraintIeJe::addToJointForceI(FColDsptr col)
{
    // aFIeO = lam * pGpXI
    // aFIeO = lam * zero
    // Do nothing.
}

void DirectionCosineConstraintIeJe::addToJointForceJ(FColDsptr col)
{
    // aFJeO = lam * pGpXJ
    // aFJeO = lam * zero
    // Do nothing.
}

void DirectionCosineConstraintIeJe::addToJointTorqueI(FColDsptr col)
{
    if (eFrmI->has_qX()) {
        const auto generalized = aAijIeJe->pvaluepEI()->transpose()->times(lam);
        col->equalSelfPlus(eFrmI->aBOp()->timesFullColumn(generalized)->times(0.5));
    }
    else {
        const auto generalized = aAijIeJe->pvaluepEJ()->transpose()->times(lam);
        col->equalSelfMinus(eFrmJ->aBOp()->timesFullColumn(generalized)->times(0.5));
    }
}

void DirectionCosineConstraintIeJe::addToJointTorqueJ(FColDsptr col)
{
    // Preserve ordinary J reporting; contact constraints report both sides.
    if (!hasContactParameters()) return;
    if (eFrmJ->has_qX()) {
        const auto generalized = aAijIeJe->pvaluepEJ()->transpose()->times(lam);
        col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(generalized)->times(0.5));
    }
    else {
        auto torqueI = FullColumn<double>::With(3, 0);
        addToJointTorqueI(torqueI);
        col->equalSelfMinus(torqueI);
    }
}

ConstraintType DirectionCosineConstraintIeJe::type()
{
    return hasContactParameters() || hasPrescribedTime() ? essential : perpendicular;
}

std::string DirectionCosineConstraintIeJe::constraintSpec()
{
    if (hasContactParameters()) {
        if (!eFrmI->has_qX()) return "DirectionCosineConstraintIesJeqs";
        return eFrmJ->has_qX() ? "DirectionCosineConstraintIeqsJeqs" : "DirectionCosineConstraintIeqsJes";
    }
    return "DirectionCosineConstraintIeJe";
}

void DirectionCosineConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || axisI > 2 || axisJ > 2)
        throw SimulationStoppingError("Direction-cosine constraint requires two end frames and axes 0, 1, or 2.");
    // Preserve the implemented endpoint combinations, including direct construction.
    const bool prescribedJ = bool(std::dynamic_pointer_cast<EndFrameqt>(eFrmJ)) ||
                             bool(std::dynamic_pointer_cast<EndFramet>(eFrmJ));
    if (prescribedJ || (!eFrmI->has_qX() && !eFrmJ->has_qX()) ||
        (hasPrescribedTime() && (hasContactParameters() || !eFrmJ->has_qX())))
        throwUnsupportedFrameCombination("DirectionCosineConstraintIeJe::initialize");
    initaAijIeJe();
    ConstraintIeJe::initialize();
    aAijIeJe->owner = this;
    if (hasContactParameters()) parameters_.frames(eFrmI, eFrmJ);
}

void DirectionCosineConstraintIeJe::initializeLocally()
{
    ConstraintIeJe::initializeLocally();
    aAijIeJe->initializeLocally();
}

void DirectionCosineConstraintIeJe::initializeGlobally()
{
    ConstraintIeJe::initializeGlobally();
    aAijIeJe->initializeGlobally();
}

void DirectionCosineConstraintIeJe::postInput()
{
    aAijIeJe->postInput();
    ConstraintIeJe::postInput();
}

void DirectionCosineConstraintIeJe::prePosIC()
{
    aAijIeJe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void DirectionCosineConstraintIeJe::postPosICIteration()
{
    aAijIeJe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void DirectionCosineConstraintIeJe::preVelIC()
{
    aAijIeJe->preVelIC();
    ConstraintIeJe::preVelIC();
    pGpt = hasPrescribedTime() ? aAijIeJe->pvaluept() : 0.0;
}

void DirectionCosineConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, true, false);
}

void DirectionCosineConstraintIeJe::preAccIC()
{
    aAijIeJe->preAccIC();
    ConstraintIeJe::preAccIC();
    ppGpEIpt = ppGpEJpt = nullptr;
    ppGptpt = 0.0;
    if (hasPrescribedTime()) {
        if (eFrmI->has_qX()) ppGpEIpt = aAijIeJe->ppvaluepEIpt();
        ppGpEJpt = aAijIeJe->ppvaluepEJpt();
        ppGptpt = aAijIeJe->ppvalueptpt();
    }
}

void DirectionCosineConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    if (hasContactParameters()) parameters_.addAccelerationError(col, iG, lam);
    addBodyResidual(col);
    double sum = 0.0;
    if (eFrmI->has_qX()) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmI);
        const auto rate = frame->qEdot();
        sum += pGpEI->timesFullColumn(frame->qEddot());
        sum += rate->transposeTimesFullColumn(ppGpEIpEI->timesFullColumn(rate));
        if (hasPrescribedTime()) sum += 2.0 * ppGpEIpt->timesFullColumn(rate);
    }
    if (eFrmJ->has_qX()) {
        const auto frame = std::static_pointer_cast<EndFrameq>(eFrmJ);
        const auto rate = frame->qEdot();
        sum += pGpEJ->timesFullColumn(frame->qEddot());
        sum += rate->transposeTimesFullColumn(ppGpEJpEJ->timesFullColumn(rate));
        if (hasPrescribedTime()) sum += 2.0 * ppGpEJpt->timesFullColumn(rate);
        if (eFrmI->has_qX()) {
            const auto rateI = std::static_pointer_cast<EndFrameq>(eFrmI)->qEdot();
            sum += 2.0 * rateI->transposeTimesFullColumn(ppGpEIpEJ->timesFullColumn(rate));
        }
    }
    col->atiplusNumber(iG, sum + ppGptpt);
}

void DirectionCosineConstraintIeJe::preDyn()
{
    aAijIeJe->preDyn();
    ConstraintIeJe::preDyn();
}

void DirectionCosineConstraintIeJe::preDynOutput()
{
    aAijIeJe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void DirectionCosineConstraintIeJe::postDynOutput()
{
    aAijIeJe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void DirectionCosineConstraintIeJe::postDynPredictor()
{
    aAijIeJe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void DirectionCosineConstraintIeJe::postDynCorrectorIteration()
{
    aAijIeJe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void MbD::DirectionCosineConstraintIeJe::postStaticIteration()
{
    aAijIeJe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void DirectionCosineConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat, true, false, true);
}

void DirectionCosineConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat, false, true, false);
}

void DirectionCosineConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, true, true);
}

void DirectionCosineConstraintIeJe::initaAijIeJe()
{
    aAijIeJe = DirectionCosineIeJe::With(eFrmI, eFrmJ, axisI, axisJ);
}

void DirectionCosineConstraintIeJe::calcpGpEI()
{
    if (eFrmI->has_qX()) pGpEI = aAijIeJe->pvaluepEI();
}

void DirectionCosineConstraintIeJe::calcpGpEJ()
{
    if (eFrmJ->has_qX()) pGpEJ = aAijIeJe->pvaluepEJ();
}

void DirectionCosineConstraintIeJe::calcppGpEIpEI()
{
    if (eFrmI->has_qX()) ppGpEIpEI = aAijIeJe->ppvaluepEIpEI();
}

void DirectionCosineConstraintIeJe::calcppGpEIpEJ()
{
    if (eFrmI->has_qX() && eFrmJ->has_qX()) ppGpEIpEJ = aAijIeJe->ppvaluepEIpEJ();
}

void DirectionCosineConstraintIeJe::calcppGpEJpEJ()
{
    if (eFrmJ->has_qX()) ppGpEJpEJ = aAijIeJe->ppvaluepEJpEJ();
}

bool DirectionCosineConstraintIeJe::hasContactParameters() const
{
    return (eFrmI && eFrmI->has_s()) || (eFrmJ && eFrmJ->has_s());
}

bool DirectionCosineConstraintIeJe::hasPrescribedTime() const
{
    return bool(std::dynamic_pointer_cast<EndFrameqt>(eFrmI)) ||
           bool(std::dynamic_pointer_cast<EndFramet>(eFrmI));
}

void DirectionCosineConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqEI = eFrmI->has_qX() ? eFrmI->iqE() : SIZE_MAX;
    iqEJ = eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
    if (hasContactParameters()) {
        aAijIeJe->useEquationNumbers();
        simUpdateAll();
    }
}

void DirectionCosineConstraintIeJe::fillVelICError(FColDsptr col)
{
    if (hasPrescribedTime()) col->atiminusNumber(iG, pGpt);
}

void DirectionCosineConstraintIeJe::addBodyResidual(FColDsptr col)
{
    if (eFrmI->has_qX()) col->atiplusFullVectortimes(iqEI, pGpEI, lam);
    if (eFrmJ->has_qX()) col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
}

void DirectionCosineConstraintIeJe::fillPosICError(FColDsptr col)
{
    // Validate contact numbering before any output mutation.
    if (hasContactParameters()) parameters_.addResidual(col, lam);
    ConstraintIeJe::fillPosICError(col);
    addBodyResidual(col);
}

void DirectionCosineConstraintIeJe::fillConstraintRate(ConstraintRate& rate) const
{
    rate.block(iqEI, iqEI, ppGpEIpEI);
    rate.block(iqEI, iqEJ, ppGpEIpEJ, true);
    rate.block(iqEJ, iqEJ, ppGpEJpEJ);
    if (!hasPrescribedTime()) return;
    rate.explicitRate = aAijIeJe->pvaluept();
    if (iqEI != SIZE_MAX) rate.timePartial(iqEI, aAijIeJe->ppvaluepEIpt());
    if (iqEJ != SIZE_MAX) rate.timePartial(iqEJ, aAijIeJe->ppvaluepEJpt());
}

void DirectionCosineConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, false, false);
}

void DirectionCosineConstraintIeJe::assembleJacobian(SpMatDsptr mat,
    bool row, bool transpose, bool hessian)
{
    if (hasContactParameters()) parameters_.addJacobian(mat, iG, lam, row, transpose, hessian);
    const auto gradient = [&](size_t index, const FRowDsptr& block) {
        if (row) mat->atijplusFullRow(iG, index, block);
        if (transpose) mat->atijplusFullColumn(index, iG, block->transpose());
    };
    if (eFrmI->has_qX()) {
        gradient(iqEI, pGpEI);
        if (hessian) mat->atijplusFullMatrixtimes(iqEI, iqEI, ppGpEIpEI, lam);
    }
    if (eFrmJ->has_qX()) {
        gradient(iqEJ, pGpEJ);
        if (hessian) {
            mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
            if (eFrmI->has_qX()) {
                const auto mixed = ppGpEIpEJ->times(lam);
                // Both mixed role contributions remain when the body indices alias.
                mat->atijplusFullMatrix(iqEI, iqEJ, mixed);
                mat->atijplusTransposeFullMatrix(iqEJ, iqEI, mixed);
            }
        }
    }
}
