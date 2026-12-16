/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <string>
#include <sstream>

#include "FullVector.h"
// #include "FullMatrix.h"
// #include "SparseMatrix.h"

namespace MbD
{
    // template<typename T>
    // class FullMatrix;
    // using FMatDsptr = std::shared_ptr<FullMatrix<double>>;
    template <typename T>
    class FullMatrix;
    template <typename T>
    using FMatsptr = std::shared_ptr<FullMatrix<T>>;
    template <typename T>
    class FullColumn;
    template <typename T>
    using FColsptr = std::shared_ptr<FullColumn<T>>;
    using FColDsptr = std::shared_ptr<FullColumn<double>>;
    template <typename T>
    class FullRow;
    template <typename T>
    using FRowsptr = std::shared_ptr<FullRow<T>>;
    using FRowDsptr = std::shared_ptr<FullRow<double>>;
    template <typename T>
    class SparseRow;
    template <typename T>
    using SpRowsptr = std::shared_ptr<SparseRow<T>>;
    class Symbolic;

    template <typename T>
    class FullColumn : public FullVector<T>
    {
    public:
        FullColumn() : FullVector<T>() {}
        FullColumn(std::vector<T> vec) : FullVector<T>(vec) {}
        FullColumn(size_t count) : FullVector<T>(count) {}
        FullColumn(size_t count, const T &value) : FullVector<T>(count, value) {}
        FullColumn(typename std::vector<T>::iterator begin, typename std::vector<T>::iterator end) : FullVector<T>(begin, end) {}
        FullColumn(typename std::vector<T>::const_iterator begin, typename std::vector<T>::const_iterator end) : FullVector<T>(begin, end) {}
        FullColumn(std::initializer_list<T> list) : FullVector<T>{list} {}
        static std::shared_ptr<FullColumn<T>> With();
        static std::shared_ptr<FullColumn<T>> With(size_t count);
        static std::shared_ptr<FullColumn<T>> With(size_t count, const T &value);

        FColsptr<T> plusNumber(T num) requires detail::AlgebraComponent<T>;
        FColsptr<T> plusFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        FColsptr<T> plusFullColumntimes(FColsptr<T> fullCol, double factor) requires detail::AlgebraComponent<T>;
        FColsptr<T> minusNumber(T num) requires detail::AlgebraComponent<T>;
        FColsptr<T> minusFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        FColsptr<T> times(T a) requires detail::AlgebraComponent<T>;
        FMatsptr<T> timesFullRowtimes(FRowsptr<T> row, double a) requires detail::AlgebraComponent<T>;
        FMatsptr<T> timesFullRow(FRowsptr<T> row) requires detail::AlgebraComponent<T>;
        FColsptr<T> negated() requires detail::AlgebraComponent<T>;
        void atiputFullColumn(size_t i, FColsptr<T> fullCol);
        void atiplusFullColumn(size_t i, FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        void equalSelfPlusFullColumnAt(FColsptr<T> fullCol, size_t i) requires detail::AlgebraComponent<T>;
        void equalSelfPlus(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        void equalSelfMinus(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        void atiminusFullColumn(size_t i, FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        void equalFullColumnAt(FColsptr<T> fullCol, size_t i);
        FColsptr<T> copy();
        FRowsptr<T> transpose();
        void atiplusFullColumntimes(size_t i, FColsptr<T> fullCol, T factor) requires detail::AlgebraComponent<T>;
        T transposeTimesFullColumn(const FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        void equalSelfPlusFullColumntimes(FColsptr<T> fullCol, T factor) requires detail::AlgebraComponent<T>;
        FColsptr<T> cross(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        FMatsptr<T> crossMatrix(FMatsptr<T> mat) requires detail::AlgebraComponent<T>;
        FColsptr<T> simplified() requires detail::AlgebraComponent<T>;
        std::shared_ptr<FullColumn<T>> copyComponents() const;
        std::shared_ptr<FullVector<T>> clonesptr() override;
        double dot(std::shared_ptr<FullVector<T>> vec) requires detail::AlgebraComponent<T>;
        std::shared_ptr<FullVector<T>> dot(std::shared_ptr<std::vector<std::shared_ptr<FullColumn<T>>>> vecvec) requires detail::AlgebraComponent<T>;

        std::ostream &printOn(std::ostream &s) const override;
    };

    template <typename T>
    inline std::shared_ptr<FullColumn<T>> FullColumn<T>::With()
    {
        auto inst = std::make_shared<FullColumn<T>>();
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullColumn<T>> FullColumn<T>::With(size_t count)
    {
        auto inst = std::make_shared<FullColumn<T>>(count);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullColumn<T>> FullColumn<T>::With(size_t count, const T &value)
    {
        auto inst = std::make_shared<FullColumn<T>>(count, value);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::plusNumber(T num) requires detail::AlgebraComponent<T>
    {
        size_t n = this->size();
        auto answer = std::make_shared<FullColumn<T>>(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) + num;
        }
        return answer;
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::plusFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        this->requireSourceRange(fullCol.get());
        size_t n = this->size();
        auto answer = std::make_shared<FullColumn<T>>(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) + fullCol->at(i);
        }
        return answer;
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::plusFullColumntimes(FColsptr<T> fullCol, double factor) requires detail::AlgebraComponent<T>
    {
        this->requireSourceRange(fullCol.get());
        size_t n = this->size();
        auto answer = std::make_shared<FullColumn<T>>(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) + fullCol->at(i) * factor;
        }
        return answer;
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::minusNumber(T num) requires detail::AlgebraComponent<T>
    {
        size_t n = this->size();
        auto answer = std::make_shared<FullColumn<T>>(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) - num;
        }
        return answer;
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::minusFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        this->requireSourceRange(fullCol.get());
        size_t n = this->size();
        auto answer = std::make_shared<FullColumn<T>>(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i) - fullCol->at(i);
        }
        return answer;
    }

    template<typename T>
    inline FColsptr<T> FullColumn<T>::times(T a) requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            size_t n = this->size();
            auto answer = std::make_shared<FullColumn<T>>(n);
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
    inline FMatsptr<T> FullColumn<T>::timesFullRowtimes(FRowsptr<T> row, double a) requires detail::AlgebraComponent<T>
    {
        if (!row) throw SimulationStoppingError("Outer product requires a row.");
        if (this->empty()) return FullMatrix<T>::With(0, row->size());
        //"a*b*scalar = a(i)b(j)*scalar"

        auto nrow = this->size();
        auto answer = FullMatrix<T>::With(nrow);
        for (size_t i = 0; i < nrow; i++)
        {
            answer->atiput(i, row->times(a * this->at(i)));
        }
        return answer;
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::negated() requires detail::AlgebraComponent<T>
    {
        return this->times(-1.0);
    }

    template <typename T>
    inline void FullColumn<T>::atiputFullColumn(size_t i, FColsptr<T> fullCol)
    {
        this->requireDestinationRange(i, fullCol.get());
        for (size_t ii = 0; ii < fullCol->size(); ii++)
        {
            this->at(i + ii) = fullCol->at(ii);
        }
    }

    template <typename T>
    inline void FullColumn<T>::atiplusFullColumn(size_t i, FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        this->atiplusFullVector(i, fullCol);
    }

    template <typename T>
    inline void FullColumn<T>::equalSelfPlusFullColumnAt(FColsptr<T> fullCol, size_t ii) requires detail::AlgebraComponent<T>
    {
        this->requireSourceRange(fullCol.get(), ii);
        // self is subcolumn of fullCol
        for (size_t i = 0; i < this->size(); i++)
        {
            this->at(i) += fullCol->at(ii + i);
        }
    }

    template <typename T>
    inline void FullColumn<T>::equalSelfPlus(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        this->requireArithmeticComponents(fullCol.get());
        size_t n = this->size();
        for (size_t i = 0; i < n; i++)
        {
            if constexpr (std::is_same_v<T, double>)
            {
                this->at(i) += fullCol->at(i);
            }
            else
            {
                this->at(i)->equalSelfPlus(fullCol->at(i));
            }
        }
    }

    template <typename T>
    inline void FullColumn<T>::equalSelfMinus(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        this->requireArithmeticComponents(fullCol.get());
        size_t n = this->size();
        for (size_t i = 0; i < n; i++)
        {
            if constexpr (std::is_same_v<T, double>)
            {
                this->at(i) -= fullCol->at(i);
            }
            else
            {
                this->at(i)->equalSelfMinus(fullCol->at(i));
            }
        }
    }

    template <typename T>
    inline void FullColumn<T>::atiminusFullColumn(size_t i1, FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        this->requireDestinationRange(i1, fullCol.get());
        for (size_t ii = 0; ii < fullCol->size(); ii++)
        {
            size_t i = i1 + ii;
            this->at(i) -= fullCol->at(ii);
        }
    }

    template <typename T>
    inline void FullColumn<T>::equalFullColumnAt(FColsptr<T> fullCol, size_t i)
    {
        this->equalArrayAt(fullCol, i);
    }

    template <>
    inline FColDsptr FullColumn<double>::copy()
    {
        auto n = this->size();
        auto answer = std::make_shared<FullColumn<double>>(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i);
        }
        return answer;
    }

    template <typename T>
    inline FRowsptr<T> FullColumn<T>::transpose()
    {
        return FullRow<T>::With(*this);
    }

    template <typename T>
    inline void FullColumn<T>::atiplusFullColumntimes(size_t i1, FColsptr<T> fullCol, T factor) requires detail::AlgebraComponent<T>
    {
        this->atiplusFullVectortimes(i1, fullCol, factor);
    }

    template <typename T>
    inline T FullColumn<T>::transposeTimesFullColumn(const FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        return this->dot(fullCol);
    }

    template <typename T>
    inline void FullColumn<T>::equalSelfPlusFullColumntimes(FColsptr<T> fullCol, T factor) requires detail::AlgebraComponent<T>
    {
        this->equalSelfPlusFullVectortimes(fullCol, factor);
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::cross(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        if (this->size() != 3 || !fullCol || fullCol->size() != 3)
            throw SimulationStoppingError("Cross product requires two three-component columns.");
        auto a0 = this->at(0);
        auto a1 = this->at(1);
        auto a2 = this->at(2);
        auto b0 = fullCol->at(0);
        auto b1 = fullCol->at(1);
        auto b2 = fullCol->at(2);
        auto answer = std::make_shared<FullColumn<T>>(3);
        answer->atiput(0, a1 * b2 - (a2 * b1));
        answer->atiput(1, a2 * b0 - (a0 * b2));
        answer->atiput(2, a0 * b1 - (a1 * b0));
        return answer;
    }

    template <typename T>
    inline FMatsptr<T> FullColumn<T>::crossMatrix(FMatsptr<T> mat) requires detail::AlgebraComponent<T>
    {
        if (this->size() != 3 || !mat || mat->nrow() != 3)
            throw SimulationStoppingError("Matrix cross product requires a three-component column and three rows.");
        const auto n = mat->ncol();
        for (const auto& row : *mat) {
            if (!row || row->size() != n)
                throw SimulationStoppingError("Matrix cross product requires populated rectangular rows.");
        }
        auto result = FullMatrix<T>::With(3, n);
        for (size_t j = 0; j < n; ++j)
            result->atijputFullColumn(0, j, this->cross(mat->column(j)));
        return result;
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::simplified() requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            return copyComponents();
        } else if constexpr (requires(T term) { !term; term = term->simplified(); }) {
            for (const auto& term : *this) {
                if (!term) throw SimulationStoppingError("Cannot simplify a missing column component.");
            }
            auto result = FullColumn<T>::With(this->size());
            for (size_t i = 0; i < this->size(); ++i) {
                result->at(i) = this->at(i)->simplified();
                if (!result->at(i))
                    throw SimulationStoppingError("Column component simplification returned no result.");
            }
            return result;
        } else {
            throw SimulationStoppingError("Column components do not support simplification.");
        }
    }

    template <typename T>
    inline FColsptr<T> FullColumn<T>::copy()
    {
        return copyComponents();
    }

    template <typename T>
    inline std::shared_ptr<FullVector<T>> FullColumn<T>::clonesptr()
    {
        this->template requireCloneType<FullColumn<T>>();
        return std::make_shared<FullColumn<T>>(*this);
    }

    template <typename T>
    inline std::shared_ptr<FullColumn<T>> FullColumn<T>::copyComponents() const
    {
        return std::make_shared<FullColumn<T>>(std::vector<T>(this->begin(), this->end()));
    }

    template <typename T>
    inline double FullColumn<T>::dot(std::shared_ptr<FullVector<T>> vec) requires detail::AlgebraComponent<T>
    {
        return FullVector<T>::dot(vec);
    }

    template <typename T>
    inline std::shared_ptr<FullVector<T>> FullColumn<T>::dot(std::shared_ptr<std::vector<std::shared_ptr<FullColumn<T>>>> vecvec) requires detail::AlgebraComponent<T>
    {
        return this->weightedColumns(vecvec.get());
    }

    template <typename T>
    inline std::ostream &FullColumn<T>::printOn(std::ostream &s) const
    {
        s << "FullCol{";
        for (size_t i = 0; i < this->size(); i++)
        {
            if (i > 0) s << ", ";
            detail::writeComponent(s, this->at(i));
        }
        s << "}";
        return s;
    }

    template <typename T>
    inline FMatsptr<T> FullColumn<T>::timesFullRow(FRowsptr<T> row) requires detail::AlgebraComponent<T>
    {
        if (!row) throw SimulationStoppingError("Outer product requires a row.");
        // Returns a matrix M(i,j) = this->at(i) * row->at(j)
        size_t nrow = this->size();
        size_t ncol = row->size();
        auto answer = FullMatrix<T>::With(nrow, ncol);
        for (size_t i = 0; i < nrow; ++i)
        {
            for (size_t j = 0; j < ncol; ++j)
            {
                answer->at(i)->at(j) = this->at(i) * row->at(j);
            }
        }
        return answer;
    }
}
