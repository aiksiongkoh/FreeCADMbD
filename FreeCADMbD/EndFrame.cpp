/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <assert.h>
#include <cmath>
#include <memory>

#include "EndFrame.h"
#include "SpatialContainerFrame.h"
#include "MarkerFrame.h"
#include "FrameProducts.h"
#include "MarkerFrameq.h"
#include "EndFrameq.h"
#include "EndFramet.h"
#include "SimulationStoppingError.h"

using namespace MbD;

EndFrmsptr EndFrame::With()
{
    auto inst = std::make_shared<EndFrame>();
    inst->initialize();
    return inst;
}

EndFrmsptr EndFrame::With(const std::string &str)
{
    auto inst = std::make_shared<EndFrame>(str);
    inst->initialize();
    return inst;
}

void EndFrame::initialize()
{
    // Do nothing.
}

FMatDsptr EndFrame::aAeO() const
{
    return aAOe->transpose();
}

System *EndFrame::root()
{
    return markerFrame->root();
}

void EndFrame::setMarkerFrame(MarkerFrame *markerFrm)
{
    markerFrame = markerFrm;
}

MarkerFrame *EndFrame::getMarkerFrame() const
{
    return markerFrame;
}

std::optional<double> EndFrame::inputMarkerOffset() const
{
    // The marker origin is available before the end-frame world caches are populated.
    const auto* marker = getMarkerFrame();
    if (!marker || !marker->rpmp) return std::nullopt;
    const auto& offset = *marker->rpmp;
    if (offset.size() != 3)
        throw SimulationStoppingError("Marker '" + marker->name + "' requires a three-component offset.");
    return std::hypot(offset.at(0), offset.at(1), offset.at(2));
}

void EndFrame::initEndFrameqt()
{
    if (has_s()) throw SimulationStoppingError("Prescribed time motion of a contact frame is not supported.");
    endFramet = EndFramet::With(name.data());
    endFramet->setMarkerFrame(markerFrame);
}

void EndFrame::simUpdateAll()
{
    if (contactState_) contactState_->updateLocalFrame();
    // rOeO = rOmO + aAOm*rmem; aAOe = aAOm*aAme;
    detail::frame::updatePosition(rOeO, markerFrame->rOmO, markerFrame->aAOm, rmem);
    detail::frame::updateRotation(aAOe, markerFrame->aAOm, aAme);
}

void EndFrame::fillContactEndFrames(std::set<EndFrame *> efrms)
{
}

FColDsptr EndFrame::ieO() const
{
    return aAOe->column(0);
}

FColDsptr EndFrame::jeO() const
{
    return aAOe->column(1);
}

FColDsptr EndFrame::keO() const
{
    return aAOe->column(2);
}

FColDsptr EndFrame::aAjOe(size_t j) const
{
    return aAOe->column(j);
}

void EndFrame::aApm(FMatDsptr mat)
{
    markerFrame->aApm = mat;
}

double EndFrame::riOeO(size_t i) const
{
    return rOeO->at(i);
}

FColDsptr EndFrame::rpmp()
{
    return markerFrame->rpmp;
}

FColDsptr EndFrame::rmeO()
{
    return markerFrame->aAOm->timesFullColumn(rmem);
}

FColDsptr EndFrame::rpep()
{
    return FColDsptr();
}

FColFMatDsptr EndFrame::pAOppE()
{
    return FColFMatDsptr();
}

FMatDsptr EndFrame::aBOp() const
{
    double aE0 = 0.0;
    double aE1 = 0.0;
    double aE2 = 0.0;
    double aE3 = 1.0;
    double mE0 = -aE0;
    double mE1 = -aE1;
    double mE2 = -aE2;
    auto aB = FullMatrix<double>::With(3, 4);
    FRowDsptr aBi;
    aBi = aB->at(0);
    aBi->at(0) = aE3;
    aBi->at(1) = mE2;
    aBi->at(2) = aE1;
    aBi->at(3) = mE0;
    aBi = aB->at(1);
    aBi->at(0) = aE2;
    aBi->at(1) = aE3;
    aBi->at(2) = mE0;
    aBi->at(3) = mE1;
    aBi = aB->at(2);
    aBi->at(0) = mE1;
    aBi->at(1) = aE0;
    aBi->at(2) = aE3;
    aBi->at(3) = mE2;

    return aB;
}

FMatDsptr EndFrame::getaBOp() const
{
    return aBOp();
}

void EndFrame::validateCopyEndFrameq() const
{
    if (has_s()) throw SimulationStoppingError("Copying a contact frame as a fixed-offset frame would lose its parameters.");
    if (!dynamic_cast<MarkerFrameq*>(markerFrame))
        throw SimulationStoppingError("Copying as EndFrameq requires a body-dependent marker frame.");
}

std::shared_ptr<EndFrameq> EndFrame::newCopyEndFrameq()
{
    validateCopyEndFrameq();
    auto eFrm = EndFrameq::With();
    eFrm->rmem = rmem->copy();
    eFrm->aAme = aAme->copy();
    markerFrame->addEndFrame(eFrm);
    return eFrm;
}

EndFrmsptr EndFrame::followEndFrame(EndFrmsptr frmi)
{
    throw SimulationStoppingError("Fixed eFrm cannot move to follow.");
}

bool EndFrame::isEndFrameq()
{
    return false;
}

SpatialContainerFrame *EndFrame::getPartFrame() const
{
    return markerFrame->getPartFrame();
}

std::shared_ptr<EulerParameters<double>> EndFrame::qEOe() const
{
    return aAOe->asEulerParameters();
}

FColDsptr EndFrame::vOeO() const
{
    auto result = markerFrame->vOmO();
    if (has_qX()) result = result->plusFullColumn(getPartFrame()->aAdotOp()->timesFullColumn(
        markerFrame->aApm->timesFullColumn(rmem)));
    return result;
}

FMatDsptr EndFrame::getprOeOpE() const
{
    return FMatDsptr();
}

FMatFColDsptr EndFrame::getpprOeOpEpE() const
{
    return FMatFColDsptr();
}

FColDsptr EndFrame::getprOeOpt() const
{
    return FColDsptr();
}

FMatDsptr EndFrame::getpprOeOpEpt() const
{
    return FMatDsptr();
}

FColDsptr EndFrame::getpprOeOptpt() const
{
    return FColDsptr();
}

FMatDsptr EndFrame::getpAOept() const
{
    return FMatDsptr();
}

FColFMatDsptr EndFrame::getppAOepEpt() const
{
    return FColFMatDsptr();
}

FMatDsptr EndFrame::getppAOeptpt() const
{
    return FMatDsptr();
}

FMatDsptr EndFrame::pAOepEtimesFullColumn(FColDsptr col) const
{
    return FMatDsptr();
}

FMatDsptr EndFrame::pAOeTpEtimesFullColumn(FColDsptr col) const
{
    return FMatDsptr();
}

FMatFColDsptr EndFrame::ppAOeTpEpEtimesFullColumn(FColDsptr col) const
{
    return FMatFColDsptr();
}

FMatDsptr EndFrame::ppAOeTpEpttimesFullColumn(FColDsptr col) const
{
    return FMatDsptr();
}

FMatFColDsptr EndFrame::pAOeTpEtimesFullMatrix(FMatDsptr mat) const
{
    return FMatFColDsptr();
}

FColDsptr EndFrame::aOeO() const
{
    if (!has_qX()) return FullColumn<double>::With(3,0.0);
    auto result = markerFrame->aOmO();
    if (has_qX()) result = result->plusFullColumn(getPartFrame()->aAddotOp()->timesFullColumn(
        markerFrame->aApm->timesFullColumn(rmem)));
    return result;
}

FMatDsptr EndFrame::pAjOepE(size_t j) const
{
    throw SimulationStoppingError("To be implemented.");
}

FMatDsptr EndFrame::pAjOepET(size_t axis) const
{
    const auto derivatives = getpAOepE();
    if (!derivatives) return nullptr;
    auto answer = FullMatrix<double>::With(4, 3);
    for (size_t i = 0; i < 4; i++)
    {
        auto answeri = answer->at(i);
        auto pAOepEi = derivatives->at(i);
        for (size_t j = 0; j < 3; j++)
        {
            auto answerij = pAOepEi->at(j)->at(axis);
            answeri->at(j) = answerij;
        }
    }
    return answer;
}

FColFMatDsptr EndFrame::getpAOepE() const
{
    return nullptr; // No body orientation coordinates on a stationary frame.
}

FColDsptr EndFrame::omeOeO()
{
    auto result = markerFrame->omeOmO();
    if (const auto explicitRotation = getpAOept()) {
        // The axial vector of (partial A/partial t)*A^T is the
        // prescribed angular velocity expressed in inertial coordinates.
        const auto spin = explicitRotation->timesTransposeFullMatrix(aAOe);
        result = result->plusFullColumn(std::make_shared<FullColumn<double>>(
            ListD{(spin->at(2)->at(1)-spin->at(1)->at(2))/2,
                  (spin->at(0)->at(2)-spin->at(2)->at(0))/2,
                  (spin->at(1)->at(0)-spin->at(0)->at(1))/2}));
    }
    return result;
}

std::unique_ptr<ContactFrameState> EndFrame::scaledContactState(const Units& units) const
{
    return contactState().nondimensionalized(units);
}

void EndFrame::installContactState(std::unique_ptr<ContactFrameState> state)
{
    contactState_ = std::move(state);
    contactState_->updateLocalFrame();
}

ContactFrameState& EndFrame::contactState() const
{
    if (!contactState_) throw SimulationStoppingError("This end frame has no contact parameters.");
    return *contactState_;
}
void EndFrame::prePosIC()
{
    if (contactState_) contactState_->prePosIC();
    Item::prePosIC();
}
void EndFrame::prePosKine() { prePosIC(); }
void EndFrame::preStatic()
{
    if (contactState_) contactState_->preStatic();
    Item::preStatic();
}
void EndFrame::preAccIC()
{
    if (contactState_) contactState_->preAccIC();
    Item::preAccIC();
}
void EndFrame::postPosIC() { if (contactState_) contactState_->postPosIC(); }
void EndFrame::postDynStep() { if (contactState_) contactState_->postDynStep(); }
void EndFrame::postDynOutput() { simUpdateAll(); }
