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
#include "SymbolicEvaluation.h"
#include <optional>

namespace MbD::detail { class SplinePrimitive; }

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
        Symsptr integrateWRTx() override;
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
        // Symbolic differentiation clones the fitted spline. Its value and
        // derivatives must choose the same side of a motion knot.
        friend class MotionSplineEvents;
        struct Boundary {
            double argument;
            size_t knot;
            bool left;
        };
        struct Segment {
            std::optional<Boundary> start, end;
        };
        std::shared_ptr<Segment> segment = std::make_shared<Segment>();
        // Retain physical coefficient exponents and rounding residues.
        // The public double matrix remains available for existing consumers.
        std::vector<detail::CompensatedNumber> scaledDerivs_;
        detail::ScaledNumber scaledDerivativeAt(size_t derivativeOrder, double arg);
        detail::CompensatedNumber compensatedDerivativeAt(size_t derivativeOrder, double arg);
        detail::CompensatedNumber segmentPrimitive(size_t segment, detail::CompensatedNumber displacement) const;
        friend class detail::SplinePrimitive;
        bool highestDerivativeIsConstant() const;
        friend bool detail::splineDerivativeValue(const Symsptr&, detail::ScaledNumber&);
        friend bool detail::splineValue(const Symsptr&, detail::CompensatedNumber&);
        friend bool detail::mayJumpWith(const Symsptr&, const Symsptr&);
        std::optional<bool> cyclic_;
    };
}

