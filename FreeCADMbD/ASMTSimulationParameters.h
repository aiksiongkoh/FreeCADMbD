/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ASMTItem.h"
#include <numbers>

namespace MbD {
    class ASMTSimulationParameters : public ASMTItem
    {
        //
    public:
        static std::shared_ptr<ASMTSimulationParameters> With();
        void initialize() override;

        void parseASMT(std::vector<std::string>& lines) override;
        void settstart(double tstart);
        void settend(double tend);
        void sethmin(double hmin);
        void sethmax(double hmax);
        void sethout(double hout);
        void seterrorTol(double errorTol);
        void setAllTolForNDigit(int nDigit);
        void setmaxIter(size_t maxIter);
        void storeOnLevel(std::ofstream& os, size_t level) override;
        std::string reportComparisonWith(std::shared_ptr<ASMTItem> other) override;

        double tstart = 0.0, tend = 1.0, hmin = 1.0e-9, hmax = 1.0e9, hout = 0.1, errorTol = 1.0e-6;
        double errorTolPosKine = 1.0e-6, errorTolAccKine = 1.0e-6, corAbsTol = 1.0e-6, corRelTol = 1.0e-6;
        double intAbsTol = 1.0e-6, intRelTol = 1.0e-6, translationLimit = 1.0e9;
        double rotationLimit = std::numbers::pi / 6.0;
        size_t iterMaxPosKine = 25, iterMaxAccKine = 25, iterMaxDyn = 4, orderMax = 5;
        // Runtime option for dynamic integration. Not serialized in ASMT files.
        bool highAccuracy = false;
        // Runtime warnings for removed equations at solved states.
        bool diagnoseRemovedDerivatives = false;
    };
}

