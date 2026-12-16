/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <type_traits>
#include <unordered_set>

#include "RowTypeMatrix.h"
#include "SparseRow.h"
#include "DiagonalMatrix.h"
#include "FullMatrix.h"

namespace MbD {
    template<typename T>
    class SparseMatrix;
    template<typename T>
    using SpMatsptr = std::shared_ptr<SparseMatrix<T>>;
    using SpMatDsptr = std::shared_ptr<SparseMatrix<double>>;

    template<typename T>
    class SparseMatrix : public RowTypeMatrix<SpRowsptr<T>>
    {
        static_assert(std::is_same_v<T, double>,
            "SparseMatrix components must be double.");
    public:
        SparseMatrix(size_t m) : RowTypeMatrix<SpRowsptr<T>>(m)
        {
        }
        SparseMatrix(size_t m, size_t n) {
            this->emptyColumns_ = n;
            for (size_t i = 0; i < m; i++)
            {
                auto row = std::make_shared<SparseRow<T>>(n);
                this->push_back(row);
            }
        }
        SparseMatrix(std::initializer_list<std::initializer_list<std::initializer_list<double>>> list2D) {
            for (auto rowList : list2D)
            {
                auto row = std::make_shared<SparseRow<T>>(rowList);
                this->push_back(row);
            }
            size_t columns = 0;
            for (const auto& row : *this) columns = std::max(columns, row->n);
            for (const auto& row : *this) row->n = columns;
        }
        static SpMatDsptr colTimesRowTimesScalar(FColDsptr col, SpRowDsptr row, double a) requires detail::AlgebraComponent<T>;
        void atiput(size_t i, SpRowsptr<T> spRow);
        void atijplusDiagonalMatrix(size_t i, size_t j, ConstDiagMatDsptr diagMat) requires detail::AlgebraComponent<T>;
        void atijminusDiagonalMatrix(size_t i, size_t j, ConstDiagMatDsptr diagMat) requires detail::AlgebraComponent<T>;
        double sumOfSquares() override;
        void zeroSelf() override;
        void atijplusFullRow(size_t i, size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        void atijplusFullColumn(size_t i, size_t j, FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        void atijplusFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>;
        void atijplusSparseMatrix(size_t i, size_t j, SpMatsptr<T> spMat) requires detail::AlgebraComponent<T>;
        void atijminusFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>;
        void atijplusTransposeFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>;
        void atijplusFullMatrixtimes(size_t i, size_t j, FMatDsptr fullMat, T factor) requires detail::AlgebraComponent<T>;
        void atijminusFullColumn(size_t i, size_t j, FColDsptr fullCol) requires detail::AlgebraComponent<T>;
        void atijminusTransposeFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>;
        void atijplusNumber(size_t i, size_t j, double value) requires detail::AlgebraComponent<T>;
        void atijminusNumber(size_t i, size_t j, double value) requires detail::AlgebraComponent<T>;
        void atijput(size_t i, size_t j, T value);
        double maxMagnitude() override;
        FColsptr<T> timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        SpMatsptr<T> plusSparseMatrix(SpMatsptr<T> spMat) requires detail::AlgebraComponent<T>;
        std::shared_ptr<SparseMatrix<T>> clonesptr();
        void magnifySelf(T factor) requires std::is_same_v<T, double>;
        void negateSelf() requires std::is_same_v<T, double>;
        // Scale row i, preserving its storage and the matrix dimensions.
        void atitimes(size_t i, double factor) requires std::is_same_v<T, double>;

        std::ostream& printOn(std::ostream& s) const override;

    private:
        friend class FullRow<T>;
        friend class FullMatrix<T>;
        void checkDenseBlock(size_t i, size_t j, const FMatDsptr& source, bool transpose = false) const;
        void checkSparseBlock(size_t i, size_t j, const SpMatsptr<T>& source) const;

    };

    template<typename T>
    inline SpMatDsptr SparseMatrix<T>::colTimesRowTimesScalar(FColDsptr col, SpRowDsptr row, double a) requires detail::AlgebraComponent<T>
    {
        if (!col || !row)
            throw SimulationStoppingError("Outer product requires a column and a valid sparse row.");
        row->requireValidIndices();
        auto nrow = col->size();
        if (nrow == 0) return std::make_shared<SparseMatrix<double>>(0, row->n);
        auto answer = std::make_shared<SparseMatrix<double>>(nrow);
        for (size_t i = 0; i < nrow; i++) {
            answer->atiput(i, row->times(a * col->at(i)));
        }
        return answer;
    }

    template<typename T>
    inline void SparseMatrix<T>::atiput(size_t i, SpRowsptr<T> spRow)
    {
        this->at(i) = spRow;
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusDiagonalMatrix(size_t i, size_t j, ConstDiagMatDsptr diagMat) requires detail::AlgebraComponent<T>
    {
        if (!diagMat) throw SimulationStoppingError("Diagonal source must not be null.");
        this->requireWritableColumns(i, diagMat->size(), j, diagMat->size());
        auto n = diagMat->nrow();
        for (size_t ii = 0; ii < n; ii++)
        {
            this->atijplusNumber(i + ii, j + ii, diagMat->at(ii));
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijminusDiagonalMatrix(size_t i1, size_t j1, ConstDiagMatDsptr diagMat) requires detail::AlgebraComponent<T>
    {
        if (!diagMat) throw SimulationStoppingError("Diagonal source must not be null.");
        this->requireWritableColumns(i1, diagMat->size(), j1, diagMat->size());
        if constexpr (std::is_same_v<T, double>) {
            auto n = diagMat->nrow();
            for (size_t ii = 0; ii < n; ii++)
            {
                this->atijminusNumber(i1 + ii, j1 + ii, diagMat->at(ii));
            }
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline double SparseMatrix<T>::sumOfSquares()
    {
        return this->sumRowSquares();
    }

    template<typename T>
    inline void SparseMatrix<T>::zeroSelf()
    {
        throw SimulationStoppingError("Zeroing is supported only for double sparse matrices.");
    }

    template<>
    inline void SparseMatrix<double>::zeroSelf()
    {
        this->checkedWidth();
        for (size_t i = 0; i < this->size(); i++) {
            this->at(i)->zeroSelf();
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusFullRow(size_t i, size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->checkedRow(i)->atiplusFullRow(j, fullRow);
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusFullColumn(size_t i, size_t j, FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        if (!fullCol) throw SimulationStoppingError("Column source must not be null.");
        this->requireWritableColumns(i, fullCol->size(), j, 1);
        for (size_t ii = 0; ii < fullCol->size(); ii++)
        {
            this->atijplusNumber(i + ii, j, fullCol->at(ii));
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijminusFullColumn(size_t i, size_t j, FColDsptr fullCol) requires detail::AlgebraComponent<T>
    {
        if (!fullCol) throw SimulationStoppingError("Column source must not be null.");
        this->requireWritableColumns(i, fullCol->size(), j, 1);
        for (size_t ii = 0; ii < fullCol->size(); ii++)
        {
            this->atijminusNumber(i + ii, j, fullCol->at(ii));
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>
    {
        checkDenseBlock(i, j, fullMat);
        for (size_t ii = 0; ii < fullMat->nrow(); ii++)
        {
            this->at(i + ii)->atiplusFullRow(j, fullMat->at(ii));
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusSparseMatrix(size_t i, size_t j, SpMatsptr<T> spMat) requires detail::AlgebraComponent<T>
    {
        checkSparseBlock(i, j, spMat);
        //"a + b."

        for (size_t ii = 0; ii < spMat->nrow(); ii++)
        {
            this->at(i + ii)->atiplusSparseRow(j, spMat->at(ii));
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijminusFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>
    {
        checkDenseBlock(i, j, fullMat);
        for (size_t ii = 0; ii < fullMat->nrow(); ii++)
        {
            this->at(i + ii)->atiminusFullRow(j, fullMat->at(ii));
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusTransposeFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>
    {
        checkDenseBlock(i, j, fullMat, true);
        for (size_t ii = 0; ii < fullMat->nrow(); ii++)
        {
            this->atijplusFullColumn(i, j + ii, fullMat->at(ii)->transpose());
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijminusTransposeFullMatrix(size_t i, size_t j, FMatDsptr fullMat) requires detail::AlgebraComponent<T>
    {
        checkDenseBlock(i, j, fullMat, true);
        for (size_t ii = 0; ii < fullMat->nrow(); ii++)
        {
            this->atijminusFullColumn(i, j + ii, fullMat->at(ii)->transpose());
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusFullMatrixtimes(size_t i, size_t j, FMatDsptr fullMat, T factor) requires detail::AlgebraComponent<T>
    {
        checkDenseBlock(i, j, fullMat);
        for (size_t ii = 0; ii < fullMat->nrow(); ii++)
        {
            this->at(i + ii)->atiplusFullRowtimes(j, fullMat->at(ii), factor);
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::atijplusNumber(size_t i, size_t j, double value) requires detail::AlgebraComponent<T>
    {
        this->checkedRow(i)->atiplusNumber(j, value);
    }

    template<typename T>
    inline void SparseMatrix<T>::atijminusNumber(size_t i, size_t j, double value) requires detail::AlgebraComponent<T>
    {
        this->checkedRow(i)->atiminusNumber(j, value);
    }

    template<typename T>
    inline void SparseMatrix<T>::atijput(size_t i, size_t j, T value)
    {
        this->checkedRow(i)->atiput(j, value);
    }

    template<typename T>
    inline double SparseMatrix<T>::maxMagnitude()
    {
        this->checkedWidth();
        if constexpr (std::is_integral_v<T>) {
            throw SimulationStoppingError("Integral arrays support index storage, not numerical operations.");
        }
        else {
            double max = 0.0;
            for (size_t i = 0; i < this->size(); i++)
            {
                double element = this->at(i)->maxMagnitude();
                if (std::isnan(element))
                    throw SimulationStoppingError("NaN in SparseMatrix::maxMagnitude at row " + std::to_string(i) + ".");
                if (max < element) max = element;
            }
            return max;
        }
    }

    template<typename T>
    inline std::ostream& SparseMatrix<T>::printOn(std::ostream& s) const
    {
        this->checkedWidth();
        s << "SpMat[" << std::endl;
        for (size_t i = 0; i < this->size(); i++)
        {
            s << *(this->at(i)) << std::endl;
        }
        s << "]" << std::endl;
        return s;
    }

    template<typename T>
    inline FColsptr<T> SparseMatrix<T>::timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        if (!fullCol || fullCol->size() != this->checkedWidth())
            throw SimulationStoppingError("Sparse matrix/column product dimensions do not match.");
        //"a*b = a(i,j)b(j) sum j."
        auto nrow = this->nrow();
        auto answer = std::make_shared<FullColumn<T>>(nrow);
        for (size_t i = 0; i < nrow; i++)
        {
            answer->at(i) = this->at(i)->timesFullColumn(fullCol);
        }
        return answer;
    }

    template<typename T>
    inline SpMatsptr<T> SparseMatrix<T>::plusSparseMatrix(SpMatsptr<T> spMat) requires detail::AlgebraComponent<T>
    {
        if (!spMat || this->nrow() != spMat->nrow() || this->checkedWidth() != spMat->checkedWidth())
            throw SimulationStoppingError("Sparse matrix sum dimensions do not match.");
        //"a + b."

        auto answer = clonesptr();
        for (size_t i = 0; i < answer->size(); i++)
        {
            answer->atiput(i, answer->at(i)->plusSparseRow(spMat->at(i)));
        }
        return answer;
    }

    template<typename T>
    inline std::shared_ptr<SparseMatrix<T>> SparseMatrix<T>::clonesptr()
    {
        return std::make_shared<SparseMatrix<T>>(*this);
    }

    template<typename T>
    inline void SparseMatrix<T>::magnifySelf(T factor) requires std::is_same_v<T, double>
    {
        this->checkedWidth();
        std::unordered_set<const void*> scaledRows;
        for (size_t i = 0; i < this->size(); i++) {
            const auto& row = this->at(i);
            if (scaledRows.insert(row.get()).second) row->magnifySelf(factor);
        }
    }

    template<typename T>
    inline void SparseMatrix<T>::negateSelf() requires std::is_same_v<T, double>
    {
        magnifySelf(-1);
    }

    template<typename T>
    inline void SparseMatrix<T>::atitimes(size_t i, double factor) requires std::is_same_v<T, double>
    {
        this->checkedRow(i)->magnifySelf(factor);
    }

    template<typename T>
    inline void SparseMatrix<T>::checkDenseBlock(size_t i, size_t j, const FMatDsptr& source, bool transpose) const
    {
        if (!source) throw SimulationStoppingError("Dense block source must not be null.");
        const auto rows = source->size(), columns = source->ncol();
        for (const auto& row : *source) {
            if (!row || row->size() != columns)
                throw SimulationStoppingError("Dense block source must be rectangular and populated.");
        }
        this->requireWritableColumns(i, transpose ? columns : rows, j, transpose ? rows : columns);
    }

    template<typename T>
    inline void SparseMatrix<T>::checkSparseBlock(size_t i, size_t j, const SpMatsptr<T>& source) const
    {
        if (!source) throw SimulationStoppingError("Sparse block source must not be null.");
        const auto columns = source->ncol();
        this->requireWritableColumns(i, source->size(), j, columns);
        std::unordered_map<const void*, size_t> destinations;
        for (size_t k = 0; k < source->size(); ++k) destinations.emplace(this->at(i + k).get(), k);
        for (size_t k = 0; k < source->size(); ++k) {
            const auto& row = source->at(k);
            if (!row || row->numberOfElements() != columns)
                throw SimulationStoppingError("Sparse block source must be rectangular and populated.");
            row->requireValidIndices();
            const auto found = destinations.find(row.get());
            if (found != destinations.end() && (found->second != k || j != 0))
                throw SimulationStoppingError("Sparse block addition does not support overlapping source rows.");
        }
    }

}
