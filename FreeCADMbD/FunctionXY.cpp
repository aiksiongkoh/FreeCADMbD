/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "FunctionXY.h"
#include "FunctionWithManyArgs.h"
#include "SimulationStoppingError.h"

using namespace MbD;

FunctionXY::FunctionXY(Symsptr base, Symsptr exp) : x(base), y(exp)
{
    if (!x || !y) throw SimulationStoppingError("A two-argument function requires both operands.");
}

void FunctionXY::arguments(Symsptr args)
{
    auto arguments = std::dynamic_pointer_cast<FunctionWithManyArgs>(args);
    if (!arguments || arguments->terms->size() != 2 || !arguments->terms->at(0) || !arguments->terms->at(1))
        throw SimulationStoppingError("A two-argument function requires exactly two operands.");
    x = arguments->terms->at(0);
    y = arguments->terms->at(1);
}

bool FunctionXY::isConstant()
{
    return x->isConstant() && y->isConstant();
}

Symsptr FunctionXY::differentiateWRTx()
{
    //Subclasses must implement.
    throw SimulationStoppingError("To be implemented.");
}

Symsptr FunctionXY::differentiateWRTy()
{
    //Subclasses must implement.
    throw SimulationStoppingError("To be implemented.");
}
