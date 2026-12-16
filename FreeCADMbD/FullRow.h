/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "FullVector.h"
#include "SimulationStoppingError.h"

namespace MbD
{
    template <typename T>
    class FullRow;
    template <typename T>
    using FRowsptr = std::shared_ptr<FullRow<T>>;
    using FRowDsptr = std::shared_ptr<FullRow<double>>;
    template <typename T>
    class SparseRow;
    template <typename T>
    using SpRowsptr = std::shared_ptr<SparseRow<T>>;
    template <typename T>
    class FullMatrix;
    template <typename T>
    using FMatsptr = std::shared_ptr<FullMatrix<T>>;
    template <typename T>
    class SparseMatrix;
    template <typename T>
    using SpMatsptr = std::shared_ptr<SparseMatrix<T>>;
    template <typename T>
    class FullColumn;
    template <typename T>
    using FColsptr = std::shared_ptr<FullColumn<T>>;
    using ListFRD = std::initializer_list<FRowDsptr>;

    template <typename T>
    class FullRow : public FullVector<T>
    {
    public:
        FullRow() : FullVector<T>() {}
        FullRow(size_t count) : FullVector<T>(count) {}
        FullRow(size_t count, const T &value) : FullVector<T>(count, value) {}
        FullRow(std::vector<T> vec) : FullVector<T>(vec) {}
        FullRow(typename std::vector<T>::const_iterator begin, typename std::vector<T>::const_iterator end) : FullVector<T>(begin, end) {}
        FullRow(std::initializer_list<T> list) : FullVector<T>{list} {}
        static std::shared_ptr<FullRow<T>> With();
        static std::shared_ptr<FullRow<T>> With(size_t count);
        static std::shared_ptr<FullRow<T>> With(size_t count, const T &value);
        static std::shared_ptr<FullRow<T>> With(std::vector<T> vec);
        static std::shared_ptr<FullRow<T>> With(typename std::vector<T>::const_iterator begin, typename std::vector<T>::const_iterator end);
        static std::shared_ptr<FullRow<T>> With(std::initializer_list<T> list);

        FRowsptr<T> times(T a) requires detail::AlgebraComponent<T>;
        FRowsptr<T> negated() requires detail::AlgebraComponent<T>;
        FRowsptr<T> plusNumber(T num) requires detail::AlgebraComponent<T>;
        FRowsptr<T> plusFullRow(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        FRowsptr<T> minusNumber(T num) requires detail::AlgebraComponent<T>;
        FRowsptr<T> minusFullRow(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        T timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        T timesFullColumn(FullColumn<T> *fullCol) requires detail::AlgebraComponent<T>;
        FRowsptr<T> timesFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        SpRowsptr<T> timesSparseMatrix(SpMatsptr<T> spMat) requires std::is_same_v<T, double>;
        FRowsptr<T> timesTransposeFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        void equalSelfPlusFullRowtimes(FRowsptr<T> fullRow, double factor) requires detail::AlgebraComponent<T>;
        void equalFullRow(FRowsptr<T> fullRow);
        FColsptr<T> transpose();
        FRowsptr<T> copy();
        void atiplusFullRow(size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        FMatsptr<T> transposeTimesFullRow(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        std::shared_ptr<FullRow<T>> copyComponents() const;
        std::shared_ptr<FullVector<T>> clonesptr() override;
        double dot(std::shared_ptr<FullVector<T>> vec) requires detail::AlgebraComponent<T>;
        std::shared_ptr<FullVector<T>> dot(std::shared_ptr<std::vector<std::shared_ptr<FullColumn<T>>>> vecvec) requires detail::AlgebraComponent<T>;
        void equalSelfPlus(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        void equalSelfMinus(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;

        std::ostream &printOn(std::ostream &s) const override;

    private:
        friend class FullMatrix<T>;
        // Row and matrix entry points have checked both shapes and all rows.
        FRowsptr<T> productWithRows(const FullMatrix<T>& matrix, size_t columns) const;
        FRowsptr<T> productWithTransposedRows(const FullMatrix<T>& matrix) const;
        SpRowsptr<T> productWithSparseRows(const SparseMatrix<T>& matrix, size_t columns) const
            requires std::is_same_v<T, double>;
    };

    template <typename T>
    inline std::shared_ptr<FullRow<T>> FullRow<T>::With()
    {
        auto inst = std::make_shared<FullRow<T>>();
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullRow<T>> FullRow<T>::With(size_t count)
    {
        auto inst = std::make_shared<FullRow<T>>(count);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullRow<T>> FullRow<T>::With(size_t count, const T &value)
    {
        auto inst = std::make_shared<FullRow<T>>(count, value);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullRow<T>> FullRow<T>::With(std::vector<T> vec)
    {
        auto inst = std::make_shared<FullRow<T>>(vec);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullRow<T>> FullRow<T>::With(typename std::vector<T>::const_iterator begin, typename std::vector<T>::const_iterator end)
    {
        auto inst = std::make_shared<FullRow<T>>(begin, end);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullRow<T>> FullRow<T>::With(std::initializer_list<T> list)
    {
        auto inst = std::make_shared<FullRow<T>>(list);
        inst->initialize();
        return inst;
    }

    template<typename T>
    inline FRowsptr<T> FullRow<T>::times(T a) requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            size_t n = this->size();
            auto answer = FullRow<T>::With(n);
            for (size_t i = 0; i < n; i++)
            {
                answer->at(i) = this->at(i) * a;
            }
            return answer;
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::negated() requires detail::AlgebraComponent<T>
    {
        return this->times(-1.0);
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::plusNumber(T num) requires detail::AlgebraComponent<T>
    {
        size_t n = this->size();
        auto answer = FullRow<T>::With(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) + num;
        }
        return answer;
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::plusFullRow(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->requireSourceRange(fullRow.get());
        size_t n = this->size();
        auto answer = FullRow<T>::With(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) + fullRow->at(i);
        }
        return answer;
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::minusNumber(T num) requires detail::AlgebraComponent<T>
    {
        size_t n = this->size();
        auto answer = FullRow<T>::With(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) - num;
        }
        return answer;
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::minusFullRow(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->requireSourceRange(fullRow.get());
        size_t n = this->size();
        auto answer = FullRow<T>::With(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) - fullRow->at(i);
        }
        return answer;
    }

    template <typename T>
    inline T FullRow<T>::timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        return this->timesFullColumn(fullCol.get());
    }

    template <typename T>
    inline T FullRow<T>::timesFullColumn(FullColumn<T> *fullCol) requires detail::AlgebraComponent<T>
    {
        if (!fullCol || fullCol->size() != this->size())
            throw SimulationStoppingError("Row/column product dimensions do not match.");
        if (this->empty()) return T{};
        auto answer = this->at(0) * fullCol->at(0);
        for (size_t i = 1; i < this->size(); i++)
        {
            answer += this->at(i) * fullCol->at(i);
        }
        return answer;
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::timesTransposeFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        if (!fullMat || this->size() != fullMat->checkedWidth())
            throw SimulationStoppingError("Row/transposed matrix product dimensions do not match.");
        return productWithTransposedRows(*fullMat);
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::productWithTransposedRows(const FullMatrix<T>& matrix) const
    {
        auto result = FullRow<T>::With(matrix.size());
        for (size_t i = 0; i < matrix.size(); ++i)
            result->at(i) = this->dotComponents(*matrix[i]);
        return result;
    }

    template <typename T>
    inline void FullRow<T>::equalSelfPlusFullRowtimes(FRowsptr<T> fullRow, double factor) requires detail::AlgebraComponent<T>
    {
        this->equalSelfPlusFullVectortimes(fullRow, factor);
    }

    template <typename T>
    inline void FullRow<T>::equalFullRow(FRowsptr<T> fullRow)
    {
        this->equalArrayAt(fullRow, 0);
    }

    template <typename T>
    inline FColsptr<T> FullRow<T>::transpose()
    {
        return std::make_shared<FullColumn<T>>(*this);
    }

    template <>
    inline FRowDsptr FullRow<double>::copy()
    {
        auto n = this->size();
        auto answer = FullRow<double>::With(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i);
        }
        return answer;
    }

    template <typename T>
    inline void FullRow<T>::atiplusFullRow(size_t j1, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->atiplusFullVector(j1, fullRow);
    }

    template <typename T>
    inline FMatsptr<T> FullRow<T>::transposeTimesFullRow(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        if (!fullRow) throw SimulationStoppingError("Outer product requires a row.");
        if (this->empty()) return FullMatrix<T>::With(0, fullRow->size());
        //"a*b = a(i)b(j)"
        auto nrow = this->size();
        auto answer = FullMatrix<T>::With(nrow);
        for (size_t i = 0; i < nrow; i++)
        {
            answer->atiput(i, fullRow->times(this->at(i)));
        }
        return answer;
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::copy()
    {
        return copyComponents();
    }

    template <typename T>
    inline std::shared_ptr<FullVector<T>> FullRow<T>::clonesptr()
    {
        this->template requireCloneType<FullRow<T>>();
        return std::make_shared<FullRow<T>>(*this);
    }

    template <typename T>
    inline std::shared_ptr<FullRow<T>> FullRow<T>::copyComponents() const
    {
        return std::make_shared<FullRow<T>>(std::vector<T>(this->begin(), this->end()));
    }

    template <typename T>
    inline double FullRow<T>::dot(std::shared_ptr<FullVector<T>> vec) requires detail::AlgebraComponent<T>
    {
        return FullVector<T>::dot(vec);
    }

    template <typename T>
    inline std::shared_ptr<FullVector<T>> FullRow<T>::dot(std::shared_ptr<std::vector<std::shared_ptr<FullColumn<T>>>> vecvec) requires detail::AlgebraComponent<T>
    {
        return this->weightedColumns(vecvec.get());
    }

    template <typename T>
    inline void FullRow<T>::equalSelfPlus(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->requireArithmeticComponents(fullRow.get());
        size_t n = this->size();
        for (size_t i = 0; i < n; i++)
        {
            if constexpr (std::is_same_v<T, double>)
            {
                this->at(i) += fullRow->at(i);
            }
            else
            {
                this->at(i)->equalSelfPlus(fullRow->at(i));
            }
        }
    }

    template <typename T>
    inline void FullRow<T>::equalSelfMinus(FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->requireArithmeticComponents(fullRow.get());
        size_t n = this->size();
        for (size_t i = 0; i < n; i++)
        {
            if constexpr (std::is_same_v<T, double>)
            {
                this->at(i) -= fullRow->at(i);
            }
            else
            {
                this->at(i)->equalSelfMinus(fullRow->at(i));
            }
        }
    }

    template <typename T>
    inline std::ostream &FullRow<T>::printOn(std::ostream &s) const
    {
        s << "FullRow{";
        for (size_t i = 0; i < this->size(); i++)
        {
            if (i > 0) s << ", ";
            detail::writeComponent(s, this->at(i));
        }
        s << "}";
        return s;
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::timesFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        if (!fullMat || this->size() != fullMat->nrow())
            throw SimulationStoppingError("Row/matrix product dimensions do not match.");
        return productWithRows(*fullMat, fullMat->checkedWidth());
    }

    template <typename T>
    inline FRowsptr<T> FullRow<T>::productWithRows(const FullMatrix<T>& matrix, size_t columns) const
    {
        assert(this->size() == matrix.size());
        if (this->empty()) return FullRow<T>::With(columns, T{});
        auto result = matrix.front()->times(this->front());
        for (size_t i = 1; i < this->size(); ++i) {
            const auto& row = *matrix[i];
            assert(row.size() == columns);
            const auto factor = (*this)[i];
            for (size_t j = 0; j < columns; ++j)
                (*result)[j] += row[j] * factor;
        }
        return result;
    }

    template <typename T>
    inline SpRowsptr<T> FullRow<T>::timesSparseMatrix(SpMatsptr<T> spMat) requires std::is_same_v<T, double>
    {
        if (!spMat || this->size() != spMat->nrow())
            throw SimulationStoppingError("Dense-row/sparse-matrix product dimensions do not match.");
        return productWithSparseRows(*spMat, spMat->checkedWidth());
    }

    template <typename T>
    inline SpRowsptr<T> FullRow<T>::productWithSparseRows(const SparseMatrix<T>& matrix, size_t columns) const
        requires std::is_same_v<T, double>
    {
        assert(this->size() == matrix.size());
        auto result = std::make_shared<SparseRow<T>>(columns);
        for (size_t i = 0; i < this->size(); ++i) {
            const auto factor = (*this)[i];
            for (const auto& [column, value] : *matrix[i])
                (*result)[column] += value * factor;
        }
        return result;
    }
}
