/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <cassert>

#include <algorithm>
#include <type_traits>
#include <typeinfo>

#include <ostream>
#include <limits>

#include "Array.h"
#include "ScaledSumOfSquares.h"

namespace MbD {
    template<typename T>
    class FullVector : public Array<T>
    {
    public:
        FullVector() : Array<T>() {}
        FullVector(std::vector<T> vec) : Array<T>(vec) {}
        FullVector(size_t count) : Array<T>(count) {}
        FullVector(size_t count, const T& value) : Array<T>(count, value) {}
        FullVector(typename std::vector<T>::iterator begin, typename std::vector<T>::iterator end) : Array<T>(begin, end) {}
        FullVector(typename std::vector<T>::const_iterator begin, typename std::vector<T>::const_iterator end) : Array<T>(begin, end) {}
        FullVector(std::initializer_list<T> list) : Array<T>{ list } {}
        static std::shared_ptr<FullVector<T>> With(size_t count);

        // Numerical operations apply to the stored scalar components.
        double rootMeanSquare() requires detail::AlgebraComponent<T>;
        void magnifySelf(T factor) requires std::is_same_v<T, double>;
        void negateSelf() requires std::is_same_v<T, double>;
        void atitimes(size_t i, double factor) requires std::is_same_v<T, double>;
        bool isZero() requires detail::AlgebraComponent<T>;
        bool equaltol(std::shared_ptr<FullVector<T>> array, double tol) requires std::is_same_v<T, double>;
        bool equaltol(double target, double tol) requires std::is_same_v<T, double>;

        double dot(std::shared_ptr<FullVector<T>> vec) requires detail::AlgebraComponent<T>;
        void atiplusNumber(size_t i, T value) requires detail::AlgebraComponent<T>;
        void atiminusNumber(size_t i, T value) requires detail::AlgebraComponent<T>;
        virtual double sumOfSquares();
        virtual size_t numberOfElements();
        virtual void zeroSelf();
        void atiplusFullVector(size_t i, std::shared_ptr<FullVector<T>> fullVec) requires detail::AlgebraComponent<T>;
        void atiplusFullVectortimes(size_t i, std::shared_ptr<FullVector<T>> fullVec, T factor) requires detail::AlgebraComponent<T>;
        void equalSelfPlusFullVectortimes(std::shared_ptr<FullVector<T>> fullVec, T factor) requires detail::AlgebraComponent<T>;
        virtual double maxMagnitude();
        void normalizeSelf() requires detail::AlgebraComponent<T>;
        double length() requires detail::AlgebraComponent<T>;
        void accumulateSquares(detail::ScaledSumOfSquares& sum) const requires std::is_same_v<T, double>;
        virtual void conditionSelf();
        virtual void conditionSelfWithTol(double tol);
        // Copy components into a plain vector; pointer-valued components remain shared.
        std::shared_ptr<FullVector<T>> copyComponents() const;
        // Preserve concrete type and object state. Subclasses must override to avoid slicing.
        virtual std::shared_ptr<FullVector<T>> clonesptr();
        bool isIncreasing();
        bool isIncreasingIfExceptionsAreLessThan(double tol) requires detail::AlgebraComponent<T>;
        bool isDecreasingIfExceptionsAreLessThan(double tol) requires detail::AlgebraComponent<T>;

        std::ostream& printOn(std::ostream& s) const override;

    protected:
        void requireArithmeticComponents(const FullVector* source) const {
            this->requireSourceRange(source);
            if constexpr (!std::is_arithmetic_v<T>) {
                for (size_t i = 0; i < this->size(); ++i) {
                    if (!this->at(i) || !source->at(i))
                        throw SimulationStoppingError("Vector arithmetic requires populated components.");
                }
            }
        }

        // Both vectors have the same length, checked by the calling operation.
        double dotComponents(const FullVector<T>& other) const requires detail::AlgebraComponent<T> {
            assert(this->size() == other.size());
            double result = 0;
            for (size_t i = 0; i < this->size(); ++i)
                result += (*this)[i] * other[i];
            return result;
        }

        // Difference operators may supply more history than the current order uses.
        template<typename Column>
        std::shared_ptr<Column> weightedColumns(const std::vector<std::shared_ptr<Column>>* series) const
            requires detail::AlgebraComponent<T>
        {
            if (!series || series->size() < this->size())
                throw SimulationStoppingError("Insufficient columns for weighted sum.");
            if (series->empty()) return std::make_shared<Column>(0);
            if (!series->front()) throw SimulationStoppingError("Missing first column in weighted sum.");
            const auto count = series->front()->size();
            for (size_t i = 0; i < this->size(); ++i) {
                const auto& column = series->at(i);
                if (!column || column->size() != count)
                    throw SimulationStoppingError("Weighted sum requires populated columns of equal length.");
            }
            auto result = std::make_shared<Column>(count);
            for (size_t k = 0; k < count; ++k) {
                double sum = 0.0;
                for (size_t i = 0; i < this->size(); ++i)
                    sum += this->at(i) * series->at(i)->at(k);
                result->at(k) = sum;
            }
            return result;
        }

        template<typename Concrete>
        void requireCloneType() const {
            if (typeid(*this) != typeid(Concrete))
                throw SimulationStoppingError("Derived vector types must override clonesptr().");
        }

    private:
        void requireOrderedComponents() const {
            if constexpr (std::is_same_v<T, double>) {
                for (double value : *this)
                    if (std::isnan(value)) throw SimulationStoppingError("NaN in vector ordering.");
            }
        }

        // Given high > low, compare the exact gap with tol. Subtract the
        // larger addend first so close comparisons are exact, and never
        // form a potentially overflowing sum of opposite-sign magnitudes.
        static bool gapExceeds(double high, double low, double tol) {
            if (!std::isfinite(high) || !std::isfinite(low)) return true;
            const double larger = std::max(std::abs(high), std::abs(low));
            const double smaller = std::min(std::abs(high), std::abs(low));
            if (low < 0 && high > 0)
                return larger > tol || smaller > tol - larger;
            return larger > tol && larger - std::max(smaller, tol) > std::min(smaller, tol);
        }
    };

    template<typename T>
    inline std::shared_ptr<FullVector<T>> FullVector<T>::With(size_t count)
    {
        auto inst = std::make_shared<FullVector<T>>(count);
        inst->initialize();
        return inst;
    }

    template<typename T>
    inline double FullVector<T>::dot(std::shared_ptr<FullVector<T>> vec) requires detail::AlgebraComponent<T>
    {
        if (!vec || vec->size() != this->size())
            throw SimulationStoppingError("Dot product dimensions do not match.");
        return dotComponents(*vec);
    }

    template<typename T>
    inline void FullVector<T>::atiplusNumber(size_t i, T value) requires detail::AlgebraComponent<T>
    {
        this->at(i) += value;
    }

    template<typename T>
    inline void FullVector<T>::atiminusNumber(size_t i, T value) requires detail::AlgebraComponent<T>
    {
        this->at(i) -= value;
    }

    template<typename T>
    inline double FullVector<T>::sumOfSquares()
    {
        if constexpr (std::is_same_v<T, double>) {
            detail::ScaledSumOfSquares sum;
            for (size_t i = 0; i < this->size(); ++i) {
                const auto value = this->at(i);
                if (std::isnan(value))
                    throw SimulationStoppingError("NaN in FullVector::sumOfSquares at index " + std::to_string(i) + ".");
                sum.add(value);
            }
            return sum.sumOfSquares();
        } else {
            throw SimulationStoppingError("FullVector::sumOfSquares requires double components.");
        }
    }

    template<typename T>
    inline size_t FullVector<T>::numberOfElements()
    {
        return this->size();
    }

    template<typename T>
    inline void FullVector<T>::zeroSelf()
    {
        if constexpr (std::is_same_v<T, double>) {
            std::fill(this->begin(), this->end(), T{});
        } else {
            throw SimulationStoppingError("FullVector::zeroSelf requires double components.");
        }
    }

    template<typename T>
    inline void FullVector<T>::atiplusFullVector(size_t i1, std::shared_ptr<FullVector<T>> fullVec) requires detail::AlgebraComponent<T>
    {
        this->requireDestinationRange(i1, fullVec.get());
        for (size_t ii = 0; ii < fullVec->size(); ii++)
        {
            auto i = i1 + ii;
            this->at(i) += fullVec->at(ii);
        }
    }

    template<typename T>
    inline void FullVector<T>::atiplusFullVectortimes(size_t i1, std::shared_ptr<FullVector<T>> fullVec, T factor) requires detail::AlgebraComponent<T>
    {
        this->requireDestinationRange(i1, fullVec.get());
        for (size_t ii = 0; ii < fullVec->size(); ii++)
        {
            auto i = i1 + ii;
            this->at(i) += fullVec->at(ii) * factor;
        }
    }

    template<typename T>
    inline void FullVector<T>::equalSelfPlusFullVectortimes(std::shared_ptr<FullVector<T>> fullVec, T factor) requires detail::AlgebraComponent<T>
    {
        this->requireSourceRange(fullVec.get());
        for (size_t i = 0; i < this->size(); i++)
        {
            this->atiplusNumber(i, fullVec->at(i) * factor);
        }
    }

    template<typename T>
    inline double FullVector<T>::maxMagnitude()
    {
        if constexpr (std::is_same_v<T, double>) {
            T largest = 0;
            for (size_t i = 0; i < this->size(); ++i) {
                const auto value = this->at(i);
                if (std::isnan(value))
                    throw SimulationStoppingError("NaN in FullVector::maxMagnitude at index " + std::to_string(i) + ".");
                largest = std::max(largest, std::abs(value));
            }
            return static_cast<double>(largest);
        } else {
            throw SimulationStoppingError("FullVector::maxMagnitude requires double components.");
        }
    }

    template<typename T>
    inline void FullVector<T>::normalizeSelf() requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            detail::ScaledSumOfSquares sum;
            accumulateSquares(sum);
            if (!sum.finite() || sum.zero())
                throw SimulationStoppingError("Normalization requires a finite nonzero vector.");
            for (auto& value : *this) value = static_cast<T>(sum.normalized(value));
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline double FullVector<T>::length() requires detail::AlgebraComponent<T>
    {
        detail::ScaledSumOfSquares sum;
        for (size_t i = 0; i < this->size(); i++)
        {
            double elem = this->at(i);
            sum.add(elem);
        }
        return sum.norm();
    }

    template<typename T>
    inline void FullVector<T>::accumulateSquares(detail::ScaledSumOfSquares& sum) const requires std::is_same_v<T, double>
    {
        for (double value : *this) sum.add(value);
    }

    template<typename T>
    inline void FullVector<T>::conditionSelf()
    {
        if constexpr (std::is_same_v<T, double>) {
            conditionSelfWithTol(this->maxMagnitude() * std::numeric_limits<T>::epsilon());
        } else {
            throw SimulationStoppingError("Vector conditioning requires double components.");
        }
    }

    template<typename T>
    inline void FullVector<T>::conditionSelfWithTol(double tol)
    {
        if constexpr (std::is_same_v<T, double>) {
            detail::requireConditioningTolerance(tol);
            maxMagnitude(); // Inspect every component before mutation.
            for (auto& value : *this)
                if (std::abs(value) < tol) value = T{};
        } else {
            throw SimulationStoppingError("Vector conditioning requires double components.");
        }
    }

    template<typename T>
    inline std::shared_ptr<FullVector<T>> FullVector<T>::clonesptr()
    {
        this->template requireCloneType<FullVector<T>>();
        return std::make_shared<FullVector<T>>(*this);
    }

    template<typename T>
    inline std::shared_ptr<FullVector<T>> FullVector<T>::copyComponents() const
    {
        return std::make_shared<FullVector<T>>(std::vector<T>(this->begin(), this->end()));
    }

    template<typename T>
    inline bool FullVector<T>::isIncreasing()
    {
        requireOrderedComponents();
        return std::is_sorted(this->begin(), this->end());
    }

    template<typename T>
    inline bool FullVector<T>::isIncreasingIfExceptionsAreLessThan(double tol) requires detail::AlgebraComponent<T>
    {
        if (!std::isfinite(tol) || tol < 0)
            throw SimulationStoppingError("Ordering tolerance must be finite and nonnegative.");
        requireOrderedComponents();
        for (size_t i = 1; i < this->size(); ++i) {
            const auto& previous = this->at(i - 1);
            const auto& next = this->at(i);
            if constexpr (std::is_same_v<T, double>) {
                if (previous > next && gapExceeds(previous, next, tol)) return false;
            }
            else if (previous > next && previous - tol > next) return false;
        }
        return true;
    }

    template<typename T>
    inline bool FullVector<T>::isDecreasingIfExceptionsAreLessThan(double tol) requires detail::AlgebraComponent<T>
    {
        if (!std::isfinite(tol) || tol < 0)
            throw SimulationStoppingError("Ordering tolerance must be finite and nonnegative.");
        requireOrderedComponents();
        for (size_t i = 1; i < this->size(); ++i) {
            const auto& previous = this->at(i - 1);
            const auto& next = this->at(i);
            if constexpr (std::is_same_v<T, double>) {
                if (previous < next && gapExceeds(next, previous, tol)) return false;
            }
            else if (previous < next && previous + tol < next) return false;
        }
        return true;
    }

    template<typename T>
    inline std::ostream& FullVector<T>::printOn(std::ostream& s) const
    {
        s << "FullVec{";
        for (size_t i = 0; i < this->size(); i++)
        {
            if (i > 0) s << ", ";
            detail::writeComponent(s, this->at(i));
        }
        s << "}";
        return s;
    }

    template<typename T>
    inline double FullVector<T>::rootMeanSquare() requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            detail::ScaledSumOfSquares sum;
            accumulateSquares(sum);
            return sum.rootMeanSquare(this->numberOfElements());
        } else {
            return std::sqrt(this->sumOfSquares() / this->numberOfElements());
        }
    }

    template<typename T>
    inline void FullVector<T>::magnifySelf(T factor) requires std::is_same_v<T, double>
    {
        for (size_t i = 0; i < this->size(); i++)
        {
            this->at(i) *= factor;
        }
    }

    template<typename T>
    inline void FullVector<T>::negateSelf() requires std::is_same_v<T, double>
    {
        magnifySelf(-1);
    }

    template<typename T>
    inline void FullVector<T>::atitimes(size_t i, double factor) requires std::is_same_v<T, double>
    {
        this->at(i) *= factor;
    }

    template<typename T>
    inline bool FullVector<T>::isZero() requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_arithmetic_v<T>) {
            for (size_t i = 0; i < this->size(); i++)
            {
                if (this->at(i) != T{}) {
                    return false;
                }
            }
        }
        else {
            for (size_t i = 0; i < this->size(); i++)
            {
                if (!this->at(i)) throw SimulationStoppingError("Missing component in FullVector::isZero.");
                if (!this->at(i)->isZero()) {
                    return false;
                }
            }
        }
        return true;
    }

    template <typename T>
    inline bool FullVector<T>::equaltol(std::shared_ptr<FullVector<T>> array, double tol) requires std::is_same_v<T, double>
    {
        if (!array)
            return false;
        const auto n = this->size();
        if (n != array->size())
            return false;
        for (size_t i = 0; i < n; i++)
        {
            if (!Numeric::equaltol(static_cast<double>((*this)[i]), static_cast<double>((*array)[i]), tol))
                return false;
        }
        return true;
    }

    template <typename T>
    inline bool FullVector<T>::equaltol(double target, double tol) requires std::is_same_v<T, double>
    {
        const auto n = this->size();
        for (size_t i = 0; i < n; i++)
        {
            if (!Numeric::equaltol(static_cast<double>((*this)[i]), target, tol))
                return false;
        }
        return true;
    }

}
