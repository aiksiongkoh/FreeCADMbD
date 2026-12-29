/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <algorithm>

#include "EulerArray.h"
#include "FullMatrix.h"

namespace MbD
{
    namespace detail { class MotionEvaluation; }
    template <typename T>
    class EulerAngles;
    template <typename T>
    class EulerAnglesDDot;

    template <typename T>
    class EulerAnglesDot : public EulerArray<T>
    {
        // aEulerAngles cAdot aAdot omeF omef
    public:
        EulerAnglesDot() : EulerArray<T>(3) {}
        static std::shared_ptr<EulerAnglesDot<T>> With();
        std::shared_ptr<EulerAnglesDDot<T>> differentiateWRT(T var);
        void calc() override;

        std::shared_ptr<FullVector<T>> clonesptr() override {
            this->template requireCloneType<EulerAnglesDot<T>>();
            auto clone = std::make_shared<EulerAnglesDot<T>>(*this);
            clone->omeF = this->copyValueCache(omeF);
            clone->omef = this->copyValueCache(omef);
            clone->aAdot = this->copyMatrixCache(aAdot);
            clone->cAdot = this->copyMatrixColumnCache(cAdot);
            return clone;
        }

        EulerAngles<T> *aEulerAngles = nullptr; // Use raw pointer to point backwards
        FColFMatDsptr cAdot;
        FMatDsptr aAdot;
        FColDsptr omeF, omef;

    private:
        friend class detail::MotionEvaluation;
        friend class EulerAnglesDDot<T>;
        struct Samples {
            std::array<double, 3> angles, rates;
        };
        Samples calcAndReturnSamples(bool reuse);
    };

    template <typename T>
    inline std::shared_ptr<EulerAnglesDot<T>> EulerAnglesDot<T>::With()
    {
        auto inst = std::make_shared<EulerAnglesDot<T>>();
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline std::shared_ptr<EulerAnglesDDot<T>> EulerAnglesDot<T>::differentiateWRT(T var)
    {
        this->requireComponents(3);
        auto derivatives = std::make_shared<EulerAnglesDDot<T>>();
        std::transform(this->begin(), this->end(), derivatives->begin(),
                       [var](T term)
                       { return term->differentiateWRT(var); });
        derivatives->aEulerAnglesDot = this;
        return derivatives;
    }

    template <typename T>
    inline void EulerAnglesDot<T>::calc()
    {
        calcAndReturnSamples(false);
    }

    template <typename T>
    inline typename EulerAnglesDot<T>::Samples EulerAnglesDot<T>::calcAndReturnSamples(bool reuse)
    {
        this->requireComponents(3);
        if (!aEulerAngles || aEulerAngles->size() != 3)
            throw SimulationStoppingError("Euler angle rates require a three-component angle dependency.");
        const auto rates = this->angleValues(*this);
        std::array<double, 3> angles;
        if (reuse) {
            angles = aEulerAngles->calcAndReturnAngles();
        } else {
            aEulerAngles->calc();
            angles = this->angleValues(*aEulerAngles);
        }
        auto rotOrder = aEulerAngles->axisOrder;
        auto cA = aEulerAngles->cA;
        cAdot = std::make_shared<FullColumn<FMatDsptr>>(3);
        for (size_t i = 0; i < 3; i++)
        {
            auto axis = rotOrder->at(i);
            const auto angle = angles[i];
            const auto angleDot = rates[i];
            if (axis == 1)
            {
                cAdot->atiput(i, FullMatrix<double>::rotatexrotDot(angle, angleDot));
            }
            else if (axis == 2)
            {
                cAdot->atiput(i, FullMatrix<double>::rotateyrotDot(angle, angleDot));
            }
            else if (axis == 3)
            {
                cAdot->atiput(i, FullMatrix<double>::rotatezrotDot(angle, angleDot));
            }
            else
            {
                throw SimulationStoppingError("Euler rotation axes must be 1, 2 or 3.");
            }
        }
        const auto [phidot, thedot, psidot] = rates;
        auto phiA = cA->at(0);
        auto theA = cA->at(1);
        auto psiA = cA->at(2);
        auto phiAdot = cAdot->at(0);
        auto theAdot = cAdot->at(1);
        auto psiAdot = cAdot->at(2);

        aAdot = phiAdot->timesFullMatrix(theA->timesFullMatrix(psiA))
                    ->plusFullMatrix(phiA->timesFullMatrix(theAdot->timesFullMatrix(psiA)))
                    ->plusFullMatrix(phiA->timesFullMatrix(theA->timesFullMatrix(psiAdot)));
        // Each elementary rotation leaves its own axis fixed. Its selected
        // column in the cumulative rotation gives that axis expressed in F.
        auto phiAxis = phiA->column(rotOrder->at(0) - 1);
        auto theAxis = phiA->timesFullMatrix(theA)->column(rotOrder->at(1) - 1);
        auto psiAxis = aEulerAngles->aA->column(rotOrder->at(2) - 1);
        omeF = phiAxis->times(phidot)->plusFullColumn(theAxis->times(thedot))
                                     ->plusFullColumn(psiAxis->times(psidot));
        omef = aEulerAngles->aA->transposeTimesFullColumn(omeF);
        return {angles, rates};
    }
}
