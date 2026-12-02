/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DistancexyConstraintIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

#include <array>

using namespace MbD;

std::shared_ptr<DistancexyConstraintIeJe> DistancexyConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = std::make_shared<DistancexyConstraintIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void DistancexyConstraintIeJe::postStaticIteration()
{
    xIeJeIe->postStaticIteration();
    yIeJeIe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void DistancexyConstraintIeJe::preStatic()
{
    xIeJeIe->preStatic();
    yIeJeIe->preStatic();
    ConstraintIeJe::preStatic();
}

void DistancexyConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s() ||
        !std::dynamic_pointer_cast<EndFrameq>(eFrmI) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmI) || !eFrmJ->has_qX())
        throw SimulationStoppingError("DistancexyConstraintIeJe received an unsupported end-frame combination.");
    ConstraintIeJe::initialize();
    init_xyIeJeIe();
}

void DistancexyConstraintIeJe::simUpdateAll()
{
    // aG = xIeJeIe^2 + yIeJeIe^2 - C^2;
    auto x = xIeJeIe->value();
    auto y = yIeJeIe->value();
    aG = x * x + (y * y) - (aConstant * aConstant);
    calcpGpXI();
    calcpGpEI();
    calcppGpXIpXI();
    calcppGpXIpEI();
    calcppGpEIpEI();
    calcpGpXJ();
    calcpGpEJ();
    calcppGpXIpXJ();
    calcppGpEIpXJ();
    calcppGpXJpXJ();
    calcppGpXIpEJ();
    calcppGpEIpEJ();
    calcppGpXJpEJ();
    calcppGpEJpEJ();
}

void DistancexyConstraintIeJe::init_xyIeJeIe()
{
    xIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, 0);
    xIeJeIe->owner = this;
    yIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, 1);
    yIeJeIe->owner = this;
}

void DistancexyConstraintIeJe::initializeGlobally()
{
    xIeJeIe->initializeGlobally();
    yIeJeIe->initializeGlobally();
}

void DistancexyConstraintIeJe::initializeLocally()
{
    xIeJeIe->initializeLocally();
    yIeJeIe->initializeLocally();
}

void DistancexyConstraintIeJe::useUniqueDispIeJeO()
{
    ConstraintIeJe::useUniqueDispIeJeO();
    xIeJeIe->useUniqueDispIeJeO();
    yIeJeIe->useUniqueDispIeJeO();
}

void DistancexyConstraintIeJe::useUniqueDispIeJeKe()
{
    ConstraintIeJe::useUniqueDispIeJeKe();
    xIeJeIe->useUniqueDispIeJeKe();
    yIeJeIe->useUniqueDispIeJeKe();
}

void DistancexyConstraintIeJe::postInput()
{
    xIeJeIe->postInput();
    yIeJeIe->postInput();
    ConstraintIeJe::postInput();
}

void DistancexyConstraintIeJe::postPosICIteration()
{
    xIeJeIe->postPosICIteration();
    yIeJeIe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void DistancexyConstraintIeJe::preAccIC()
{
    xIeJeIe->preAccIC();
    yIeJeIe->preAccIC();
    ConstraintIeJe::preAccIC();
}

void DistancexyConstraintIeJe::prePosIC()
{
    xIeJeIe->prePosIC();
    yIeJeIe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void DistancexyConstraintIeJe::preVelIC()
{
    xIeJeIe->preVelIC();
    yIeJeIe->preVelIC();
    ConstraintIeJe::preVelIC();
}

ConstraintType DistancexyConstraintIeJe::type()
{
    return displacement;
}

void DistancexyConstraintIeJe::postDynPredictor()
{
    xIeJeIe->postDynPredictor();
    yIeJeIe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void DistancexyConstraintIeJe::postDynCorrectorIteration()
{
    xIeJeIe->postDynCorrectorIteration();
    yIeJeIe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void DistancexyConstraintIeJe::preDynOutput()
{
    xIeJeIe->preDynOutput();
    yIeJeIe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void DistancexyConstraintIeJe::postDynOutput()
{
    xIeJeIe->postDynOutput();
    yIeJeIe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void DistancexyConstraintIeJe::addToJointForceI(FColDsptr col)
{
    //aFIeO = lam * pGpXI
    col->equalSelfPlusFullVectortimes(pGpXI, lam);
}

void DistancexyConstraintIeJe::addToJointTorqueI(FColDsptr col)
{
    //aTIeO = 0.5 * aBOIp * (lam * pGpEI - prOIeOpEIT * aFIeO)
    auto aFIeOT = pGpXI->times(lam);
    auto rIpIeIp = eFrmI->rpep();
    auto pAOIppEI = eFrmI->pAOppE();
    auto aBOIp = eFrmI->aBOp();
    auto prOIeOpEITaFIeO = std::make_shared<FullColumn<double>>(4, 0.0);    //prOIeOpEIT * aFIeO
    for (size_t i = 0; i < 4; i++)
    {
        auto prOIeOpEITaFIeOi = aFIeOT->timesFullColumn(pAOIppEI->at(i)->timesFullColumn(rIpIeIp));
        prOIeOpEITaFIeO->atiput(i, prOIeOpEITaFIeOi);
    }
    auto lampGpEI = pGpEI->transpose()->times(lam);  //lam * pGpEI
    auto aTIeO = aBOIp->timesFullColumn(lampGpEI->minusFullColumn(prOIeOpEITaFIeO))->times(0.5);
    col->equalSelfPlus(aTIeO);
}

void DistancexyConstraintIeJe::calcpGpEI()
{
    pGpEI = (xIeJeIe->pvaluepEI()->times(xIeJeIe->value())->plusFullRow(yIeJeIe->pvaluepEI()->times(yIeJeIe->value())));
    pGpEI->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcpGpXI()
{
    pGpXI = (xIeJeIe->pvaluepXI()->times(xIeJeIe->value())->plusFullRow(yIeJeIe->pvaluepXI()->times(yIeJeIe->value())));
    pGpXI->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpEIpEI()
{
    ppGpEIpEI = (xIeJeIe->pvaluepEI()->transposeTimesFullRow(xIeJeIe->pvaluepEI()));
    ppGpEIpEI = ppGpEIpEI->plusFullMatrix(xIeJeIe->ppvaluepEIpEI()->times(xIeJeIe->value()));
    ppGpEIpEI = ppGpEIpEI->plusFullMatrix(yIeJeIe->pvaluepEI()->transposeTimesFullRow(yIeJeIe->pvaluepEI()));
    ppGpEIpEI = ppGpEIpEI->plusFullMatrix(yIeJeIe->ppvaluepEIpEI()->times(yIeJeIe->value()));
    ppGpEIpEI->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpXIpEI()
{
    ppGpXIpEI = (xIeJeIe->pvaluepXI()->transposeTimesFullRow(xIeJeIe->pvaluepEI()));
    ppGpXIpEI = ppGpXIpEI->plusFullMatrix(xIeJeIe->ppvaluepXIpEI()->times(xIeJeIe->value()));
    ppGpXIpEI = ppGpXIpEI->plusFullMatrix(yIeJeIe->pvaluepXI()->transposeTimesFullRow(yIeJeIe->pvaluepEI()));
    ppGpXIpEI = ppGpXIpEI->plusFullMatrix(yIeJeIe->ppvaluepXIpEI()->times(yIeJeIe->value()));
    ppGpXIpEI->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpXIpXI()
{
    //xIeJeIe ppvaluepXIpXI = 0
    //yIeJeIe ppvaluepXIpXI = 0
    ppGpXIpXI = (xIeJeIe->pvaluepXI()->transposeTimesFullRow(xIeJeIe->pvaluepXI()));
    ppGpXIpXI = ppGpXIpXI->plusFullMatrix(yIeJeIe->pvaluepXI()->transposeTimesFullRow(yIeJeIe->pvaluepXI()));
    ppGpXIpXI->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    const std::array<std::array<FMatDsptr,4>,4> blocks={{
        {ppGpXIpXI,ppGpXIpEI,ppGpXIpXJ,ppGpXIpEJ},
        {nullptr,ppGpEIpEI,ppGpEIpXJ,ppGpEIpEJ},
        {nullptr,nullptr,ppGpXJpXJ,ppGpXJpEJ},
        {nullptr,nullptr,nullptr,ppGpEJpEJ}
    }};
    const auto frameI=std::static_pointer_cast<EndFrameq>(eFrmI);
    const auto frameJ=hasJ ? std::static_pointer_cast<EndFrameq>(eFrmJ) : nullptr;
    const std::array<FColDsptr,4> rates={frameI->qXdot(),frameI->qEdot(),hasJ ? frameJ->qXdot() : nullptr,hasJ ? frameJ->qEdot() : nullptr};
    const std::array<FColDsptr,4> accelerations={frameI->qXddot(),frameI->qEddot(),hasJ ? frameJ->qXddot() : nullptr,hasJ ? frameJ->qEddot() : nullptr};
    double sum=0.0;
    for (size_t a=0;a<4;++a) {
        if (a>=2 && !hasJ) continue;
        col->atiplusFullVectortimes(indices[a],gradient[a],lam);
        sum+=gradient[a]->timesFullColumn(accelerations[a]);
        for (size_t b=a;b<4;++b) {
            if ((b>=2 && !hasJ) || !blocks[a][b]) continue;
            sum+=(a==b ? 1.0 : 2.0)*rates[a]->transposeTimesFullColumn(blocks[a][b]->timesFullColumn(rates[b]));
        }
    }
    col->atiplusNumber(iG,sum);
}

void DistancexyConstraintIeJe::fillPosICError(FColDsptr col)
{
    ConstraintIeJe::fillPosICError(col);
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    for (size_t a=0;a<4;++a) if (a<2 || hasJ) col->atiplusFullVectortimes(indices[a],gradient[a],lam);
}

void DistancexyConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,true);
}

void DistancexyConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,false);
}

void DistancexyConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,false);
}

void DistancexyConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqXI=eFrmI->iqX(); iqEI=eFrmI->iqE();
    iqXJ=eFrmJ->has_qX() ? eFrmJ->iqX() : SIZE_MAX;
    iqEJ=eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
}

void DistancexyConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,true);
}

void DistancexyConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat,false,true,false);
}

std::string DistancexyConstraintIeJe::constraintSpec()
{
    return "DistancexyConstraintIeJe";
}

void DistancexyConstraintIeJe::calcpGpXJ()
{
    pGpXJ = (xIeJeIe->pvaluepXJ()->times(xIeJeIe->value())->plusFullRow(yIeJeIe->pvaluepXJ()->times(yIeJeIe->value())));
    pGpXJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcpGpEJ()
{
    pGpEJ = (xIeJeIe->pvaluepEJ()->times(xIeJeIe->value())->plusFullRow(yIeJeIe->pvaluepEJ()->times(yIeJeIe->value())));
    pGpEJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpXIpXJ()
{
    //xIeJeIe ppvaluepXIpXJ = 0
    //yIeJeIe ppvaluepXIpXJ = 0
    ppGpXIpXJ = (xIeJeIe->pvaluepXI()->transposeTimesFullRow(xIeJeIe->pvaluepXJ()));
    ppGpXIpXJ = ppGpXIpXJ->plusFullMatrix(yIeJeIe->pvaluepXI()->transposeTimesFullRow(yIeJeIe->pvaluepXJ()));
    ppGpXIpXJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpEIpXJ()
{
    ppGpEIpXJ = (xIeJeIe->pvaluepEI()->transposeTimesFullRow(xIeJeIe->pvaluepXJ()));
    ppGpEIpXJ = ppGpEIpXJ->plusFullMatrix(xIeJeIe->ppvaluepEIpXJ()->times(xIeJeIe->value()));
    ppGpEIpXJ = ppGpEIpXJ->plusFullMatrix(yIeJeIe->pvaluepEI()->transposeTimesFullRow(yIeJeIe->pvaluepXJ()));
    ppGpEIpXJ = ppGpEIpXJ->plusFullMatrix(yIeJeIe->ppvaluepEIpXJ()->times(yIeJeIe->value()));
    ppGpEIpXJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpXJpXJ()
{
    //xIeJeIe ppvaluepXJpXJ = 0
    //yIeJeIe ppvaluepXJpXJ = 0
    ppGpXJpXJ = (xIeJeIe->pvaluepXJ()->transposeTimesFullRow(xIeJeIe->pvaluepXJ()));
    ppGpXJpXJ = ppGpXJpXJ->plusFullMatrix(yIeJeIe->pvaluepXJ()->transposeTimesFullRow(yIeJeIe->pvaluepXJ()));
    ppGpXJpXJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpXIpEJ()
{
    //xIeJeIe ppvaluepXIpEJ = 0
    //yIeJeIe ppvaluepXIpEJ = 0
    ppGpXIpEJ = (xIeJeIe->pvaluepXI()->transposeTimesFullRow(xIeJeIe->pvaluepEJ()));
    ppGpXIpEJ = ppGpXIpEJ->plusFullMatrix(yIeJeIe->pvaluepXI()->transposeTimesFullRow(yIeJeIe->pvaluepEJ()));
    ppGpXIpEJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpEIpEJ()
{
    ppGpEIpEJ = (xIeJeIe->pvaluepEI()->transposeTimesFullRow(xIeJeIe->pvaluepEJ()));
    ppGpEIpEJ = ppGpEIpEJ->plusFullMatrix(xIeJeIe->ppvaluepEIpEJ()->times(xIeJeIe->value()));
    ppGpEIpEJ = ppGpEIpEJ->plusFullMatrix(yIeJeIe->pvaluepEI()->transposeTimesFullRow(yIeJeIe->pvaluepEJ()));
    ppGpEIpEJ = ppGpEIpEJ->plusFullMatrix(yIeJeIe->ppvaluepEIpEJ()->times(yIeJeIe->value()));
    ppGpEIpEJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpXJpEJ()
{
    //xIeJeIe ppvaluepXJpEJ = 0
    //yIeJeIe ppvaluepXJpEJ = 0
    ppGpXJpEJ = (xIeJeIe->pvaluepXJ()->transposeTimesFullRow(xIeJeIe->pvaluepEJ()));
    ppGpXJpEJ = ppGpXJpEJ->plusFullMatrix(yIeJeIe->pvaluepXJ()->transposeTimesFullRow(yIeJeIe->pvaluepEJ()));
    ppGpXJpEJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::calcppGpEJpEJ()
{
    ppGpEJpEJ = (xIeJeIe->pvaluepEJ()->transposeTimesFullRow(xIeJeIe->pvaluepEJ()));
    ppGpEJpEJ = ppGpEJpEJ->plusFullMatrix(xIeJeIe->ppvaluepEJpEJ()->times(xIeJeIe->value()));
    ppGpEJpEJ = ppGpEJpEJ->plusFullMatrix(yIeJeIe->pvaluepEJ()->transposeTimesFullRow(yIeJeIe->pvaluepEJ()));
    ppGpEJpEJ = ppGpEJpEJ->plusFullMatrix(yIeJeIe->ppvaluepEJpEJ()->times(yIeJeIe->value()));
    ppGpEJpEJ->magnifySelf(2.0);
}

void DistancexyConstraintIeJe::assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian)
{
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    const std::array<std::array<FMatDsptr,4>,4> blocks={{
        {ppGpXIpXI,ppGpXIpEI,ppGpXIpXJ,ppGpXIpEJ},
        {nullptr,ppGpEIpEI,ppGpEIpXJ,ppGpEIpEJ},
        {nullptr,nullptr,ppGpXJpXJ,ppGpXJpEJ},
        {nullptr,nullptr,nullptr,ppGpEJpEJ}
    }};
    // Assemble endpoint roles separately so shared-body contributions accumulate.
    for (size_t a=0;a<4;++a) {
        if (a>=2 && !hasJ) continue;
        if (row) mat->atijplusFullRow(iG,indices[a],gradient[a]);
        if (transpose) mat->atijplusFullColumn(indices[a],iG,gradient[a]->transpose());
        if (hessian) for (size_t b=a;b<4;++b) {
            if ((b>=2 && !hasJ) || !blocks[a][b]) continue;
            const auto scaled=blocks[a][b]->times(lam);
            mat->atijplusFullMatrix(indices[a],indices[b],scaled);
            if (a!=b) mat->atijplusTransposeFullMatrix(indices[b],indices[a],scaled);
        }
    }
}
