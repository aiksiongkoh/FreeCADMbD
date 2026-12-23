
#include "RampStepFunction.h"
#include "Constant.h"
#include "Polynomial.h"
#include "Negative.h"
#include "SymbolicEvaluation.h"
#include "Arguments.h"
#include "SimulationStoppingError.h"
#include "Sum.h"
#include <cassert>

using namespace MbD;

RampStepFunction::RampStepFunction(Symsptr var, std::shared_ptr<std::vector<double>> consts, std::shared_ptr<std::vector<double>> trans)
{

    if (!var || !consts || !trans || consts->size() != 2 || trans->size() != 2)
        throw SimulationStoppingError("Ramp step requires a variable, two levels, and two transitions.");
    double x0 = trans->at(0);
    double x1 = trans->at(1);
    double y0 = consts->at(0);
    double y1 = consts->at(1);
    initFunctionsTransitions(var, x0, y0, x1, y1);
}

std::shared_ptr<RampStepFunction> RampStepFunction::With()
{
    auto inst = std::make_shared<RampStepFunction>();
    inst->initialize();
    return inst;
}

void RampStepFunction::arguments(Symsptr args)
{
    auto array = std::dynamic_pointer_cast<FunctionWithManyArgs>(args);
    if (!array || !array->terms || array->terms->size() != 5)
        throw SimulationStoppingError("Ramp step requires exactly five operands.");
    auto arguments = array->terms;
    auto var = arguments->at(0);
    auto symx0 = arguments->at(1);
    auto symy0 = arguments->at(2);
    auto symx1 = arguments->at(3);
    auto symy1 = arguments->at(4);
    initializeSymbolicRamp(var, symx0, symy0, symx1, symy1);
}

void RampStepFunction::initFunctionsTransitions(Symsptr var, double x0, double y0, double x1, double y1)
{
    auto symx0 = sptrConstant(x0);
    auto symy0 = sptrConstant(y0);
    auto symx1 = sptrConstant(x1);
    auto symy1 = sptrConstant(y1);
    initializeSymbolicRamp(var, symx0, symy0, symx1, symy1);
}

void RampStepFunction::initFunctionsTransitions(Symsptr var, double, double, double, double, Symsptr symx0, Symsptr symy0, Symsptr symx1, Symsptr symy1)
{
    // Retain the legacy signature; the symbolic operands define the ramp.
    initializeSymbolicRamp(var, symx0, symy0, symx1, symy1);
}

void RampStepFunction::initializeSymbolicRamp(Symsptr var, Symsptr symx0, Symsptr symy0, Symsptr symx1, Symsptr symy1)
{
    //(y - y0)/(x - x0) = (y1 - y0)/(x1 - x0)
    //y = (x - x0)(y1 - y0)/(x1 - x0)  + y0
    //y = (y1 - y0)*x/(x1 - x0) + y0 - (y1 - y0)*x0/(x1 - x0)
    if (!var || !symx0 || !symy0 || !symx1 || !symy1)
        throw SimulationStoppingError("Ramp step requires valid symbolic operands.");
    for (const auto& operand : {symx0, symy0, symx1, symy1})
        if (operand->isConstant() && !std::isfinite(operand->getValue()))
            throw SimulationStoppingError("Ramp step requires finite constant operands.");
    if (symx0->isConstant() && symx1->isConstant() && symx0->getValue() >= symx1->getValue())
        throw SimulationStoppingError("Ramp step requires its first transition before its second.");
    auto func0 = symy0;
    auto rise = Symbolic::sum(symy1, Negative::With(symy0));
    auto width = Symbolic::sum(symx1, Negative::With(symx0));

    // Evaluate in the local coordinate so nearby x and x0 are subtracted
    // before scaling, rather than cancelling two large intercept terms.
    auto offset = Symbolic::sum(var, Negative::With(symx0));
    auto coeffs = std::make_shared<std::vector<Symsptr>>();
    coeffs->push_back(symy0);
    coeffs->push_back(rise);
    auto func1 = std::make_shared<Polynomial>(detail::quotient(offset, width), coeffs);
    auto func2 = symy1;
    auto newFunctions = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{func0, func1, func2});
    auto newTransitions = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{symx0, symx1});
    xx = var;
    functions = newFunctions;
    transitions = newTransitions;
}
