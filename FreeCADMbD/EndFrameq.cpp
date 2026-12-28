/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
#include "EndFrameq.h"
#include "EulerParameters.h"

#include <memory>

#include "EndFrameq.h"
#include "EndFrameqt.h"
#include "FrameProducts.h"
#include "Variable.h"
#include "MarkerFrameq.h"
#include "EndFrameqccq.h"
#include "EndFrameccq.h"
#include "SpatialContainerFrame.h"

using namespace MbD;

std::shared_ptr<EndFrameq> EndFrameq::With()
{
    auto inst = std::make_shared<EndFrameq>();
    inst->initialize();
    return inst;
}

std::shared_ptr<EndFrameq> EndFrameq::With(const std::string &str)
{
    auto inst = std::make_shared<EndFrameq>(str);
    inst->initialize();
    return inst;
}

void EndFrameq::initialize()
{
    prOeOpE = FullMatrix<double>::With(3, 4);
    pprOeOpEpE = std::make_shared<FullMatrix<FColDsptr>>(4, 4);
    pAOepE = std::make_shared<FullColumn<FMatDsptr>>(4);
    ppAOepEpE = std::make_shared<FullMatrix<FMatDsptr>>(4, 4);
}

void EndFrameq::initializeGlobally()
{
    // rOeO = rOmO + aAOm*rmem
    // aAOe = aAOm*aAme;
    auto mkrFrmqc = static_cast<MarkerFrameq *>(markerFrame);
    for (size_t i = 0; i < 4; i++)
    {
        for (size_t j = 0; j < 4; j++)
        {
            auto pprOmOpEipEj = mkrFrmqc->pprOmOpEpE->at(i)->at(j);
            auto ppAOmpEipEj = mkrFrmqc->ppAOmpEpE->at(i)->at(j);
            pprOeOpEpE->atijput(i, j, pprOmOpEipEj->plusFullColumn(ppAOmpEipEj->timesFullColumn(rmem)));
            ppAOepEpE->atijput(i, j, ppAOmpEipEj->timesFullMatrix(aAme));
        }
    }
}

void EndFrameq::initEndFrameqt()
{
    if (has_s()) throw SimulationStoppingError("Prescribed time motion of a contact frame is not supported.");
    endFrameqt = EndFrameqt::With(name.data());
    endFrameqt->prOeOpE = prOeOpE;
    endFrameqt->pprOeOpEpE = pprOeOpEpE;
    endFrameqt->pAOepE = pAOepE;
    endFrameqt->ppAOepEpE = ppAOepEpE;
    endFrameqt->setMarkerFrame(markerFrame);
}

FMatFColDsptr EndFrameq::ppAjOepEpE(size_t jj) const
{
    auto answer = std::make_shared<FullMatrix<FColDsptr>>(4, 4);
    for (size_t i = 0; i < 4; i++)
    {
        auto answeri = answer->at(i);
        auto ppAOepEipE = ppAOepEpE->at(i);
        for (size_t j = i; j < 4; j++)
        {
            answeri->at(j) = ppAOepEipE->at(j)->column(jj);
        }
    }
    answer->symLowerWithUpper();
    return answer;
}

void EndFrameq::simUpdateAll()
{
    // rOeO = rOmO + aAOm*rmem
    // aAOe = aAOm*aAme;
    EndFrame::simUpdateAll();
    auto mkrFrmqc = static_cast<MarkerFrameq *>(markerFrame);
    const auto& originDerivative = mkrFrmqc->prOmOpE;
    const bool direct = detail::frame::reusable(prOeOpE, 4) &&
                        detail::frame::hasShape(originDerivative, 4);
    for (size_t i = 0; i < 4; i++)
    {
        const auto& pAOmpEi = mkrFrmqc->pAOmpE->at(i);
        if (direct && detail::frame::hasShape(pAOmpEi, 3)) {
            for (size_t j = 0; j < 3; ++j)
                prOeOpE->at(j)->at(i) = originDerivative->at(j)->at(i) +
                                        pAOmpEi->at(j)->timesFullColumn(rmem.get());
        } else {
            auto column = originDerivative->column(i);
            prOeOpE->atijputFullColumn(0, i, column->plusFullColumn(pAOmpEi->timesFullColumn(rmem)));
        }
        detail::frame::updateRotation(pAOepE->at(i), pAOmpEi, aAme);
    }
}

FMatDsptr EndFrameq::pAjOepE(size_t jj) const
{
    auto answer = FullMatrix<double>::With(3, 4);
    for (size_t i = 0; i < 3; i++)
    {
        auto answeri = answer->at(i);
        for (size_t j = 0; j < 4; j++)
        {
            auto pAOepEj = pAOepE->at(j);
            auto answerij = pAOepEj->at(i)->at(jj);
            answeri->atiput(j, answerij);
        }
    }
    return answer;
}

FMatDsptr EndFrameq::pAjOepET(size_t axis) const
{
    auto answer = FullMatrix<double>::With(4, 3);
    for (size_t i = 0; i < 4; i++)
    {
        auto answeri = answer->at(i);
        auto pAOepEi = pAOepE->at(i);
        for (size_t j = 0; j < 3; j++)
        {
            auto answerij = pAOepEi->at(j)->at(axis);
            answeri->at(j) = answerij;
        }
    }
    return answer;
}

FMatDsptr EndFrameq::ppriOeOpEpE(size_t ii) const
{
    auto answer = FullMatrix<double>::With(4, 4);
    for (size_t i = 0; i < 4; i++)
    {
        auto answeri = answer->at(i);
        auto pprOeOpEipE = pprOeOpEpE->at(i);
        for (size_t j = 0; j < 4; j++)
        {
            auto answerij = pprOeOpEipE->at(j)->at(ii);
            answeri->at(j) = answerij;
        }
    }
    return answer;
}

size_t EndFrameq::iqX() const
{
    return static_cast<MarkerFrameq *>(markerFrame)->iqX();
}

size_t EndFrameq::iqE() const
{
    return static_cast<MarkerFrameq *>(markerFrame)->iqE();
}

FRowDsptr EndFrameq::priOeOpE(size_t i) const
{
    return prOeOpE->at(i);
}

FColDsptr EndFrameq::qXdot()
{
    return static_cast<MarkerFrameq *>(markerFrame)->qXdot();
}

std::shared_ptr<EulerParametersDot<double>> EndFrameq::qEdot()
{
    return static_cast<MarkerFrameq *>(markerFrame)->qEdot();
}

FColDsptr EndFrameq::qXddot()
{
    return static_cast<MarkerFrameq *>(markerFrame)->qXddot();
}

FColDsptr EndFrameq::qEddot()
{
    return static_cast<MarkerFrameq *>(markerFrame)->qEddot();
}

FColDsptr EndFrameq::rpep()
{
    auto mkrFrmqc = static_cast<MarkerFrameq *>(markerFrame);
    auto rpmp = mkrFrmqc->rpmp;
    auto aApm = mkrFrmqc->aApm;
    auto rpep = rpmp->plusFullColumn(aApm->timesFullColumn(rmem));
    return rpep;
}

FColFMatDsptr EndFrameq::pAOppE()
{
    return static_cast<MarkerFrameq *>(markerFrame)->pAOppE();
}

FMatDsptr EndFrameq::aBOp() const
{
    return static_cast<MarkerFrameq *>(markerFrame)->aBOp();
}

bool EndFrameq::isEndFrameq()
{
    return true;
}

FMatDsptr EndFrameq::pvOeOpE()
{
    const auto derivatives = getPartFrame()->pAdotOppE();
    const auto offset = rpep();
    auto result = FullMatrix<double>::With(3,4);
    for (size_t i = 0; i < 4; ++i)
        result->atijputFullColumn(0,i,derivatives->at(i)->timesFullColumn(offset));
    if (const auto explicitMotion = getpprOeOpEpt())
        for (size_t k = 0; k < 3; ++k)
            for (size_t i = 0; i < 4; ++i)
                result->at(k)->at(i) += explicitMotion->at(k)->at(i);
    return result;
}

FColDsptr EndFrameq::omeOeO()
{
    return EndFrame::omeOeO();
}

FMatDsptr EndFrameq::pomeOeOpE()
{
    auto result = markerFrame->pomeOmOpE();
    if (const auto explicitRotation = getpAOept()) {
        const auto mixedRotation = getppAOepEpt();
        const auto orientation = getpAOepE();
        for (size_t i = 0; i < 4; ++i) {
            // Differentiate the same spin matrix used by omeOeO():
            // d[(partial A/partial t)*A^T]/dE_i.
            const auto spinDerivative = mixedRotation->at(i)->timesTransposeFullMatrix(aAOe)
                ->plusFullMatrix(explicitRotation->timesTransposeFullMatrix(orientation->at(i)));
            result->at(0)->at(i) += (spinDerivative->at(2)->at(1)-spinDerivative->at(1)->at(2))/2;
            result->at(1)->at(i) += (spinDerivative->at(0)->at(2)-spinDerivative->at(2)->at(0))/2;
            result->at(2)->at(i) += (spinDerivative->at(1)->at(0)-spinDerivative->at(0)->at(1))/2;
        }
    }
    return result;
}

FMatDsptr EndFrameq::pomeOeOpEdot()
{
    return static_cast<MarkerFrameq *>(markerFrame)->pomeOmOpEdot();
}

EndFrmsptr EndFrameq::followEndFrame(EndFrmsptr)
{
    throw SimulationStoppingError("Following end-frame kinematics is not implemented.");
}

bool EndFrameq::has_qX() const
{
    return true;
}

FMatDsptr EndFrameq::getprOeOpE() const
{
    return prOeOpE;
}

FMatFColDsptr EndFrameq::getpprOeOpEpE() const
{
    return pprOeOpEpE;
}

FMatDsptr EndFrameq::pAOepEtimesFullColumn(FColDsptr col) const
{
    auto answer = FullMatrix<double>::With(3, 4);
    for (size_t j = 0; j < 4; j++)
    {
        auto pAOepEj = pAOepE->at(j);
        auto answerCol = pAOepEj->timesFullColumn(col);
        answer->atijputFullColumn(0, j, answerCol);
    }
    return answer;
}

FMatDsptr EndFrameq::pAOeTpEtimesFullColumn(FColDsptr col) const
{
    auto answer = FullMatrix<double>::With(3, 4);
    for (size_t j = 0; j < 4; j++)
    {
        auto pAOepEj = pAOepE->at(j);
        auto answerCol = pAOepEj->transposeTimesFullColumn(col);
        answer->atijputFullColumn(0, j, answerCol);
    }
    return answer;
}

FMatFColDsptr EndFrameq::ppAOeTpEpEtimesFullColumn(FColDsptr col) const
{
    // pprIeJeKepEKpEK = ppAOKeTpEKpEK * rIeJeO
    auto answer = FullMatrix<FColDsptr>::With(4, 4);
    for (size_t i = 0; i < 4; i++)
    {
        auto ppAOepEipE = ppAOepEpE->at(i);
        auto rowi = answer->at(i);
        for (size_t j = 0; j < 4; j++)
        {
            auto ppAOepEipEj = ppAOepEipE->at(j);
            auto answerCol = ppAOepEipEj->transposeTimesFullColumn(col);
            rowi->atiput(j, answerCol);
        }
    }
    return answer;
}

FMatFColDsptr EndFrameq::pAOeTpEtimesFullMatrix(FMatDsptr prIeJeOpq) const
{
    // pprIeJeKepXIpEK = pAOKeTpEK * prIeJeOpXI
    // pprIeJeKepEIpEK = pAOKeTpEK * prIeJeOpEI
    // pprIeJeKepXJpEK = pAOKeTpEK * prIeJeOpXJ
    // pprIeJeKepEJpEK = pAOKeTpEK * prIeJeOpEJ
    auto pAOKepEK = getpAOepE();
    auto m = prIeJeOpq->ncol();
    auto pprIeJeKepqpEK = FullMatrix<FColDsptr>::With(m, 4);
    for (size_t i = 0; i < m; i++)
    {
        auto coli = prIeJeOpq->column(i);
        auto rowi = pprIeJeKepqpEK->at(i);
        for (size_t j = 0; j < 4; j++)
        {
            auto pAOKepEKj = pAOKepEK->at(j);
            auto answerCol = pAOKepEKj->transposeTimesFullColumn(coli);
            rowi->atiput(j, answerCol);
        }
    }
    return pprIeJeKepqpEK;
}
