/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "FunctionXY.h"

namespace MbD {
    class Power : public FunctionXY
    {
        //
    public:
        Power() {}
        Power(Symsptr base, Symsptr exp);
        static std::shared_ptr<Power> With();
        static std::shared_ptr<Power> With(Symsptr base, Symsptr exp);

        Symsptr differentiateWRTx() override;
        Symsptr differentiateWRTy() override;
        Symsptr differentiateWRT(Symsptr var) override;
        Symsptr expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        Symsptr simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        Symsptr clonesptr() override;
        void createMbD() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        double getValue() override;
        std::ostream& printOn(std::ostream& stream) const override;
    private:
        void requireOperands() const;
    };
}

