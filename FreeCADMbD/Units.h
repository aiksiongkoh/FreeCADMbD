/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "Numeric.h"

namespace MbD {
    class Units : public Numeric
    {
    public:
        Units() {}
        Units(double unitTime, double unitMass, double unitLength, double unitAngle);
        static std::shared_ptr<Units> With();
        void initialize();

        // Commit derived scales together. Validate again after any public field edits.
        void calc();
        void validate() const;

        double time = 1.0, mass = 1.0, aJ = 1.0, length = 1.0, angle = 1.0;
        double velocity = 1.0, omega = 1.0, acceleration = 1.0, alpha = 1.0;
        double force = 1.0, torque = 1.0;
        double impulse = 1.0, angularImpulse = 1.0; // N·s and N·m·s


    };
}
