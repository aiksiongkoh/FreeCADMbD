/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <type_traits>
#include <algorithm>
#include <map>
#include <fstream>
#include <cmath>
#include <sstream> 
#include <iomanip>
#include <cstdint>
#include <limits>
#include "ArrayComponent.h"
#include "SimulationStoppingError.h"
#include "ScaledSumOfSquares.h"

namespace MbD {
    template<typename T>
    class SparseVector : public std::map<size_t, T>
    {
        static_assert(detail::StorageComponent<T>, "SparseVector floating-point components must be double.");
    public:
        size_t n = 0;
        SparseVector() {}
        SparseVector(size_t n) : std::map<size_t, T>(), n(n) {}
        SparseVector(std::initializer_list<std::pair<const size_t, T>> list) : std::map<size_t, T>{ list } {
            for (const auto& entry : *this) includeIndex(entry.first);
        }
        SparseVector(std::initializer_list<std::initializer_list<T>> list) {
            for (auto pair : list) {
                if (pair.size() != 2)
                    throw SimulationStoppingError("A sparse entry requires an index and a value.");
                auto element = pair.begin();
                const size_t index = checkedIndex(*element++);
                const T value = *element;
                includeIndex(index);
                this->insert(std::pair<const size_t, T>(index, value));
            }
        }
        void requireValidIndices() const {
            // Map keys are ordered, so the last index bounds every stored entry.
            if (!this->empty() && this->rbegin()->first >= this->n)
                throw SimulationStoppingError("A sparse entry exceeds its logical dimension.");
        }
        virtual ~SparseVector() = default;
        void noop();
        double rootMeanSquare() requires detail::AlgebraComponent<T>;
        size_t numberOfElements();
        double sumOfSquares() requires detail::AlgebraComponent<T>;
        void accumulateSquares(detail::ScaledSumOfSquares& sum) const requires std::is_same_v<T, double>;
        void atiput(size_t i, T value);
        void atiplusNumber(size_t i, double value) requires detail::AlgebraComponent<T>;
        void atiminusNumber(size_t i, double value) requires detail::AlgebraComponent<T>;
        void zeroSelf() requires detail::AlgebraComponent<T>;
        bool isZero() requires detail::AlgebraComponent<T>;
        double maxMagnitude() requires detail::AlgebraComponent<T>;
        void magnifySelf(T factor) requires detail::AlgebraComponent<T>;
        virtual std::string to_CSV() { return std::as_const(*this).to_CSV(); }
        virtual std::string to_CSV() const;
        void outputCSV(std::string filename) const;
        void appendCSV(std::string filename) const;
        void outputCSV(std::string filename);
        void appendCSV(std::string filename);
        void aaaa();

        virtual std::ostream& printOn(std::ostream& s) const;
        friend std::ostream& operator<<(std::ostream& s, const SparseVector& spVec)
        {
            return spVec.printOn(s);
        }

    private:
        void includeIndex(size_t index) {
            if (index == std::numeric_limits<size_t>::max())
                throw SimulationStoppingError("Sparse index exceeds the representable logical dimension.");
            n = std::max(n, index + 1);
        }
        static size_t checkedIndex(T value) {
            if constexpr (std::is_integral_v<T>) {
                if constexpr (std::is_signed_v<T>) {
                    if (value < 0) throw SimulationStoppingError("A sparse index must be nonnegative.");
                }
                const auto index = static_cast<std::uintmax_t>(value);
                if (index >= std::numeric_limits<size_t>::max())
                    throw SimulationStoppingError("Sparse index exceeds the representable logical dimension.");
                return static_cast<size_t>(index);
            } else {
                // Compare against the exact exclusive bound before converting.
                // includeIndex also rejects SIZE_MAX when it is representable.
                const double limit = std::ldexp(1.0, std::numeric_limits<size_t>::digits);
                const double index = static_cast<double>(value);
                if (!std::isfinite(index) || index < 0 || std::floor(index) != index
                    || index >= limit)
                    throw SimulationStoppingError("A sparse index must be a finite representable nonnegative integer.");
                return static_cast<size_t>(index);
            }
        }
    };

    template<typename T>
    inline double SparseVector<T>::rootMeanSquare() requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            detail::ScaledSumOfSquares sum;
            accumulateSquares(sum);
            return sum.rootMeanSquare(numberOfElements());
        } else {
            return std::sqrt(sumOfSquares() / numberOfElements());
        }
    }

    template<typename T>
    inline void SparseVector<T>::accumulateSquares(detail::ScaledSumOfSquares& sum) const requires std::is_same_v<T, double>
    {
        requireValidIndices();
        for (const auto& entry : *this) sum.add(entry.second);
    }

    template<typename T>
    inline size_t SparseVector<T>::numberOfElements()
    {
        return n;
    }

    template<typename T>
    inline double SparseVector<T>::sumOfSquares() requires detail::AlgebraComponent<T>
    {
        requireValidIndices();
        detail::ScaledSumOfSquares sum;
        for (auto const& keyValue : *this)
        {
            if (std::isnan(keyValue.second))
                throw SimulationStoppingError("NaN in SparseVector::sumOfSquares at index " + std::to_string(keyValue.first) + ".");
            sum.add(keyValue.second);
        }
        return sum.sumOfSquares();
    }

    template<typename T>
    inline void SparseVector<T>::atiput(size_t i, T value)
    {
        requireValidIndices();
        if (i >= n) throw SimulationStoppingError("Sparse write exceeds the logical dimension.");
        (*this)[i] = value;
    }

    template<typename T>
    inline void SparseVector<T>::atiplusNumber(size_t i, double value) requires detail::AlgebraComponent<T>
    {
        requireValidIndices();
        if (i >= n) throw SimulationStoppingError("Sparse write exceeds the logical dimension.");
        if constexpr (std::is_same_v<T, double>) {
            (*this)[i] += value;
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline void SparseVector<T>::atiminusNumber(size_t i, double value) requires detail::AlgebraComponent<T>
    {
        requireValidIndices();
        if (i >= n) throw SimulationStoppingError("Sparse write exceeds the logical dimension.");
        (*this)[i] -= value;
    }

    template<typename T>
    inline void SparseVector<T>::zeroSelf() requires detail::AlgebraComponent<T>
    {
        requireValidIndices();
        if constexpr (std::is_same_v<T, double>) {
            this->clear();
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline void SparseVector<T>::noop()
    {
    }

    template<typename T>
    inline double SparseVector<T>::maxMagnitude() requires detail::AlgebraComponent<T>
    {
        requireValidIndices();
        double max = 0.0;
        for (const auto& keyValue : *this) {
            auto val = keyValue.second;
            if (std::isnan(val))
                throw SimulationStoppingError("NaN in SparseVector::maxMagnitude at index " + std::to_string(keyValue.first) + ".");
            if (val < 0.0) val = -val;
            if (max < val) max = val;
        }
        return max;
    }

    template<typename T>
    inline void SparseVector<T>::magnifySelf(T factor) requires detail::AlgebraComponent<T>
    {
        requireValidIndices();
        for (const auto& keyValue : *this) {
            auto key = keyValue.first;
            auto val = keyValue.second;
            val *= factor;
            this->at(key) = val;
        }
    }

    template<typename T>
    inline std::string SparseVector<T>::to_CSV() const
    {
        requireValidIndices();
        std::stringstream ss;
        ss.exceptions(std::ios::badbit | std::ios::failbit);
        ss.imbue(std::locale::classic());
        ss << std::setprecision(std::numeric_limits<double>::max_digits10);
        for (size_t i = 0; i < n; i++) {
            auto it = this->find(i);
            if (it == this->end()) {
                ss << 0.0;
            }
            else {
                detail::writeComponent(ss, it->second);
            }
            if (i < n - 1) {
                ss << ", ";
            }
            else {
                ss << std::endl;
            }
        }
        return ss.str();
    }

    template<typename T>
    inline void SparseVector<T>::outputCSV(std::string filename)
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::trunc);
    }

    template<typename T>
    inline void SparseVector<T>::appendCSV(std::string filename)
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::app);
    }

    template<typename T>
    inline void SparseVector<T>::outputCSV(std::string filename) const
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::trunc);
    }

    template<typename T>
    inline void SparseVector<T>::appendCSV(std::string filename) const
    {
        detail::writeArrayCSV(filename, to_CSV(), std::ios_base::app);
    }

    template<typename T>
    inline void SparseVector<T>::aaaa()
    {
    }

    template<typename T>
    inline std::ostream& SparseVector<T>::printOn(std::ostream& s) const
    {

        std::stringstream ss;
        ss.exceptions(std::ios::badbit | std::ios::failbit);
        ss.imbue(std::locale::classic());
        ss << std::setprecision(std::numeric_limits<double>::max_digits10);
        ss << "{" << std::endl;
        size_t index = 0;
        for (const auto& keyValue : *this) {
            if (index > 0) ss << ", " << std::endl;
            ss << keyValue.first;
            ss << "->";
            detail::writeComponent(ss, keyValue.second);
            index++;
        }
        ss << std::endl << "}";
        s << ss.str();
        return s;
    }
    template<typename T>
    inline bool SparseVector<T>::isZero() requires detail::AlgebraComponent<T>
    {
        requireValidIndices();
        // Missing entries are zero; explicit stored zeros are allowed.
        for (const auto& entry : *this) {
            if (entry.second != T{}) return false;
        }
        return true;
    }

}

