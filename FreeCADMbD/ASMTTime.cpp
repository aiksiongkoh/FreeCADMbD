/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ASMTTime.h"
#include "SimulationStoppingError.h"

#include <cmath>

using namespace MbD;

std::shared_ptr<ASMTTime> ASMTTime::With()
{
    auto time = std::make_shared<ASMTTime>();
    time->initialize();
    return time;
}

void ASMTTime::initialize()
{
    setName("time");
    setValue(0.0);
}

void ASMTTime::setValue(double seconds)
{
    if (!std::isfinite(seconds))
        throw SimulationStoppingError("ASMT time requires finite seconds.");
    Variable::setValue(seconds);
}

void ASMTTime::createMbD()
{
    // A standalone model expression retains its own coordinate.
}
