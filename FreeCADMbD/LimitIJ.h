/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ConstraintSet.h"

namespace MbD {
    class Units;

    class LimitIJ : public ConstraintSet
    {
        //
    public:
        LimitIJ() = default;
        void nondimensionalize(const std::shared_ptr<Units>& units);
        bool satisfied() const;
        void verifyTravel(const Units& units, double seconds) const;
        void deactivate();
        void activate();

        double limit = std::numeric_limits<double>::max();
        double tol = std::numeric_limits<double>::max();
        std::string type;
        bool active = false;

    protected:
        virtual double characteristicScale(const std::shared_ptr<Units>& units) const;
        bool participatesInEquations() const override { return active; }

    private:
        bool nondimensionalized = false;
    };
}
