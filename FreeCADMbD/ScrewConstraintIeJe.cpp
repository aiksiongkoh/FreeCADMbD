/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <cmath>
#include <numbers>

#include "ScrewConstraintIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

#include <array>

using namespace MbD;

std::shared_ptr<ScrewConstraintIeJe> ScrewConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = std::make_shared<ScrewConstraintIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void ScrewConstraintIeJe::postStaticIteration()
{
    zIeJeIe->postStaticIteration();
    thezIeJe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void ScrewConstraintIeJe::preStatic()
{
    zIeJeIe->preStatic();
    thezIeJe->preStatic();
    ConstraintIeJe::preStatic();
}

void ScrewConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s() ||
        !std::dynamic_pointer_cast<EndFrameq>(eFrmI) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmI) || !eFrmJ->has_qX())
        throw SimulationStoppingError("ScrewConstraintIeJe received an unsupported end-frame combination.");
    ConstraintIeJe::initialize();
    initzIeJeIe();
    initthezIeJe();
}

void ScrewConstraintIeJe::simUpdateAll()
{
    auto z = zIeJeIe->value();
    auto thez = thezIeJe->thez;
    aG = (2.0 * std::numbers::pi * z) - (pitch * thez) - aConstant;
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

void ScrewConstraintIeJe::initzIeJeIe()
{
    zIeJeIe = DispCompiIeJeIe::With(eFrmI, eFrmJ, 2);
    zIeJeIe->owner = this;
}

void ScrewConstraintIeJe::initthezIeJe()
{
    thezIeJe = AngleZIeJe::With(eFrmI, eFrmJ);
    thezIeJe->owner = this;
}

void ScrewConstraintIeJe::initializeGlobally()
{
    zIeJeIe->initializeGlobally();
    thezIeJe->initializeGlobally();
}

void ScrewConstraintIeJe::initializeLocally()
{
    zIeJeIe->initializeLocally();
    thezIeJe->initializeLocally();
}

void ScrewConstraintIeJe::useUniqueDispIeJeO()
{
    ConstraintIeJe::useUniqueDispIeJeO();
    zIeJeIe->useUniqueDispIeJeO();
    thezIeJe->useUniqueDispIeJeO();
}

void ScrewConstraintIeJe::useUniqueDispIeJeKe()
{
    ConstraintIeJe::useUniqueDispIeJeKe();
    zIeJeIe->useUniqueDispIeJeKe();
    thezIeJe->useUniqueDispIeJeKe();
}

void ScrewConstraintIeJe::postInput()
{
    zIeJeIe->postInput();
    thezIeJe->postInput();
    aConstant = (2.0 * std::numbers::pi * zIeJeIe->value()) - (thezIeJe->value() * pitch);
    ConstraintIeJe::postInput();
}

void ScrewConstraintIeJe::postPosICIteration()
{
    zIeJeIe->postPosICIteration();
    thezIeJe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void ScrewConstraintIeJe::preAccIC()
{
    zIeJeIe->preAccIC();
    thezIeJe->preAccIC();
    ConstraintIeJe::preAccIC();
}

void ScrewConstraintIeJe::prePosIC()
{
    zIeJeIe->prePosIC();
    thezIeJe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void ScrewConstraintIeJe::preVelIC()
{
    zIeJeIe->preVelIC();
    thezIeJe->preVelIC();
    ConstraintIeJe::preVelIC();
}

void ScrewConstraintIeJe::postDynPredictor()
{
    zIeJeIe->postDynPredictor();
    thezIeJe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void ScrewConstraintIeJe::postDynCorrectorIteration()
{
    zIeJeIe->postDynCorrectorIteration();
    thezIeJe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void ScrewConstraintIeJe::preDynOutput()
{
    zIeJeIe->preDynOutput();
    thezIeJe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void ScrewConstraintIeJe::postDynOutput()
{
    zIeJeIe->postDynOutput();
    thezIeJe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void ScrewConstraintIeJe::addToJointForceI(FColDsptr col)
{
    //aFIeO = lam * pGpXI
    col->equalSelfPlusFullVectortimes(pGpXI, lam);
}

void ScrewConstraintIeJe::addToJointTorqueI(FColDsptr col)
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

void ScrewConstraintIeJe::calcpGpEI()
{
    pGpEI = zIeJeIe->pvaluepEI()->times(2.0 * std::numbers::pi)->minusFullRow(thezIeJe->pvaluepEI()->times(pitch));
}

void ScrewConstraintIeJe::calcpGpXI()
{
    pGpXI = zIeJeIe->pvaluepXI()->times(2.0 * std::numbers::pi);
}

void ScrewConstraintIeJe::calcppGpEIpEI()
{
    ppGpEIpEI = zIeJeIe->ppvaluepEIpEI()->times(2.0 * std::numbers::pi)
        ->minusFullMatrix(thezIeJe->ppvaluepEIpEI()->times(pitch));
}

void ScrewConstraintIeJe::calcppGpXIpEI()
{
    ppGpXIpEI = zIeJeIe->ppvaluepXIpEI()->times(2.0 * std::numbers::pi);
}

void ScrewConstraintIeJe::fillAccICIterError(FColDsptr col)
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

void ScrewConstraintIeJe::fillPosICError(FColDsptr col)
{
    ConstraintIeJe::fillPosICError(col);
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    for (size_t a=0;a<4;++a) if (a<2 || hasJ) col->atiplusFullVectortimes(indices[a],gradient[a],lam);
}

void ScrewConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,true);
}

void ScrewConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,false);
}

void ScrewConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,false);
}

void ScrewConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqXI=eFrmI->iqX(); iqEI=eFrmI->iqE();
    iqXJ=eFrmJ->has_qX() ? eFrmJ->iqX() : SIZE_MAX;
    iqEJ=eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
}

void ScrewConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,true);
}

void ScrewConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat,false,true,false);
}

std::string ScrewConstraintIeJe::constraintSpec()
{
    return "ScrewConstraintIeJe";
}

void ScrewConstraintIeJe::calcpGpEJ()
{
    pGpEJ = zIeJeIe->pvaluepEJ()->times(2.0 * std::numbers::pi)->minusFullRow(thezIeJe->pvaluepEJ()->times(pitch));
}

void ScrewConstraintIeJe::calcpGpXJ()
{
    pGpXJ = zIeJeIe->pvaluepXJ()->times(2.0 * std::numbers::pi);
}

void ScrewConstraintIeJe::calcppGpEIpEJ()
{
    ppGpEIpEJ = zIeJeIe->ppvaluepEIpEJ()->times(2.0 * std::numbers::pi)
        ->minusFullMatrix(thezIeJe->ppvaluepEIpEJ()->times(pitch));
}

void ScrewConstraintIeJe::calcppGpEIpXJ()
{
    ppGpEIpXJ = zIeJeIe->ppvaluepEIpXJ()->times(2.0 * std::numbers::pi);
}

void ScrewConstraintIeJe::calcppGpEJpEJ()
{
    ppGpEJpEJ = zIeJeIe->ppvaluepEJpEJ()->times(2.0 * std::numbers::pi)
        ->minusFullMatrix(thezIeJe->ppvaluepEJpEJ()->times(pitch));
}

void ScrewConstraintIeJe::assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian)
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
