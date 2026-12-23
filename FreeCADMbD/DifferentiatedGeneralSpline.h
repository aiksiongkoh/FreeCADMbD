/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "AnyGeneralSpline.h"

namespace MbD {
    class DifferentiatedGeneralSpline : public AnyGeneralSpline
    {
        //derivativeOrder
    public:
        DifferentiatedGeneralSpline() = default;
        DifferentiatedGeneralSpline(Symsptr arg);
        DifferentiatedGeneralSpline(Symsptr arg, Symsptr spline, size_t derivOrder);
        static std::shared_ptr<DifferentiatedGeneralSpline> With();
        static std::shared_ptr<DifferentiatedGeneralSpline> With(Symsptr arg);
        static std::shared_ptr<DifferentiatedGeneralSpline> With(Symsptr arg, Symsptr spline, size_t derivOrder);
        
        double getValue() override;
        Symsptr differentiateWRTx() override;
        Symsptr integrateWRTx() override;
        Symsptr clonesptr() override;
        Symsptr copyWith(Symsptr arg) override;

        std::ostream& printOn(std::ostream& s) const override;

        Symsptr expandUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set);
        Symsptr simplifyUntil(Symsptr sptr, std::shared_ptr<std::unordered_set<Symsptr>> set) override;

        Symsptr generalSpline;
        size_t derivativeOrder;
    };
}
