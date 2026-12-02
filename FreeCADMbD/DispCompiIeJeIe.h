/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "KinematicCompiIeJe.h"
#include "DispIeJeIe.h"

namespace MbD {
    class DispCompiIeJeIe : public KinematicCompiIeJe
    {
    public:
        DispCompiIeJeIe() {}
        DispCompiIeJeIe(EndFrmsptr frmi, EndFrmsptr frmj, size_t axis) : KinematicCompiIeJe(frmi, frmj, axis) {}
        static std::shared_ptr<DispCompiIeJeIe> With(EndFrmsptr frmi, EndFrmsptr frmj, size_t axis);
        void initialize() override;
        void useUniqueDispIeJeKe() override;
        std::shared_ptr<DispIeJeIe> dispIeJeIe;

    protected:
        std::shared_ptr<KinematicVectorIeJe> kineVector() const override;
        FColDsptr currentVector() const override;
    };
}
