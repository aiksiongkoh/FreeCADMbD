/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "IndependentVariable.h"

namespace MbD {
    // The user model's current time in SI seconds, independent of a simulation.
    class ASMTTime : public IndependentVariable
    {
    public:
        static std::shared_ptr<ASMTTime> With();
        void initialize() override;
        void setValue(double seconds) override;
        void createMbD() override;
    };
}
