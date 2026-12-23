#include "ForceFunctionParser.h"
#include "BasicUserFunction.h"

using namespace MbD;

std::shared_ptr<ForceFunctionParser> ForceFunctionParser::With()
{
    auto inst = std::make_shared<ForceFunctionParser>();
    inst->initialize();
    return inst;
}

bool ForceFunctionParser::namedFunction()
{
    if (!FunctionParser::namedFunction()) return false;
    if (auto quantity = std::dynamic_pointer_cast<ASMTSymbolicFunctionIJ>(stack->top()))
        inputs.emplace_back(quantity);
    return true;
}

Symsptr ForceFunctionParser::parseLoad(const std::string& text)
{
    parseUserFunction(std::make_shared<BasicUserFunction>(text, 1.0));
    auto formula = stack->top();
    stack->pop();
    formula->createMbD();
    return formula->simplified(formula);
}
