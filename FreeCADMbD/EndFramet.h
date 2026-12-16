/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "EndFrame.h"
#include "Symbolic.h"
#include "EulerAngles.h"
#include "EulerAnglesDot.h"
#include "EulerAnglesDDot.h"

namespace MbD {

    class EndFramet : public EndFrame
    {
        //rOeO = rOpO + aAOp * rpep
        //rOeO = rOpO(qX) + aAOp(qE) * (rpmp + aApm * (rmem(t)))
        //aAOe = aAOp(qE) * aApm * aAme(t)
        //time rmemBlks prmemptBlks pprmemptptBlks eulerAnglesBlks eulerAnglesDotBlks eulerAnglesDDotBlks
        //rmem prmempt pprmemptpt aAme pAmept ppAmeptpt prOeOpt pprOeOpEpt pprOeOptpt pAOept ppAOepEpt ppAOeptpt 
    public:
        EndFramet() {}
        EndFramet(const std::string& str) : EndFrame(str) {}
        static std::shared_ptr<EndFramet> With(const std::string& str);
        void initialize() override;

        void initializeLocally() override;
        void initializeGlobally() override;
        void initprmemptBlks();
        void initpprmemptptBlks();
        virtual void initEulerAnglesDotBlks();
        virtual void initEulerAnglesDDotBlks();
        void postInput() override;
        void prePosIC() override;
        void evalrmem() const;
        virtual void evalAme();
        void preVelIC() override;
        FColDsptr pAjOept(size_t j) const;
        FColDsptr ppAjOeptpt(size_t j) const;
        double time = 0.0;
        double priOeOpt(size_t i) const;
        double ppriOeOptpt(size_t i) const;
        void evalprmempt() const;
        virtual void evalpAmept();
        void evalpprmemptpt() const;
        virtual void evalppAmeptpt();
        //FColDsptr rpep() override;
        void preAccIC() override;
        void preStatic() override;
        void postDynPredictor() override;
        void preDynOutput() override;
        void postDynOutput() override;
        void simUpdateAll() override;
        FColDsptr vOeO() const override;
        FColDsptr aOeO() const override;
        FColDsptr getprOeOpt() const override;
        FColDsptr getpprOeOptpt() const override;
        FMatDsptr getpAOept() const override;
        FMatDsptr getppAOeptpt() const override;

        std::shared_ptr<FullColumn<Symsptr>> rmemBlks, prmemptBlks, pprmemptptBlks;
        // The frame retains the chain; derivative objects observe their predecessor.
        std::shared_ptr<EulerAngles<Symsptr>> eulerAnglesBlks;
        std::shared_ptr<EulerAnglesDot<Symsptr>> eulerAnglesDotBlks;
        std::shared_ptr<EulerAnglesDDot<Symsptr>> eulerAnglesDDotBlks;
        FColDsptr prmempt, pprmemptpt, prOeOpt, pprOeOptpt;
        FMatDsptr pAmept, ppAmeptpt, pAOept, ppAOeptpt;
    private:
        void clearPrescribedTranslation();
        void clearPrescribedRotation();
    };
}

