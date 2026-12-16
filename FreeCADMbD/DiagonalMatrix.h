/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <type_traits>
#include <utility>

#include "Array.h"
#include "FullColumn.h"
#include "FullMatrix.h"

namespace MbD
{
    template <typename T>
    class DiagonalMatrix;
    template <typename T>
    using DiagMatsptr = std::shared_ptr<DiagonalMatrix<T>>;
    using DiagMatDsptr = std::shared_ptr<DiagonalMatrix<double>>;
    using ConstDiagMatDsptr = std::shared_ptr<const DiagonalMatrix<double>>;

    template <typename T>
    class DiagonalMatrix : public Array<T>
    {
        //
    public:
        DiagonalMatrix() : Array<T>() {}
        DiagonalMatrix(size_t count) : Array<T>(count) {}
        DiagonalMatrix(size_t count, const T &value) : Array<T>(count, value) {}
        DiagonalMatrix(std::initializer_list<T> list) : Array<T>{list} {}
        static std::shared_ptr<DiagonalMatrix<T>> With();
        static std::shared_ptr<DiagonalMatrix<T>> With(size_t count);
        static std::shared_ptr<DiagonalMatrix<T>> With(size_t count, const T &value);
        static std::shared_ptr<DiagonalMatrix<T>> With(std::initializer_list<T> list);

        // Numerical operations apply to the stored scalar components.
        double rootMeanSquare() const requires detail::AlgebraComponent<T>;
        void magnifySelf(T factor) requires std::is_same_v<T, double>;
        void negateSelf() requires std::is_same_v<T, double>;
        void atitimes(size_t i, double factor) requires std::is_same_v<T, double>;
        bool isZero() const requires detail::AlgebraComponent<T>;
        bool equaltol(std::shared_ptr<const DiagonalMatrix<T>> array, double tol) const requires std::is_same_v<T, double>;
        bool equaltol(double target, double tol) const requires std::is_same_v<T, double>;

        void atiputDiagonalMatrix(size_t i, std::shared_ptr<const DiagonalMatrix<T>> diagMat);
        DiagMatsptr<T> times(T factor) const requires detail::AlgebraComponent<T>;
        FColsptr<T> timesFullColumn(FColsptr<T> fullCol) const requires detail::AlgebraComponent<T>;
        FMatsptr<T> timesFullMatrix(FMatsptr<T> fullMat) const requires detail::AlgebraComponent<T>;
        size_t nrow() const
        {
            return this->size();
        }
        size_t ncol() const
        {
            return this->size();
        }
        virtual double sumOfSquares() { return std::as_const(*this).sumOfSquares(); }
        double sumOfSquares() const;
        virtual size_t numberOfElements() { return std::as_const(*this).numberOfElements(); }
        size_t numberOfElements() const;
        virtual void zeroSelf();
        virtual double maxMagnitude() { return std::as_const(*this).maxMagnitude(); }
        double maxMagnitude() const;

        std::ostream &printOn(std::ostream &s) const override;

        static const ConstDiagMatDsptr Identity3by3;
        static const ConstDiagMatDsptr Identity4by4;
    };

    template <>
    inline const ConstDiagMatDsptr DiagonalMatrix<double>::Identity3by3 =
        std::make_shared<const DiagonalMatrix<double>>(3, 1.0);

    template <>
    inline const ConstDiagMatDsptr DiagonalMatrix<double>::Identity4by4 =
        std::make_shared<const DiagonalMatrix<double>>(4, 1.0);

    template <typename T>
    inline std::shared_ptr<DiagonalMatrix<T>> DiagonalMatrix<T>::With()
    {
        auto inst = std::make_shared<DiagonalMatrix<T>>();
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<DiagonalMatrix<T>> DiagonalMatrix<T>::With(size_t count)
    {
        auto inst = std::make_shared<DiagonalMatrix<T>>(count);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<DiagonalMatrix<T>> DiagonalMatrix<T>::With(size_t count, const T &value)
    {
        auto inst = std::make_shared<DiagonalMatrix<T>>(count, value);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<DiagonalMatrix<T>> DiagonalMatrix<T>::With(std::initializer_list<T> list)
    {
        auto inst = std::make_shared<DiagonalMatrix<T>>(list);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline void DiagonalMatrix<T>::atiputDiagonalMatrix(size_t i, std::shared_ptr<const DiagonalMatrix<T>> diagMat)
    {
        this->requireDestinationRange(i, diagMat.get());
        for (size_t ii = 0; ii < diagMat->size(); ii++)
        {
            this->at(i + ii) = diagMat->at(ii);
        }
    }

    template<typename T>
    inline DiagMatsptr<T> DiagonalMatrix<T>::times(T factor) const requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            auto nrow = this->size();
            auto answer = DiagonalMatrix<T>::With(nrow);
            for (size_t i = 0; i < nrow; i++)
            {
                answer->at(i) = this->at(i) * factor;
            }
            return answer;
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template <typename T>
    inline FColsptr<T> DiagonalMatrix<T>::timesFullColumn(FColsptr<T> fullCol) const requires detail::AlgebraComponent<T>
    {
        if (!fullCol || fullCol->size() != this->size())
            throw SimulationStoppingError("Diagonal/column product dimensions do not match.");
        //"a*b = a(i,j)b(j) sum j."

        auto nrow = this->size();
        auto answer = std::make_shared<FullColumn<T>>(nrow);
        for (size_t i = 0; i < nrow; i++)
        {
            answer->at(i) = this->at(i) * fullCol->at(i);
        }
        return answer;
    }

    template <typename T>
    inline FMatsptr<T> DiagonalMatrix<T>::timesFullMatrix(FMatsptr<T> fullMat) const requires detail::AlgebraComponent<T>
    {
        if (!fullMat || fullMat->nrow() != this->size())
            throw SimulationStoppingError("Diagonal/matrix product dimensions do not match.");
        const auto columns = fullMat->ncol();
        if (this->empty()) return FullMatrix<T>::With(0, columns);
        auto answer = FullMatrix<T>::With(this->size());
        for (size_t i = 0; i < this->size(); ++i) {
            const auto& row = fullMat->at(i);
            if (!row || row->size() != columns)
                throw SimulationStoppingError("Diagonal product requires populated rectangular rows.");
            answer->at(i) = row->times(this->at(i));
        }
        return answer;
    }

    template <typename T>
    inline double DiagonalMatrix<T>::sumOfSquares() const
    {
        if constexpr (std::is_same_v<T, double>) {
            detail::ScaledSumOfSquares sum;
            for (size_t i = 0; i < this->size(); ++i) {
                const auto value = this->at(i);
                if (std::isnan(value))
                    throw SimulationStoppingError("NaN in DiagonalMatrix::sumOfSquares at index " + std::to_string(i) + ".");
                sum.add(value);
            }
            return sum.sumOfSquares();
        } else {
            throw SimulationStoppingError("DiagonalMatrix::sumOfSquares requires double components.");
        }
    }

    template <typename T>
    inline size_t DiagonalMatrix<T>::numberOfElements() const
    {
        auto n = this->size();
        if (n != 0 && n > std::numeric_limits<size_t>::max() / n)
            throw SimulationStoppingError("Diagonal matrix logical element count is not representable.");
        return n * n;
    }

    template <typename T>
    inline void DiagonalMatrix<T>::zeroSelf()
    {
        if constexpr (std::is_same_v<T, double>) {
            std::fill(this->begin(), this->end(), T{});
        } else {
            throw SimulationStoppingError("DiagonalMatrix::zeroSelf requires double components.");
        }
    }

    template <typename T>
    inline double DiagonalMatrix<T>::maxMagnitude() const
    {
        if constexpr (std::is_same_v<T, double>) {
            T largest = 0;
            for (size_t i = 0; i < this->size(); ++i) {
                const auto value = this->at(i);
                if (std::isnan(value))
                    throw SimulationStoppingError("NaN in DiagonalMatrix::maxMagnitude at index " + std::to_string(i) + ".");
                largest = std::max(largest, std::abs(value));
            }
            return static_cast<double>(largest);
        } else {
            throw SimulationStoppingError("DiagonalMatrix::maxMagnitude requires double components.");
        }
    }

    template <typename T>
    inline std::ostream &DiagonalMatrix<T>::printOn(std::ostream &s) const
    {
        s << "DiagMat[";
        for (size_t i = 0; i < this->size(); i++)
        {
            if (i > 0) s << ", ";
            detail::writeComponent(s, this->at(i));
        }
        s << "]";
        return s;
    }

    template<typename T>
    inline double DiagonalMatrix<T>::rootMeanSquare() const requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            detail::ScaledSumOfSquares sum;
            for (double value : *this) sum.add(value);
            return sum.rootMeanSquare(this->numberOfElements());
        } else {
            return std::sqrt(this->sumOfSquares() / this->numberOfElements());
        }
    }

    template<typename T>
    inline void DiagonalMatrix<T>::magnifySelf(T factor) requires std::is_same_v<T, double>
    {
        for (size_t i = 0; i < this->size(); i++)
        {
            this->at(i) *= factor;
        }
    }

    template<typename T>
    inline void DiagonalMatrix<T>::negateSelf() requires std::is_same_v<T, double>
    {
        magnifySelf(-1);
    }

    template<typename T>
    inline void DiagonalMatrix<T>::atitimes(size_t i, double factor) requires std::is_same_v<T, double>
    {
        this->at(i) *= factor;
    }

    template<typename T>
    inline bool DiagonalMatrix<T>::isZero() const requires detail::AlgebraComponent<T>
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
                if (!this->at(i)) throw SimulationStoppingError("Missing component in DiagonalMatrix::isZero.");
                if (!this->at(i)->isZero()) {
                    return false;
                }
            }
        }
        return true;
    }

    template <typename T>
    inline bool DiagonalMatrix<T>::equaltol(std::shared_ptr<const DiagonalMatrix<T>> array, double tol) const requires std::is_same_v<T, double>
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
    inline bool DiagonalMatrix<T>::equaltol(double target, double tol) const requires std::is_same_v<T, double>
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
