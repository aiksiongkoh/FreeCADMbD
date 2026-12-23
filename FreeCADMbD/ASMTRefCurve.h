/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "ASMTRefItem.h"
#include "ContactGeometry.h"

namespace MbD {
    class ASMTRefCurve : public ASMTRefItem
    {
        //
    public:
        static std::shared_ptr<ASMTRefCurve> With();
        
        void parseASMT(std::vector<std::string>& lines) override;
        void storeOnLevel(std::ofstream& os, size_t level) override;
        void createMbD() override;
        std::string fullName(const std::string& partialName) override;
        std::string reportComparisonWith(std::shared_ptr<ASMTItem> other) override;
        std::shared_ptr<const ContactGeometry> contactGeometry(double lengthScale) const;
        bool hasLengthParameter() const;

        enum class Profile { Circle, Ellipse, Line, Spline, TwoPointLine };
        Profile profile = Profile::Circle;
        double xRadius = 1, yRadius = 1;
        ContactVector direction{1,0,0};
        LineContactGeometry::Points linePoints{{0.0,0.0,0.0}, {1.0,0.0,0.0}};
        size_t splineDegree = 5;
        std::vector<double> splineParameters;
        std::vector<ContactVector> splinePoints;
    };
}

