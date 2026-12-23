/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include <memory>
#include <optional>

#include "CartesianFrame.h"
#include "ContactFrameState.h"
#include "MarkerFrame.h"
#include "FullColumn.h"     //FColDsptr is defined
#include "FullMatrix.h"     //FMatDsptr is defined

namespace MbD {
    class SpatialContainerFrame;
    class EndFrameq;
    class EndFrame;
    class EndFramet;

    class EndFrame : public CartesianFrame
    {
        //markerFrame rOeO aAOe 
    public:
        EndFrame() {}
        EndFrame(const std::string& str) : CartesianFrame(str) {}
        static EndFrmsptr With();
        static EndFrmsptr With(const std::string& str);

        virtual FMatDsptr aAeO() const;
        virtual FColDsptr aAjOe(size_t j) const;
        virtual void aApm(FMatDsptr mat);
        virtual FMatDsptr aBOp() const;
        virtual FMatDsptr getaBOp() const;
        virtual FColDsptr aOeO() const;
        void simUpdateAll() override;
        virtual void fillContactEndFrames(std::set<EndFrame*> efrms);
        virtual EndFrmsptr followEndFrame(EndFrmsptr frmi);
        virtual MarkerFrame* getMarkerFrame() const;
        std::optional<double> inputMarkerOffset() const;
        virtual SpatialContainerFrame* getPartFrame() const;
        virtual FColDsptr ieO() const;
        void initialize() override;
        virtual void initEndFrameqt();
        virtual bool isEndFrameq();
        virtual FColDsptr jeO() const;
        virtual FColDsptr keO() const;
        virtual std::shared_ptr<EndFrameq> newCopyEndFrameq();
        void validateCopyEndFrameq() const;
        virtual FColDsptr omeOeO();
        virtual FColFMatDsptr getpAOepE() const;
        virtual FColFMatDsptr pAOppE();
        virtual FMatDsptr pAjOepE(size_t j) const;
        virtual FMatDsptr pAjOepET(size_t j) const;
        virtual std::shared_ptr<EulerParameters<double>> qEOe() const;
        virtual double riOeO(size_t i) const;
        virtual FColDsptr rmeO();
        System* root() override;
        virtual FColDsptr rpep();
        virtual FColDsptr rpmp();
        virtual void setMarkerFrame(MarkerFrame* markerFrm);
        virtual void setTargetFrame(EndFrmsptr targetFrm) {}
        virtual FColDsptr vOeO() const;
        virtual FMatDsptr getprOeOpE() const;
        virtual FMatFColDsptr getpprOeOpEpE() const;
        virtual FColDsptr getprOeOpt() const;
        virtual FMatDsptr getpprOeOpEpt() const;
        virtual FColDsptr getpprOeOptpt() const;
        virtual FMatDsptr getpAOept() const;
        virtual FColFMatDsptr getppAOepEpt() const;
        virtual FMatDsptr getppAOeptpt() const;
        virtual FMatDsptr pAOepEtimesFullColumn(FColDsptr col) const;
        virtual FMatDsptr pAOeTpEtimesFullColumn(FColDsptr col) const;
        virtual FMatFColDsptr ppAOeTpEpEtimesFullColumn(FColDsptr col) const;
        virtual FMatDsptr ppAOeTpEpttimesFullColumn(FColDsptr col) const;
        virtual FMatFColDsptr pAOeTpEtimesFullMatrix(FMatDsptr mat) const;

        bool has_s() const override { return bool(contactState_); }
        size_t sSize() const { return contactState_ ? contactState_->sSize() : 0; }
        std::shared_ptr<const ContactGeometry> contactGeometry() const { return contactState().geometry(); }
        size_t parameterIndex() const { return contactState().parameterIndex(); }
        void parameterIndex(size_t index) { contactState().parameterIndex(index); }
        const std::vector<double>& parameters() const { return contactState().parameters(); }
        const std::vector<double>& parameterRates() const { return contactState().parameterRates(); }
        const std::vector<double>& parameterAccelerations() const { return contactState().parameterAccelerations(); }
        std::vector<double> parameterScales() const { return contactState().parameterScales(); }
        void setParameters(const std::vector<double>& values) { contactState().setParameters(values); }
        void setParameterRates(const std::vector<double>& values) { contactState().setParameterRates(values); }
        void setParameterAccelerations(const std::vector<double>& values) { contactState().setParameterAccelerations(values); }
        void restoreAcceptedState() { contactState().restoreAcceptedState(); }
        FColDsptr contactVelocity() const { return contactState().contactVelocity(); }
        std::vector<size_t> coordinateIndices() const { return contactState().coordinateIndices(); }
        std::vector<double> coordinateRates() const { return contactState().coordinateRates(); }
        std::vector<double> coordinateAccelerations() const { return contactState().coordinateAccelerations(); }
        ContactDetail::Frame differential(const std::vector<size_t>& columns) const { return contactState().differential(columns); }
        void prePosIC() override;
        void prePosKine() override;
        void preStatic() override;
        void preAccIC() override;
        void postPosIC() override;
        void postDynStep() override;
        void postDynOutput() override;
        void fillqsu(FColDsptr col) override { if (contactState_) contactState_->fillqsu(col); }
        void fillqsulam(FColDsptr col) override { if (contactState_) contactState_->fillqsulam(col); }
        void fillqsudot(FColDsptr col) override { if (contactState_) contactState_->fillqsudot(col); }
        void fillqsuddotlam(FColDsptr col) override { if (contactState_) contactState_->fillqsuddotlam(col); }
        void fillpqsumu(FColDsptr col) override { if (contactState_) contactState_->fillpqsumu(col); }
        void fillpqsumudot(FColDsptr col) override { if (contactState_) contactState_->fillpqsumudot(col); }
        void setqsu(FColDsptr col) override { if (contactState_) contactState_->setqsu(col); }
        void setqsulam(FColDsptr col) override { if (contactState_) contactState_->setqsulam(col); }
        void setqsudot(FColDsptr col) override { if (contactState_) contactState_->setqsudot(col); }
        void setqsudotlam(FColDsptr col) override { if (contactState_) contactState_->setqsudotlam(col); }
        void setqsuddotlam(FColDsptr col) override { if (contactState_) contactState_->setqsuddotlam(col); }
        void setpqsumu(FColDsptr col) override { if (contactState_) contactState_->setpqsumu(col); }
        void setpqsumudot(FColDsptr col) override { if (contactState_) contactState_->setpqsumudot(col); }
        void setpqsumuddot(FColDsptr col) override { if (contactState_) contactState_->setpqsumuddot(col); }
        void fillqsuWeights(DiagMatDsptr mat) override { if (contactState_) contactState_->fillqsuWeights(mat); }
        void fillqsudotWeights(DiagMatDsptr mat) override { if (contactState_) contactState_->fillqsudotWeights(mat); }

        FColDsptr rmem = std::make_shared<FullColumn<double>>(3);
        FMatDsptr aAme = FullMatrix<double>::identitysptr(3);
        MarkerFrame* markerFrame = nullptr; //Use raw pointer when pointing backwards.
        FColDsptr rOeO = std::make_shared<FullColumn<double>>(3);
        FMatDsptr aAOe = FullMatrix<double>::identitysptr(3);
        std::shared_ptr<EndFramet> endFramet;
    private:
        friend class EndFrames;
        friend class System;
        std::unique_ptr<ContactFrameState> scaledContactState(const Units& units) const;
        void installContactState(std::unique_ptr<ContactFrameState> state);
        ContactFrameState& contactState() const;
        std::unique_ptr<ContactFrameState> contactState_;
    };
}

