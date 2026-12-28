/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include <unordered_map>
#include <unordered_set>

#include "Array.h"
#include "ScaledSumOfSquares.h"

namespace MbD {

    template<typename T>
    class RowTypeMatrix : public Array<T>
    {
    protected:
        using Array<T>::With; // The inherited factory constructs plain array storage.
        RowTypeMatrix() {}
        RowTypeMatrix(size_t m) : Array<T>(m) {}
        RowTypeMatrix(std::initializer_list<T> list) : Array<T>{ list } {}
    public:
        // Copy row elements into existing rows; preserve row pointers and dimensions.
        // Requires nonnull x/rows and sufficient destination row/column sizes.
        // Copied destination rows must be unique, including against trailing rows.
        // Cross-row source/destination overlap is rejected before any writes.
        // This protocol is supported by full rows, not sparse map rows.
        void copyValuesFrom(std::shared_ptr<const RowTypeMatrix<T>> x)
            requires requires(T row) { row->copyElementsFrom(row); };
        virtual void zeroSelf() = 0;
        virtual double sumOfSquares() = 0;
        virtual double maxMagnitude() = 0;
        double rootMeanSquare() requires requires(T row) { row->rootMeanSquare(); };
        bool isZero() requires requires(T row) { row->isZero(); };
        virtual size_t numberOfElements();
        size_t nrow() {
            return this->size();
        }
        size_t ncol() {
            if (this->empty()) return emptyColumns_;
            if (!this->at(0)) throw SimulationStoppingError("Matrix rows must be populated.");
            return this->at(0)->numberOfElements();
        }
        using Array<T>::to_CSV;
        std::string to_CSV() const override;

    protected:
        double sumRowSquares() const {
            checkedWidth();
            double total = 0;
            for (const auto& row : *this) {
                const double squares = row->sumOfSquares();
                if (squares < std::numeric_limits<double>::min() && !row->isZero()) {
                    // Avoid rounding each tiny row separately. Keep the original
                    // row-wise reduction order for ordinary matrix inputs.
                    detail::ScaledSumOfSquares sum;
                    for (const auto& item : *this) item->accumulateSquares(sum);
                    return sum.sumOfSquares();
                }
                total += squares;
            }
            return total;
        }

        // Single-row operations are also used while other rows are being built.
        const T& checkedRow(size_t i) const {
            const auto& row = this->at(i);
            if (!row) throw SimulationStoppingError("Matrix rows must be populated.");
            if constexpr (requires { row->requireValidIndices(); })
                row->requireValidIndices();
            return row;
        }

        size_t checkedWidth() const {
            if (this->empty()) return emptyColumns_;
            const auto columns = checkedRow(0)->numberOfElements();
            for (size_t i = 1; i < this->size(); ++i) {
                if (checkedRow(i)->numberOfElements() != columns)
                    throw SimulationStoppingError("Matrix rows must have equal widths.");
            }
            return columns;
        }

        // Nonempty matrices derive their width from rows; retain explicit 0-by-N shapes.
        size_t emptyColumns_ = 0;
        void requireWritableRows(size_t first, size_t count) const;
        void requireWritableColumns(size_t first, size_t count, size_t column, size_t width) const;
    };

    template<typename T>
    inline void RowTypeMatrix<T>::copyValuesFrom(std::shared_ptr<const RowTypeMatrix<T>> x)
        requires requires(T row) { row->copyElementsFrom(row); }
    {
        if (!x || this->size() < x->size()) {
            throw SimulationStoppingError("Matrix value copy requires a source and sufficient destination rows.");
        }
        std::unordered_map<const void*, size_t> destinations;
        for (size_t i = 0; i < x->size(); ++i) {
            const auto& target = this->at(i);
            const auto& source = x->at(i);
            if (!target || !source || target->size() < source->size()) {
                throw SimulationStoppingError("Matrix value copy requires populated rows and sufficient destination columns.");
            }
            if (!destinations.emplace(target.get(), i).second) {
                throw SimulationStoppingError("Matrix value copy requires distinct destination rows.");
            }
        }
        for (size_t i = x->size(); i < this->size(); ++i) {
            if (destinations.contains(this->at(i).get())) {
                throw SimulationStoppingError("Matrix value copy must not modify a shared trailing row.");
            }
        }
        for (size_t i = 0; i < x->size(); ++i) {
            const auto target = destinations.find(x->at(i).get());
            if (target != destinations.end() && target->second != i) {
                throw SimulationStoppingError("Matrix value copy does not support cross-row overlap.");
            }
        }
        for (size_t i = 0; i < x->size(); i++) {
            this->at(i)->copyElementsFrom(x->at(i));
        }
    }
    template<typename T>
    inline void RowTypeMatrix<T>::requireWritableRows(size_t first, size_t count) const
    {
        if (first > this->size() || count > this->size() - first)
            throw SimulationStoppingError("Matrix block exceeds destination rows.");
        if (count == 0) return;
        if (count <= 4) {
            const void* local[4];
            for (size_t i = 0; i < count; ++i) {
                const auto& row = checkedRow(first + i);
                for (size_t j = 0; j < i; ++j)
                    if (row.get() == local[j])
                        throw SimulationStoppingError("Matrix block writes require populated distinct destination rows.");
                local[i] = row.get();
            }
            // Pad with a touched row so null rows outside the block remain legal.
            for (size_t i = count; i < 4; ++i) local[i] = local[0];
            for (size_t i = 0; i < this->size(); ++i) {
                if (i >= first && i - first < count) continue;
                const auto candidate = (*this)[i].get();
                if (candidate == local[0] || candidate == local[1] ||
                    candidate == local[2] || candidate == local[3])
                    throw SimulationStoppingError("Matrix block write would modify a shared row outside the block.");
            }
            return;
        }
        std::unordered_set<const void*> rows;
        rows.reserve(count);
        for (size_t k = 0; k < count; ++k) {
            const auto& row = checkedRow(first + k);
            if (!rows.insert(row.get()).second)
                throw SimulationStoppingError("Matrix block writes require populated distinct destination rows.");
        }
        for (size_t k = 0; k < this->size(); ++k) {
            if ((k < first || k - first >= count) && rows.contains(this->at(k).get()))
                throw SimulationStoppingError("Matrix block write would modify a shared row outside the block.");
        }
    }

    template<typename T>
    inline void RowTypeMatrix<T>::requireWritableColumns(size_t first, size_t count, size_t column, size_t width) const
    {
        requireWritableRows(first, count);
        const auto checkWidth = [column, width](size_t size) {
            if (column > size || width > size - column)
                throw SimulationStoppingError("Matrix block exceeds destination columns.");
        };
        if (count == 0) checkWidth(checkedWidth());
        for (size_t k = 0; k < count; ++k)
            checkWidth(this->at(first + k)->numberOfElements());
    }

    template<typename T>
    inline size_t RowTypeMatrix<T>::numberOfElements()
    {
        const auto rows = this->nrow(), columns = checkedWidth();
        if (rows != 0 && columns > std::numeric_limits<size_t>::max() / rows)
            throw SimulationStoppingError("Matrix logical element count is not representable.");
        return rows * columns;
    }

    template<typename T>
    inline std::string RowTypeMatrix<T>::to_CSV() const
    {
        checkedWidth();
        std::stringstream ss;
        ss.exceptions(std::ios::badbit | std::ios::failbit);
        ss << std::setprecision(std::numeric_limits<double>::max_digits10);
        auto n = this->size();
        for (size_t i = 0; i < n; i++) {
            ss << this->at(i)->to_CSV();
        }
        return ss.str();
    }

    template<typename T>
    inline double RowTypeMatrix<T>::rootMeanSquare() requires requires(T row) { row->rootMeanSquare(); }
    {
        const auto count = this->numberOfElements();
        if constexpr (requires(T row, detail::ScaledSumOfSquares& sum) { row->accumulateSquares(sum); }) {
            detail::ScaledSumOfSquares sum;
            for (const auto& row : *this) row->accumulateSquares(sum);
            return sum.rootMeanSquare(count);
        } else {
            return std::sqrt(this->sumOfSquares() / count);
        }
    }

    template<typename T>
    inline bool RowTypeMatrix<T>::isZero() requires requires(T row) { row->isZero(); }
    {
        checkedWidth();
        for (const auto& row : *this) {
            if (!row->isZero()) return false;
        }
        return true;
    }

}

