/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include <array>
#include "FullColumn.h"

namespace MbD {

    template<typename T>
    class EulerArray : public FullColumn<T>
    {
        static_assert(detail::AlgebraComponent<T>, "Euler objects require double or symbolic components.");
        // Abstract Euler calculation protocol shared by angles, parameters, and their rates.
    public:
        void equalFullColumn(FColsptr<T> fullCol);
        void equalFullColumnAt(FColsptr<T> fullCol, size_t i);
        virtual void calc() = 0;
        std::shared_ptr<FullVector<T>> clonesptr() override = 0;

    protected:
        static size_t checkedCount(size_t count, size_t expected) {
            if (count != expected)
                throw SimulationStoppingError("Euler representation requires exactly " + std::to_string(expected) + " components.");
            return count;
        }
        void requireComponents(size_t expected) const {
            checkedCount(this->size(), expected);
            for (const auto& component : *this) {
                if constexpr (std::is_same_v<T, double>) {
                    if (!std::isfinite(component))
                        throw SimulationStoppingError("Euler components must be finite.");
                } else if constexpr (requires { component->getValue(); }) {
                    if (!component) throw SimulationStoppingError("Missing Euler expression.");
                }
            }
        }
        static std::array<double, 3> angleValues(const EulerArray& angles) {
            angles.requireComponents(3);
            std::array<double, 3> values;
            for (size_t i = 0; i < 3; ++i) {
                if constexpr (std::is_same_v<T, double>) {
                    values[i] = angles.at(i);
                } else {
                    values[i] = angles.at(i)->getValue();
                    if (!std::isfinite(values[i]))
                        throw SimulationStoppingError("Euler expression must have a finite value.");
                }
            }
            return values;
        }
        // Fixed-size calculation caches are allocated by initialize(). Clones
        // may deliberately carry partial caches until explicitly initialized.
        template<typename Matrix>
        static void requireCache(const std::shared_ptr<Matrix>& matrix, size_t columns = 3) {
            if (!matrix || matrix->size() != 3)
                throw SimulationStoppingError("Euler matrix cache requires three rows.");
            for (size_t i = 0; i < 3; ++i) {
                const auto& row = matrix->at(i);
                if (!row || row->size() != columns)
                    throw SimulationStoppingError("Euler matrix cache has missing or incorrectly sized rows.");
                for (size_t j = 0; j < i; ++j)
                    if (row == matrix->at(j))
                        throw SimulationStoppingError("Euler matrix cache requires distinct rows.");
            }
        }
        template<typename Column>
        static void requireParameterPartials(const std::shared_ptr<Column>& partials) {
            if (!partials || partials->size() != 4)
                throw SimulationStoppingError("Euler parameter derivatives require four matrix caches.");
            for (const auto& matrix : *partials) requireCache(matrix);
        }
        EulerArray(size_t count) : FullColumn<T>(count) {}
        EulerArray(size_t count, const T& value) : FullColumn<T>(count, value) {}
        EulerArray(std::initializer_list<T> list) : FullColumn<T>{ list } {}
        // A FullColumn factory must not masquerade as an EulerArray factory.
        using FullColumn<T>::With;

        // Copy cached state without initialization, evaluation, or dependency updates.
        template<typename Cache>
        static std::shared_ptr<Cache> copyValueCache(const std::shared_ptr<Cache>& cache) {
            return cache ? std::make_shared<Cache>(*cache) : nullptr;
        }

        template<typename Matrix>
        static std::shared_ptr<Matrix> copyMatrixCache(const std::shared_ptr<Matrix>& cache) {
            auto result = copyValueCache(cache);
            if (result) {
                for (auto& row : *result) row = copyValueCache(row);
            }
            return result;
        }

        template<typename Column>
        static std::shared_ptr<Column> copyMatrixColumnCache(const std::shared_ptr<Column>& cache) {
            auto result = copyValueCache(cache);
            if (result) {
                for (auto& matrix : *result) matrix = copyMatrixCache(matrix);
            }
            return result;
        }

    };

    template<typename T>
    inline void EulerArray<T>::equalFullColumn(FColsptr<T> fullCol)
    {
        this->equalArrayAt(fullCol, 0);
    }

    template<typename T>
    inline void EulerArray<T>::equalFullColumnAt(FColsptr<T> fullCol, size_t i)
    {
        this->equalArrayAt(fullCol, i);
    }

}

