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

#include <numbers>
#include <memory>

#include "RowTypeMatrix.h"
#include "FullVector.h"
#include "FullColumn.h"
#include "FullRow.h"
#include "SimulationStoppingError.h"

namespace MbD
{
    template <typename T>
    class FullMatrix;
    template <typename T>
    using FMatsptr = std::shared_ptr<FullMatrix<T>>;
    using FMatDsptr = std::shared_ptr<FullMatrix<double>>;
    template <typename T>
    class FullColumn;
    using FColDsptr = std::shared_ptr<FullColumn<double>>;
    template <typename T>
    class SparseMatrix;
    template <typename T>
    using SpMatsptr = std::shared_ptr<SparseMatrix<T>>;
    template <typename T>
    class FullRow;
    using FRowDsptr = std::shared_ptr<FullRow<double>>;
    template <typename T>
    class EulerParameters;
    template <typename T>
    class EulerAngles;
    template <typename T>
    class DiagonalMatrix;

    using FMatFColDsptr = std::shared_ptr<FullMatrix<FColDsptr>>;
    using FMatFMatDsptr = std::shared_ptr<FullMatrix<FMatDsptr>>;
    using FColFMatDsptr = std::shared_ptr<FullColumn<FMatDsptr>>;

    template <typename T>
    class FullMatrix : public RowTypeMatrix<FRowsptr<T>>
    {
        // Array sees row pointers, so check the scalar type here too.
        static_assert(detail::StorageComponent<T>, "FullMatrix floating-point components must be double.");
    public:
        FullMatrix() {}
        FullMatrix(size_t m) : RowTypeMatrix<FRowsptr<T>>(m)
        {
        }
        FullMatrix(size_t m, size_t n)
        {
            this->emptyColumns_ = n;
            for (size_t i = 0; i < m; i++)
            {
                auto row = FullRow<T>::With(n);
                this->push_back(row);
            }
        }
        FullMatrix(std::initializer_list<FRowsptr<T>> listOfRows)
        {
            for (auto row : listOfRows)
            {
                this->push_back(row);
            }
        }
        FullMatrix(std::initializer_list<std::initializer_list<T>> list2D)
        {
            for (auto rowList : list2D)
            {
                auto row = std::make_shared<FullRow<T>>(rowList);
                this->push_back(row);
            }
        }
        static std::shared_ptr<FullMatrix<T>> With();
        static std::shared_ptr<FullMatrix<T>> With(size_t m);
        static std::shared_ptr<FullMatrix<T>> With(size_t m, size_t n);
        static std::shared_ptr<FullMatrix<T>> With(std::initializer_list<FRowsptr<T>> listOfRows);
        static std::shared_ptr<FullMatrix<T>> With(std::initializer_list<std::initializer_list<T>> list2D);

        static FMatsptr<T> rotatex(T angle) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotatey(T angle) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotatez(T angle) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotatexrotDot(T angle, T angledot) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotateyrotDot(T angle, T angledot) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotatezrotDot(T angle, T angledot) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotatexrotDotrotDDot(T angle, T angleDot, T angleDDot) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotateyrotDotrotDDot(T angle, T angleDot, T angleDDot) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> rotatezrotDotrotDDot(T angle, T angleDot, T angleDDot) requires detail::AlgebraComponent<T>;
        static FMatsptr<T> identitysptr(size_t n) requires detail::AlgebraComponent<T>;
        static FMatDsptr tildeMatrix(FColDsptr col) requires detail::AlgebraComponent<T>;
        static FMatDsptr colTimesRowTimesScalar(FColDsptr col, FRowDsptr row, double a) requires detail::AlgebraComponent<T>;
        void identity() requires detail::AlgebraComponent<T>;
        FColsptr<T> column(size_t j);
        FColsptr<T> timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        FColsptr<T> timesFullColumn(FullColumn<T> *fullCol) requires detail::AlgebraComponent<T>;
        FMatsptr<T> timesFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        FMatsptr<T> timesTransposeFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        SpMatsptr<T> timesSparseMatrix(SpMatsptr<T> spMat) requires detail::AlgebraComponent<T>;
        FMatsptr<T> times(T a) requires detail::AlgebraComponent<T>;
        FMatsptr<T> transposeTimesFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        FMatsptr<T> plusFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        FMatsptr<T> plusFullMatrixtimes(FMatsptr<T> fullMat, double factor) requires detail::AlgebraComponent<T>;
        FMatsptr<T> minusFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        FMatsptr<T> transpose();
        FMatsptr<T> negated() requires detail::AlgebraComponent<T>;
        void symLowerWithUpper() requires detail::AlgebraComponent<T>;
        T atij(size_t i, size_t j);
        void atiput(size_t i, FRowsptr<T> fullRow);
        void atijput(size_t i, size_t j, T value);
        void atijputFullColumn(size_t i, size_t j, FColsptr<T> fullCol);
        void atijplusFullRow(size_t i, size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>;
        void atijplusFullMatrix(size_t i, size_t j, FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        void atijplusNumber(size_t i, size_t j, T value) requires detail::AlgebraComponent<T>;
        void atijminusNumber(size_t i, size_t j, T value) requires detail::AlgebraComponent<T>;
        double sumOfSquares() override;
        void zeroSelf() override;
        FMatsptr<T> copy();
        FColsptr<T> transposeTimesFullColumn(const FColsptr<T> fullCol) requires detail::AlgebraComponent<T>;
        void magnifySelf(T factor) requires std::is_same_v<T, double>;
        void negateSelf() requires std::is_same_v<T, double>;
        // Scale row i, preserving its storage and the matrix dimensions.
        void atitimes(size_t i, double factor) requires std::is_same_v<T, double>;
        std::shared_ptr<EulerParameters<T>> asEulerParameters() requires detail::AlgebraComponent<T>;
        T trace() requires detail::AlgebraComponent<T>;
        double maxMagnitude() override;
        std::shared_ptr<EulerAngles<T>> bryantAngles() requires detail::AlgebraComponent<T>;
        std::shared_ptr<EulerAngles<T>> eulerAngleszxz() requires detail::AlgebraComponent<T>;
        std::shared_ptr<EulerAngles<T>> eulerAngles() requires detail::AlgebraComponent<T>;
        bool isDiagonal() requires detail::AlgebraComponent<T>;
        bool isDiagonalToWithin(double ratio) requires detail::AlgebraComponent<T>;
        bool equaltol(FMatsptr<T> mat, double ratio) requires std::is_same_v<T, double>;
        std::shared_ptr<DiagonalMatrix<T>> asDiagonalMatrix();
        void conditionSelfWithTol(double tol) requires detail::AlgebraComponent<T>;
        FRowsptr<T> dot(FColsptr<T> col) requires detail::AlgebraComponent<T>;
        FMatsptr<double> elementsTransposeTimesFullColumn(FColsptr<double> col) requires detail::AlgebraComponent<T>;
        std::ostream &printOn(std::ostream &s) const override;

        std::shared_ptr<FullMatrix<T>> cross(FColsptr<T> col) requires detail::AlgebraComponent<T>;
        // Require distinct destination rows and no cross-row source overlap.
        // Validate all participating rows before writing; same-index sharing is allowed.
        void equalSelfPlus(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;
        void equalSelfMinus(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>;

    private:
        friend class FullRow<T>;

        // Operations returning new rows need only the slots, even for 0-by-N.
        FMatsptr<T> mapRows(size_t columns, auto makeRow) const {
            auto result = FullMatrix<T>::With(this->size());
            result->emptyColumns_ = columns;
            for (size_t i = 0; i < this->size(); ++i)
                result->at(i) = makeRow(i);
            return result;
        }

        size_t requireArithmeticSource(const FullMatrix<T>* source) const {
            const auto columns = this->checkedWidth();
            if (!source || source->size() < this->size() || source->checkedWidth() < columns)
                throw SimulationStoppingError("Matrix arithmetic requires sufficient source rows and columns.");
            return columns;
        }
        void checkInPlaceArithmeticRows(const FMatsptr<T>& fullMat) const;
        void checkBlockArithmeticRows(size_t i, size_t j, const FMatsptr<T>& fullMat) const;
        void requireRotationShape() const;
    };

    template <typename T>
    inline std::shared_ptr<FullMatrix<T>> FullMatrix<T>::With()
    {
        auto inst = std::make_shared<FullMatrix<T>>();
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullMatrix<T>> FullMatrix<T>::With(size_t m)
    {
        auto inst = std::make_shared<FullMatrix<T>>(m);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullMatrix<T>> FullMatrix<T>::With(size_t m, size_t n)
    {
        auto inst = std::make_shared<FullMatrix<T>>(m, n);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullMatrix<T>> FullMatrix<T>::With(std::initializer_list<FRowsptr<T>> listOfRows)
    {
        auto inst = std::make_shared<FullMatrix<T>>(listOfRows);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<FullMatrix<T>> FullMatrix<T>::With(std::initializer_list<std::initializer_list<T>> list2D)
    {
        auto inst = std::make_shared<FullMatrix<T>>(list2D);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotatex(T the) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, 1.0);
        row0->atiput(1, 0.0);
        row0->atiput(2, 0.0);
        auto row1 = rotMat->at(1);
        row1->atiput(0, 0.0);
        row1->atiput(1, cthe);
        row1->atiput(2, -sthe);
        auto row2 = rotMat->at(2);
        row2->atiput(0, 0.0);
        row2->atiput(1, sthe);
        row2->atiput(2, cthe);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotatey(T the) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, cthe);
        row0->atiput(1, 0.0);
        row0->atiput(2, sthe);
        auto row1 = rotMat->at(1);
        row1->atiput(0, 0.0);
        row1->atiput(1, 1.0);
        row1->atiput(2, 0.0);
        auto row2 = rotMat->at(2);
        row2->atiput(0, -sthe);
        row2->atiput(1, 0.0);
        row2->atiput(2, cthe);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotatez(T the) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, cthe);
        row0->atiput(1, -sthe);
        row0->atiput(2, 0.0);
        auto row1 = rotMat->at(1);
        row1->atiput(0, sthe);
        row1->atiput(1, cthe);
        row1->atiput(2, 0.0);
        auto row2 = rotMat->at(2);
        row2->atiput(0, 0.0);
        row2->atiput(1, 0.0);
        row2->atiput(2, 1.0);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotatexrotDot(T the, T thedot) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto sthedot = cthe * thedot;
        auto cthedot = -sthe * thedot;
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, 0.0);
        row0->atiput(1, 0.0);
        row0->atiput(2, 0.0);
        auto row1 = rotMat->at(1);
        row1->atiput(0, 0.0);
        row1->atiput(1, cthedot);
        row1->atiput(2, -sthedot);
        auto row2 = rotMat->at(2);
        row2->atiput(0, 0.0);
        row2->atiput(1, sthedot);
        row2->atiput(2, cthedot);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotateyrotDot(T the, T thedot) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto sthedot = cthe * thedot;
        auto cthedot = -sthe * thedot;
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, cthedot);
        row0->atiput(1, 0.0);
        row0->atiput(2, sthedot);
        auto row1 = rotMat->at(1);
        row1->atiput(0, 0.0);
        row1->atiput(1, 0.0);
        row1->atiput(2, 0.0);
        auto row2 = rotMat->at(2);
        row2->atiput(0, -sthedot);
        row2->atiput(1, 0.0);
        row2->atiput(2, cthedot);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotatezrotDot(T the, T thedot) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto sthedot = cthe * thedot;
        auto cthedot = -sthe * thedot;
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, cthedot);
        row0->atiput(1, -sthedot);
        row0->atiput(2, 0.0);
        auto row1 = rotMat->at(1);
        row1->atiput(0, sthedot);
        row1->atiput(1, cthedot);
        row1->atiput(2, 0.0);
        auto row2 = rotMat->at(2);
        row2->atiput(0, 0.0);
        row2->atiput(1, 0.0);
        row2->atiput(2, 0.0);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotatexrotDotrotDDot(T the, T thedot, T theddot) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto sthedot = cthe * thedot;
        auto cthedot = -sthe * thedot;
        auto stheddot = cthedot * thedot + (cthe * theddot);
        auto ctheddot = -(sthedot * thedot) - (sthe * theddot);
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, 0.0);
        row0->atiput(1, 0.0);
        row0->atiput(2, 0.0);
        auto row1 = rotMat->at(1);
        row1->atiput(0, 0.0);
        row1->atiput(1, ctheddot);
        row1->atiput(2, -stheddot);
        auto row2 = rotMat->at(2);
        row2->atiput(0, 0.0);
        row2->atiput(1, stheddot);
        row2->atiput(2, ctheddot);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotateyrotDotrotDDot(T the, T thedot, T theddot) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto sthedot = cthe * thedot;
        auto cthedot = -sthe * thedot;
        auto stheddot = cthedot * thedot + (cthe * theddot);
        auto ctheddot = -(sthedot * thedot) - (sthe * theddot);
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, ctheddot);
        row0->atiput(1, 0.0);
        row0->atiput(2, stheddot);
        auto row1 = rotMat->at(1);
        row1->atiput(0, 0.0);
        row1->atiput(1, 0.0);
        row1->atiput(2, 0.0);
        auto row2 = rotMat->at(2);
        row2->atiput(0, -stheddot);
        row2->atiput(1, 0.0);
        row2->atiput(2, ctheddot);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::rotatezrotDotrotDDot(T the, T thedot, T theddot) requires detail::AlgebraComponent<T>
    {
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto sthedot = cthe * thedot;
        auto cthedot = -sthe * thedot;
        auto stheddot = cthedot * thedot + (cthe * theddot);
        auto ctheddot = -(sthedot * thedot) - (sthe * theddot);
        auto rotMat = FullMatrix<T>::With(3, 3);
        auto row0 = rotMat->at(0);
        row0->atiput(0, ctheddot);
        row0->atiput(1, -stheddot);
        row0->atiput(2, 0.0);
        auto row1 = rotMat->at(1);
        row1->atiput(0, stheddot);
        row1->atiput(1, ctheddot);
        row1->atiput(2, 0.0);
        auto row2 = rotMat->at(2);
        row2->atiput(0, 0.0);
        row2->atiput(1, 0.0);
        row2->atiput(2, 0.0);
        return rotMat;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::identitysptr(size_t n) requires detail::AlgebraComponent<T>
    {
        auto mat = FullMatrix<T>::With(n, n);
        mat->identity();
        return mat;
    }

    template<typename T>
    inline FMatDsptr FullMatrix<T>::tildeMatrix(FColDsptr col) requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            //"tildeMatrix is skew symmetric matrix related to angular velocity and cross product."
            if (!col || col->size() != 3)
                throw SimulationStoppingError("Tilde matrix requires a three-component column.");
            auto tilde = FullMatrix<double>::With(3, 3);
            auto c0 = col->at(0);
            auto c1 = col->at(1);
            auto c2 = col->at(2);
            tilde->atijput(0, 0, 0.0);
            tilde->atijput(1, 1, 0.0);
            tilde->atijput(2, 2, 0.0);
            tilde->atijput(1, 2, -c0);
            tilde->atijput(0, 2, c1);
            tilde->atijput(0, 1, -c2);
            tilde->atijput(1, 0, c2);
            tilde->atijput(2, 0, -c1);
            tilde->atijput(2, 1, c0);
            return tilde;
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline FMatDsptr FullMatrix<T>::colTimesRowTimesScalar(FColDsptr col, FRowDsptr row, double a) requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            if (!col) throw SimulationStoppingError("Outer product requires a column.");
            return col->timesFullRowtimes(row, a);
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template<typename T>
    inline void FullMatrix<T>::zeroSelf()
    {
        if constexpr (std::is_same_v<T, double>) {
            this->checkedWidth();
            for (const auto& row : *this) row->zeroSelf();
        } else {
            throw SimulationStoppingError("FullMatrix::zeroSelf requires double components.");
        }
    }

    template<typename T>
    inline void FullMatrix<T>::identity() requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            this->requireWritableColumns(0, this->size(), 0, this->size());
            zeroSelf();
            for (size_t i = 0; i < this->size(); i++)
            {
                this->at(i)->at(i) = 1.0;
            }
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template <typename T>
    inline FColsptr<T> FullMatrix<T>::column(size_t j)
    {
        if (j >= this->checkedWidth()) throw std::out_of_range("Matrix column out of range.");
        auto n = this->size();
        auto answer = std::make_shared<FullColumn<T>>(n);
        for (size_t i = 0; i < n; i++)
        {
            answer->at(i) = this->at(i)->at(j);
        }
        return answer;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::timesFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        if (!fullMat || this->checkedWidth() != fullMat->nrow())
            throw SimulationStoppingError("Matrix product dimensions do not match.");
        const auto columns = fullMat->checkedWidth();
        return mapRows(columns, [&](size_t i) {
            return this->at(i)->productWithRows(*fullMat, columns);
        });
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::timesTransposeFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        if (!fullMat || this->checkedWidth() != fullMat->checkedWidth())
            throw SimulationStoppingError("Matrix product dimensions do not match.");
        return mapRows(fullMat->size(), [&](size_t i) {
            return this->at(i)->productWithTransposedRows(*fullMat);
        });
    }

    template <typename T>
    inline SpMatsptr<T> FullMatrix<T>::timesSparseMatrix(SpMatsptr<T> spMat) requires detail::AlgebraComponent<T>
    {
        if (!spMat || this->checkedWidth() != spMat->nrow())
            throw SimulationStoppingError("Dense/sparse matrix product dimensions do not match.");
        const auto columns = spMat->checkedWidth();
        if (this->empty()) return std::make_shared<SparseMatrix<T>>(0, columns);
        auto result = std::make_shared<SparseMatrix<T>>(this->size());
        for (size_t i = 0; i < this->size(); ++i)
            result->at(i) = this->at(i)->productWithSparseRows(*spMat, columns);
        return result;
    }

    template<typename T>
    inline FMatsptr<T> FullMatrix<T>::times(T a) requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) {
            return mapRows(this->checkedWidth(), [&](size_t i) {
                return this->at(i)->times(a);
            });
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::transposeTimesFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        return this->transpose()->timesFullMatrix(fullMat);
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::plusFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        return mapRows(requireArithmeticSource(fullMat.get()), [&](size_t i) {
            return this->at(i)->plusFullRow(fullMat->at(i));
        });
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::plusFullMatrixtimes(FMatsptr<T> mat, double factor) requires detail::AlgebraComponent<T>
    {
        if (!mat) throw SimulationStoppingError("Scaled matrix addition requires a matrix.");
        auto m = mat->nrow();
        auto n = mat->requireArithmeticSource(this);
        auto answer = FullMatrix<T>::With(m, n);
        for (size_t i = 0; i < m; i++)
        {
            auto answeri = answer->at(i);
            auto thisi = this->at(i);
            auto mati = mat->at(i);
            for (size_t j = 0; j < n; j++)
            {
                answeri->at(j) = thisi->at(j) + mati->at(j) * factor;
            }
        }
        return answer;
    }

    template <typename T>
    void FullMatrix<T>::atijplusFullMatrix(size_t i, size_t j, FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        checkBlockArithmeticRows(i, j, fullMat);
        if (fullMat->empty()) return;
        auto m = fullMat->nrow();
        auto n = fullMat->ncol();
        for (size_t ii = 0; ii < m; ii++)
        {
            auto thisiii = this->at(i + ii);
            auto rowii = fullMat->at(ii);
            for (size_t jj = 0; jj < n; jj++)
            {
                thisiii->at(j + jj) += rowii->at(jj);
            }
        }
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::minusFullMatrix(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        return mapRows(requireArithmeticSource(fullMat.get()), [&](size_t i) {
            return this->at(i)->minusFullRow(fullMat->at(i));
        });
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::transpose()
    {
        size_t nrow = this->nrow();
        auto ncol = this->checkedWidth();
        auto answer = FullMatrix<T>::With(ncol, nrow);
        for (size_t i = 0; i < nrow; i++)
        {
            auto row = this->at(i);
            for (size_t j = 0; j < ncol; j++)
            {
                answer->at(j)->at(i) = row->at(j);
            }
        }
        return answer;
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::negated() requires detail::AlgebraComponent<T>
    {
        size_t m = this->nrow();
        size_t n = this->checkedWidth();
        auto answer = FullMatrix<T>::With(m, n);
        for (size_t i = 0; i < m; i++)
        {
            auto thisi = this->at(i);
            auto answeri = answer->at(i);
            for (size_t j = 0; j < n; j++)
            {
                if constexpr (std::is_same_v<T, double>)
                {
                    answeri->at(j) = -thisi->at(j);
                }
                else
                {
                    if (!thisi->at(j)) throw SimulationStoppingError("Missing component in matrix negation.");
                    answeri->at(j) = thisi->at(j)->negated();
                }
            }
        }
        return answer;
    }

    template <typename T>
    inline void FullMatrix<T>::symLowerWithUpper() requires detail::AlgebraComponent<T>
    {
        this->checkedWidth();
        auto n = this->size();
        this->requireWritableColumns(0, n, 0, n);
        for (size_t i = 0; i < n; i++)
        {
            for (size_t j = i + 1; j < n; j++)
            {
                this->at(j)->at(i) = this->at(i)->at(j);
            }
        }
    }

    template <typename T>
    inline T FullMatrix<T>::atij(size_t i, size_t j)
    {
        return this->checkedRow(i)->at(j);
    }

    template <typename T>
    inline void FullMatrix<T>::atiput(size_t i, FRowsptr<T> fullRow)
    {
        this->at(i) = fullRow;
    }

    template <typename T>
    inline void FullMatrix<T>::atijput(size_t i, size_t j, T value)
    {
        this->checkedRow(i)->atiput(j, value);
    }

    template <typename T>
    inline void FullMatrix<T>::atijputFullColumn(size_t i1, size_t j1, FColsptr<T> fullCol)
    {
        if (!fullCol) throw SimulationStoppingError("Column source must not be null.");
        this->requireWritableColumns(i1, fullCol->size(), j1, 1);
        for (size_t ii = 0; ii < fullCol->size(); ii++)
        {
            this->at(i1 + ii)->at(j1) = fullCol->at(ii);
        }
    }

    template <typename T>
    inline void FullMatrix<T>::atijplusFullRow(size_t i, size_t j, FRowsptr<T> fullRow) requires detail::AlgebraComponent<T>
    {
        this->checkedRow(i)->atiplusFullRow(j, fullRow);
    }

    template <typename T>
    inline void FullMatrix<T>::atijplusNumber(size_t i, size_t j, T value) requires detail::AlgebraComponent<T>
    {
        auto rowi = this->checkedRow(i);
        rowi->at(j) += value;
    }

    template <typename T>
    inline void FullMatrix<T>::atijminusNumber(size_t i, size_t j, T value) requires detail::AlgebraComponent<T>
    {
        auto rowi = this->checkedRow(i);
        rowi->at(j) -= value;
    }

    template<typename T>
    inline double FullMatrix<T>::sumOfSquares()
    {
        if constexpr (std::is_same_v<T, double>) {
            return this->sumRowSquares();
        } else {
            throw SimulationStoppingError("FullMatrix::sumOfSquares requires double components.");
        }
    }

    template <typename T>
    inline FMatsptr<T> FullMatrix<T>::copy()
    {
        auto m = this->size();
        auto answer = FullMatrix<T>::With(m, this->checkedWidth());
        for (size_t i = 0; i < m; i++)
        {
            answer->at(i) = this->at(i)->copy();
        }
        return answer;
    }

    template <typename T>
    inline FColsptr<T> FullMatrix<T>::transposeTimesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        if (!fullCol) throw SimulationStoppingError("Transposed product requires a column.");
        auto sptr = std::make_shared<FullMatrix<T>>(*this);
        return fullCol->transpose()->timesFullMatrix(sptr)->transpose();
    }

    template <typename T>
    inline void FullMatrix<T>::magnifySelf(T factor) requires std::is_same_v<T, double>
    {
        this->checkedWidth();
        std::unordered_set<const void*> scaledRows;
        for (size_t i = 0; i < this->size(); i++)
        {
            const auto& row = this->at(i);
            if (scaledRows.insert(row.get()).second) row->magnifySelf(factor);
        }
    }

    template <typename T>
    inline std::ostream &FullMatrix<T>::printOn(std::ostream &s) const
    {
        this->checkedWidth();
        s << "FullMat[" << std::endl;
        for (size_t i = 0; i < this->size(); i++)
        {
            s << *(this->at(i)) << std::endl;
        }
        s << "]";
        return s;
    }

    template <typename T>
    inline std::shared_ptr<EulerParameters<T>> FullMatrix<T>::asEulerParameters() requires detail::AlgebraComponent<T>
    {
        requireRotationShape();
        //"Given [A], compute Euler parameter."

        auto traceA = trace();
        T dum = 0.0;
        T dumSq = 0.0;
        auto qE = std::make_shared<EulerParameters<T>>(4);
        qE->initialize();
        auto OneMinusTraceDivFour = (1.0 - traceA) / 4.0;
        for (size_t i = 0; i < 3; i++)
        {
            dumSq = this->at(i)->at(i) / 2.0 + OneMinusTraceDivFour;
            dum = (dumSq > 0.0) ? std::sqrt(dumSq) : 0.0;
            qE->atiput(i, dum);
        }
        dumSq = (1.0 + traceA) / 4.0;
        dum = (dumSq > 0.0) ? std::sqrt(dumSq) : 0.0;
        qE->atiput(3, dum);
        T max = 0.0;
        size_t maxE = SIZE_MAX;
        for (size_t i = 0; i < 4; i++)
        {
            auto num = qE->at(i);
            if (max < num)
            {
                max = num;
                maxE = i;
            }
        }

        if (maxE == 0)
        {
            auto FourE = 4.0 * qE->at(0);
            qE->atiput(1, (this->at(0)->at(1) + this->at(1)->at(0)) / FourE);
            qE->atiput(2, (this->at(0)->at(2) + this->at(2)->at(0)) / FourE);
            qE->atiput(3, (this->at(2)->at(1) - this->at(1)->at(2)) / FourE);
        }
        else if (maxE == 1)
        {
            auto FourE = 4.0 * qE->at(1);
            qE->atiput(0, (this->at(0)->at(1) + this->at(1)->at(0)) / FourE);
            qE->atiput(2, (this->at(1)->at(2) + this->at(2)->at(1)) / FourE);
            qE->atiput(3, (this->at(0)->at(2) - this->at(2)->at(0)) / FourE);
        }
        else if (maxE == 2)
        {
            auto FourE = 4.0 * qE->at(2);
            qE->atiput(0, (this->at(0)->at(2) + this->at(2)->at(0)) / FourE);
            qE->atiput(1, (this->at(1)->at(2) + this->at(2)->at(1)) / FourE);
            qE->atiput(3, (this->at(1)->at(0) - this->at(0)->at(1)) / FourE);
        }
        else if (maxE == 3)
        {
            auto FourE = 4.0 * qE->at(3);
            qE->atiput(0, (this->at(2)->at(1) - this->at(1)->at(2)) / FourE);
            qE->atiput(1, (this->at(0)->at(2) - this->at(2)->at(0)) / FourE);
            qE->atiput(2, (this->at(1)->at(0) - this->at(0)->at(1)) / FourE);
        }
        qE->conditionSelf();
        qE->calc();
        return qE;
    }

    template <typename T>
    inline T FullMatrix<T>::trace() requires detail::AlgebraComponent<T>
    {
        if (this->checkedWidth() < this->size())
            throw SimulationStoppingError("Trace requires a diagonal entry for every row.");
        T trace = 0.0;
        for (size_t i = 0; i < this->size(); i++)
        {
            trace += this->at(i)->at(i);
        }
        return trace;
    }

    template <typename T>
    inline double FullMatrix<T>::maxMagnitude()
    {
        this->checkedWidth();
        if constexpr (!detail::AlgebraComponent<T>) {
            throw SimulationStoppingError("FullMatrix::maxMagnitude requires double components.");
        }
        else {
            double max = 0.0;
            for (size_t i = 0; i < this->size(); i++)
            {
                double element = this->at(i)->maxMagnitude();
                if (std::isnan(element))
                    throw SimulationStoppingError("NaN in FullMatrix::maxMagnitude at row " + std::to_string(i) + ".");
                if (max < element)
                    max = element;
            }
            return max;
        }
    }

    template <typename T>
    inline std::shared_ptr<EulerAngles<T>> FullMatrix<T>::bryantAngles() requires detail::AlgebraComponent<T>
    {
        requireRotationShape();
        auto answer = EulerAngles<T>::With();
        const T sthe1y = this->at(0)->at(2);
        // R = Rx(x) Ry(y) Rz(z): hypot(R00, R01) = |cos(y)|.
        // Detect the vanishing entries directly; R02 can drift away from
        // +/-1 in a numerically computed matrix even at gimbal lock.
        const T cy = std::hypot(this->at(0)->at(0), this->at(0)->at(1));
        constexpr T singularTol = T(1.0e-12);
        T the0x, the1y, the2z;
        if (cy <= singularTol)
        {
            // X and Z cannot be separated. Choose Z=0 and recover X
            // from well-conditioned entries for either sign of Y.
            const T sign = sthe1y >= T(0) ? T(1) : T(-1);
            the0x = std::atan2(sign * this->at(1)->at(0), this->at(1)->at(1));
            the1y = sign * std::numbers::pi_v<T> / T(2);
            the2z = T(0);
        }
        else
        {
            the0x = std::atan2(-this->at(1)->at(2), this->at(2)->at(2));
            the1y = std::atan2(sthe1y, cy);
            the2z = std::atan2(-this->at(0)->at(1), this->at(0)->at(0));
        }
        answer->atiput(0, the0x);
        answer->atiput(1, the1y);
        answer->atiput(2, the2z);
        return answer;
    }

    template <typename T>
    inline std::shared_ptr<EulerAngles<T>> FullMatrix<T>::eulerAngleszxz() requires detail::AlgebraComponent<T>
    {
        requireRotationShape();
        auto answer = EulerAngles<T>::With();
        answer->setRotOrder(3, 1, 3);
        const T sine = std::hypot(this->at(2)->at(0), this->at(2)->at(1));
        const T cosine = this->at(2)->at(2);
        T phi, theta, psi;
        if (sine <= T(1e-12)) {
            phi = std::atan2(this->at(1)->at(0), this->at(0)->at(0));
            theta = cosine >= 0 ? T(0) : std::numbers::pi_v<T>;
            psi = 0;
        } else {
            phi = std::atan2(this->at(0)->at(2), -this->at(1)->at(2));
            theta = std::atan2(sine, cosine);
            psi = std::atan2(this->at(2)->at(0), this->at(2)->at(1));
        }
        answer->atiput(0, phi);
        answer->atiput(1, theta);
        answer->atiput(2, psi);
        return answer;
    }

    template <typename T>
    inline std::shared_ptr<EulerAngles<T>> FullMatrix<T>::eulerAngles() requires detail::AlgebraComponent<T>
    {
        return bryantAngles();
    }

    template <typename T>
    inline bool FullMatrix<T>::isDiagonal() requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, double>) return isDiagonalToWithin(0.0);
        auto m = this->nrow();
        auto n = this->checkedWidth();
        if (m != n)
            return false;
        for (size_t i = 0; i < m; i++)
        {
            auto rowi = this->at(i);
            for (size_t j = 0; j < n; j++)
            {
                if (i != j && rowi->at(j) != 0)
                    return false;
            }
        }
        return true;
    }

    template <typename T>
    inline bool FullMatrix<T>::isDiagonalToWithin(double ratio) requires detail::AlgebraComponent<T>
    {
        if (!std::isfinite(ratio) || ratio < 0)
            throw SimulationStoppingError("A diagonal tolerance ratio must be finite and nonnegative.");
        const auto rows = this->nrow();
        if (this->checkedWidth() != rows) return false;
        const double scale = this->maxMagnitude();
        if (!std::isfinite(scale)) return false;
        if (scale == 0 || ratio >= 1) return true;
        double offDiagonal = 0;
        for (size_t i = 0; i < rows; ++i) {
            const auto& row = *this->at(i);
            for (size_t j = 0; j < rows; ++j) {
                if (i != j) offDiagonal = std::max(offDiagonal, std::abs(row.at(j)));
            }
        }
        if (offDiagonal == 0) return true;
        if (ratio == 0) return false;

        // Compare offDiagonal <= ratio * scale without rounding the threshold.
        // The product of the two fractions lies in [0.25, 1), so only
        // two exponent alignments need a fused comparison.
        int offExp, ratioExp, scaleExp;
        const double offFraction = std::frexp(offDiagonal, &offExp);
        const double ratioFraction = std::frexp(ratio, &ratioExp);
        const double scaleFraction = std::frexp(scale, &scaleExp);
        const int shift = offExp - (ratioExp + scaleExp);
        if (shift < -1) return true;
        if (shift > 0) return false;
        return std::fma(ratioFraction, scaleFraction, -std::ldexp(offFraction, shift)) >= 0;
    }

    template <typename T>
    inline bool FullMatrix<T>::equaltol(FMatsptr<T> mat2, double tol) requires std::is_same_v<T, double>
    {
        if (!mat2 || this->checkedWidth() != mat2->checkedWidth() || this->size() != mat2->size())
            return false;
        for (size_t i = 0; i < this->size(); i++)
        {
            const auto& rowi = this->at(i);
            const auto& rowi2 = mat2->at(i);
            for (size_t j = 0; j < rowi->size(); j++)
            {
                if (!Numeric::equaltol((double)rowi->at(j), (double)rowi2->at(j), tol))
                    return false;
            }
        }
        return true;
    }

    template <typename T>
    inline std::shared_ptr<DiagonalMatrix<T>> FullMatrix<T>::asDiagonalMatrix()
    {
        if (this->checkedWidth() < this->size())
            throw SimulationStoppingError("Diagonal extraction requires a diagonal entry for every row.");
        size_t nrow = this->nrow();
        auto diagMat = std::make_shared<DiagonalMatrix<T>>(nrow);
        for (size_t i = 0; i < nrow; i++)
        {
            diagMat->atiput(i, this->at(i)->at(i));
        }
        return diagMat;
    }

    template <typename T>
    inline void FullMatrix<T>::conditionSelfWithTol(double tol) requires detail::AlgebraComponent<T>
    {
        this->checkedWidth();
        detail::requireConditioningTolerance(tol);
        for (const auto& row : *this) {
            row->maxMagnitude(); // Validate all rows before changing any component.
        }
        for (auto row : *this)
        {
            row->conditionSelfWithTol(tol);
        }
    }

    template <typename T>
    inline FRowsptr<T> FullMatrix<T>::dot(FColsptr<T> col) requires detail::AlgebraComponent<T>
    {
        if (!col || col->size() != this->nrow())
            throw SimulationStoppingError("Matrix transposed product dimensions do not match.");
        auto answer = FullRow<T>::With(this->checkedWidth());
        for (size_t i = 0; i < this->nrow(); i++)
        {
            answer->equalSelfPlusFullRowtimes(this->at(i), col->at(i));
        }
        return answer;
    }

    template<typename T>
    inline FMatsptr<double> FullMatrix<T>::elementsTransposeTimesFullColumn(FColsptr<double> col) requires detail::AlgebraComponent<T>
    {
        if constexpr (std::is_same_v<T, FColsptr<double>>) {
            if (!col) throw SimulationStoppingError("Element products require a column.");
            auto m = this->nrow();
            auto n = this->checkedWidth();
            auto answer = FullMatrix<double>::With(m, n);
            for (size_t i = 0; i < m; i++)
            {
                auto answeri = answer->at(i);
                auto thisi = this->at(i);
                for (size_t j = 0; j < n; j++)
                {
                    if (!thisi->at(j)) throw SimulationStoppingError("Missing column in matrix product.");
                    answeri->at(j) = thisi->at(j)->dot(col);
                }
            }
            return answer;
        } else {
            throw SimulationStoppingError("Operation is not supported for this component type.");
        }
    }

    template <typename T>
    inline FColsptr<T> FullMatrix<T>::timesFullColumn(FColsptr<T> fullCol) requires detail::AlgebraComponent<T>
    {
        return this->timesFullColumn(fullCol.get());
    }

    template <typename T>
    inline FColsptr<T> FullMatrix<T>::timesFullColumn(FullColumn<T> *fullCol) requires detail::AlgebraComponent<T>
    {
        if (!fullCol || fullCol->size() != this->checkedWidth())
            throw SimulationStoppingError("Matrix/column product dimensions do not match.");
        //"a*b = a(i,j)b(j) sum j."
        auto nrow = this->nrow();
        auto answer = std::make_shared<FullColumn<T>>(nrow);
        for (size_t i = 0; i < nrow; i++)
        {
            answer->at(i) = this->at(i)->timesFullColumn(fullCol);
        }
        return answer;
    }

    template <typename T>
    inline std::shared_ptr<FullMatrix<T>> FullMatrix<T>::cross(FColsptr<T> col) requires detail::AlgebraComponent<T>
    {
        if (this->nrow() != 3 || !col || col->size() != 3)
            throw SimulationStoppingError("Matrix cross product requires three rows and a three-component column.");
        const auto n = this->checkedWidth();
        auto result = FullMatrix<T>::With(3, n);
        for (size_t j = 0; j < n; ++j)
        {
            auto colj = this->column(j);
            result->atijputFullColumn(0, j, colj->cross(col));
        }
        return result;
    }

    template <typename T>
    inline void FullMatrix<T>::checkInPlaceArithmeticRows(const FMatsptr<T>& fullMat) const
    {
        this->checkedWidth();
        if (!fullMat || fullMat->size() < this->size()) {
            throw SimulationStoppingError("Matrix arithmetic requires a source and sufficient source rows.");
        }
        std::unordered_map<const void*, size_t> destinations;
        for (size_t i = 0; i < this->size(); ++i) {
            const auto& target = this->at(i);
            const auto& source = fullMat->at(i);
            if (!target || !source || source->size() < target->size()) {
                throw SimulationStoppingError("Matrix arithmetic requires populated rows and sufficient source columns.");
            }
            if constexpr (!std::is_arithmetic_v<T>) {
                for (size_t j = 0; j < target->size(); ++j) {
                    if (!target->at(j) || !source->at(j))
                        throw SimulationStoppingError("Matrix arithmetic requires populated components.");
                }
            }
            if (!destinations.emplace(target.get(), i).second) {
                throw SimulationStoppingError("Matrix arithmetic requires distinct destination rows.");
            }
        }
        for (size_t i = 0; i < this->size(); ++i) {
            const auto target = destinations.find(fullMat->at(i).get());
            if (target != destinations.end() && target->second != i) {
                throw SimulationStoppingError("Matrix arithmetic does not support cross-row overlap.");
            }
        }
    }

    template <typename T>
    inline void FullMatrix<T>::equalSelfPlus(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        checkInPlaceArithmeticRows(fullMat);
        size_t nrow = this->nrow();
        for (size_t i = 0; i < nrow; i++)
        {
            this->at(i)->equalSelfPlus(fullMat->at(i));
        }
    }

    template <typename T>
    inline void FullMatrix<T>::equalSelfMinus(FMatsptr<T> fullMat) requires detail::AlgebraComponent<T>
    {
        checkInPlaceArithmeticRows(fullMat);
        size_t nrow = this->nrow();
        for (size_t i = 0; i < nrow; i++)
        {
            this->at(i)->equalSelfMinus(fullMat->at(i));
        }
    }

    template<typename T>
    inline void FullMatrix<T>::negateSelf() requires std::is_same_v<T, double>
    {
        magnifySelf(-1);
    }

    template<typename T>
    inline void FullMatrix<T>::atitimes(size_t i, double factor) requires std::is_same_v<T, double>
    {
        this->checkedRow(i)->magnifySelf(factor);
    }

    template<typename T>
    inline void FullMatrix<T>::requireRotationShape() const
    {
        if (this->size() != 3)
            throw SimulationStoppingError("A rotation matrix requires three rows and columns.");
        for (size_t i = 0; i < this->size(); ++i) {
            const auto& row = this->at(i);
            if (!row || row->size() != 3)
                throw SimulationStoppingError("A rotation matrix requires three populated rows and columns.");
            if constexpr (std::is_same_v<T, double>) {
                for (size_t j = 0; j < 3; ++j) {
                    if (!std::isfinite(row->at(j)))
                        throw SimulationStoppingError("NaN or infinity in rotation conversion at row "
                            + std::to_string(i) + ", column " + std::to_string(j) + ".");
                }
            }
        }
    }

    template<typename T>
    inline void FullMatrix<T>::checkBlockArithmeticRows(size_t i, size_t j, const FMatsptr<T>& source) const
    {
        if (!source) throw SimulationStoppingError("Matrix block source must not be null.");
        const auto width = source->ncol();
        this->requireWritableColumns(i, source->size(), j, width);
        std::unordered_map<const void*, size_t> destinations;
        for (size_t k = 0; k < source->size(); ++k) destinations.emplace(this->at(i + k).get(), k);
        for (size_t k = 0; k < source->size(); ++k) {
            const auto& row = source->at(k);
            if (!row || row->size() != width)
                throw SimulationStoppingError("Matrix block source must be rectangular and populated.");
            const auto found = destinations.find(row.get());
            if (found != destinations.end() && (found->second != k || j != 0))
                throw SimulationStoppingError("Matrix block addition does not support overlapping source rows.");
        }
    }

}
