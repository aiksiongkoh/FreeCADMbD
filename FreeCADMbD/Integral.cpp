#include "Integral.h"
#include <cassert>
#include "SimulationStoppingError.h"
#include "FunctionWithManyArgs.h"
#include "SymbolicEvaluation.h"

using namespace MbD;

Integral::Integral(Symsptr, Symsptr)
{
    throw SimulationStoppingError("To be implemented.");
}

std::shared_ptr<Integral> Integral::With()
{
    auto inst = std::make_shared<Integral>();
    inst->initialize();
    return inst;
}

void Integral::arguments(Symsptr args)
{
    auto array = std::dynamic_pointer_cast<FunctionWithManyArgs>(args);
    if (!array || !array->terms || array->terms->size() != 2 || !array->terms->at(0) || !array->terms->at(1))
        throw SimulationStoppingError("Integral requires exactly two valid operands.");
    auto variable = array->terms->at(0), function = array->terms->at(1);
    auto primitive = function->integrateWRT(variable);
    xx = variable;
    integrand = function;
    expression = primitive;
}

Symsptr Integral::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto expand = expression->expandUntil(expression, set);
    auto answer = std::make_shared<Integral>();
    answer->xx = xx;
    answer->expression = expand;
    answer->integrand = integrand;
    answer->integrationConstant = integrationConstant;
    return answer;
}

Symsptr Integral::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    if (set->count(sptr)) return sptr;
    set = std::make_shared<std::unordered_set<Symsptr>>(*set);
    set->insert(xx);
    auto simple = expression->simplifyUntil(expression, set);
    auto answer = std::make_shared<Integral>();
    answer->xx = xx;
    answer->expression = simple;
    answer->integrand = integrand;
    answer->integrationConstant = integrationConstant;
    return answer;
}

void Integral::setIntegrationConstant(double integConstant)
{
    integrationConstant = sptrConstant(integConstant);
}

double Integral::getValue()
{
    return (detail::evaluateCompensated(expression) + detail::evaluateCompensated(integrationConstant)).value();
}

Symsptr Integral::clonesptr()
{
    return std::make_shared<Integral>(*this);
}

std::ostream& Integral::printOn(std::ostream& s) const
{
    s << *expression << " + ";
    s << *integrationConstant;
    return s;
}
