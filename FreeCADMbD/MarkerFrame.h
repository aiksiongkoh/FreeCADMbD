/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <memory>
#include <functional>

#include "CartesianFrame.h"
#include "FullColumn.h"
#include "FullMatrix.h"
#include "EulerParametersDot.h"
#include "EulerParametersDDot.h"

namespace MbD {
    class SpatialContainerFrame;
    class PartFrame;
    class EndFrame;
    class Units;

    class MarkerFrame : public CartesianFrame
    {
        //partFrame rpmp aApm rOmO aAOm endFrames
    public:
        MarkerFrame() {}
        MarkerFrame(const std::string& str) : CartesianFrame(str) {}
        static MkrFrmsptr With(const std::string& str);
        void initialize() override;
        void nondimensionalize(const std::shared_ptr<Units>& units);
        System* root() override;
        void addEndFrame(EndFrmsptr x);
        //void endFramesDo(const std::function <void(EndFrmsptr)>& f) const;
        template<class F>
        void endFramesDo(F&& f) const {
            for (auto& e : *endFrames)
                f(e);
        }

        FColDsptr aAdotjOm(size_t j);
        void setaApm(FMatDsptr mat) const;
        virtual FMatDsptr aBOp() const;
        virtual FColDsptr aOmO() const;
        void simUpdateAll() override;
        void fillpqsumu(FColDsptr col) override;
        void fillpqsumudot(FColDsptr col) override;
        void fillqsu(FColDsptr col) override;
        void fillqsuddotlam(FColDsptr col) override;
        void fillqsudot(FColDsptr col) override;
        void fillqsudotPlam(FColDsptr col) override;
        void fillqsudotPlamDeriv(FColDsptr col) override;
        void fillqsudotWeights(DiagMatDsptr mat) override;
        void fillqsulam(FColDsptr col) override;
        void fillqsuWeights(DiagMatDsptr mat) override;
        void initializeGlobally() override;
        void initializeLocally() override;
        size_t iqE() const override;
        size_t iqX() const override;
        virtual FColDsptr omeOmO() const;
        FMatDsptr pAdotjOmpE(size_t j);
        FMatDsptr pAdotjOmpET(size_t j);
        FColFMatDsptr pAOppE();
        SpatialContainerFrame* getPartFrame() const;
        void setPartFrame(SpatialContainerFrame* partFrm);
        FMatDsptr pomeOmOpE();
        FMatDsptr pomeOmOpEdot();
        void postDynCorrectorIteration() override;
        void postDynOutput() override;
        void postDynPredictor() override;
        void postDynStep() override;
        void postInput() override;
        void postPosIC() override;
        void postPosICIteration() override;
        void postStaticIteration() override;
        void postVelIC() override;
        void preAccIC() override;
        void preDyn() override;
        void preDynOutput() override;
        void prePosIC() override;
        void prePosKine() override;
        void preStatic() override;
        void preVelIC() override;
        FMatDsptr pvOmOpE();
        virtual FColDsptr qEddot() const;
        virtual std::shared_ptr<EulerParametersDot<double>> qEdot() const;
        virtual FColDsptr qX() const;
        virtual FColDsptr qXddot() const;
        virtual FColDsptr qXdot() const;
        FColDsptr rmemOFrOeO(FColDsptr rOeOCol) const;
        FColDsptr rOeOOFrmem(FColDsptr rmemCol) const;
        void setrpmp(FColDsptr x) const;
        void setpqsumu(FColDsptr col) override;
        void setpqsumuddot(FColDsptr col) override;
        void setpqsumudot(FColDsptr col) override;
        void setqsu(FColDsptr col) override;
        void setqsuddotlam(FColDsptr col) override;
        void setqsudot(FColDsptr col) override;
        void setqsudotlam(FColDsptr col) override;
        void setqsudotPlam(FColDsptr col) override;
        void setqsudotPlamDeriv(FColDsptr col) override;
        void setqsulam(FColDsptr col) override;
        void storeDynState() override;
        virtual FColDsptr vOmO() const;
        FColDsptr vOeO_of_rmem() const;
        FMatDsptr prOmOpE() const;
        FColFMatDsptr pAOmpE() const;

        SpatialContainerFrame* partFrame = nullptr; //Use raw pointer when pointing backwards.
        FColDsptr rpmp = std::make_shared<FullColumn<double>>(3);
        FMatDsptr aApm = FullMatrix<double>::identitysptr(3);
        FColDsptr rOmO = std::make_shared<FullColumn<double>>(3);
        FMatDsptr aAOm = FullMatrix<double>::identitysptr(3);
        std::shared_ptr<std::vector<EndFrmsptr>> endFrames;

    protected:
        // Local initialization starts deriving frame geometry from this offset.
        bool offsetFinalized = false;

    private:
        friend class SpatialContainerFrame;
        static double checkedLength(const std::shared_ptr<Units>& units);
        FColDsptr scaledOffset(double length) const;
        void installOffset(FColDsptr offset) noexcept;
    };
}

