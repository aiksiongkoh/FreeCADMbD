/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "GearConstraintIeJe.h"
#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

#include <array>

using namespace MbD;

std::shared_ptr<GearConstraintIeJe> GearConstraintIeJe::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    auto inst = std::make_shared<GearConstraintIeJe>(frmi, frmj);
    inst->initialize();
    return inst;
}

void GearConstraintIeJe::postStaticIteration()
{
    orbitIeJe->postStaticIteration();
    orbitJeIe->postStaticIteration();
    ConstraintIeJe::postStaticIteration();
}

void GearConstraintIeJe::preStatic()
{
    orbitIeJe->preStatic();
    orbitJeIe->preStatic();
    ConstraintIeJe::preStatic();
}

void GearConstraintIeJe::initialize()
{
    if (!eFrmI || !eFrmJ || eFrmI->has_s() || eFrmJ->has_s() ||
        !std::dynamic_pointer_cast<EndFrameq>(eFrmI) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFramet>(eFrmJ) ||
        std::dynamic_pointer_cast<EndFrameqt>(eFrmI) || !eFrmJ->has_qX())
        throw SimulationStoppingError("GearConstraintIeJe received an unsupported end-frame combination.");
    ConstraintIeJe::initialize();
    initorbitsIJ();
}

void GearConstraintIeJe::simUpdateAll()
{
    aG = orbitJeIe->value() + (ratio() * orbitIeJe->value()) - aConstant;
    calcpGpXI();
    calcpGpEI();
    calcppGpXIpXI();
    calcppGpXIpEI();
    calcppGpEIpEI();
    calcpGpXJ();
    calcpGpEJ();
    calcppGpXIpXJ();
    calcppGpXIpEJ();
    calcppGpEIpXJ();
    calcppGpEIpEJ();
    calcppGpXJpXJ();
    calcppGpXJpEJ();
    calcppGpEJpEJ();
}

void GearConstraintIeJe::initializeGlobally()
{
    orbitIeJe->initializeGlobally();
    orbitJeIe->initializeGlobally();
}

void GearConstraintIeJe::initializeLocally()
{
    orbitIeJe->initializeLocally();
    orbitJeIe->initializeLocally();
}

void GearConstraintIeJe::useUniqueDispIeJeO()
{
    ConstraintIeJe::useUniqueDispIeJeO();
    orbitIeJe->useUniqueDispIeJeO();
    orbitJeIe->useUniqueDispIeJeO();
}

void GearConstraintIeJe::useUniqueDispIeJeKe()
{
    ConstraintIeJe::useUniqueDispIeJeKe();
    orbitIeJe->useUniqueDispIeJeKe();
    orbitJeIe->useUniqueDispIeJeKe();
}

void GearConstraintIeJe::initorbitsIJ()
{
    orbitIeJe = OrbitAngleZIeJe::With(eFrmI, eFrmJ);
    orbitIeJe->owner = this;
    orbitJeIe = OrbitAngleZIeJe::With(eFrmJ, eFrmI);
    orbitJeIe->owner = this;
}

void GearConstraintIeJe::postInput()
{
    orbitIeJe->postInput();
    orbitJeIe->postInput();
    if (aConstant == std::numeric_limits<double>::min())
    {
        aConstant = orbitJeIe->value() + (ratio() * orbitIeJe->value());
    }
    ConstraintIeJe::postInput();
}

void GearConstraintIeJe::postPosICIteration()
{
    orbitIeJe->postPosICIteration();
    orbitJeIe->postPosICIteration();
    ConstraintIeJe::postPosICIteration();
}

void GearConstraintIeJe::preAccIC()
{
    orbitIeJe->preAccIC();
    orbitJeIe->preAccIC();
    ConstraintIeJe::preAccIC();
}

void GearConstraintIeJe::prePosIC()
{
    orbitIeJe->prePosIC();
    orbitJeIe->prePosIC();
    ConstraintIeJe::prePosIC();
}

void GearConstraintIeJe::preVelIC()
{
    orbitIeJe->preVelIC();
    orbitJeIe->preVelIC();
    ConstraintIeJe::preVelIC();
}

double GearConstraintIeJe::ratio()
{
    return radiusI / radiusJ;
}

void GearConstraintIeJe::postDynPredictor()
{
    orbitIeJe->postDynPredictor();
    orbitJeIe->postDynPredictor();
    ConstraintIeJe::postDynPredictor();
}

void GearConstraintIeJe::postDynCorrectorIteration()
{
    orbitIeJe->postDynCorrectorIteration();
    orbitJeIe->postDynCorrectorIteration();
    ConstraintIeJe::postDynCorrectorIteration();
}

void GearConstraintIeJe::preDynOutput()
{
    orbitIeJe->preDynOutput();
    orbitJeIe->preDynOutput();
    ConstraintIeJe::preDynOutput();
}

void GearConstraintIeJe::postDynOutput()
{
    orbitIeJe->postDynOutput();
    orbitJeIe->postDynOutput();
    ConstraintIeJe::postDynOutput();
}

void GearConstraintIeJe::addToJointForceI(FColDsptr col)
{
    //aFIeO = lam * pGpXI
    col->equalSelfPlusFullVectortimes(pGpXI, lam);
}

void GearConstraintIeJe::addToJointTorqueI(FColDsptr col)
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

void GearConstraintIeJe::calcpGpEI()
{
    pGpEI = orbitJeIe->pvaluepEJ()->plusFullRow(orbitIeJe->pvaluepEI()->times(ratio()));
}

void GearConstraintIeJe::calcpGpXI()
{
    pGpXI = orbitJeIe->pvaluepXJ()->plusFullRow(orbitIeJe->pvaluepXI()->times(ratio()));
}

void GearConstraintIeJe::calcppGpEIpEI()
{
    ppGpEIpEI = orbitJeIe->ppvaluepEJpEJ()->plusFullMatrix(orbitIeJe->ppvaluepEIpEI()->times(ratio()));
}

void GearConstraintIeJe::calcppGpXIpEI()
{
    ppGpXIpEI = orbitJeIe->ppvaluepXJpEJ()->plusFullMatrix(orbitIeJe->ppvaluepXIpEI()->times(ratio()));
}

void GearConstraintIeJe::calcppGpXIpXI()
{
    ppGpXIpXI = orbitJeIe->ppvaluepXJpXJ()->plusFullMatrix(orbitIeJe->ppvaluepXIpXI()->times(ratio()));
}

void GearConstraintIeJe::fillAccICIterError(FColDsptr col)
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

void GearConstraintIeJe::fillPosICError(FColDsptr col)
{
    ConstraintIeJe::fillPosICError(col);
    const std::array<size_t,4> indices={iqXI,iqEI,iqXJ,iqEJ};
    const std::array<FRowDsptr,4> gradient={pGpXI,pGpEI,pGpXJ,pGpEJ};
    const bool hasJ=eFrmJ->has_qX();
    for (size_t a=0;a<4;++a) if (a<2 || hasJ) col->atiplusFullVectortimes(indices[a],gradient[a],lam);
}

void GearConstraintIeJe::fillPosICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,true);
}

void GearConstraintIeJe::fillPosKineJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,false);
}

void GearConstraintIeJe::fillVelICJacob(SpMatDsptr mat)
{
    assembleJacobian(mat,true,true,false);
}

void GearConstraintIeJe::useEquationNumbers()
{
    ConstraintIeJe::useEquationNumbers();
    iqXI=eFrmI->iqX(); iqEI=eFrmI->iqE();
    iqXJ=eFrmJ->has_qX() ? eFrmJ->iqX() : SIZE_MAX;
    iqEJ=eFrmJ->has_qX() ? eFrmJ->iqE() : SIZE_MAX;
}

void GearConstraintIeJe::fillpFpy(SpMatDsptr mat)
{
    assembleJacobian(mat,true,false,true);
}

void GearConstraintIeJe::fillpFpydot(SpMatDsptr mat)
{
    assembleJacobian(mat,false,true,false);
}

std::string GearConstraintIeJe::constraintSpec()
{
    return "GearConstraintIeqJe";
}

void GearConstraintIeJe::calcpGpEJ()
{
    pGpEJ = orbitJeIe->pvaluepEI()->plusFullRow(orbitIeJe->pvaluepEJ()->times(ratio()));
}

void GearConstraintIeJe::calcpGpXJ()
{
    pGpXJ = orbitJeIe->pvaluepXI()->plusFullRow(orbitIeJe->pvaluepXJ()->times(ratio()));
}

void GearConstraintIeJe::calcppGpEIpEJ()
{
    ppGpEIpEJ = orbitJeIe->ppvaluepEIpEJ()->transpose()->plusFullMatrix(orbitIeJe->ppvaluepEIpEJ()->times(ratio()));
}

void GearConstraintIeJe::calcppGpEIpXJ()
{
    ppGpEIpXJ = orbitJeIe->ppvaluepXIpEJ()->transpose()->plusFullMatrix(orbitIeJe->ppvaluepEIpXJ()->times(ratio()));
}

void GearConstraintIeJe::calcppGpEJpEJ()
{
    ppGpEJpEJ = orbitJeIe->ppvaluepEIpEI()->plusFullMatrix(orbitIeJe->ppvaluepEJpEJ()->times(ratio()));
}

void GearConstraintIeJe::calcppGpXIpEJ()
{
    ppGpXIpEJ = orbitJeIe->ppvaluepEIpXJ()->transpose()->plusFullMatrix(orbitIeJe->ppvaluepXIpEJ()->times(ratio()));
}

void GearConstraintIeJe::calcppGpXIpXJ()
{
    ppGpXIpXJ = orbitJeIe->ppvaluepXIpXJ()->transpose()->plusFullMatrix(orbitIeJe->ppvaluepXIpXJ()->times(ratio()));
}

void GearConstraintIeJe::calcppGpXJpEJ()
{
    ppGpXJpEJ = orbitJeIe->ppvaluepXIpEI()->plusFullMatrix(orbitIeJe->ppvaluepXJpEJ()->times(ratio()));
}

void GearConstraintIeJe::calcppGpXJpXJ()
{
    ppGpXJpXJ = orbitJeIe->ppvaluepXIpXI()->plusFullMatrix(orbitIeJe->ppvaluepXJpXJ()->times(ratio()));
}

void GearConstraintIeJe::assembleJacobian(SpMatDsptr mat, bool row, bool transpose, bool hessian)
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
