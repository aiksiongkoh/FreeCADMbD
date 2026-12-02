/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "DispIeJeqIe.h"

namespace MbD {
    class DispIetJeqIet : public DispIeJeqIe
    {
    public:
        DispIetJeqIet() {}
        DispIetJeqIet(EndFrmsptr frmi, EndFrmsptr frmj) : DispIeJeqIe(frmi, frmj) {}
        static std::shared_ptr<DispIetJeqIet> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void simUpdateAll() override;
    };
}
