/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "JointIJ.h"

namespace MbD {
    class Units;

    class CompoundJoint : public JointIJ
    {
        //distanceIJ
    public:
        CompoundJoint() {}
        CompoundJoint(const std::string& str) : JointIJ(str) {}
        static std::shared_ptr<CompoundJoint> With();
        static std::shared_ptr<CompoundJoint> With(const std::string& str);
        void nondimensionalize(const std::shared_ptr<Units>& units) override;

        double distanceIJ = 0.0;

    private:
        bool nondimensionalized = false;
    };
}


