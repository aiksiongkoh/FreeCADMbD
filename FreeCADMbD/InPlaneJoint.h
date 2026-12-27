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
    class InPlaneJoint : public JointIJ
    {
    public:
        InPlaneJoint() {}
        InPlaneJoint(const std::string& str) : JointIJ(str) {}
        
        void nondimensionalize(const std::shared_ptr<Units>& units) override;
        virtual void initializeGlobally();

        void createInPlaneConstraint();

        double offset = 0.0;

    private:
        bool nondimensionalized = false;
    };
}

