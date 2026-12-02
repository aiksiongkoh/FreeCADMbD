/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "DirectionCosineConstraintIeJe.h"

namespace MbD {

    class AllowZRotationConstraintIeJe : public DirectionCosineConstraintIeJe
    {
    public:
        AllowZRotationConstraintIeJe(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj);
        static std::shared_ptr<AllowZRotationConstraintIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj);

        void initialize() override;
        void postInput() override;
        std::string constraintSpec() override;

    };
}
