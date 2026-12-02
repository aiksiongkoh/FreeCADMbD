/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "DispIeqJeIeq.h"

namespace MbD {
    class DispIeqJeqIeq : public DispIeqJeIeq
    {
    public:
        DispIeqJeqIeq() {}
        DispIeqJeqIeq(EndFrmsptr frmi, EndFrmsptr frmj) : DispIeqJeIeq(frmi, frmj) {}
        static std::shared_ptr<DispIeqJeqIeq> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void simUpdateAll() override;
        void calcpVectorpXJ() override;
        void calcpVectorpEJ() override;
        void calcppVectorpEIpXJ() override;
        void calcppVectorpEIpEJ() override;
        void calcppVectorpEJpEJ() override;
    };
}
