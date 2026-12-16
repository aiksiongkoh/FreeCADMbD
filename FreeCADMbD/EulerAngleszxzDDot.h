/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "EulerArray.h"
#include "EulerAngleszxzDot.h"

namespace MbD {

    template<typename T>
    class EulerAngleszxzDDot : public EulerArray<T>
    {
        //phiThePsiDot phiAddot theAddot psiAddot aAddot 
    public:
        EulerAngleszxzDDot() : EulerArray<T>(3) {}
        static std::shared_ptr<EulerAngleszxzDDot<T>> With();
        void initialize() override;
        
        void calc() override;

        std::shared_ptr<FullVector<T>> clonesptr() override {
            this->template requireCloneType<EulerAngleszxzDDot<T>>();
            auto clone = std::make_shared<EulerAngleszxzDDot<T>>(*this);
            clone->phiAddot = this->copyMatrixCache(phiAddot);
            clone->theAddot = this->copyMatrixCache(theAddot);
            clone->psiAddot = this->copyMatrixCache(psiAddot);
            clone->aAddot = this->copyMatrixCache(aAddot);
            return clone;
        }

        std::shared_ptr<EulerAngleszxzDot<double>> phiThePsiDot;
        FMatDsptr phiAddot, theAddot, psiAddot, aAddot;
    };

    template<typename T>
    inline std::shared_ptr<EulerAngleszxzDDot<T>> EulerAngleszxzDDot<T>::With()
    {
        auto inst = std::make_shared<EulerAngleszxzDDot<T>>();
        inst->initialize();
        return inst;
    }

    template<typename T>
    inline void EulerAngleszxzDDot<T>::initialize()
    {
        EulerArray<T>::initialize();
        phiAddot = FullMatrix<double>::With(3, 3);
        phiAddot->zeroSelf();
        theAddot = FullMatrix<double>::With(3, 3);
        theAddot->zeroSelf();
        psiAddot = FullMatrix<double>::With(3, 3);
        psiAddot->zeroSelf();
    }

    template<typename T>
    inline void EulerAngleszxzDDot<T>::calc()
    {
        this->requireComponents(3);
        if (!phiThePsiDot || phiThePsiDot->size() != 3 || !phiThePsiDot->phiThePsi || phiThePsiDot->phiThePsi->size() != 3)
            throw SimulationStoppingError("ZXZ accelerations require three-component dependencies.");
        this->requireCache(phiAddot);
        this->requireCache(theAddot);
        this->requireCache(psiAddot);
        this->requireCache(phiThePsiDot->phiAdot);
        this->requireCache(phiThePsiDot->theAdot);
        this->requireCache(phiThePsiDot->psiAdot);
        this->requireCache(phiThePsiDot->phiThePsi->phiA);
        this->requireCache(phiThePsiDot->phiThePsi->theA);
        this->requireCache(phiThePsiDot->phiThePsi->psiA);
        //| zero phiThePsi phi sphi cphi phidot phiddot cphiddot sphiddot the sthe cthe thedot theddot ctheddot stheddot 
        // psi spsi cpsi psidot psiddot cpsiddot spsiddot phiA theA psiA phiAdot theAdot psiAdot |
        double zero = 0.0;
        auto phiThePsi = phiThePsiDot->phiThePsi;
        auto phi = phiThePsi->at(0);
        auto sphi = std::sin(phi);
        auto cphi = std::cos(phi);
        auto phidot = phiThePsiDot->at(0);
        auto phiddot = this->at(0);
        auto cphiddot = zero - (sphi * phiddot) - (cphi * phidot * phidot);
        auto sphiddot = cphi * phiddot - (sphi * phidot * phidot);
        auto the = phiThePsi->at(1);
        auto sthe = std::sin(the);
        auto cthe = std::cos(the);
        auto thedot = phiThePsiDot->at(1);
        auto theddot = this->at(1);
        auto ctheddot = zero - (sthe * theddot) - (cthe * thedot * thedot);
        auto stheddot = cthe * theddot - (sthe * thedot * thedot);
        auto psi = phiThePsi->at(2);
        auto spsi = std::sin(psi);
        auto cpsi = std::cos(psi);
        auto psidot = phiThePsiDot->at(2);
        auto psiddot = this->at(2);
        auto cpsiddot = zero - (spsi * psiddot) - (cpsi * psidot * psidot);
        auto spsiddot = cpsi * psiddot - (spsi * psidot * psidot);
        phiAddot->at(0)->atiput(0, cphiddot);
        phiAddot->at(0)->atiput(1, zero - sphiddot);
        phiAddot->at(1)->atiput(0, sphiddot);
        phiAddot->at(1)->atiput(1, cphiddot);
        theAddot->at(1)->atiput(1, ctheddot);
        theAddot->at(1)->atiput(2, zero - stheddot);
        theAddot->at(2)->atiput(1, stheddot);
        theAddot->at(2)->atiput(2, ctheddot);
        psiAddot->at(0)->atiput(0, cpsiddot);
        psiAddot->at(0)->atiput(1, zero - spsiddot);
        psiAddot->at(1)->atiput(0, spsiddot);
        psiAddot->at(1)->atiput(1, cpsiddot);
        auto phiA = phiThePsi->phiA;
        auto theA = phiThePsi->theA;
        auto psiA = phiThePsi->psiA;
        auto phiAdot = phiThePsiDot->phiAdot;
        auto theAdot = phiThePsiDot->theAdot;
        auto psiAdot = phiThePsiDot->psiAdot;
        aAddot = phiAddot->timesFullMatrix(theA->timesFullMatrix(psiA))
            ->plusFullMatrix(phiAdot->timesFullMatrix(theAdot->timesFullMatrix(psiA)))
            ->plusFullMatrix(phiAdot->timesFullMatrix(theA->timesFullMatrix(psiAdot)))
            ->plusFullMatrix(phiAdot->timesFullMatrix(theAdot->timesFullMatrix(psiA)))
            ->plusFullMatrix(phiA->timesFullMatrix(theAddot->timesFullMatrix(psiA)))
            ->plusFullMatrix(phiA->timesFullMatrix(theAdot->timesFullMatrix(psiAdot)))
            ->plusFullMatrix(phiAdot->timesFullMatrix(theA->timesFullMatrix(psiAdot)))
            ->plusFullMatrix(phiA->timesFullMatrix(theAdot->timesFullMatrix(psiAdot)))
            ->plusFullMatrix(phiA->timesFullMatrix(theA->timesFullMatrix(psiAddot)));
    }
}

