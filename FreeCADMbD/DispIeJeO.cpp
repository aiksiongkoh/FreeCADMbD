/***************************************************************************
 *   Copyright (c) 2025 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "DispIeJeO.h"
#include "EndFrame.h"
#include "EndFramet.h"
#include "EndFrameqt.h"
#include "DispIeqJeqO.h"
#include "DispIeJeqO.h"
#include "DispIetJeqO.h"
#include "DispIeqtJeqO.h"
#include "DispIeqsJeqsO.h"
#include "DispIesJeqsO.h"

using namespace MbD;

namespace {
    FMatFColDsptr zeroHessian(EndFrmsptr a, size_t rows, EndFrmsptr b, size_t columns)
    {
        if (!a->has_qX() || !b->has_qX()) return nullptr;
        auto result = FullMatrix<FColDsptr>::With(rows, columns);
        for (size_t i = 0; i < rows; ++i)
            for (size_t j = 0; j < columns; ++j)
                result->atijput(i, j, FullColumn<double>::With(3, 0.0));
        return result;
    }
}

std::shared_ptr<DispIeJeO> DispIeJeO::With(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi || !frmj)
        throw SimulationStoppingError("Displacement requires two end frames.");
    if ((frmi && frmi->has_s()) || (frmj && frmj->has_s())) {
        if (frmi && frmj && !frmi->has_qX() && frmj->has_qX())
            return DispIesJeqsO::With(frmi,frmj);
        return DispIeqsJeqsO::With(frmi,frmj);
    }
    std::shared_ptr<DispIeJeO> inst;
    if (std::dynamic_pointer_cast<EndFrameqt>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            inst = std::make_shared<DispIeqtJeqO>(frmi, frmj);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
    }
    else if (std::dynamic_pointer_cast<EndFrameq>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            inst = std::make_shared<DispIeqJeqO>(frmi, frmj);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            inst = std::make_shared<DispIeqJeO>(frmi, frmj);
        }
    }
    else if (std::dynamic_pointer_cast<EndFramet>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            inst = std::make_shared<DispIetJeqO>(frmi, frmj);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
    }
    else if (std::dynamic_pointer_cast<EndFrame>(frmi)) {
        if (std::dynamic_pointer_cast<EndFrameqt>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrameq>(frmj)) {
            inst = std::make_shared<DispIeJeqO>(frmi, frmj);
        }
        else if (std::dynamic_pointer_cast<EndFramet>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
        else if (std::dynamic_pointer_cast<EndFrame>(frmj)) {
            throw SimulationStoppingError("To be implemented.");
        }
    }
    assert(inst);
    inst->initialize();
    return inst;
}

void DispIeJeO::simUpdateAll()
{
    calcVector();
}

void DispIeJeO::calcVector()
{
    //rIeJeO = rOJeO - rOIeO
    rIeJeO = eFrmJ->rOeO->minusFullColumn(eFrmI->rOeO);
}

FColDsptr DispIeJeO::getVector()
{
    return rIeJeO;
}

FMatDsptr DispIeJeO::getpVectorpXI()
{
    return FMatDsptr();
}

FMatDsptr DispIeJeO::getpVectorpEI()
{
    return FMatDsptr();
}

FMatDsptr DispIeJeO::getpVectorpXJ()
{
    return FMatDsptr();
}

FMatDsptr DispIeJeO::getpVectorpEJ()
{
    return FMatDsptr();
}

// Translation is affine and the I/J contributions are independent.
FMatFColDsptr DispIeJeO::getppVectorpXIpXI()
{
    return zeroHessian(eFrmI, 3, eFrmI, 3);
}

FMatFColDsptr DispIeJeO::getppVectorpXIpEI()
{
    return zeroHessian(eFrmI, 3, eFrmI, 4);
}

FMatFColDsptr DispIeJeO::getppVectorpEIpEI()
{
    // Body-dependent subclasses supply their nonzero rotational Hessians.
    return nullptr;
}

FMatFColDsptr DispIeJeO::getppVectorpXIpXJ()
{
    return zeroHessian(eFrmI, 3, eFrmJ, 3);
}

FMatFColDsptr DispIeJeO::getppVectorpXIpEJ()
{
    return zeroHessian(eFrmI, 3, eFrmJ, 4);
}

FMatFColDsptr DispIeJeO::getppVectorpEIpXJ()
{
    return zeroHessian(eFrmI, 4, eFrmJ, 3);
}

FMatFColDsptr DispIeJeO::getppVectorpEIpEJ()
{
    return zeroHessian(eFrmI, 4, eFrmJ, 4);
}

FMatFColDsptr DispIeJeO::getppVectorpXJpXJ()
{
    return zeroHessian(eFrmJ, 3, eFrmJ, 3);
}

FMatFColDsptr DispIeJeO::getppVectorpXJpEJ()
{
    return zeroHessian(eFrmJ, 3, eFrmJ, 4);
}

FMatFColDsptr DispIeJeO::getppVectorpEJpEJ()
{
    return nullptr;
}

FMatDsptr DispIeJeO::getpVectorpEK()
{
    return nullptr;
}

FMatFColDsptr DispIeJeO::getppVectorpXIpEK()
{
    return nullptr;
}

FMatFColDsptr DispIeJeO::getppVectorpEIpEK()
{
    return nullptr;
}

FMatFColDsptr DispIeJeO::getppVectorpXJpEK()
{
    return nullptr;
}

FMatFColDsptr DispIeJeO::getppVectorpEJpEK()
{
    return nullptr;
}

FMatFColDsptr DispIeJeO::getppVectorpEKpEK()
{
    return nullptr;
}

FMatDsptr DispIeJeO::getppVectorpEKpt()
{
    return nullptr;
}

FMatDsptr DispIeJeO::getppCompipEIpEI(size_t axis)
{
    return FMatDsptr();
}

FMatDsptr DispIeJeO::getppCompipEJpEJ(size_t axis)
{
    return FMatDsptr();
}

FColDsptr DispIeJeO::getpVectorpt()
{
    return FullColumn<double>::With(3, 0.0);
}

FMatDsptr DispIeJeO::getppVectorpXIpt()
{
    return eFrmI->has_qX() ? FullMatrix<double>::With(3, 3) : nullptr;
}

FMatDsptr DispIeJeO::getppVectorpEIpt()
{
    return eFrmI->has_qX() ? FullMatrix<double>::With(3, 4) : nullptr;
}

FMatDsptr DispIeJeO::getppVectorpXJpt()
{
    return eFrmJ->has_qX() ? FullMatrix<double>::With(3, 3) : nullptr;
}

FMatDsptr DispIeJeO::getppVectorpEJpt()
{
    return eFrmJ->has_qX() ? FullMatrix<double>::With(3, 4) : nullptr;
}

FColDsptr DispIeJeO::getppVectorptpt()
{
    return FullColumn<double>::With(3, 0.0);
}

bool DispIeJeO::hasSameEndFrms(const std::shared_ptr<KinematicVectorIeJe> other) const
{
    auto disp = std::dynamic_pointer_cast<DispIeJeO>(other);
    if (disp) {
        return eFrmI == disp->eFrmI && eFrmJ == disp->eFrmJ;
    }
    return false;
}
