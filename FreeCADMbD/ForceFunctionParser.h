/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "FunctionParser.h"

namespace MbD {
    class ForceFunctionParser : public FunctionParser
    {
        //
    public:
        static std::shared_ptr<ForceFunctionParser> With();
        bool namedFunction() override;
        Symsptr parseLoad(const std::string& text);

        std::vector<std::weak_ptr<ASMTSymbolicFunctionIJ>> inputs;
    };
}

