/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <algorithm>
#include <cmath>

#include "GESpMatParPv.h"
#include "SimulationStoppingError.h"

using namespace MbD;

namespace {
    // Keep double precision but defer rounding to the double exponent range
    // until the solution is known. Different equations can have unrelated scales.
    struct ScaledValue {
        double fraction;
        int exponent;

        explicit ScaledValue(double value, int shift = 0)
        {
            fraction = std::frexp(value, &exponent);
            exponent += shift;
        }

        ScaledValue operator*(double factor) const
        {
            const ScaledValue other(factor);
            return ScaledValue(fraction * other.fraction, exponent + other.exponent);
        }

        ScaledValue operator/(double divisor) const
        {
            const ScaledValue other(divisor);
            return ScaledValue(fraction / other.fraction, exponent - other.exponent);
        }

        ScaledValue operator+(const ScaledValue& other) const
        {
            if (other.fraction == 0) return *this;
            if (fraction == 0) return other;
            const int common = std::max(exponent, other.exponent);
            return ScaledValue(std::scalbn(fraction, exponent - common)
                               + std::scalbn(other.fraction, other.exponent - common), common);
        }

        ScaledValue operator-(const ScaledValue& other) const
        {
            return *this + ScaledValue(-other.fraction, other.exponent);
        }
    };
}

std::shared_ptr<GESpMatParPv> GESpMatParPv::With()
{
    //Should not create abstract class.
    throw SimulationStoppingError("To be implemented.");
}

void GESpMatParPv::prepareRightHandSide(const FColDsptr& column, bool saveOriginal)
{
    rhsExponents.clear();
    rightHandSideB = saveOriginal ? column->copy() : column;
}

void GESpMatParPv::swapRightHandSide(size_t i, size_t j)
{
    rightHandSideB->swapElems(i, j);
    if (!rhsExponents.empty()) std::swap(rhsExponents[i], rhsExponents[j]);
}

bool GESpMatParPv::normalizeExtremeRow(size_t i, const SpRowDsptr& row, double maximum)
{
    // A multiplier can span two row scales and its product a third.
    // Reserve the remaining exponent range for pivot tolerance and growth.
    constexpr double limit = 0x1p300;
    auto& b = rightHandSideB->at(i);
    if (!std::isfinite(maximum) || !std::isfinite(b))
        throw SimulationStoppingError("Nonfinite sparse equation.");
    const bool normalize = maximum < 1 / limit || maximum > limit;
    if (!normalize && std::abs(b) <= limit && (b == 0 || std::abs(b) >= 1 / limit))
        return false;

    if (rhsExponents.empty()) rhsExponents.resize(m, 0);
    const auto rhs = normalize ? ScaledValue(b) / maximum : ScaledValue(b);
    b = rhs.fraction;
    rhsExponents[i] = rhs.exponent;
    if (!normalize) return false;

    auto normalized = row->clonesptr();
    for (auto& entry : *normalized) entry.second /= maximum;
    matrixA->at(i) = normalized->conditionedWithTol(singularPivotTolerance);
    return true;
}

void GESpMatParPv::forwardEliminateWithPivot(size_t p)
{
    //"rightHandSideB may be multidimensional."

    auto rowp = matrixA->at(p);
    auto app = rowp->at(p);
    auto elementsInPivotRow = std::make_shared<std::vector<const std::pair<const size_t, double>*>>(rowp->size() - 1);
    size_t index = 0;
    for (auto const& keyValue : *rowp) {
        if (keyValue.first != p) {
            elementsInPivotRow->at(index) = (&keyValue);
            index++;
        }
    }
    auto bp = rightHandSideB->at(p);
    for (size_t ii = 0; ii < markowitzPivotColCount; ii++)
    {
        auto i = rowPositionsOfNonZerosInPivotColumn->at(ii);
        auto rowi = matrixA->at(i);
        auto aip = rowi->at(p);
        rowi->erase(p);
        auto factor = aip / app;
        // Pivot entries are in ascending column order, so the destination never needs to rewind.
        auto pos = rowi->begin();
        for (auto keyValue : *elementsInPivotRow)
        {
            auto j = keyValue->first;
            auto apj = keyValue->second;
            while (pos != rowi->end() && pos->first < j) ++pos;
            if (pos == rowi->end() || pos->first != j)
                pos = rowi->emplace_hint(pos, j, 0.0);
            pos->second -= factor * apj;
            ++pos;
        }
        if (rhsExponents.empty()) {
            rightHandSideB->at(i) -= bp * factor;
        }
        else {
            auto& b = rightHandSideB->at(i);
            const auto updated = ScaledValue(b, rhsExponents[i]) - ScaledValue(bp, rhsExponents[p]) * factor;
            b = updated.fraction;
            rhsExponents[i] = updated.exponent;
        }
    }
}

void GESpMatParPv::backSubstituteIntoDU()
{
    //"DU is upper triangular with nonzero diagonals."

    double sum, duij, duii;
    //answerX = rightHandSideB->copyEmpty();
    assert(m == n);
    answerX = std::make_shared<FullColumn<double>>(m);
    if (!rhsExponents.empty()) {
        backSubstituteScaled();
        return;
    }
    answerX->at(n - 1) = rightHandSideB->at(m - 1) / matrixA->at(m - 1)->at(n - 1);
    //auto rhsZeroElement = this->rhsZeroElement();
    for (int i = (int)n - 2; i >= 0; i--)    //Use int because of decrement
    {
        auto rowi = matrixA->at(i);
        sum = 0.0; // rhsZeroElement copy.
        for (auto const& keyValue : *rowi) {
            auto j = keyValue.first;
            if (j > i) {
                duij = keyValue.second;
                sum += answerX->at(j) * duij;
            }
            else {
                duii = keyValue.second;
            }
        }
        answerX->at(i) = (rightHandSideB->at(i) - sum) / duii;
    }
}

void GESpMatParPv::backSubstituteScaled()
{
    for (size_t i = n; i-- > 0;) {
        const auto& row = *matrixA->at(i);
        // Match the ordinary dot product's order and subtract the sum once.
        ScaledValue sum(0.0);
        for (const auto& [j, coefficient] : row) {
            if (j > i) sum = sum + ScaledValue(answerX->at(j)) * coefficient;
        }
        const auto x = (ScaledValue(rightHandSideB->at(i), rhsExponents[i]) - sum) / row.at(i);
        answerX->at(i) = std::scalbn(x.fraction, x.exponent);
    }
}

void GESpMatParPv::postSolve()
{
    for (double value : *answerX) {
        if (!std::isfinite(value))
            throw SimulationStoppingError("Nonfinite sparse solution.");
    }
}
