/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DistanceConstraintIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

#include <array>

using namespace MbD;

std::shared_ptr<DistanceConstraintIeJe> DistanceConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = std::make_shared<DistanceConstraintIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void DistanceConstraintIeJe::postStaticIteration()
{
    distIeJe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void DistanceConstraintIeJe::preStatic()
{
    distIeJe->preStatic();
    ConstraintIeJe::preStatic();
}

void DistanceConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s() ||
        !std::dynamic_pointer_cast<EndFrameq>(eFrmI) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmJ) ||
        (std::dynamic_pointer_cast<EndFrameqt>(eFrmI) && !eFrmJ->has_qX()))
        throw SimulationStoppingError("DistanceConstraintIeJe received an unsupported end-frame combination.");
    ConstraintIeJe::initialize();
    init_distIeJe();
}

void DistanceConstraintIeJe::simUpdateAll()
{
    // aG = rIeJe - C;
    aG = distIeJe->value() - aConstant;
    pGpXI = distIeJe->pvaluepXI();
    pGpEI = distIeJe->pvaluepEI();
    ppGpXIpXI = distIeJe->ppvaluepXIpXI();
    ppGpXIpEI = distIeJe->ppvaluepXIpEI();
    ppGpEIpEI = distIeJe->ppvaluepEIpEI();
    if (eFrmJ->has_qX()) {
        pGpXJ = distIeJe->pvaluepXJ();
        pGpEJ = distIeJe->pvaluepEJ();
        ppGpXIpXJ = distIeJe->ppvaluepXIpXJ();
        ppGpEIpXJ = distIeJe->ppvaluepEIpXJ();
        ppGpXJpXJ = distIeJe->ppvaluepXJpXJ();
        ppGpXIpEJ = distIeJe->ppvaluepXIpEJ();
        ppGpEIpEJ = distIeJe->ppvaluepEIpEJ();
        ppGpXJpEJ = distIeJe->ppvaluepXJpEJ();
        ppGpEJpEJ = distIeJe->ppvaluepEJpEJ();
    }
}

void DistanceConstraintIeJe::init_distIeJe()
{
    distIeJe = DistIeJe::With(eFrmI, eFrmJ);
    distIeJe->owner = this;
}

void DistanceConstraintIeJe::initializeGlobally()
{
    distIeJe->initializeGlobally();
}

void DistanceConstraintIeJe::initializeLocally()
{
    distIeJe->initializeLocally();
}

void MbD::DistanceConstraintIeJe::useUniqueDispIeJeO()
{
    ConstraintIeJe::useUniqueDispIeJeO();
    distIeJe->useUniqueDispIeJeO();
}

void MbD::DistanceConstraintIeJe::useUniqueDispIeJeKe()
{
    ConstraintIeJe::useUniqueDispIeJeKe();
    distIeJe->useUniqueDispIeJeKe();
}

void DistanceConstraintIeJe::postInput()
{
    distIeJe->postInput();
    ConstraintIeJe::postInput();
}

void DistanceConstraintIeJe::postPosICIteration()
{
    distIeJe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void DistanceConstraintIeJe::preAccIC()
{
    distIeJe->preAccIC();
    ConstraintIeJe::preAccIC();
    if (std::dynamic_pointer_cast<EndFrameqt>(eFrmI)) {
        ppGpXIpt = distIeJe->ppvaluepXIpt();
        ppGpEIpt = distIeJe->ppvaluepEIpt();
        ppGpXJpt = distIeJe->ppvaluepXJpt();
        ppGpEJpt = distIeJe->ppvaluepEJpt();
        ppGptpt = distIeJe->ppvalueptpt();
    }
    else {
        ppGpXIpt.reset();
        ppGpEIpt.reset();
        ppGpXJpt.reset();
        ppGpEJpt.reset();
        ppGptpt = 0.0;
    }
}

void DistanceConstraintIeJe::prePosIC()
{
    distIeJe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void DistanceConstraintIeJe::preVelIC()
{
    distIeJe->preVelIC();
    ConstraintIeJe::preVelIC();
    pGpt = std::dynamic_pointer_cast<EndFrameqt>(eFrmI) ? distIeJe->pvaluept() : 0.0;
}

ConstraintType DistanceConstraintIeJe::type()
{
    return std::dynamic_pointer_cast<EndFrameqt>(eFrmI) ? essential : displacement;
}

void DistanceConstraintIeJe::postDynPredictor()
{
    distIeJe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void DistanceConstraintIeJe::postDynCorrectorIteration()
{
    distIeJe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void DistanceConstraintIeJe::preDynOutput()
{
    distIeJe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void DistanceConstraintIeJe::postDynOutput()
{
    distIeJe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void DistanceConstraintIeJe::addToJointForceI(FColDsptr col)
{
    //aFIeO = lam * pGpXI
    col->equalSelfPlusFullVectortimes(pGpXI, lam);
}

void DistanceConstraintIeJe::addToJointTorqueI(FColDsptr col)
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

void DistanceConstraintIeJe::fillAccICIterError(FColDsptr col)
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
    // MbDDistanceConstraintIqctJqc: the total second derivative also includes
    // 2*G_qt*qdot + G_tt for the explicitly prescribed I frame.
    const bool prescribed = bool(std::dynamic_pointer_cast<EndFrameqt>(eFrmI));
    const std::array<FRowDsptr,4> mixedTime={ppGpXIpt,ppGpEIpt,ppGpXJpt,ppGpEJpt};
    double sum=prescribed ? ppGptpt : 0.0;
    for (size_t a=0;a<4;++a) {
        if (a>=2 && !hasJ) continue;
        col->atiplusFullVectortimes(indices[a],gradient[a],lam);
        sum+=gradient[a]->timesFullColumn(accelerations[a]);
        if (prescribed) sum+=2.0*mixedTime[a]->timesFullColumn(rates[a]);
        for (size_t b=a;b<4;++b) {
            if ((b>=2 && !hasJ) || !blocks[a][b]) continue;
            sum+=(a==b ? 1.0 : 2.0)*rates[a]->transposeTimesFullColumn(blocks[a][b]->timesFullColumn(rates[b]));
        }
    }
    col->atiplusNumber(iG,sum);
}

void DistanceConstraintIeJe::fillPosICError(FColDsptr col)
{
    ConstraintIeJe::fillPosICError(col);
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    for (size_t a=0;a<4;++a) if (a<2 || hasJ) col->atiplusFullVectortimes(indices[a],gradient[a],lam);
}

void DistanceConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,true);
}

void DistanceConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,false);
}

void DistanceConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,false);
}

void DistanceConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqXI=eFrmI->iqX(); iqEI=eFrmI->iqE();
    iqXJ=eFrmJ->has_qX() ? eFrmJ->iqX() : SIZE_MAX;
    iqEJ=eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
}

void DistanceConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,true);
}

void DistanceConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat,false,true,false);
}

std::string DistanceConstraintIeJe::constraintSpec()
{
    return "DistanceConstraintIeJe";
}

void DistanceConstraintIeJe::fillVelICError(FColDsptr col)
{
    if (std::dynamic_pointer_cast<EndFrameqt>(eFrmI)) col->atiminusNumber(iG, pGpt);
}

void DistanceConstraintIeJe::assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian)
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
