/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "DispIeJeIe.h"

namespace MbD {
    class DispIeJeqIe : public DispIeJeIe
    {
    public:
        DispIeJeqIe() {}
        DispIeJeqIe(EndFrmsptr frmi, EndFrmsptr frmj) : DispIeJeIe(frmi, frmj) {}
        static std::shared_ptr<DispIeJeqIe> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void simUpdateAll() override;
        void calcpVectorpXJ() override;
        void calcpVectorpEJ() override;
        void calcppVectorpEJpEJ() override;
    };
}
