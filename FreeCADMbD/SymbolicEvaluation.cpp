#include "SymbolicEvaluation.h"
#include "MotionEvaluation.h"
#include "ArcTan.h"
#include "PhysicalTime.h"
#include "SymTime.h"
#include "Constant.h"
#include "FunctionWithManyArgs.h"
#include "Negative.h"
#include "Power.h"
#include "Polynomial.h"
#include "Reciprocal.h"
#include "SimulationStoppingError.h"
#include "Sum.h"
#include "Product.h"
#include "Exponential.h"
#include "ExpressionX.h"
#include "Integral.h"
#include "PiecewiseFunction.h"
#include "StepFunction.h"
#include "RampStepFunction.h"
#include "Abs.h"
#include "GeneralSpline.h"
#include "DifferentiatedGeneralSpline.h"

using namespace MbD;
using namespace MbD::detail;

namespace {
std::int64_t addExponent(std::int64_t a, std::int64_t b)
{
    if ((b > 0 && a > std::numeric_limits<std::int64_t>::max() - b) ||
        (b < 0 && a < std::numeric_limits<std::int64_t>::min() - b))
        throw SimulationStoppingError("Symbolic exponent exceeds the internal integer range.");
    return a + b;
}
std::int64_t subtractExponent(std::int64_t a, std::int64_t b)
{
    if ((b > 0 && a < std::numeric_limits<std::int64_t>::min() + b) ||
        (b < 0 && a > std::numeric_limits<std::int64_t>::max() + b))
        throw SimulationStoppingError("Symbolic exponent exceeds the internal integer range.");
    return a - b;
}
// Outside the representable internal integer range, retain the ordinary
// scalar underflow/overflow result. In particular, valid underflow stays zero.
bool fitsExponent(double exponent)
{
    constexpr double limit = 0x1p62;
    return std::isfinite(exponent) && std::abs(exponent) < limit;
}
}

ScaledNumber::ScaledNumber(double value) : ScaledNumber(value, 0) {}

ScaledNumber::ScaledNumber(double fraction, std::int64_t exponent) : fraction_(fraction), exponent_(exponent)
{
    if (fraction_ == 0.0 || !std::isfinite(fraction_)) { exponent_ = 0; return; }
    int adjustment;
    fraction_ = std::frexp(fraction_, &adjustment);
    exponent_ = addExponent(exponent_, adjustment);
}

double ScaledNumber::value() const
{
    if (fraction_ == 0.0 || !std::isfinite(fraction_)) return fraction_;
    if (exponent_ > std::numeric_limits<int>::max())
        return std::copysign(std::numeric_limits<double>::infinity(), fraction_);
    if (exponent_ < std::numeric_limits<int>::min()) return std::copysign(0.0, fraction_);
    return std::scalbn(fraction_, static_cast<int>(exponent_));
}

bool ScaledNumber::canFold() const
{
    const double result = value();
    return std::isfinite(result) && (isZero() || std::isnormal(result));
}

ScaledNumber ScaledNumber::shifted(std::int64_t exponent) const
{
    return ScaledNumber(fraction_, addExponent(exponent_, exponent));
}

ScaledNumber MbD::detail::operator+(ScaledNumber a, ScaledNumber b)
{
    if (!std::isfinite(a.fraction_) || !std::isfinite(b.fraction_)) return ScaledNumber(a.value() + b.value());
    if (a.isZero()) return b;
    if (b.isZero()) return a;
    if (a.exponent_ < b.exponent_) std::swap(a, b);
    const auto difference = static_cast<std::uint64_t>(a.exponent_) - static_cast<std::uint64_t>(b.exponent_);
    const double smaller = difference > 1074 ? 0.0 : std::scalbn(b.fraction_, -static_cast<int>(difference));
    return ScaledNumber(a.fraction_ + smaller, a.exponent_);
}

ScaledNumber MbD::detail::operator-(ScaledNumber a, ScaledNumber b)
{
    b.fraction_ = -b.fraction_;
    return a + b;
}

ScaledNumber MbD::detail::operator*(ScaledNumber a, ScaledNumber b)
{
    if (a.isZero() || b.isZero() || !a.isFinite() || !b.isFinite())
        return ScaledNumber(a.fraction_ * b.fraction_);
    return ScaledNumber(a.fraction_ * b.fraction_, addExponent(a.exponent_, b.exponent_));
}

ScaledNumber MbD::detail::operator/(ScaledNumber a, ScaledNumber b)
{
    if (b.isZero()) throw SimulationStoppingError("Symbolic division requires a nonzero denominator.");
    if (a.isZero() || !a.isFinite() || !b.isFinite()) return ScaledNumber(a.fraction_ / b.fraction_);
    return ScaledNumber(a.fraction_ / b.fraction_, subtractExponent(a.exponent_, b.exponent_));
}

ScaledNumber MbD::detail::productResidual(ScaledNumber a, ScaledNumber b)
{
    const double product = a.fraction_ * b.fraction_;
    if (!std::isfinite(product) || a.isZero() || b.isZero()) return ScaledNumber();
    return ScaledNumber(std::fma(a.fraction_, b.fraction_, -product), addExponent(a.exponent_, b.exponent_));
}

ScaledNumber MbD::detail::scaledPower(double base, double exponent)
{
    if (!std::isfinite(base) || !std::isfinite(exponent) ||
        (base < 0.0 && exponent != std::trunc(exponent)) || (base == 0.0 && exponent < 0.0))
        throw SimulationStoppingError("Power is outside its real domain.");
    const double direct = std::pow(base, exponent);
    if (std::isnormal(direct) || base == 0.0) return ScaledNumber(direct);
    const double binaryPower = exponent * std::log2(std::abs(base));
    if (!fitsExponent(binaryPower)) return ScaledNumber(direct);
    // log2(base) needs more than scalar precision before multiplication by a
    // large exponent. Reduce the mantissa using the convergent atanh series.
    int baseExponent;
    const double mantissa = 2 * std::frexp(std::abs(base), &baseExponent);
    const CompensatedNumber one(1), m(mantissa);
    const auto z = (m - one) / (m + one), square = z * z;
    auto term = z, logarithm = z;
    for (int i = 1; i < 64; ++i) {
        term = term * square;
        logarithm = logarithm + term / static_cast<double>(2 * i + 1);
    }
    const auto ln2 = CompensatedNumber(0x1.62e42fefa39efp-1) + CompensatedNumber(0x1.abc9e3b39803fp-56);
    const auto binary = (logarithm * CompensatedNumber(2) / ln2 +
        CompensatedNumber(static_cast<double>(baseExponent - 1))) * CompensatedNumber(exponent);
    const auto whole = static_cast<std::int64_t>(std::nearbyint(binary.value()));
    const double remainder = (binary - CompensatedNumber(static_cast<double>(whole))).value();
    double fraction = std::exp2(remainder);
    if (base < 0.0 && std::fmod(std::abs(exponent), 2.0) == 1.0) fraction = -fraction;
    return ScaledNumber(fraction).shifted(whole);
}

CompensatedNumber::CompensatedNumber(double value) : high_(value) {}
CompensatedNumber::CompensatedNumber(ScaledNumber value) : high_(value) {}
ScaledNumber CompensatedNumber::scaledValue() const { return high_ + low_; }
double CompensatedNumber::value() const { return scaledValue().value(); }
bool CompensatedNumber::canFold() const { return low_.isZero() && high_.canFold(); }

CompensatedNumber CompensatedNumber::normalized(ScaledNumber high, ScaledNumber low)
{
    if (!high.isFinite() || !low.isFinite()) return CompensatedNumber(high + low);
    CompensatedNumber result;
    result.high_ = high + low;
    const auto virtualLow = result.high_ - high;
    result.low_ = (high - (result.high_ - virtualLow)) + (low - virtualLow);
    return result;
}

bool MbD::detail::operator<(CompensatedNumber a, CompensatedNumber b)
{
    const auto difference = a - b;
    if (!difference.high_.isZero()) return std::signbit(difference.high_.value());
    return !difference.low_.isZero() && std::signbit(difference.low_.value());
}

CompensatedNumber MbD::detail::operator+(CompensatedNumber a, CompensatedNumber b)
{
    if (!a.high_.isFinite() || !b.high_.isFinite()) return CompensatedNumber(a.scaledValue() + b.scaledValue());
    const auto sum = a.high_ + b.high_;
    const auto virtualB = sum - a.high_;
    const auto error = (a.high_ - (sum - virtualB)) + (b.high_ - virtualB);
    return CompensatedNumber::normalized(sum, error + a.low_ + b.low_);
}

CompensatedNumber MbD::detail::operator-(CompensatedNumber a, CompensatedNumber b)
{
    b.high_ = ScaledNumber(-1.0) * b.high_;
    b.low_ = ScaledNumber(-1.0) * b.low_;
    return a + b;
}

CompensatedNumber MbD::detail::operator*(CompensatedNumber a, CompensatedNumber b)
{
    if (!a.high_.isFinite() || !b.high_.isFinite()) return CompensatedNumber(a.scaledValue() * b.scaledValue());
    const auto product = a.high_ * b.high_;
    const auto error = productResidual(a.high_, b.high_) + a.high_ * b.low_ + a.low_ * b.high_ + a.low_ * b.low_;
    return CompensatedNumber::normalized(product, error);
}

CompensatedNumber MbD::detail::operator/(CompensatedNumber a, CompensatedNumber b)
{
    if (!a.high_.isFinite() || !b.high_.isFinite()) return CompensatedNumber(a.scaledValue() / b.scaledValue());
    const auto quotient = a.high_ / b.high_;
    const auto residue = a - CompensatedNumber(quotient) * b;
    return CompensatedNumber::normalized(quotient, residue.scaledValue() / b.high_);
}

CompensatedNumber MbD::detail::operator/(CompensatedNumber a, double b)
{
    return a / CompensatedNumber(b);
}

ScaledNumber MbD::detail::scaledExponential(double argument)
{
    if (!std::isfinite(argument))
        throw SimulationStoppingError("Exponential requires a finite argument.");
    const double direct = std::exp(argument);
    if (std::isnormal(direct)) return ScaledNumber(direct);
    const double binary = argument / std::log(2.0);
    if (!fitsExponent(binary)) return ScaledNumber(direct);
    const auto whole = static_cast<std::int64_t>(std::nearbyint(binary));
    // FMA and the low part of ln(2) retain the remainder before conversion
    // to the extended binary exponent; a rounded argument/ln(2) cannot do so.
    const double count = static_cast<double>(whole);
    const double remainder = std::fma(-count, 0x1.abc9e3b39803fp-56,
        std::fma(-count, 0x1.62e42fefa39efp-1, argument));
    return ScaledNumber(std::exp(remainder)).shifted(whole);
}

namespace {
class Quotient : public FunctionWithManyArgs {
public:
    Quotient(Symsptr numerator, Symsptr denominator) : FunctionWithManyArgs(numerator, denominator) {}
    double getValue() override { return (evaluateCompensated(terms->at(0)) / evaluateCompensated(terms->at(1))).value(); }
    Symsptr differentiateWRT(Symsptr variable) override
    {
        if (this == variable.get()) return sptrConstant(1.0);
        auto dn = terms->at(0)->differentiateWRT(variable);
        auto dd = terms->at(1)->differentiateWRT(variable);
        if (dn->isZero() && dd->isZero()) return sptrConstant(0.0);
        auto operands = std::make_shared<std::vector<Symsptr>>(*terms);
        operands->push_back(dn); operands->push_back(dd);
        auto numerator = dd->isZero() ? dn : Symbolic::sum(dn,
            Negative::With(Symbolic::times(clonesptr(), dd)));
        numerator = simplifyPreserving(numerator, variable, operands);
        return numerator->isZero() ? sptrConstant(0.0) : quotient(numerator, terms->at(1));
    }
    Symsptr expandUntil(Symsptr self, std::shared_ptr<std::unordered_set<Symsptr>> stop) override
    {
        if (stop->count(self)) return self;
        return transformed(terms->at(0)->expandUntil(terms->at(0), stop), terms->at(1)->expandUntil(terms->at(1), stop), stop);
    }
    Symsptr simplifyUntil(Symsptr self, std::shared_ptr<std::unordered_set<Symsptr>> stop) override
    {
        if (stop->count(self)) return self;
        return transformed(terms->at(0)->simplifyUntil(terms->at(0), stop), terms->at(1)->simplifyUntil(terms->at(1), stop), stop);
    }
    Symsptr clonesptr() override { return quotient(terms->at(0), terms->at(1)); }
    std::ostream& printOn(std::ostream& stream) const override
    { return stream << "(" << *terms->at(0) << "/" << *terms->at(1) << ")"; }
private:
    Symsptr transformed(Symsptr numerator, Symsptr denominator,
        const std::shared_ptr<std::unordered_set<Symsptr>>& stop)
    {
        auto result = quotient(numerator, denominator);
        if (result->isConstant() && !containsProtected(result, stop)) {
            auto value = evaluateCompensated(result);
            if (value.canFold()) return sptrConstant(value.value());
        }
        return result;
    }
};
}

Symsptr MbD::detail::quotient(Symsptr numerator, Symsptr denominator)
{
    if (!numerator || !denominator) throw SimulationStoppingError("Symbolic division requires two operands.");
    return std::make_shared<Quotient>(numerator, denominator);
}

// Only accept concrete, side-effect-free nodes. In particular a spline's
// selected side can change without a clock change, so always evaluate it.
bool MbD::detail::isMotionExpression(const Symbolic& expression, const SymTime& clock)
{
    const auto& kind = typeid(expression);
    if (kind == typeid(Constant)) return true;
    if (kind == typeid(SymTime)) return &expression == &clock;
    if (kind == typeid(PhysicalTime)) {
        const auto& time = static_cast<const PhysicalTime&>(expression);
        return time.isFinalized() && time.isClock(clock);
    }
    if (kind == typeid(Sum) || kind == typeid(Product) || kind == typeid(Quotient)) {
        for (const auto& term : *static_cast<const FunctionWithManyArgs&>(expression).terms)
            if (!isMotionExpression(*term, clock)) return false;
        return true;
    }
    if (kind == typeid(Negative) || kind == typeid(Reciprocal) ||
        kind == typeid(ArcTan) || isArcTanDerivative(expression))
        return isMotionExpression(*static_cast<const FunctionX&>(expression).xx, clock);
    return false;
}

bool MbD::detail::isQuotient(const Symsptr& expression)
{
    return static_cast<bool>(std::dynamic_pointer_cast<Quotient>(expression));
}

bool MbD::detail::containsProtected(const Symsptr& expression,
    const std::shared_ptr<std::unordered_set<Symsptr>>& stop)
{
    std::vector<Symsptr> pending{expression};
    std::unordered_set<Symbolic*> visited;
    while (!pending.empty()) {
        auto node = pending.back(); pending.pop_back();
        if (!node || !visited.insert(node.get()).second) continue;
        // Literal constants have zero partials even with respect to themselves.
        // Composite constant expressions, in contrast, are formal coordinates.
        if (std::dynamic_pointer_cast<Constant>(node)) continue;
        if (stop->count(node)) return true;
        if (auto parameter = powerDerivativeParameter(node)) pending.push_back(parameter);
        if (auto args = std::dynamic_pointer_cast<FunctionWithManyArgs>(node))
            pending.insert(pending.end(), args->terms->begin(), args->terms->end());
        if (auto unary = std::dynamic_pointer_cast<FunctionX>(node)) pending.push_back(unary->xx);
        if (auto binary = std::dynamic_pointer_cast<FunctionXY>(node)) {
            pending.push_back(binary->x); pending.push_back(binary->y);
        }
        if (auto polynomial = std::dynamic_pointer_cast<Polynomial>(node))
            pending.insert(pending.end(), polynomial->coeffs->begin(), polynomial->coeffs->end());
        if (auto wrapper = std::dynamic_pointer_cast<ExpressionX>(node)) pending.push_back(wrapper->expression);
        if (auto integral = std::dynamic_pointer_cast<Integral>(node)) pending.push_back(integral->integrationConstant);
        if (auto piecewise = std::dynamic_pointer_cast<PiecewiseFunction>(node)) {
            pending.insert(pending.end(), piecewise->functions->begin(), piecewise->functions->end());
            pending.insert(pending.end(), piecewise->transitions->begin(), piecewise->transitions->end());
        }
    }
    return false;
}

bool MbD::detail::independentOf(const Symsptr& expression, const Symsptr& variable)
{
    auto stop = std::make_shared<std::unordered_set<Symsptr>>();
    stop->insert(variable);
    // Constant concrete functions may have incomplete calculus hooks. Those
    // hooks are unnecessary when the selected coordinate is absent altogether.
    if (expression->isConstant() && !containsProtected(expression, stop)) return true;
    return expression->differentiateWRT(variable)->isZero() && !mayJumpWith(expression, variable);
}

namespace {
bool sameBranches(const std::vector<Symsptr>& branches)
{
    if (branches.empty()) return false;
    const auto& first = branches.front();
    for (const auto& branch : branches) {
        if (branch == first) continue;
        if (typeid(*first) != typeid(Constant) || typeid(*branch) != typeid(Constant) ||
            first->getValue() != branch->getValue()) return false;
    }
    return true;
}
bool literalValue(const Symsptr& expression, double value)
{
    return expression && typeid(*expression) == typeid(Constant) && expression->getValue() == value;
}
}

bool MbD::detail::mayJumpWith(const Symsptr& expression, const Symsptr& variable)
{
    std::vector<Symsptr> pending{expression};
    std::unordered_set<Symbolic*> visited;
    while (!pending.empty()) {
        auto node = pending.back(); pending.pop_back();
        if (!node || !visited.insert(node.get()).second) continue;
        if (auto piecewise = std::dynamic_pointer_cast<PiecewiseFunction>(node)) {
            // Ordinary branch derivatives omit jumps. Selection is irrelevant
            // only when every branch is known to have the same value.
            if (!sameBranches(*piecewise->functions)) {
                if (!independentOf(piecewise->xx, variable)) return true;
                for (const auto& boundary : *piecewise->transitions)
                    if (!independentOf(boundary, variable)) return true;
            }
            pending.insert(pending.end(), piecewise->functions->begin(), piecewise->functions->end());
            continue;
        }
        if (auto argument = absDerivativeArgument(node)) {
            if (!independentOf(argument, variable)) return true;
            continue;
        }
        if (auto derivative = std::dynamic_pointer_cast<DifferentiatedGeneralSpline>(node)) {
            auto fit = std::dynamic_pointer_cast<GeneralSpline>(derivative->generalSpline);
            if (!fit) return true;
            if (derivative->derivativeOrder > fit->degree) continue;
            bool constant = derivative->derivativeOrder == fit->degree && fit->highestDerivativeIsConstant();
            if (!constant && !independentOf(derivative->xx, variable)) return true;
            continue;
        }
        if (auto integral = std::dynamic_pointer_cast<Integral>(node)) {
            pending.push_back(integral->expression); pending.push_back(integral->integrationConstant);
            continue;
        }
        if (auto wrapper = std::dynamic_pointer_cast<ExpressionX>(node)) {
            pending.push_back(wrapper->expression); // xx is coordinate metadata here.
            continue;
        }
        if (auto power = std::dynamic_pointer_cast<Power>(node)) {
            if (literalValue(power->y, 0.0) || literalValue(power->x, 1.0)) continue;
        }
        if (auto polynomial = std::dynamic_pointer_cast<Polynomial>(node)) {
            pending.insert(pending.end(), polynomial->coeffs->begin(), polynomial->coeffs->end());
            bool usesArgument = false;
            for (size_t i = 1; i < polynomial->coeffs->size(); ++i)
                if (!literalValue(polynomial->coeffs->at(i), 0.0)) usesArgument = true;
            if (usesArgument) pending.push_back(polynomial->xx);
            continue;
        }
        if (auto args = std::dynamic_pointer_cast<FunctionWithManyArgs>(node)) {
            if (node->isProduct() && std::any_of(args->terms->begin(), args->terms->end(),
                [](const Symsptr& term) { return literalValue(term, 0.0); })) continue;
            pending.insert(pending.end(), args->terms->begin(), args->terms->end());
            continue;
        }
        if (auto parameter = powerDerivativeParameter(node)) pending.push_back(parameter);
        if (auto unary = std::dynamic_pointer_cast<FunctionX>(node)) pending.push_back(unary->xx);
        if (auto binary = std::dynamic_pointer_cast<FunctionXY>(node)) {
            pending.push_back(binary->x); pending.push_back(binary->y);
        }
    }
    return false;
}

CompensatedNumber MbD::detail::polynomialValue(const Symsptr& argument, const std::vector<Symsptr>& coefficients)
{
    const auto value = evaluateCompensated(argument);
    CompensatedNumber result;
    for (auto coefficient = coefficients.rbegin(); coefficient != coefficients.rend(); ++coefficient)
        result = result * value + evaluateCompensated(*coefficient);
    return result;
}

CompensatedNumber MbD::detail::evaluateCompensated(const Symsptr& expression)
{
    const auto& kind = typeid(*expression);
    if (kind == typeid(Power)) {
        auto power = std::static_pointer_cast<Power>(expression);
        if (power->y && power->y->isConstant() && power->y->getValue() == 1.0) {
            // Preserve the arithmetic identity and its residue, while keeping
            // Power's finite-base domain check before exposing the operand.
            if (!power->x) throw SimulationStoppingError("Power requires a base and exponent.");
            auto base = evaluateCompensated(power->x);
            if (!std::isfinite(base.value())) throw SimulationStoppingError("Power requires a finite base.");
            return base;
        }
    }
    if (kind == typeid(Product) || kind == typeid(Sum)) {
        CompensatedNumber result(kind == typeid(Product) ? 1.0 : 0.0);
        for (const auto& term : *expression->getTerms())
            result = kind == typeid(Product) ? result * evaluateCompensated(term) : result + evaluateCompensated(term);
        return result;
    }
    if (auto ratio = std::dynamic_pointer_cast<Quotient>(expression))
        return evaluateCompensated(ratio->terms->at(0)) / evaluateCompensated(ratio->terms->at(1));
    if (kind == typeid(Reciprocal))
        return CompensatedNumber(1.0) / evaluateCompensated(std::static_pointer_cast<Reciprocal>(expression)->xx);
    if (kind == typeid(Negative))
        return CompensatedNumber() - evaluateCompensated(std::static_pointer_cast<Negative>(expression)->xx);
    if (kind == typeid(Abs)) {
        auto value = evaluateCompensated(std::static_pointer_cast<Abs>(expression)->xx);
        return value < CompensatedNumber() ? CompensatedNumber() - value : value;
    }
    if (kind == typeid(Polynomial)) {
        auto polynomial = std::static_pointer_cast<Polynomial>(expression);
        return polynomialValue(polynomial->xx, *polynomial->coeffs);
    }
    if (kind == typeid(Integral)) {
        auto integral = std::static_pointer_cast<Integral>(expression);
        return evaluateCompensated(integral->expression) + evaluateCompensated(integral->integrationConstant);
    }
    if (kind == typeid(ExpressionX))
        return evaluateCompensated(std::static_pointer_cast<ExpressionX>(expression)->expression);
    if (kind == typeid(PiecewiseFunction) || kind == typeid(StepFunction) || kind == typeid(RampStepFunction))
        return evaluateCompensated(std::static_pointer_cast<PiecewiseFunction>(expression)->selectedBranch());
    CompensatedNumber primitive;
    if (arcTanPrimitiveValue(expression, primitive) || arcSinePrimitiveValue(expression, primitive) ||
        splinePrimitiveValue(expression, primitive) || splineValue(expression, primitive)) return primitive;
    // Preserve virtual value overrides and the established elementary-function
    // domains. Compensation applies to arithmetic, not new function domains.
    return CompensatedNumber(evaluateScaled(expression));
}

ScaledNumber MbD::detail::evaluateScaled(const Symsptr& expression)
{
    // Only known concrete implementations can be evaluated here. A derived
    // object's getValue override remains authoritative for its own behavior.
    const auto& kind = typeid(*expression);
    if (kind == typeid(Product) || kind == typeid(Sum) || kind == typeid(Quotient) ||
        kind == typeid(Reciprocal) || kind == typeid(Negative) || kind == typeid(Abs) ||
        kind == typeid(Polynomial) || kind == typeid(Integral) || kind == typeid(ExpressionX) ||
        kind == typeid(PiecewiseFunction) || kind == typeid(StepFunction) || kind == typeid(RampStepFunction))
        return evaluateCompensated(expression).scaledValue();
    if (auto power = std::dynamic_pointer_cast<Power>(expression); power && kind == typeid(Power)) {
        if (!power->x || !power->y)
            throw SimulationStoppingError("Power requires a base and exponent.");
        const double exponent = power->y->getValue();
        if (!std::isfinite(exponent))
            throw SimulationStoppingError("Power requires a finite exponent.");
        if (power->y->isConstant() && exponent == 0.0) return ScaledNumber(1.0);
        if (power->y->isConstant() && exponent == 1.0) {
            auto base = evaluateCompensated(power->x);
            if (!std::isfinite(base.value())) throw SimulationStoppingError("Power requires a finite base.");
            return base.scaledValue();
        }
        const double base = power->x->getValue();
        if (base <= 0.0 && !power->y->isConstant())
            throw SimulationStoppingError("Variable exponents require a positive base.");
        return scaledPower(base, exponent);
    }
    if (kind == typeid(Exponential))
        return scaledExponential(std::static_pointer_cast<Exponential>(expression)->xx->getValue());
    CompensatedNumber primitive;
    if (arcTanPrimitiveValue(expression, primitive) || arcSinePrimitiveValue(expression, primitive) ||
        splinePrimitiveValue(expression, primitive) || splineValue(expression, primitive)) return primitive.scaledValue();
    ScaledNumber derivative;
    if (powerDerivativeValue(expression, derivative) || log10DerivativeValue(expression, derivative) || lnDerivativeValue(expression, derivative) ||
        arcTanDerivativeValue(expression, derivative) || splineDerivativeValue(expression, derivative)) return derivative;
    return ScaledNumber(expression->getValue());
}
