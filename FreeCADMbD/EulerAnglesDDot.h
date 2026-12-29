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
#include "EulerAngles.h"
#include "EulerAnglesDot.h"

namespace MbD
{
    template <typename T>
    class EulerAngles;
    template <typename T>
    class EulerAnglesDot;

    template <typename T>
    class EulerAnglesDDot : public EulerArray<T>
    {
        // aEulerAnglesDot cAddot aAddot alpF alpf
    public:
        EulerAnglesDDot() : EulerArray<T>(3) {}
        static std::shared_ptr<EulerAnglesDDot<T>> With();

        void calc() override;

        std::shared_ptr<FullVector<T>> clonesptr() override {
            this->template requireCloneType<EulerAnglesDDot<T>>();
            auto clone = std::make_shared<EulerAnglesDDot<T>>(*this);
            clone->alpF = this->copyValueCache(alpF);
            clone->alpf = this->copyValueCache(alpf);
            clone->aAddot = this->copyMatrixCache(aAddot);
            clone->cAddot = this->copyMatrixColumnCache(cAddot);
            return clone;
        }

        EulerAnglesDot<T> *aEulerAnglesDot = nullptr; // Use raw pointer to point backwards
        FColFMatDsptr cAddot;
        FMatDsptr aAddot;
        FColDsptr alpF, alpf;
        void aEulerAngles(EulerAngles<T> *eulerAngles);

    private:
        friend class detail::MotionEvaluation;
        void calcAcceleration(bool reuse);
    };

    template <typename T>
    inline std::shared_ptr<EulerAnglesDDot<T>> EulerAnglesDDot<T>::With()
    {
        auto inst = std::make_shared<EulerAnglesDDot<T>>();
        inst->initialize();
        return inst;
    }

    template <typename T>
    inline void EulerAnglesDDot<T>::calc()
    {
        calcAcceleration(false);
    }

    template <typename T>
    inline void EulerAnglesDDot<T>::calcAcceleration(bool reuse)
    {
        this->requireComponents(3);
        if (!aEulerAnglesDot || aEulerAnglesDot->size() != 3)
            throw SimulationStoppingError("Euler angle accelerations require a three-component rate dependency.");
        const auto accelerations = this->angleValues(*this);
        typename EulerAnglesDot<T>::Samples samples;
        if (reuse) {
            samples = aEulerAnglesDot->calcAndReturnSamples(true);
        } else {
            aEulerAnglesDot->calc();
            samples.angles = this->angleValues(*aEulerAnglesDot->aEulerAngles);
            samples.rates = this->angleValues(*aEulerAnglesDot);
        }
        auto aEulerAngles = aEulerAnglesDot->aEulerAngles;
        const auto& [angles, rates] = samples;
        auto rotOrder = aEulerAngles->axisOrder;
        auto cA = aEulerAngles->cA;
        auto cAdot = aEulerAnglesDot->cAdot;
        cAddot = std::make_shared<FullColumn<FMatDsptr>>(3);
        for (size_t i = 0; i < 3; i++)
        {
            auto axis = rotOrder->at(i);
            const auto angle = angles[i];
            const auto angleDot = rates[i];
            const auto angleDDot = accelerations[i];
            if (axis == 1)
            {
                cAddot->atiput(i, FullMatrix<double>::rotatexrotDotrotDDot(angle, angleDot, angleDDot));
            }
            else if (axis == 2)
            {
                cAddot->atiput(i, FullMatrix<double>::rotateyrotDotrotDDot(angle, angleDot, angleDDot));
            }
            else if (axis == 3)
            {
                cAddot->atiput(i, FullMatrix<double>::rotatezrotDotrotDDot(angle, angleDot, angleDDot));
            }
            else
            {
                throw SimulationStoppingError("Euler rotation axes must be 1, 2 or 3.");
            }
        }
        auto phiA = cA->at(0);
        auto theA = cA->at(1);
        auto psiA = cA->at(2);
        auto phiAdot = cAdot->at(0);
        auto theAdot = cAdot->at(1);
        auto psiAdot = cAdot->at(2);
        auto phiAddot = cAddot->at(0);
        auto theAddot = cAddot->at(1);
        auto psiAddot = cAddot->at(2);

        auto term = phiAddot->timesFullMatrix(theA->timesFullMatrix(psiA));
        auto term1 = phiAdot->timesFullMatrix(theAdot->timesFullMatrix(psiA));
        auto term2 = phiAdot->timesFullMatrix(theA->timesFullMatrix(psiAdot));
        auto term3 = phiAdot->timesFullMatrix(theAdot->timesFullMatrix(psiA));
        auto term4 = phiA->timesFullMatrix(theAddot->timesFullMatrix(psiA));
        auto term5 = phiA->timesFullMatrix(theAdot->timesFullMatrix(psiAdot));
        auto term6 = phiAdot->timesFullMatrix(theA->timesFullMatrix(psiAdot));
        auto term7 = phiA->timesFullMatrix(theAdot->timesFullMatrix(psiAdot));
        auto term8 = phiA->timesFullMatrix(theA->timesFullMatrix(psiAddot));

        aAddot = term->plusFullMatrix(term1)->plusFullMatrix(term2)->plusFullMatrix(term3)->plusFullMatrix(term4)->plusFullMatrix(term5)->plusFullMatrix(term6)->plusFullMatrix(term7)->plusFullMatrix(term8);
        // alpha_F = axial(skew(A_ddot * A^T)); omega-tilde squared is symmetric.
        auto operatorRate = aAddot->timesTransposeFullMatrix(aEulerAngles->aA);
        alpF = FullColumn<double>::With(3);
        alpF->at(0) = (operatorRate->atij(2, 1) - operatorRate->atij(1, 2)) * 0.5;
        alpF->at(1) = (operatorRate->atij(0, 2) - operatorRate->atij(2, 0)) * 0.5;
        alpF->at(2) = (operatorRate->atij(1, 0) - operatorRate->atij(0, 1)) * 0.5;
        alpf = aEulerAngles->aA->transposeTimesFullColumn(alpF);
    }

    template <typename T>
    inline void EulerAnglesDDot<T>::aEulerAngles(EulerAngles<T> *eulerAngles)
    {
        if (!aEulerAnglesDot) throw SimulationStoppingError("Missing Euler angle rate dependency.");
        aEulerAnglesDot->aEulerAngles = eulerAngles;
    }
}
