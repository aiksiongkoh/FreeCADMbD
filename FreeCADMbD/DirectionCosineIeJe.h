/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#pragma once

#include <memory>

#include "KinematicScalarIeJe.h"
#include "ContactDifferential.h"

namespace MbD {
    template<typename T>
    class FullColumn;

    class DirectionCosineIeJe : public KinematicScalarIeJe
    {
        //aAijIeJe axisI axisJ aAjOIe aAjOJe 
    public:
        DirectionCosineIeJe() {}
        DirectionCosineIeJe(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj) : KinematicScalarIeJe(frmi, frmj), axisI(axisi), axisJ(axisj) {}
        static std::shared_ptr<DirectionCosineIeJe> With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axisi, size_t axisj);

        void simUpdateAll() override;
        double value() override;
        // Parameterized subclasses supply derivatives in caller-selected equation columns.
        virtual ContactDetail::Scalar differential(const std::vector<size_t>& columns) const;

        size_t axisI = SIZE_MAX, axisJ = SIZE_MAX;   //0, 1, 2 = x, y, z
        double aAijIeJe{};
        FColDsptr aAjOIe, aAjOJe;
    };
}

