/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <memory>
#include <cmath>

#include "SparseVector.h"
#include "FullRow.h"

namespace MbD {
    template<typename T>
    class SparseRow;
    template<typename T>
    using SpRowsptr = std::shared_ptr<SparseRow<T>>;
    using SpRowDsptr = std::shared_ptr<SparseRow<double>>;

    template<typename T>
    class SparseRow : public SparseVector<T>
    {
    public:
        SparseRow() {}
        SparseRow(size_t n) : SparseVector<T>(n) {}
        SparseRow(std::initializer_list<std::pair<const size_t, T>> list) : SparseVector<T>{ list } {}
        SparseRow(std::initializer_list<std::initializer_list<T>> list) : SparseVector<T>{ list } {}
        SpRowDsptr timesconditionedWithTol(double scaling, double tol) requires detail::AlgebraComponent<T>;
        SpRowDsptr conditionedWithTol(double tol) requires detail::AlgebraComponent<T>;
        SpRowsptr<T> times(T a) requires detail::AlgebraComponent<T>;
        void atiplusFullRow(size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        void atiminusFullRow(size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        void atiplusFullRowtimes(size_t j, FRowsptr<T> fullRow, double factor) requires detail::AlgebraComponent<T>;
        void atiplusSparseRow(size_t j, SpRowsptr<T> spRow) requires detail::AlgebraComponent<T>;
        T timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        SpRowsptr<T> plusSparseRow(SpRowsptr<T> spMat) requires detail::AlgebraComponent<T>;
        SpRowsptr<T> clonesptr();

    };

    template<typename T>
    inline SpRowDsptr SparseRow<T>::timesconditionedWithTol(double scaling, double tol) requires detail::AlgebraComponent<T>
    {
        this->requireValidIndices();
        if constexpr (std::is_same_v<T, double>) {
            detail::requireConditioningTolerance(tol);
            if (std::isnan(scaling))
                throw SimulationStoppingError("NaN scaling in SparseRow::timesconditionedWithTol.");
            auto answer = std::make_shared<SparseRow<double>>(this->numberOfElements());
            for (auto const& keyValue : *this)
            {
                auto val = keyValue.second * scaling;
                if (std::isnan(val))
                    throw SimulationStoppingError("NaN in SparseRow::timesconditionedWithTol at index " + std::to_string(keyValue.first) + ".");
                if (std::abs(val) >= tol) (*answer)[keyValue.first] = val;
            }
            return answer;
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline SpRowDsptr SparseRow<T>::conditionedWithTol(double tol) requires detail::AlgebraComponent<T>
    {
        this->requireValidIndices();
        if constexpr (std::is_same_v<T, double>) {
            detail::requireConditioningTolerance(tol);
            auto answer = std::make_shared<SparseRow<double>>(this->numberOfElements());
            for (auto const& keyValue : *this)
            {
                auto val = keyValue.second;
                if (std::isnan(val))
                    throw SimulationStoppingError("NaN in SparseRow::conditionedWithTol at index " + std::to_string(keyValue.first) + ".");
                if (std::abs(val) >= tol) (*answer)[keyValue.first] = val;
            }
            return answer;
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline SpRowsptr<T> SparseRow<T>::times(T a) requires detail::AlgebraComponent<T>
    {
        auto answer = std::make_shared<SparseRow<T>>(*this);
        answer->magnifySelf(a);
        return answer;
    }

    template<typename T>
    inline void SparseRow<T>::atiplusFullRow(size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->requireValidIndices();
        if (!fullRow || j > this->n || fullRow->size() > this->n - j)
            throw SimulationStoppingError("Sparse-row addition exceeds the logical dimension.");
        for (size_t jj = 0; jj < fullRow->size(); jj++)
        {
            (*this)[j + jj] += fullRow->at(jj);
        }
    }

    template<typename T>
    inline void SparseRow<T>::atiminusFullRow(size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->requireValidIndices();
        if (!fullRow || j > this->n || fullRow->size() > this->n - j)
            throw SimulationStoppingError("Sparse-row subtraction exceeds the logical dimension.");
        for (size_t jj = 0; jj < fullRow->size(); jj++)
        {
            (*this)[j + jj] -= fullRow->at(jj);
        }
    }

    template<typename T>
    inline void SparseRow<T>::atiplusFullRowtimes(size_t j, FRowsptr<T> fullRow, double factor) requires detail::AlgebraComponent<T>
    {
        this->requireValidIndices();
        if (!fullRow || j > this->n || fullRow->size() > this->n - j)
            throw SimulationStoppingError("Sparse-row addition exceeds the logical dimension.");
        for (size_t jj = 0; jj < fullRow->size(); jj++)
        {
            (*this)[j + jj] += fullRow->at(jj) * factor;
        }
    }

    template<typename T>
    inline void SparseRow<T>::atiplusSparseRow(size_t j, SpRowsptr<T> spRow) requires detail::AlgebraComponent<T>
    {
        this->requireValidIndices();
        if constexpr (std::is_same_v<T, double>) {
            if (!spRow || j > this->n || spRow->n > this->n - j)
                throw SimulationStoppingError("Sparse-row addition exceeds the logical dimension.");
            spRow->requireValidIndices();
            for (const auto& entry : *spRow) (*this)[j + entry.first] += entry.second;
        } else {
            throw SimulationStoppingError("Sparse-row arithmetic requires double components.");
        }
    }

    template<typename T>
    inline T SparseRow<T>::timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        if (!fullCol || fullCol->size() != this->n)
            throw SimulationStoppingError("Sparse-row/column product dimensions do not match.");
        this->requireValidIndices();
        T sum = 0.0;
        for (auto const& keyValue : *this) {
            sum += fullCol->at(keyValue.first) * keyValue.second;
        }
        return sum;
    }

    template<typename T>
    inline SpRowsptr<T> SparseRow<T>::plusSparseRow(SpRowsptr<T> spRow) requires detail::AlgebraComponent<T>
    {
        if (!spRow || this->n != spRow->n)
            throw SimulationStoppingError("Sparse-row sum dimensions do not match.");
        this->requireValidIndices();
        spRow->requireValidIndices();
        auto answer = clonesptr();
        for (auto const& keyValue : *spRow)
        {
            auto key = keyValue.first;
            auto val = keyValue.second;
            if (answer->find(key) == answer->end()) {
                (*answer)[key] = val;
            }
            else {
                (*answer)[key] = val + answer->at(key);
            }
        }
        return answer;
    }

    template<typename T>
    inline std::shared_ptr<SparseRow<T>> SparseRow<T>::clonesptr()
    {
        return std::make_shared<SparseRow<T>>(*this);
    }
}

