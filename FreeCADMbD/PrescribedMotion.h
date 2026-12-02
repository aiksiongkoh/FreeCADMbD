/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once
#include <memory>

#include "ConstraintSet.h"
#include "EulerAngles.h"

namespace MbD {
    class Symbolic;
    using Symsptr = std::shared_ptr<Symbolic>;
    class EndFrame;

    class PrescribedMotion : public ConstraintSet
    {
    public:
        PrescribedMotion() {}
        PrescribedMotion(const std::string& str) : ConstraintSet(str) {}
        static std::shared_ptr<PrescribedMotion> With(const std::string& str);
        void initialize() override;

        void connectsItoJ(EndFrmsptr frmi, EndFrmsptr frmj) override;
        virtual void initMotions();

        std::shared_ptr<FullColumn<Symsptr>> dispIJIBlks;
        std::shared_ptr<EulerAngles<Symsptr>> eulerAngleIJJBlks;
    };
}

