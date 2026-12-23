#pragma once

#include "Symbolic.h"
#include <cstdint>

// Internal numerical mechanism. The public expression objects retain their
// responsibilities. Conversion to double is delayed; integer exponents are checked.
namespace MbD::detail {
class ScaledNumber {
public:
    explicit ScaledNumber(double value = 0.0);
    double value() const;
    bool isZero() const { return fraction_ == 0.0; }
    bool isFinite() const { return std::isfinite(fraction_); }
    bool canFold() const;
    ScaledNumber shifted(std::int64_t exponent) const;
    friend ScaledNumber operator+(ScaledNumber a, ScaledNumber b);
    friend ScaledNumber operator-(ScaledNumber a, ScaledNumber b);
    friend ScaledNumber operator*(ScaledNumber a, ScaledNumber b);
    friend ScaledNumber operator/(ScaledNumber a, ScaledNumber b);
    friend ScaledNumber productResidual(ScaledNumber a, ScaledNumber b);
private:
    ScaledNumber(double fraction, std::int64_t exponent);
    double fraction_;
    std::int64_t exponent_ = 0;
};
ScaledNumber operator+(ScaledNumber a, ScaledNumber b);
ScaledNumber operator-(ScaledNumber a, ScaledNumber b);
ScaledNumber operator*(ScaledNumber a, ScaledNumber b);
ScaledNumber operator/(ScaledNumber a, ScaledNumber b);
ScaledNumber productResidual(ScaledNumber a, ScaledNumber b);
// High part plus rounding residue, with the same extended exponent range.
class CompensatedNumber {
public:
    explicit CompensatedNumber(double value = 0.0);
    explicit CompensatedNumber(ScaledNumber value);
    ScaledNumber scaledValue() const;
    double value() const;
    bool canFold() const;
    friend bool operator<(CompensatedNumber a, CompensatedNumber b);
    friend CompensatedNumber operator+(CompensatedNumber a, CompensatedNumber b);
    friend CompensatedNumber operator-(CompensatedNumber a, CompensatedNumber b);
    friend CompensatedNumber operator*(CompensatedNumber a, CompensatedNumber b);
    friend CompensatedNumber operator/(CompensatedNumber a, CompensatedNumber b);
    friend CompensatedNumber operator/(CompensatedNumber a, double b);
private:
    static CompensatedNumber normalized(ScaledNumber high, ScaledNumber low);
    ScaledNumber high_, low_;
};
bool operator<(CompensatedNumber a, CompensatedNumber b);
CompensatedNumber operator+(CompensatedNumber a, CompensatedNumber b);
CompensatedNumber operator-(CompensatedNumber a, CompensatedNumber b);
CompensatedNumber operator*(CompensatedNumber a, CompensatedNumber b);
CompensatedNumber operator/(CompensatedNumber a, CompensatedNumber b);
CompensatedNumber operator/(CompensatedNumber a, double b);
CompensatedNumber evaluateCompensated(const Symsptr& expression);
CompensatedNumber polynomialValue(const Symsptr& argument, const std::vector<Symsptr>& coefficients);
bool independentOf(const Symsptr& expression, const Symsptr& variable);
bool mayJumpWith(const Symsptr& expression, const Symsptr& variable);
bool containsProtected(const Symsptr& expression,
    const std::shared_ptr<std::unordered_set<Symsptr>>& stop);
ScaledNumber scaledPower(double base, double exponent);
ScaledNumber scaledExponential(double argument);
// Private derivative objects retain responsibility for their own formulas.
bool powerDerivativeValue(const Symsptr& expression, ScaledNumber& result);
Symsptr powerDerivativeParameter(const Symsptr& expression);
Symsptr absDerivativeArgument(const Symsptr& expression);
bool log10DerivativeValue(const Symsptr& expression, ScaledNumber& result);
bool lnDerivativeValue(const Symsptr& expression, ScaledNumber& result);
bool splineValue(const Symsptr& expression, CompensatedNumber& result);
bool arcTanDerivativeValue(const Symsptr& expression, ScaledNumber& result);
bool arcTanPrimitiveValue(const Symsptr& expression, CompensatedNumber& result);
bool arcSinePrimitiveValue(const Symsptr& expression, CompensatedNumber& result);
bool splinePrimitiveValue(const Symsptr& expression, CompensatedNumber& result);
bool splineDerivativeValue(const Symsptr& expression, ScaledNumber& result);
ScaledNumber evaluateScaled(const Symsptr& expression);
struct TimeDependence {
    enum class Kind { Constant, Affine, Sinusoidal, Unknown };
    Kind kind;
    ScaledNumber rate; // Signed slope for affine expressions, phase slope for sinusoids.
};
TimeDependence timeDependence(const Symsptr& expression, const SymTime& clock);
Symsptr quotient(Symsptr numerator, Symsptr denominator);
bool isQuotient(const Symsptr& expression);
}
