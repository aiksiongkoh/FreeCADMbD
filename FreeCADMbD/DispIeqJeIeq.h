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
    class DispIeqJeIeq : public DispIeJeIe
    {
    public:
        DispIeqJeIeq() {}
        DispIeqJeIeq(EndFrmsptr frmi, EndFrmsptr frmj) : DispIeJeIe(frmi, frmj) {}
        static std::shared_ptr<DispIeqJeIeq> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void simUpdateAll() override;
        void calcpVectorpXI() override;
        void calcpVectorpEI() override;
        void calcppVectorpXIpEI() override;
        void calcppVectorpEIpEI() override;
    };
}
