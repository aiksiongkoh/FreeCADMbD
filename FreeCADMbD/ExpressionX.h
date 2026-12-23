/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "FunctionX.h"

namespace MbD {
    class ExpressionX : public FunctionX
    {
        //
    public:
        static std::shared_ptr<ExpressionX> With();

        void xexpression(Symsptr arg, Symsptr func);
        void createMbD() override;
        Symsptr expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        Symsptr simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;
        bool isConstant() override;
        Symsptr differentiateWRTx() override;
        Symsptr differentiateWRT(Symsptr var) override;
        double getValue() override;
        void useUniqueDispIeJeO() override;
        void useUniqueDispIeJeKe() override;
        void fillKineIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillKinedotIJs(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillJointForces(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;
        void fillJointTorques(std::shared_ptr<std::vector<std::shared_ptr<MbDSymbolicFunction>>> items) override;

        Symsptr expression = std::make_shared<Symbolic>();
    };
}

