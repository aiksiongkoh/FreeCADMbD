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
    class Constraint;
    class EndFrame;
    class Units;

    class JointIJ : public ConstraintSet
    {
    public:
        JointIJ() {}
        JointIJ(const std::string& str) : ConstraintSet(str) {}
        JointIJ(EndFrmsptr frmi, EndFrmsptr frmj) : ConstraintSet(frmi, frmj) {}
        static std::shared_ptr<JointIJ> With();
        static std::shared_ptr<JointIJ> With(const std::string& str);

        virtual bool fixesRelativePose() const { return false; }

        // Frames own marker offsets. Only joints with additional dimensional
        // parameters need to convert them before constraint creation.
        virtual void nondimensionalize(const std::shared_ptr<Units>&) {}

        // Separated contacts retain their frames without dynamic parameter rows.
        virtual bool usesContactParameters() const { return true; }

    protected:
        double scaledLength(double value, const std::shared_ptr<Units>& units) const;
    };
}

