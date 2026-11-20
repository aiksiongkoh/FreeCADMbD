/***************************************************************************
 *   Copyright (c) 2026                                                     *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include "ConstraintSet.h"

namespace MbD {
    class ContactIJ : public ConstraintSet
    {
    public:
        ContactIJ() {}
        ContactIJ(const std::string& str) : ConstraintSet(str) {}
        ContactIJ(EndFrmsptr frmi, EndFrmsptr frmj) : ConstraintSet(frmi, frmj) {}
        static std::shared_ptr<ContactIJ> With();
        static std::shared_ptr<ContactIJ> With(const std::string& str);

        // Separated contacts retain their frames without dynamic parameter rows.
        virtual bool usesContactParameters() const { return true; }
    };
}
