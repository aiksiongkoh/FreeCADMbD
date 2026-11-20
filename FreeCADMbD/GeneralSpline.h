/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "AnyGeneralSpline.h"
#include "FullMatrix.h"
#include <optional>

namespace MbD {
    class GeneralSpline : public AnyGeneralSpline
    {
        //derivs degree index delta 
    public:
        GeneralSpline() = default;
        GeneralSpline(Symsptr arg);
        static std::shared_ptr<GeneralSpline> With();
        static std::shared_ptr<GeneralSpline> With(Symsptr arg);
        
        double getValue() override;
        Symsptr differentiateWRTx() override;
        void arguments(Symsptr args) override;
        void initxdegreexsys(Symsptr arg, size_t order, std::shared_ptr<std::vector<double>> xarr, std::shared_ptr<std::vector<double>> yarr);
        void initxdegreexsys(Symsptr arg, size_t order, std::shared_ptr<std::vector<double>> xarr,
            std::shared_ptr<std::vector<double>> yarr, std::optional<bool> cyclic);
        void computeDerivatives();
        bool isCyclic() const;
        double derivativeAt(size_t derivativeOrder, double arg);
        void calcIndexAndDeltaFor(double xxx);
        void calcCyclicIndexAndDelta();
        void calcNonCyclicIndexAndDelta();
        void calcIndexAndDelta();
        void searchIndexFromto(size_t start, size_t end);
        Symsptr clonesptr() override;
        Symsptr copyWith(Symsptr arg) override;
        double y(double xxx);
        Symsptr expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set);
        Symsptr simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;

        std::ostream& printOn(std::ostream& s) const override;

        FMatDsptr derivs;
        size_t degree = SIZE_MAX, index = SIZE_MAX;
        double delta = std::numeric_limits<double>::min();
    private:
        std::optional<bool> cyclic_;
    };
}

