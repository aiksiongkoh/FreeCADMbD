/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ConstVelConstraintIeJe.h"
#include "DirectionCosineIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

using namespace MbD;

void ConstVelConstraintIeJe::postStaticIteration()
{
    aA01IeJe->postStaticIteration();
    aA10IeJe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void ConstVelConstraintIeJe::preStatic()
{
    aA01IeJe->preStatic();
    aA10IeJe->preStatic();
    ConstraintIeJe::preStatic();
}

std::shared_ptr<ConstVelConstraintIeJe> ConstVelConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = std::make_shared<ConstVelConstraintIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void ConstVelConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ)
        throw SimulationStoppingError("ConstVelConstraintIeJe requires two end frames.");
    // Preserve the two implemented endpoint cases: moving I and moving or
    // stationary J. There is no explicit-time or contact-parameter assembly.
    if (!std::dynamic_pointer_cast<EndFrameq>(eFrmI) ||
        eFrmI->has_s() || eFrmJ->has_s() ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmI) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmJ))
        throw SimulationStoppingError("ConstVelConstraintIeJe received an unsupported end-frame combination.");
    ConstraintIeJe::initialize();
    initA01IeJe();
    initA10IeJe();
}

void ConstVelConstraintIeJe::simUpdateAll()
{
    // Lifecycle messages have updated the owned cosines after the end frames.
    calcG();
    pGpEI = aA01IeJe->pvaluepEI()->plusFullRow(aA10IeJe->pvaluepEI());
    ppGpEIpEI = aA01IeJe->ppvaluepEIpEI()->plusFullMatrix(aA10IeJe->ppvaluepEIpEI());
    if (eFrmJ->has_qX()) {
        pGpEJ = aA01IeJe->pvaluepEJ()->plusFullRow(aA10IeJe->pvaluepEJ());
        ppGpEIpEJ = aA01IeJe->ppvaluepEIpEJ()->plusFullMatrix(aA10IeJe->ppvaluepEIpEJ());
        ppGpEJpEJ = aA01IeJe->ppvaluepEJpEJ()->plusFullMatrix(aA10IeJe->ppvaluepEJpEJ());
    }
}

void ConstVelConstraintIeJe::calcG()
{
    aG = aA01IeJe->value() + aA10IeJe->value() - aConstant;
}

void ConstVelConstraintIeJe::initA01IeJe()
{
    aA01IeJe = DirectionCosineIeJe::With(eFrmI, eFrmJ, 0, 1);
    aA01IeJe->owner = this;
}

void ConstVelConstraintIeJe::initA10IeJe()
{
    aA10IeJe = DirectionCosineIeJe::With(eFrmI, eFrmJ, 1, 0);
    aA10IeJe->owner = this;
}

void ConstVelConstraintIeJe::initializeGlobally()
{
    aA01IeJe->initializeGlobally();
    aA10IeJe->initializeGlobally();
}

void ConstVelConstraintIeJe::initializeLocally()
{
    aA01IeJe->initializeLocally();
    aA10IeJe->initializeLocally();
}

void ConstVelConstraintIeJe::postInput()
{
    aA01IeJe->postInput();
    aA10IeJe->postInput();
    ConstraintIeJe::postInput();
}

void ConstVelConstraintIeJe::postPosICIteration()
{
    aA01IeJe->postPosICIteration();
    aA10IeJe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void ConstVelConstraintIeJe::preAccIC()
{
    aA01IeJe->preAccIC();
    aA10IeJe->preAccIC();
    ConstraintIeJe::preAccIC();
}

void ConstVelConstraintIeJe::prePosIC()
{
    aA01IeJe->prePosIC();
    aA10IeJe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void ConstVelConstraintIeJe::preVelIC()
{
    aA01IeJe->preVelIC();
    aA10IeJe->preVelIC();
    ConstraintIeJe::preVelIC();
}

void ConstVelConstraintIeJe::postDynPredictor()
{
    aA01IeJe->postDynPredictor();
    aA10IeJe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void ConstVelConstraintIeJe::postDynCorrectorIteration()
{
    aA01IeJe->postDynCorrectorIteration();
    aA10IeJe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void ConstVelConstraintIeJe::preDynOutput()
{
    aA01IeJe->preDynOutput();
    aA10IeJe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void ConstVelConstraintIeJe::postDynOutput()
{
    aA01IeJe->postDynOutput();
    aA10IeJe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void ConstVelConstraintIeJe::addToJointForceI(FColDsptr col)
{
    // aFIeO = lam * pGpXI
    // aFIeO = lam * zero
    // Do nothing.
}

void ConstVelConstraintIeJe::addToJointTorqueI(FColDsptr col)
{
    col->equalSelfPlus(eFrmI->aBOp()->timesFullColumn(pGpEI->transpose()->times(lam))->times(0.5));
}

void ConstVelConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqEI = eFrmI->iqE();
    iqEJ = eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
}

std::string ConstVelConstraintIeJe::constraintSpec()
{
    return "ConstVelConstraintIeJe";
}

void ConstVelConstraintIeJe::addBodyResidual(FColDsptr col)
{
    col->atiplusFullVectortimes(iqEI, pGpEI, lam);
    if (eFrmJ->has_qX()) col->atiplusFullVectortimes(iqEJ, pGpEJ, lam);
}

void ConstVelConstraintIeJe::fillPosICError(FColDsptr col)
{
    ConstraintIeJe::fillPosICError(col);
    addBodyResidual(col);
}

void ConstVelConstraintIeJe::assembleJacobian(SpMatDsptr mat,
    bool row, bool transpose, bool hessian)
{
    const auto gradient = [&](size_t index, const FRowDsptr& block) {
        if (row) mat->atijplusFullRow(iG, index, block);
        if (transpose) mat->atijplusFullColumn(index, iG, block->transpose());
    };
    gradient(iqEI, pGpEI);
    if (hessian) mat->atijplusFullMatrixtimes(iqEI, iqEI, ppGpEIpEI, lam);
    if (eFrmJ->has_qX()) {
        gradient(iqEJ, pGpEJ);
        if (hessian) {
            mat->atijplusFullMatrixtimes(iqEJ, iqEJ, ppGpEJpEJ, lam);
            const auto mixed = ppGpEIpEJ->times(lam);
            // Both mixed role blocks contribute when I and J share a body.
            mat->atijplusFullMatrix(iqEI, iqEJ, mixed);
            mat->atijplusTransposeFullMatrix(iqEJ, iqEI, mixed);
        }
    }
}

void ConstVelConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, true, true);
}

void ConstVelConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, false, false);
}

void ConstVelConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat, true, true, false);
}

void ConstVelConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat, true, false, true);
}

void ConstVelConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat, false, true, false);
}

void ConstVelConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    addBodyResidual(col);
    const auto frameI = std::static_pointer_cast<EndFrameq>(eFrmI);
    const auto rateI = frameI->qEdot();
    double sum = pGpEI->timesFullColumn(frameI->qEddot());
    sum += rateI->transposeTimesFullColumn(ppGpEIpEI->timesFullColumn(rateI));
    if (eFrmJ->has_qX()) {
        const auto frameJ = std::static_pointer_cast<EndFrameq>(eFrmJ);
        const auto rateJ = frameJ->qEdot();
        sum += pGpEJ->timesFullColumn(frameJ->qEddot());
        sum += rateJ->transposeTimesFullColumn(ppGpEJpEJ->timesFullColumn(rateJ));
        sum += 2.0 * rateI->transposeTimesFullColumn(ppGpEIpEJ->timesFullColumn(rateJ));
    }
    col->atiplusNumber(iG, sum);
}
