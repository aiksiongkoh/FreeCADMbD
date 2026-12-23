/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include "PrescribedMotion.h"

namespace MbD {

    class FullMotion : public PrescribedMotion
    {
    public:
        FullMotion() {}
        FullMotion(const std::string& str);
        static std::shared_ptr<FullMotion> With();
        static std::shared_ptr<FullMotion> With(const std::string& str);

        void initializeGlobally() override;
        std::optional<double> characteristicAngularFrequency(const SymTime& clock) const override;

    };
}

