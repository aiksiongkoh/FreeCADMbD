/***************************************************************************
 *   Copyright (c) 2026                                                     *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "ContactIJ.h"

using namespace MbD;

std::shared_ptr<ContactIJ> ContactIJ::With()
{
    auto inst = std::make_shared<ContactIJ>();
    inst->initialize();
    return inst;
}

std::shared_ptr<ContactIJ> ContactIJ::With(const std::string& str)
{
    auto inst = std::make_shared<ContactIJ>(str);
    inst->initialize();
    return inst;
}
