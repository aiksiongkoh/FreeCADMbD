/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "EulerArray.h"
#include "FullMatrix.h"
#include "EulerAnglesDot.h"
#include "Symbolic.h"

namespace MbD
{
    // template<typename T>
    // class EulerAnglesDot;

    template <typename T>
    class EulerAngles : public EulerArray<T>
    {
        // rotOrder cA aA
        // Used for user input.
    public:
        EulerAngles() : EulerArray<T>(3) {}
        EulerAngles(size_t count, const T& value) : EulerArray<T>(checkedComponentCount(count), value) {}
        EulerAngles(std::initializer_list<T> list) : EulerArray<T>{list} {
            checkedComponentCount(list.size());
        }
        static std::shared_ptr<EulerAngles<T>> With();
        static std::shared_ptr<EulerAngles<T>> With(size_t count, const T &value);
        static std::shared_ptr<EulerAngles<T>> With(FColsptr<T> col);
        void initialize() override;

        void calc() override;

        std::shared_ptr<FullVector<T>> clonesptr() override {
            this->template requireCloneType<EulerAngles<T>>();
            auto clone = std::make_shared<EulerAngles<T>>(*this);
            clone->axisOrder = this->copyValueCache(axisOrder);
            clone->aA = this->copyMatrixCache(aA);
            clone->cA = this->copyMatrixColumnCache(cA);
            return clone;
        }
        std::shared_ptr<EulerAnglesDot<T>> differentiateWRT(T var);
        void setRotOrder(size_t i, size_t j, size_t k);

        std::shared_ptr<std::vector<size_t>> axisOrder;
        FColFMatDsptr cA;
        FMatDsptr aA;

    private:
        friend class EulerAnglesDot<T>;
        std::array<double, 3> calcAndReturnAngles();

        static size_t checkedComponentCount(size_t count) {
            if (count != 3)
                throw SimulationStoppingError("EulerAngles requires exactly three components.");
            return count;
        }
    };

    template <typename T>
    inline std::shared_ptr<EulerAngles<T>> EulerAngles<T>::With()
    {
        auto inst = std::make_shared<EulerAngles<T>>();
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<EulerAngles<T>> EulerAngles<T>::With(size_t count, const T &value)
    {
        auto inst = std::make_shared<EulerAngles<T>>(count, value);
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<EulerAngles<T>> EulerAngles<T>::With(FColsptr<T> col)
    {
        checkedComponentCount(col ? col->size() : 0);
        auto inst = EulerAngles<T>::With();
        inst->equalFullColumn(col);
        return inst;
    }

    template <typename T>
    inline void EulerAngles<T>::initialize()
    {
        EulerArray<T>::initialize();
        axisOrder = std::make_shared<std::vector<size_t>>(3);
        axisOrder->at(0) = 1;
        axisOrder->at(1) = 2;
        axisOrder->at(2) = 3;
    }

    template <typename T>
    inline void EulerAngles<T>::calc()
    {
        calcAndReturnAngles();
    }

    template <typename T>
    inline std::array<double, 3> EulerAngles<T>::calcAndReturnAngles()
    {
        if constexpr (std::is_same_v<T, double> || std::is_same_v<T, Symsptr>) {
            if (!axisOrder || axisOrder->size() != 3)
                throw SimulationStoppingError("Euler rotation order requires three axes.");
            for (auto axis : *axisOrder) {
                if (axis < 1 || axis > 3)
                    throw SimulationStoppingError("Euler rotation axes must be 1, 2 or 3.");
            }
            const auto angles = this->angleValues(*this);
            auto rotations = std::make_shared<FullColumn<FMatDsptr>>(3);
            for (size_t i = 0; i < 3; ++i) {
                switch (axisOrder->at(i)) {
                case 1: rotations->at(i) = FullMatrix<double>::rotatex(angles[i]); break;
                case 2: rotations->at(i) = FullMatrix<double>::rotatey(angles[i]); break;
                case 3: rotations->at(i) = FullMatrix<double>::rotatez(angles[i]); break;
                }
            }
            aA = rotations->at(0)->timesFullMatrix(rotations->at(1)->timesFullMatrix(rotations->at(2)));
            cA = rotations;
            return angles;
        } else {
            throw SimulationStoppingError("Euler angles require double or symbolic components.");
        }
    }

    template <typename T>
    inline std::shared_ptr<EulerAnglesDot<T>> EulerAngles<T>::differentiateWRT(T var)
    {
        this->requireComponents(3);
        auto derivatives = std::make_shared<EulerAnglesDot<T>>();
        std::transform(this->begin(), this->end(), derivatives->begin(),
                       [var](T term)
                       { return term->differentiateWRT(var); });
        derivatives->aEulerAngles = this;
        return derivatives;
    }

    template <typename T>
    inline void EulerAngles<T>::setRotOrder(size_t i, size_t j, size_t k)
    {
        axisOrder = std::make_shared<std::vector<size_t>>(3);
        axisOrder->at(0) = i;
        axisOrder->at(1) = j;
        axisOrder->at(2) = k;
    }
}
