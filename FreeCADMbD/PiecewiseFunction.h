/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "FunctionXcParameter.h"

namespace MbD {
    class Symbolic;
    using Symsptr = std::shared_ptr<Symbolic>;
    namespace detail {
        class ScaledNumber;
        class CompensatedNumber;
        ScaledNumber evaluateScaled(const Symsptr& expression);
        CompensatedNumber evaluateCompensated(const Symsptr& expression);
    }
    
    class PiecewiseFunction : public FunctionXcParameter
    {
        //functions transitions 
        //func0 tran0 func1 tran1 func2
    public:
        PiecewiseFunction() {}
        PiecewiseFunction(Symsptr var, std::shared_ptr<std::vector<Symsptr>> funcs, std::shared_ptr<std::vector<Symsptr>> trans);
        static std::shared_ptr<PiecewiseFunction> With();
        static std::shared_ptr<PiecewiseFunction> With(Symsptr var, std::shared_ptr<std::vector<Symsptr>> funcs, std::shared_ptr<std::vector<Symsptr>> trans);

        Symsptr expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        Symsptr simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        Symsptr differentiateWRTx() override;
        Symsptr differentiateWRT(Symsptr var) override;
        Symsptr integrateWRT(Symsptr var) override;
        double getValue() override;
        void arguments(Symsptr args) override;
        Symsptr clonesptr() override;
        bool isConstant() override;
        void createMbD() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;

        std::ostream& printOn(std::ostream& s) const override;

        std::shared_ptr<std::vector<Symsptr>> functions = std::make_shared<std::vector<Symsptr>>();
        std::shared_ptr<std::vector<Symsptr>> transitions = std::make_shared<std::vector<Symsptr>>();
    private:
        Symsptr selectedBranch();
        friend detail::ScaledNumber detail::evaluateScaled(const Symsptr& expression);
        friend detail::CompensatedNumber detail::evaluateCompensated(const Symsptr& expression);
    };
}
