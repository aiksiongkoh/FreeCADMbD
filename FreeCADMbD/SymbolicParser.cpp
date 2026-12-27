/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <cmath>
#include <numbers>
#include <sstream>
#include <iomanip>
#include <charconv>
#include <system_error>

#include "SymbolicParser.h"
#include "Symbolic.h"
#include "BasicUserFunction.h"
#include "Constant.h"
#include "Sum.h"
#include "Product.h"
#include "Power.h"
#include "Abs.h"
#include "ArcTan.h"
#include "Sine.h"
#include "Cosine.h"
#include "Negative.h"
#include "Reciprocal.h"
#include "GeneralSpline.h"
#include "ArcSine.h"
#include "Integral.h"
#include "RampStepFunction.h"
#include "Arguments.h"
#include "Functions.h"
#include "Transitions.h"
#include "SimulationStoppingError.h"
#include "ASMTAssembly.h"
#include "PhysicalTime.h"
#include "System.h"

using namespace MbD;

std::shared_ptr<SymbolicParser> SymbolicParser::With()
{
    auto inst = std::make_shared<SymbolicParser>();
    inst->initialize();
    return inst;
}

void SymbolicParser::initialize()
{
    variables = std::make_shared<std::map<std::string, Symsptr>>();
    stack = std::make_shared<std::stack<Symsptr>>();
    buffer = std::make_shared<std::stringstream>();

}

void SymbolicParser::parseUserFunction(Symsptr userFunc)
{
    auto usrFunc = std::static_pointer_cast<BasicUserFunction>(userFunc);
    units = usrFunc->units;
    parseString(usrFunc->funcText);
    Symsptr func = stack->top();
    stack->pop();
    stack->push(Symbolic::times(func, std::make_shared<Constant>(usrFunc->myUnit)));
}

void SymbolicParser::parseString(std::string expr)
{
    buffer->clear();
    while (!stack->empty()) {
        stack->pop();
    }
    source = std::make_shared<std::istringstream>(expr);
    hereChar = source->get();
    prevEnd = -1;
    try {
        scanToken();
        if (!expression()) expected("expression");
        if (tokenType != "end") expected("end of expression");
        if (stack->size() != 1) notify("Stack size error, compiler bug!");
    }
    catch (...) {
        while (!stack->empty()) stack->pop();
        throw;
    }
}

bool SymbolicParser::commaExpression()
{
    if (peekForTypeNoPush(",")) {
        if (expression()) return true;
        expected("expression");
    }
    return false;
}

bool SymbolicParser::plusTerm()
{
    if (peekForTypeNoPush("+")) {
        if (plainTerm()) return true;
        expected("plainTerm");
    }
    return false;
}

bool SymbolicParser::minusTerm()
{
    if (peekForTypeNoPush("-")) {
        if (term()) {
            Symsptr trm = stack->top();
            stack->pop();
            auto negativeTrm = std::make_shared<Negative>(trm);
            Symsptr sum = stack->top();
            sum->addTerm(negativeTrm);
            return true;
        }
        expected("term");
    }
    return false;
}

bool SymbolicParser::plainTerm()
{
    if (term()) {
        Symsptr trm = stack->top();
        stack->pop();
        Symsptr sum = stack->top();
        sum->addTerm(trm);
        return true;
    }
    return false;
}

bool SymbolicParser::term()
{
    auto product = std::make_shared<Product>();
    stack->push(product);
    if (plainFunction()) {
        while (timesFunction() || divideByFunction()) {}
        Symsptr term = stack->top();
        if (term->isProduct()) {
            if (term->isOne()) {
                stack->pop();
            }
            else if (term->getTerms()->size() == 1) {
                stack->pop();
                stack->push(term->getTerms()->front());
            }
        }
        else {
            notify("SymbolicParser error");
        }
        return true;
    }
    return false;
}

bool SymbolicParser::plainFunction()
{
    if (symfunction()) {
        Symsptr trm = stack->top();
        stack->pop();
        Symsptr product = stack->top();
        product->addTerm(trm);
        return true;
    }
    return false;
}

bool SymbolicParser::timesFunction()
{
    if (peekForTypeNoPush("*")) {
        if (plainFunction()) return true;
        expected("plainFunction");
    }
    return false;
}

bool SymbolicParser::divideByFunction()
{
    if (peekForTypeNoPush("/")) {
        if (symfunction()) {
            Symsptr trm = stack->top();
            stack->pop();
            auto reciprocalTrm = std::make_shared<Reciprocal>(trm);
            Symsptr product = stack->top();
            product->addTerm(reciprocalTrm);
            return true;
        }
        expected("function");
    }
    return false;
}

bool SymbolicParser::peekForTypeNoPush(std::string c)
{
    //"Test to see if tokenType matches aType. If so, advance to the next token, leaving the stack unchanged"

    if (tokenType == c) {
        scanToken();
        return true;
    }
    return false;
}

std::string SymbolicParser::scanToken()
{
    prevEnd = (int)source->tellg();    //Use int because of decrement
    prevEnd--;
    // Quoted ASMT comments separate tokens just like whitespace and <n>.
    for (;;) {
        while (std::isspace(hereChar) || isNextLineTag(hereChar))
            hereChar = source->get();
        if (hereChar != '"') break;
        xDoubleQuote();
    }
    if (hereChar == EOF) {
        mark = static_cast<int>(source->str().size());
        tokenType = "end";
        return token = "";
    }
    mark = static_cast<int>(source->tellg()) - 1;
    if (std::isalpha(hereChar)) {
        xLetter();
    }
    else if (std::isdigit(hereChar) || hereChar == '.') {
        xDigit();
    }
    else {
        token = std::string(1, static_cast<char>(hereChar));
        tokenType = token;
        hereChar = source->get();
    }
    return token;
}

void SymbolicParser::xLetter()
{
    buffer->str("");
    buffer->clear();
    *buffer << static_cast<char>(hereChar);
    while (true) {
        hereChar = source->get();
        if (hereChar == EOF) break;
        if (!std::isalnum(hereChar) && hereChar != '_') break;
        *buffer << static_cast<char>(hereChar);
    }
    tokenType = "word";
    token = buffer->str();
}

void SymbolicParser::xDigit()
{
    tokenType = "number";
    std::string literal;
    const auto isDigit = [](int c) { return c >= '0' && c <= '9'; };
    auto digits = [&]() {
        while (isDigit(hereChar)) {
            literal += static_cast<char>(hereChar);
            hereChar = source->get();
        }
    };
    digits();
    if (hereChar == '.') {
        literal += static_cast<char>(hereChar);
        hereChar = source->get();
        digits();
    }
    if (hereChar == 'e' || hereChar == 'E' || hereChar == 'd' || hereChar == 'D') {
        const bool legacyDouble = hereChar == 'd' || hereChar == 'D';
        hereChar = source->get();
        // A bare d suffix denotes a legacy double; a signed d exponent still
        // requires digits. Normalize complete exponents for from_chars.
        if (!legacyDouble || isDigit(hereChar) || hereChar == '+' || hereChar == '-') {
            literal += 'e';
            if (hereChar == '+' || hereChar == '-') {
                literal += static_cast<char>(hereChar);
                hereChar = source->get();
            }
            if (!isDigit(hereChar)) notify("Expected digits in numeric exponent");
            digits();
        }
    }
    const auto result = std::from_chars(literal.data(), literal.data() + literal.size(), tokenNum);
    if (result.ec != std::errc{} || result.ptr != literal.data() + literal.size() || !std::isfinite(tokenNum))
        notify("Numeric literal is outside the finite representable range");
    token = "";
}

void SymbolicParser::xDoubleQuote()
{
    // The opening quote is already in hereChar. Include it in std::quoted
    // so escaped quotes stay inside the comment.
    mark = static_cast<int>(source->tellg()) - 1;
    source->unget();
    if (!(*source >> std::quoted(token)))
        notify("Unterminated quoted comment");
    hereChar = source->get();
}

bool SymbolicParser::symfunction()
{
    // Prefix signs bind less tightly than powers, in every factor position.
    if (tokenType == "+" || tokenType == "-") {
        const bool negative = tokenType == "-";
        scanToken();
        if (!symfunction()) expected("function after unary sign");
        if (negative) {
            auto argument = stack->top();
            stack->pop();
            stack->push(Negative::With(argument));
        }
        return true;
    }
    if (expressionInParentheses() || constant() || namedFunction() || variable()) {
        raisedTo();
        return true;
    }
    else {
        notify("Unrecognized symbol ->");
    }
    return false;
}

bool SymbolicParser::expression()
{
    if (token == "" && tokenType == "end") {
        auto symNum = std::make_shared<Constant>(0.0);
        stack->push(symNum);
        return true;
    }
    auto sum = std::make_shared<Sum>();
    stack->push(sum);
    if (plusTerm() || minusTerm() || plainTerm()) {
        while (plusTerm() || minusTerm()) {}
        Symsptr term = stack->top();
        if (term->isSum()) {
            auto sum1 = std::static_pointer_cast<Sum>(term);
            if (sum1->isZero()) {
                stack->pop();
            }
            else if (sum1->terms->size() == 1) {
                stack->pop();
                stack->push(sum1->terms->front());
            }
        }
        else {
            notify("Compiler error!");
        }
        return true;
    }
    return false;
}

bool SymbolicParser::expressionInParentheses()
{
    if (peekForTypeNoPush("(")) {
        if (expression()) {
            if (peekForTypeNoPush(")")) {
                return true;
            }
            else {
                expected(")");
            }
        }
        else {
            expected("expression");
        }
    }
    return false;
}

bool SymbolicParser::constant()
{
    if (signedNumber()) {
        return true;
    }
    if (peekForTypevalue("word", "pi")) {
        auto symconst = std::make_shared<Constant>(std::numbers::pi);
        stack->push(symconst);
        return true;
    }
    return false;
}

bool SymbolicParser::namedFunction()
{
    return intrinsic();
}

bool SymbolicParser::intrinsic()
{
    Symsptr symfunc = nullptr;
    if (peekForTypevalue("word", "abs")) {
        symfunc = std::make_shared<Abs>();
    }
    else if (peekForTypevalue("word", "asin") || peekForTypevalue("word", "arcsin")) {
        symfunc = std::make_shared<ArcSine>();
    }
    else if (peekForTypevalue("word", "arctan")) {
        symfunc = std::make_shared<ArcTan>();
    }
    else if (peekForTypevalue("word", "cos")) {
        symfunc = std::make_shared<Cosine>();
    }
    else if (peekForTypevalue("word", "sin")) {
        symfunc = std::make_shared<Sine>();
    }
    else if (peekForTypevalue("word", "spline")) {
        symfunc = std::make_shared<GeneralSpline>();
    }
    else if (peekForTypevalue("word", "integral")) {
        symfunc = std::make_shared<Integral>();
    }
    else if (peekForTypevalue("word", "rampstep")) {
        symfunc = std::make_shared<RampStepFunction>();
    }
    else if (peekForTypevalue("word", "piecewise")) {
        symfunc = std::make_shared<PiecewiseFunction>();
    }
    else if (peekForTypevalue("word", "functions")) {
        symfunc = std::make_shared<Functions>();
    }
    else if (peekForTypevalue("word", "transitions")) {
        symfunc = std::make_shared<Transitions>();
    }
    if (symfunc != nullptr) {
        stack->push(symfunc);
        if (peekForTypeNoPush("(")) {
            auto startsize = stack->size();
            if (expression()) {
                while (commaExpression()) {}
                if (stack->size() > startsize) {
                    combineStackTo(startsize);
                    if (peekForTypeNoPush(")")) {
                        Symsptr args = stack->top();    //args is a Sum with "terms" containing the actual arguments
                        stack->pop();
                        auto func = std::static_pointer_cast<Function>(stack->top());
                        func->arguments(args);
                        return true;
                    }
                    expected(")");
                }
            }
            expected("expression");
        }
        expected("(");
    }
    return false;
}

bool SymbolicParser::variable()
{
    if ((tokenType == "word") && (variables->count(token) == 1)) {
        auto var = variables->at(token);
        stack->push(var);
        scanToken();
        return true;
    }
    return false;
}

bool SymbolicParser::raisedTo()
{
    if (peekForTypeNoPush("^")) {
        if (symfunction()) {
            Symsptr exp = stack->top();
            stack->pop();
            Symsptr base = stack->top();
            stack->pop();
            auto pow = std::make_shared<Power>(base, exp);
            stack->push(pow);
            return true;
        }
        expected("function");
    }
    return false;
}

bool SymbolicParser::expected(std::string msg)
{
    notify("Expected " + msg);
    return false; // notify always throws.
}

bool SymbolicParser::signedNumber()
{
    if (tokenType == "number") {
        auto symNum = std::make_shared<Constant>(tokenNum);
        stack->push(symNum);
        scanToken();
        return true;
    }
    return false;
}

bool SymbolicParser::peekForTypevalue(std::string type, std::string symbol)
{
    if ((tokenType == type) && (token == symbol)) {
        scanToken();
        return true;
    }
    return false;
}

void SymbolicParser::notify(std::string msg) const
{
    notifyat(msg, mark);
}

void SymbolicParser::notifyat(std::string msg, int mrk) const
{
    throw SimulationStoppingError(msg + " at position " + std::to_string(std::max(0, mrk))
        + " in expression: " + source->str());
}

void SymbolicParser::combineStackTo(size_t pos) const
{
    auto args = std::make_shared<std::vector<Symsptr>>();
    while (stack->size() > pos) {
        Symsptr arg = stack->top();
        stack->pop();
        args->push_back(arg);
    }
    std::reverse(args->begin(), args->end());
    auto sum = std::make_shared<Arguments>();
    sum->terms = args;
    stack->push(sum);
}

bool SymbolicParser::isNextLineTag(char c) const
{
    //Skip <n> tag in asmt file
    auto pos = source->tellg();
    char ch = c;
    if (ch == '<') {
        ch = source->get();
        if (ch == 'n') {
            ch = source->get();
            if (ch == '>') {
                return true;
            }
            else {
                source->seekg(pos);
            }
        }
        else {
            source->seekg(pos);
        }
    }
    return false;
}

void SymbolicParser::initVariables()
{
    const auto system = owner ? owner->mbdSys() : nullptr;
    if (!system)
        throw SimulationStoppingError("Binding expression time requires an MbD system.");
    variables->insert_or_assign("time", system->physicalTime());
}

