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
    class Log10 : public FunctionX
    {
        //
    public:
        Log10() = default;
        Log10(Symsptr arg);
        static std::shared_ptr<Log10> With();
        static std::shared_ptr<Log10> With(Symsptr arg);

        double getValue() override;
        Symsptr copyWith(Symsptr arg) override;
        Symsptr clonesptr() override;
        Symsptr differentiateWRTx() override;

        std::ostream& printOn(std::ostream& s) const override;


    };
}

