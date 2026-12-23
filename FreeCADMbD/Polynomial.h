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
    class Polynomial : public FunctionXcParameter
    {
        //pn = a0*x^0 + a1*x^1 ... an*x^n
    public:
        Polynomial() {}
        Polynomial(Symsptr var, std::shared_ptr<std::vector<double>> coeffs);
        Polynomial(Symsptr var, std::shared_ptr<std::vector<Symsptr>> coeffs);
        static std::shared_ptr<Polynomial> With();
        static std::shared_ptr<Polynomial> With(Symsptr var, std::shared_ptr<std::vector<double>> coeffs);
        static std::shared_ptr<Polynomial> With(Symsptr var, std::shared_ptr<std::vector<Symsptr>> coeffs);

        Symsptr expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        Symsptr simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        Symsptr differentiateWRTx() override;
        Symsptr differentiateWRT(Symsptr var) override;
        Symsptr integrateWRT(Symsptr var) override;
        double getValue() override;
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

        std::shared_ptr<std::vector<Symsptr>> coeffs = std::make_shared<std::vector<Symsptr>>();

    };
}

