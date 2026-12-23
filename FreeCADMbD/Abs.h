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
    class Abs : public FunctionX
    {
        //
    public:
        Abs() = default;
        Abs(Symsptr arg);
        static std::shared_ptr<Abs> With();
        static std::shared_ptr<Abs> With(Symsptr arg);
        double getValue() override;
        Symsptr copyWith(Symsptr arg) override;
        Symsptr differentiateWRTx() override;
        Symsptr integrateWRTx() override;
        Symsptr clonesptr() override;

        std::ostream& printOn(std::ostream& s) const override;

    };
}

