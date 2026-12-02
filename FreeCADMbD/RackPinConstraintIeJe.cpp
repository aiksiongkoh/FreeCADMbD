/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "RackPinConstraintIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

#include <array>

using namespace MbD;

std::shared_ptr<RackPinConstraintIeJe> RackPinConstraintIeJe::With()
{
    auto inst = std::make_shared<RackPinConstraintIeJe>();
    inst->initialize();
    return inst;
}

std::shared_ptr<RackPinConstraintIeJe> RackPinConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = std::make_shared<RackPinConstraintIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void RackPinConstraintIeJe::postStaticIteration()
{
    xIeJeIe->postStaticIteration();
    thezIeJe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void RackPinConstraintIeJe::preStatic()
{
    xIeJeIe->preStatic();
    thezIeJe->preStatic();
    ConstraintIeJe::preStatic();
}

void RackPinConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s() ||
        !std::dynamic_pointer_cast<EndFrameq>(eFrmI) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmI) || !eFrmJ->has_qX())
        throw SimulationStoppingError("RackPinConstraintIeJe received an unsupported end-frame combination.");
    ConstraintIeJe::initialize();
    initxIeJeIe();
    initthezIeJe();
}

void RackPinConstraintIeJe::simUpdateAll()
{
    auto x = xIeJeIe->value();
    auto thez = thezIeJe->value();
    aG = x + (pitchRadius * thez) - aConstant;
    calcpGpXI();
    calcpGpEI();
    calcppGpXIpEI();
    calcppGpEIpEI();
    calcpGpXJ();
    calcpGpEJ();
    calcppGpEIpXJ();
    calcppGpEIpEJ();
    calcppGpEJpEJ();
}

void RackPinConstraintIeJe::initxIeJeIe()
{
    xIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, 0);
    xIeJeIe->owner = this;
}

void RackPinConstraintIeJe::initthezIeJe()
{
    thezIeJe = AngleZIeJe::With(eFrmI, eFrmJ);
    thezIeJe->owner = this;
}

void RackPinConstraintIeJe::initializeGlobally()
{
    xIeJeIe->initializeGlobally();
    thezIeJe->initializeGlobally();
}

void RackPinConstraintIeJe::initializeLocally()
{
    xIeJeIe->initializeLocally();
    thezIeJe->initializeLocally();
}

void RackPinConstraintIeJe::useUniqueDispIeJeO()
{
    ConstraintIeJe::useUniqueDispIeJeO();
    xIeJeIe->useUniqueDispIeJeO();
    thezIeJe->useUniqueDispIeJeO();
}

void RackPinConstraintIeJe::useUniqueDispIeJeKe()
{
    ConstraintIeJe::useUniqueDispIeJeKe();
    xIeJeIe->useUniqueDispIeJeKe();
    thezIeJe->useUniqueDispIeJeKe();
}

void RackPinConstraintIeJe::postInput()
{
    xIeJeIe->postInput();
    thezIeJe->postInput();
    if (aConstant == std::numeric_limits<double>::min())
    {
        aConstant = xIeJeIe->value() + (pitchRadius * thezIeJe->value());
    }
    ConstraintIeJe::postInput();
}

void RackPinConstraintIeJe::postPosICIteration()
{
    xIeJeIe->postPosICIteration();
    thezIeJe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void RackPinConstraintIeJe::preAccIC()
{
    xIeJeIe->preAccIC();
    thezIeJe->preAccIC();
    ConstraintIeJe::preAccIC();
}

void RackPinConstraintIeJe::prePosIC()
{
    xIeJeIe->prePosIC();
    thezIeJe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void RackPinConstraintIeJe::preVelIC()
{
    xIeJeIe->preVelIC();
    thezIeJe->preVelIC();
    ConstraintIeJe::preVelIC();
}

void RackPinConstraintIeJe::postDynPredictor()
{
    xIeJeIe->postDynPredictor();
    thezIeJe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void RackPinConstraintIeJe::postDynCorrectorIteration()
{
    xIeJeIe->postDynCorrectorIteration();
    thezIeJe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void RackPinConstraintIeJe::preDynOutput()
{
    xIeJeIe->preDynOutput();
    thezIeJe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void RackPinConstraintIeJe::postDynOutput()
{
    xIeJeIe->postDynOutput();
    thezIeJe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

std::string RackPinConstraintIeJe::constraintSpec()
{
    return "RackPinConstraintIeJe";
}

void RackPinConstraintIeJe::addToJointForceI(FColDsptr col)
{
    //aFIeO = lam * pGpXI
    col->equalSelfPlusFullVectortimes(pGpXI, lam);
}

void RackPinConstraintIeJe::addToJointTorqueI(FColDsptr col)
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

void RackPinConstraintIeJe::calcpGpEI()
{
    pGpEI = xIeJeIe->pvaluepEI()->plusFullRow(thezIeJe->pvaluepEI()->times(pitchRadius));
}

void RackPinConstraintIeJe::calcpGpXI()
{
    pGpXI = xIeJeIe->pvaluepXI();
}

void RackPinConstraintIeJe::calcppGpEIpEI()
{
    ppGpEIpEI = xIeJeIe->ppvaluepEIpEI()
        ->plusFullMatrix(thezIeJe->ppvaluepEIpEI()->times(pitchRadius));
}

void RackPinConstraintIeJe::calcppGpXIpEI()
{
    ppGpXIpEI = xIeJeIe->ppvaluepXIpEI();
}

void RackPinConstraintIeJe::fillAccICIterError(FColDsptr col)
{
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    const std::array<std::array<FMatDsptr,4>,4> blocks={{
        {nullptr,ppGpXIpEI,nullptr,nullptr},
        {nullptr,ppGpEIpEI,ppGpEIpXJ,ppGpEIpEJ},
        {nullptr,nullptr,nullptr,nullptr},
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

void RackPinConstraintIeJe::fillPosICError(FColDsptr col)
{
    ConstraintIeJe::fillPosICError(col);
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    for (size_t a=0;a<4;++a) if (a<2 || hasJ) col->atiplusFullVectortimes(indices[a],gradient[a],lam);
}

void RackPinConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,true);
}

void RackPinConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,false);
}

void RackPinConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,false);
}

void RackPinConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqXI=eFrmI->iqX(); iqEI=eFrmI->iqE();
    iqXJ=eFrmJ->has_qX() ? eFrmJ->iqX() : SIZE_MAX;
    iqEJ=eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
}

void RackPinConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,true);
}

void RackPinConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat,false,true,false);
}

void RackPinConstraintIeJe::calcpGpEJ()
{
    pGpEJ = xIeJeIe->pvaluepEJ()->plusFullRow(thezIeJe->pvaluepEJ()->times(pitchRadius));
}

void RackPinConstraintIeJe::calcpGpXJ()
{
    pGpXJ = xIeJeIe->pvaluepXJ();
}

void RackPinConstraintIeJe::calcppGpEIpEJ()
{
    ppGpEIpEJ = xIeJeIe->ppvaluepEIpEJ()
        ->plusFullMatrix(thezIeJe->ppvaluepEIpEJ()->times(pitchRadius));
}

void RackPinConstraintIeJe::calcppGpEIpXJ()
{
    ppGpEIpXJ = xIeJeIe->ppvaluepEIpXJ();
}

void RackPinConstraintIeJe::calcppGpEJpEJ()
{
    ppGpEJpEJ = xIeJeIe->ppvaluepEJpEJ()
        ->plusFullMatrix(thezIeJe->ppvaluepEJpEJ()->times(pitchRadius));
}

void RackPinConstraintIeJe::assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian)
{
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    const std::array<std::array<FMatDsptr,4>,4> blocks={{
        {nullptr,ppGpXIpEI,nullptr,nullptr},
        {nullptr,ppGpEIpEI,ppGpEIpXJ,ppGpEIpEJ},
        {nullptr,nullptr,nullptr,nullptr},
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
