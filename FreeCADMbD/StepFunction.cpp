/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/


#include "StepFunction.h"
#include "Constant.h"
#include "SimulationStoppingError.h"
#include <algorithm>
#include <cassert>

using namespace MbD;

StepFunction::StepFunction(Symsptr var, std::shared_ptr<std::vector<double>> consts, std::shared_ptr<std::vector<double>> trans)
{
    if (!var || !consts || !trans || consts->empty() || consts->size() != trans->size() + 1)
        throw SimulationStoppingError("Step function requires a variable and one more level than transitions.");
    if (!std::all_of(consts->begin(), consts->end(), [](double value) { return std::isfinite(value); }) ||
        !std::all_of(trans->begin(), trans->end(), [](double value) { return std::isfinite(value); }) ||
        std::adjacent_find(trans->begin(), trans->end(), [](double left, double right) { return left >= right; }) != trans->end())
        throw SimulationStoppingError("Step function requires finite levels and strictly increasing finite transitions.");
    xx = var;
    functions->resize(consts->size());
    transitions->resize(trans->size());
    std::transform(consts->begin(), consts->end(), functions->begin(),
        [&](auto constant) { return sptrConstant(constant); }
    );
    std::transform(trans->begin(), trans->end(), transitions->begin(),
        [&](auto constant) { return sptrConstant(constant); }
    );
}

std::shared_ptr<StepFunction> StepFunction::With()
{
    auto inst = std::make_shared<StepFunction>();
    inst->initialize();
    return inst;
}
