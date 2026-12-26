/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include <functional>

#include "GeneralSpline.h"
#include "DifferentiatedGeneralSpline.h"
#include "Numeric.h"
#include "SimulationStoppingError.h"
#include "FunctionWithManyArgs.h"
#include "SymbolicEvaluation.h"
#include "SingularMatrixError.h"
#include <map>
#include <array>
#include <bit>

using namespace MbD;

namespace {
using detail::CompensatedNumber;

// A finite double is an integer multiple of 2^-1074. This fixed-size unsigned
// integer retains all of those bits, including when subtracting two endpoints
// produces a period with widely separated significant bits. One extra bit
// accommodates differences of finite coordinates with opposite signs.
class BinaryCoordinate {
public:
    static BinaryCoordinate magnitude(double value)
    {
        BinaryCoordinate result;
        auto bits = std::bit_cast<std::uint64_t>(value);
        const auto exponent = (bits >> 52) & 0x7ff;
        auto significand = bits & ((std::uint64_t(1) << 52) - 1);
        if (exponent) significand |= std::uint64_t(1) << 52;
        const size_t shift = exponent ? exponent - 1 : 0;
        for (size_t i = 0; i <= 52; ++i)
            if ((significand >> i) & 1) result.words_[(shift + i) / 64] |= std::uint64_t(1) << ((shift + i) % 64);
        return result;
    }
    bool operator<(const BinaryCoordinate& other) const
    {
        for (size_t i = words_.size(); i-- > 0;)
            if (words_[i] != other.words_[i]) return words_[i] < other.words_[i];
        return false;
    }
    BinaryCoordinate operator+(const BinaryCoordinate& other) const
    {
        BinaryCoordinate result;
        std::uint64_t carry = 0;
        for (size_t i = 0; i < words_.size(); ++i) {
            const auto sum = words_[i] + other.words_[i];
            result.words_[i] = sum + carry;
            carry = (sum < words_[i]) || (result.words_[i] < sum);
        }
        return result;
    }
    // The caller establishes that the left operand is at least the right.
    BinaryCoordinate operator-(const BinaryCoordinate& other) const
    {
        BinaryCoordinate result;
        std::uint64_t borrow = 0;
        for (size_t i = 0; i < words_.size(); ++i) {
            const auto difference = words_[i] - other.words_[i];
            result.words_[i] = difference - borrow;
            borrow = (words_[i] < other.words_[i]) || (difference < borrow);
        }
        return result;
    }
    bool isZero() const { return highestBit() < 0; }
    BinaryCoordinate incremented() const
    {
        BinaryCoordinate one;
        one.words_[0] = 1;
        return *this + one;
    }
    detail::CompensatedNumber compensatedCount() const
    {
        auto remainder = *this;
        detail::CompensatedNumber result;
        // Keep the leading two floating components of the integer count.
        // Phase reduction itself always retains every integer bit.
        for (int component = 0; component < 2; ++component) {
            const int highest = remainder.highestBit();
            if (highest < 0) break;
            const int shift = std::max(0, highest - 52);
            std::uint64_t leading = 0;
            for (int i = highest; i >= shift; --i) {
                leading = (leading << 1) | static_cast<std::uint64_t>(remainder.bit(i));
                remainder.words_[i / 64] &= ~(std::uint64_t(1) << (i % 64));
            }
            result = result + detail::CompensatedNumber(detail::ScaledNumber(static_cast<double>(leading)).shifted(shift));
        }
        return result;
    }
    BinaryCoordinate remainder(const BinaryCoordinate& divisor, BinaryCoordinate* quotient = nullptr) const
    {
        if (quotient) *quotient = BinaryCoordinate();
        auto result = *this;
        const int shift = highestBit() - divisor.highestBit();
        if (shift < 0) return result;
        BinaryCoordinate aligned;
        for (int i = 0; i <= divisor.highestBit(); ++i)
            if (divisor.bit(i)) aligned.words_[(i + shift) / 64] |= std::uint64_t(1) << ((i + shift) % 64);
        for (int i = shift; i >= 0; --i) {
            if (!(result < aligned)) {
                result = result - aligned;
                if (quotient) quotient->words_[i / 64] |= std::uint64_t(1) << (i % 64);
            }
            for (size_t j = 0; j < aligned.words_.size(); ++j)
                aligned.words_[j] = (aligned.words_[j] >> 1) |
                    (j + 1 < aligned.words_.size() ? aligned.words_[j + 1] << 63 : 0);
        }
        return result;
    }
    double roundedValue(bool negative) const
    {
        const int highest = highestBit();
        if (highest < 0) return 0.0;
        const int shift = std::max(0, highest - 52);
        std::uint64_t leading = 0;
        for (int i = highest; i >= shift; --i) leading = (leading << 1) | static_cast<std::uint64_t>(bit(i));
        if (shift && bit(shift - 1)) {
            bool sticky = false;
            for (int i = 0; i < shift - 1; ++i) sticky = sticky || bit(i);
            if (sticky || (leading & 1)) ++leading; // Round to nearest, ties to even.
        }
        const double value = std::scalbn(static_cast<double>(leading), shift - 1074);
        return negative ? -value : value;
    }
private:
    bool bit(int index) const { return (words_[index / 64] >> (index % 64)) & 1; }
    int highestBit() const
    {
        for (size_t i = words_.size(); i-- > 0;)
            if (words_[i]) return static_cast<int>(64 * i + 63 - std::countl_zero(words_[i]));
        return -1;
    }
    std::array<std::uint64_t, 34> words_{};
};

double exactCyclicCoordinate(double query, double first, double last, CompensatedNumber* cycles = nullptr)
{
    const auto q = BinaryCoordinate::magnitude(query), a = BinaryCoordinate::magnitude(first), b = BinaryCoordinate::magnitude(last);
    const auto period = std::signbit(first) == std::signbit(last) ? (first < 0 ? a - b : b - a) : a + b;
    const bool negativeOffset = query < first;
    const auto distance = std::signbit(query) != std::signbit(first) ? q + a :
        (negativeOffset == std::signbit(query) ? q - a : a - q);
    BinaryCoordinate quotient;
    auto offset = distance.remainder(period, cycles ? &quotient : nullptr);
    if (negativeOffset && !offset.isZero()) {
        offset = period - offset;
        if (cycles) quotient = quotient.incremented();
    }
    if (cycles) {
        *cycles = quotient.compensatedCount();
        if (negativeOffset) *cycles = CompensatedNumber(-1) * *cycles;
    }
    double wrapped = first >= 0 ? (a + offset).roundedValue(false) :
        (offset < a ? (a - offset).roundedValue(true) : (offset - a).roundedValue(false));
    if (wrapped >= last) {
        wrapped = first;
        if (cycles) *cycles = *cycles + CompensatedNumber(1);
    }
    return wrapped;
}

// Same spline equations and endpoint conditions as the ordinary solve, with
// extended exponents for intervals that its double matrix cannot retain.
std::vector<detail::CompensatedNumber> scaledSplineSolve(size_t n, size_t p,
    const std::vector<CompensatedNumber>& hs, const std::vector<double>& ys,
    double hmax, int yExponent, bool cyclic)
{
    using Number = detail::CompensatedNumber;
    const size_t np = n * p;
    std::vector<std::map<size_t, Number>> rows(np);
    std::vector<Number> rhs(np), solution(np);
    for (size_t i = 0; i + 1 < n; ++i) {
        const size_t offset = i * p;
        const auto h = hs.at(i) / Number(hmax);
        for (size_t j = 1; j < p; ++j) {
            rows[offset + j][offset + j - 1] = Number(1.0);
            rows[offset + j][offset + j - 1 + p] = Number(-1.0);
        }
        Number coefficient(1.0);
        for (size_t j = 0; j < p; ++j) {
            coefficient = coefficient * h / static_cast<double>(j + 1);
            for (size_t k = j; k < p; ++k) rows[offset + k - j][offset + k] = coefficient;
        }
        rhs[offset] = (Number(ys.at(i + 1)) - Number(ys.at(i))) * Number(detail::ScaledNumber(1).shifted(-yExponent));
    }
    if (cyclic) {
        for (size_t j = 1; j <= p; ++j) {
            rows[np - j][np - j] = Number(1.0);
            rows[np - j][p - j] = Number(-1.0);
        }
    } else {
        size_t count = 0, pass = 0;
        while (count < p) {
            rows[np - 1 - count][np - 1 - pass] = Number(1.0);
            ++count;
            if (count < p) { rows[np - 1 - count][p - 1 - pass] = Number(1.0); ++count; }
            ++pass;
        }
    }
    // Sparse Gaussian elimination with partial pivoting. Do not drop a small
    // nonzero entry merely because another interval has a much larger scale.
    for (size_t col = 0; col < np; ++col) {
        size_t pivot = np;
        Number largest;
        for (size_t row = col; row < np; ++row) {
            const auto entry = rows[row].find(col);
            if (entry != rows[row].end() && !entry->second.scaledValue().isZero() &&
                (pivot == np || std::abs((entry->second / largest).value()) > 1.0)) {
                pivot = row; largest = entry->second;
            }
        }
        if (pivot == np) throw SingularMatrixError("Singular scaled spline system.");
        std::swap(rows[col], rows[pivot]); std::swap(rhs[col], rhs[pivot]);
        for (size_t row = col + 1; row < np; ++row) {
            const auto entry = rows[row].find(col);
            if (entry == rows[row].end()) continue;
            const auto factor = entry->second / rows[col].at(col);
            rows[row].erase(entry);
            for (auto term = rows[col].upper_bound(col); term != rows[col].end(); ++term) {
                auto value = rows[row][term->first] - factor * term->second;
                if (value.scaledValue().isZero()) rows[row].erase(term->first);
                else rows[row][term->first] = value;
            }
            rhs[row] = rhs[row] - factor * rhs[col];
        }
    }
    for (size_t row = np; row-- > 0;) {
        auto value = rhs[row];
        for (auto term = rows[row].upper_bound(row); term != rows[row].end(); ++term)
            value = value - term->second * solution[term->first];
        solution[row] = value / rows[row].at(row);
    }
    return solution;
}
}

namespace MbD::detail {
class SplinePrimitive : public FunctionX {
public:
    SplinePrimitive(Symsptr argument, std::shared_ptr<GeneralSpline> spline)
        : FunctionX(argument), spline_(std::move(spline))
    {
        if (!spline_->xs || !spline_->ys || !spline_->derivs || spline_->xs->size() < 2 ||
            spline_->degree == 0 || spline_->degree == SIZE_MAX)
            throw SimulationStoppingError("Spline integration requires a fitted spline.");
        prefix_.resize(spline_->xs->size());
        for (size_t i = 0; i + 1 < prefix_.size(); ++i) {
            const auto width = CompensatedNumber(spline_->xs->at(i + 1)) - CompensatedNumber(spline_->xs->at(i));
            prefix_[i + 1] = prefix_[i] + spline_->segmentPrimitive(i, width);
        }
    }
    CompensatedNumber compensatedValue()
    {
        const double query = xx->getValue();
        if (!std::isfinite(query)) throw SimulationStoppingError("Spline primitive requires a finite coordinate.");
        CompensatedNumber cycles;
        if (spline_->isCyclic()) {
            spline_->xvalue = exactCyclicCoordinate(query, spline_->xs->front(), spline_->xs->back(), &cycles);
            spline_->calcIndexAndDelta();
        } else {
            spline_->calcIndexAndDeltaFor(query);
        }
        const auto index = spline_->index;
        const auto displacement = CompensatedNumber(spline_->xvalue) - CompensatedNumber(spline_->xs->at(index));
        return cycles * prefix_.back() + prefix_.at(index) + spline_->segmentPrimitive(index, displacement);
    }
    double getValue() override { return compensatedValue().value(); }
    Symsptr differentiateWRTx() override { return spline_->copyWith(xx); }
    Symsptr copyWith(Symsptr argument) override
    {
        auto copy = std::make_shared<SplinePrimitive>(*this);
        copy->xx = argument;
        return copy;
    }
    Symsptr clonesptr() override { return std::make_shared<SplinePrimitive>(*this); }
    std::ostream& printOn(std::ostream& stream) const override { return stream << "splinePrimitive(" << *xx << ")"; }
private:
    std::shared_ptr<GeneralSpline> spline_;
    std::vector<CompensatedNumber> prefix_;
};
}

bool MbD::detail::splinePrimitiveValue(const Symsptr& expression, CompensatedNumber& result)
{
    auto primitive = std::dynamic_pointer_cast<SplinePrimitive>(expression);
    if (!primitive) return false;
    result = primitive->compensatedValue();
    return true;
}

GeneralSpline::GeneralSpline(Symsptr arg) : AnyGeneralSpline(arg)
{
}

std::shared_ptr<GeneralSpline> GeneralSpline::With()
{
    auto inst = std::make_shared<GeneralSpline>();
    inst->initialize();
    return inst;
}

std::shared_ptr<GeneralSpline> GeneralSpline::With(Symsptr arg)
{
    auto inst = std::make_shared<GeneralSpline>(arg);
    inst->initialize();
    return inst;
}

double GeneralSpline::getValue()
{
    return y(xx->getValue());
}

Symsptr GeneralSpline::differentiateWRTx()
{
    auto self = clonesptr();
    auto arg = std::static_pointer_cast<GeneralSpline>(self)->xx;
    auto deriv = std::make_shared<DifferentiatedGeneralSpline>(arg, self, 1);
    return deriv;
}

Symsptr GeneralSpline::integrateWRTx()
{
    return std::make_shared<detail::SplinePrimitive>(xx, std::static_pointer_cast<GeneralSpline>(clonesptr()));
}

void GeneralSpline::arguments(Symsptr args)
{
    auto arguments = std::dynamic_pointer_cast<FunctionWithManyArgs>(args);
    if (!arguments || !arguments->terms || arguments->terms->size() < 6 || arguments->terms->size() % 2 != 0 ||
        std::any_of(arguments->terms->begin(), arguments->terms->end(), [](const Symsptr& term) { return !term; }))
        throw SimulationStoppingError("Spline requires a variable, a degree, and at least two complete coordinate pairs.");
    auto array = arguments->terms;
    auto arg = array->at(0);
    const double degreeValue = array->at(1)->getValue();
    if (!std::isfinite(degreeValue) || degreeValue < 1 || std::trunc(degreeValue) != degreeValue ||
        degreeValue >= static_cast<double>(std::numeric_limits<size_t>::max()))
        throw SimulationStoppingError("Spline degree must be a positive, representable integer.");
    size_t order = static_cast<size_t>(degreeValue);
    size_t n = (array->size() - 2) / 2;
    auto xarray = std::make_shared<std::vector<double>>(n);
    auto yarray = std::make_shared<std::vector<double>>(n);
    for (size_t i = 0; i < n; i++)
    {
        size_t ii = 2 * (i + 1);
        xarray->at(i) = array->at(ii)->getValue();
        yarray->at(i) = array->at(ii + 1)->getValue();
    }
    initxdegreexsys(arg, order, xarray, yarray);
}

void GeneralSpline::initxdegreexsys(Symsptr arg, size_t order, std::shared_ptr<std::vector<double>> xarr, std::shared_ptr<std::vector<double>> yarr)
{
    initxdegreexsys(arg,order,xarr,yarr,std::nullopt);
}

void GeneralSpline::initxdegreexsys(Symsptr arg, size_t order, std::shared_ptr<std::vector<double>> xarr,
    std::shared_ptr<std::vector<double>> yarr, std::optional<bool> cyclic)
{
    if (!xarr || !yarr || xarr->size() != yarr->size() || xarr->size() < 2 || order == 0 ||
        order > std::numeric_limits<size_t>::max() / xarr->size())
        throw SimulationStoppingError("Spline requires positive degree and equally sized data arrays with at least two points.");
    for (size_t i=0; i<xarr->size(); ++i)
        if (!std::isfinite(xarr->at(i)) || !std::isfinite(yarr->at(i)))
            throw SimulationStoppingError("Spline data must be finite.");
    for (size_t i = 1; i < xarr->size(); ++i)
        if (!(xarr->at(i - 1) < xarr->at(i)))
            throw SimulationStoppingError("Spline x coordinates must be strictly increasing.");
    GeneralSpline candidate(arg);
    candidate.degree = order;
    candidate.xs = std::make_shared<std::vector<double>>(*xarr);
    candidate.ys = std::make_shared<std::vector<double>>(*yarr);
    candidate.cyclic_ = cyclic;
    if (candidate.isCyclic() && candidate.ys->front() != candidate.ys->back())
        throw SimulationStoppingError("Cyclic spline endpoint values must agree.");
    if (candidate.isCyclic() && !std::isfinite(candidate.xs->back() - candidate.xs->front()))
        throw SimulationStoppingError("Cyclic spline period must be finite.");
    if (candidate.isCyclic() && order % 2 == 0)
        throw SimulationStoppingError("Cyclic spline degree must be odd.");
    candidate.computeDerivatives();
    // Commit only after validation and the derivative solve both succeed.
    segment = candidate.segment;
    xx = candidate.xx;
    degree = candidate.degree;
    xs = candidate.xs;
    ys = candidate.ys;
    cyclic_ = candidate.cyclic_;
    derivs = candidate.derivs;
    scaledDerivs_ = std::move(candidate.scaledDerivs_);
    index = candidate.index;
    delta = candidate.delta;
    xvalue = candidate.xvalue;
}

void GeneralSpline::computeDerivatives()
{
    // Same fitted equations and endpoint conditions, retaining both the
    // extended exponent and the rounding residue of each coefficient.
    if (degree == 0) throw std::runtime_error("ToDo: Use ZeroDegreeSpline");
    const auto n = xs->size(), p = degree;
    scaledDerivs_.assign(n * p, CompensatedNumber());
    std::vector<CompensatedNumber> hs(n - 1);
    double hmax = 0;
    for (size_t i = 0; i + 1 < n; ++i) {
        hs[i] = CompensatedNumber(xs->at(i + 1)) - CompensatedNumber(xs->at(i));
        const double h = hs[i].value();
        if (!(h > 0) || !std::isfinite(h))
            throw SimulationStoppingError("Spline interval widths must be positive and finite.");
        hmax = std::max(hmax, h);
    }
    derivs = FullMatrix<double>::With(n, p);
    if (p == 1) {
        for (size_t i = 0; i + 1 < n; ++i) {
            const auto slope = (CompensatedNumber(ys->at(i + 1)) - CompensatedNumber(ys->at(i))) / hs[i];
            if (!std::isfinite(slope.value()))
                throw SimulationStoppingError("Spline derivatives exceed the representable range.");
            scaledDerivs_[i] = slope;
            derivs->at(i)->atiput(0, slope.value());
        }
        scaledDerivs_[n - 1] = isCyclic() ? scaledDerivs_[0] : CompensatedNumber();
        derivs->at(n - 1)->atiput(0, scaledDerivs_[n - 1].value());
        return;
    }
    double ymax = 0;
    for (double value : *ys) ymax = std::max(ymax, std::abs(value));
    int yExponent = 0;
    if (ymax != 0) std::frexp(ymax, &yExponent);
    const auto coefficients = scaledSplineSolve(n, p, hs, *ys, hmax, yExponent, isCyclic());
    const CompensatedNumber yScale(detail::ScaledNumber(1).shifted(yExponent));
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < p; ++j) {
            auto coefficient = coefficients[i * p + j] * yScale;
            for (size_t k = 0; k <= j; ++k) coefficient = coefficient / hmax;
            if (!std::isfinite(coefficient.value()))
                throw SimulationStoppingError("Spline derivatives exceed the representable range.");
            scaledDerivs_[i * p + j] = coefficient;
            derivs->at(i)->atiput(j, coefficient.value());
        }
    }
}

bool GeneralSpline::isCyclic() const
{
    return cyclic_.value_or((ys->size() > 3) && (ys->front() == ys->back()));
}

double GeneralSpline::derivativeAt(size_t n, double xxx)
{
    return scaledDerivativeAt(n, xxx).value();
}

detail::ScaledNumber GeneralSpline::scaledDerivativeAt(size_t n, double xxx)
{
    return compensatedDerivativeAt(n, xxx).scaledValue();
}

detail::CompensatedNumber GeneralSpline::compensatedDerivativeAt(size_t n, double xxx)
{
    //"dydx(x) := dydxi + d2ydx2i*hi + d3ydx3i*hi^2/2! +"
    //"d2ydx2(x) := d2ydx2i + d3ydx3i*hi + d4ydx4i*hi^2/2! +"
    if (n > degree) return CompensatedNumber();
    if (degree == 1) {
        for (const auto& bound : {segment->start, segment->end}) {
            if (bound && xxx == bound->argument) {
                if (n == 0) return CompensatedNumber(ys->at(bound->knot));
                return scaledDerivs_.at(bound->knot - (bound->left ? 1 : 0));
            }
        }
    }
    calcIndexAndDeltaFor(xxx);
    auto coefficient = [&](size_t j) {
        return scaledDerivs_.empty() ? CompensatedNumber(derivs->at(index)->at(j)) : scaledDerivs_.at(index * degree + j);
    };
    const auto displacement = CompensatedNumber(xvalue) - CompensatedNumber(xs->at(index));
    CompensatedNumber sum;
    for (size_t j = degree; j > n; --j)
        sum = (sum + CompensatedNumber(coefficient(j - 1))) * displacement / static_cast<double>(j - n);
    return (n == 0 ? CompensatedNumber(ys->at(index)) : CompensatedNumber(coefficient(n - 1))) + sum;
}

bool MbD::detail::splineValue(const Symsptr& expression, CompensatedNumber& result)
{
    // Preserve value overrides on user-derived objects.
    if (typeid(*expression) == typeid(GeneralSpline)) {
        auto spline = std::static_pointer_cast<GeneralSpline>(expression);
        result = spline->compensatedDerivativeAt(0, spline->xx->getValue());
        return true;
    }
    if (typeid(*expression) == typeid(DifferentiatedGeneralSpline)) {
        auto derivative = std::static_pointer_cast<DifferentiatedGeneralSpline>(expression);
        auto spline = std::static_pointer_cast<GeneralSpline>(derivative->generalSpline);
        result = spline->compensatedDerivativeAt(derivative->derivativeOrder, derivative->xx->getValue());
        return true;
    }
    return false;
}

bool GeneralSpline::highestDerivativeIsConstant() const
{
    if (!derivs || derivs->empty() || degree == 0) return false;
    if (scaledDerivs_.empty()) {
        const double value = derivs->at(0)->at(degree - 1);
        for (const auto& row : *derivs)
            if (row->at(degree - 1) != value) return false;
    } else {
        const auto value = scaledDerivs_.at(degree - 1);
        for (size_t i = 1; i < xs->size(); ++i)
            if (!(scaledDerivs_.at(i * degree + degree - 1) - value).scaledValue().isZero()) return false;
    }
    return true;
}

detail::CompensatedNumber GeneralSpline::segmentPrimitive(size_t segment, detail::CompensatedNumber displacement) const
{
    detail::CompensatedNumber sum;
    for (size_t j = degree; j > 0; --j) {
        const auto coefficient = scaledDerivs_.empty() ? CompensatedNumber(derivs->at(segment)->at(j - 1)) :
            scaledDerivs_.at(segment * degree + j - 1);
        sum = (sum + detail::CompensatedNumber(coefficient)) * displacement / static_cast<double>(j + 1);
    }
    return (detail::CompensatedNumber(ys->at(segment)) + sum) * displacement;
}

void GeneralSpline::calcIndexAndDeltaFor(double xxx)
{
    if (!std::isfinite(xxx))
        throw SimulationStoppingError("Spline evaluation requires a finite coordinate.");
    xvalue = xxx;
    if (isCyclic()) {
        calcCyclicIndexAndDelta();
    }
    else {
        calcNonCyclicIndexAndDelta();
    }
}

void GeneralSpline::calcCyclicIndexAndDelta()
{
    double xFirst = xs->front();
    double xLast = xs->back();
    // In-range values, especially original knots, need no phase arithmetic.
    if (xFirst <= xvalue && xvalue <= xLast) {
        if (xvalue == xLast) xvalue = xFirst;
        calcIndexAndDelta();
        return;
    }
    const double period = xLast - xFirst;
    const auto periodError = CompensatedNumber(xLast) - CompensatedNumber(xFirst) - CompensatedNumber(period);
    if (!periodError.scaledValue().isZero()) {
        xvalue = exactCyclicCoordinate(xvalue, xFirst, xLast);
        if (xvalue >= xLast) xvalue = xFirst;
        calcIndexAndDelta();
        return;
    }
    // Subtract signed remainders before normalization. Adding a large period
    // to a tiny negative remainder first would discard the remainder itself.
    auto offset = CompensatedNumber(std::fmod(xvalue, period)) - CompensatedNumber(std::fmod(xFirst, period));
    if (offset < CompensatedNumber()) offset = offset + CompensatedNumber(period);
    if (!(offset < CompensatedNumber(period))) offset = offset - CompensatedNumber(period);
    xvalue = (CompensatedNumber(xFirst) + offset).value();
    if (xvalue >= xLast) xvalue = xFirst;
    calcIndexAndDelta();
}

void GeneralSpline::calcNonCyclicIndexAndDelta()
{
    double xFirst = xs->front();
    double xLast = xs->back();
    if (xvalue <= xFirst) {
        index = 0;
        delta = xvalue - xFirst;
    }
    else {
        if (xvalue >= xLast) {
            index = xs->size() - 1;
            delta = xvalue - xLast;
        }
        else {
            calcIndexAndDelta();
        }
    }
}

void GeneralSpline::calcIndexAndDelta()
{
    if (!(index < xs->size() - 1) || !(xs->at(index) <= xvalue) || !(xvalue < xs->at(index + 1))) {
        searchIndexFromto(0, xs->size()-1);    //Last knot bounds the final interval.
    }
    delta = xvalue - xs->at(index);
}

void GeneralSpline::searchIndexFromto(size_t first, size_t last)
{
    //"Assume xs(first) <= xvalue < xs(last)."
    if (first + 1 == last) {
        index = first;
    }
    else {
        auto middle = (size_t)std::floor((first + last) / 2);
        if (xvalue < xs->at(middle)) {
            searchIndexFromto(first, middle);
        }
        else {
            searchIndexFromto(middle, last);
        }
    }
}

Symsptr GeneralSpline::clonesptr()
{
    return std::make_shared<GeneralSpline>(*this);
}

Symsptr GeneralSpline::copyWith(Symsptr arg)
{
    auto copy = std::make_shared<GeneralSpline>(*this);
    copy->xx = arg;
    copy->index = SIZE_MAX;
    copy->delta = std::numeric_limits<double>::min();
    copy->xvalue = std::numeric_limits<double>::min();
    return copy;
}

double GeneralSpline::y(double xxx)
{
    //"y(x) := yi + dydxi*hi + d2ydx2i*hi^2/2! + d3ydx3i*hi^3/3! +"

    return scaledDerivativeAt(0, xxx).value();
}

Symsptr GeneralSpline::expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    return sptr;
}

Symsptr GeneralSpline::simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set)
{
    return sptr;
}

std::ostream& GeneralSpline::printOn(std::ostream& s) const
{
    s << "Spline(";
    s << *xx << ", ";
    s << degree << ", " << std::endl;
    s << "xs{";
    s << xs->at(0);
    for (size_t i = 1; i < xs->size(); i++)
    {
        s << ", " << xs->at(i);
    }
    s << "}, " << std::endl;
    s << "ys{";
    s << ys->at(0);
    for (size_t i = 1; i < ys->size(); i++)
    {
        s << ", " << ys->at(i);
    }
    s << "})" << std::endl;
    return s;
}
