/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "DispIeqJeqIeq.h"

namespace MbD {
    class DispIeqtJeqIeqt : public DispIeqJeqIeq
    {
    public:
        DispIeqtJeqIeqt() {}
        DispIeqtJeqIeqt(EndFrmsptr frmi, EndFrmsptr frmj) : DispIeqJeqIeq(frmi, frmj) {}
        static std::shared_ptr<DispIeqtJeqIeqt> With(EndFrmsptr frmi, EndFrmsptr frmj);
        void simUpdateAll() override;
    };
}
