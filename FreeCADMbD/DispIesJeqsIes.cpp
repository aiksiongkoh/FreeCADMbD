/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIesJeqsIes.h"
#include "DispIeqsJeqsO.h"
#include "DispIesJeqsO.h"
#include "EndFrameqs.h"
#include "EndFrames.h"
#include "SimulationStoppingError.h"
#include <cmath>
#include <typeinfo>

using namespace MbD;
using Coordinate = DisplacementCoordinate;

std::shared_ptr<DispIesJeqsIes> DispIesJeqsIes::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = DispIeJeIe::With(i,j);
    if (typeid(*result) != typeid(DispIesJeqsIes))
        throw SimulationStoppingError("DispIesJeqsIes received incompatible end frames.");
    return std::static_pointer_cast<DispIesJeqsIes>(result);
}

void DispIesJeqsIes::initialize()
{
    const auto supported = [](const EndFrmsptr& frame) {
        return frame && frame->has_s() && (frame->has_qX()
            ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
            : bool(std::dynamic_pointer_cast<EndFrames>(frame)));
    };
    if (!supported(eFrmI) || !supported(eFrmJ) || eFrmI->has_qX() != false || !eFrmJ->has_qX())
        throw SimulationStoppingError("DispIesJeqsIes requires compatible parameterized endpoint supports.");
    if (eFrmI->root() != eFrmJ->root())
        throw SimulationStoppingError("Parameterized displacement frames must belong to the same system.");
    // Reject shared supports before creating any owned dependencies.
    derivatives_.frames(eFrmI,eFrmJ);
    initializeWorldDisplacement();
}

void DispIesJeqsIes::initializeGlobally() { simUpdateAll(); }
void DispIesJeqsIes::useEquationNumbers() { simUpdateAll(); }

FColDsptr DispIesJeqsIes::referenceAxis(size_t axis) const
{
    auto value = eFrmI->aAjOe(axis);
    const double length = value->length();
    if (!std::isfinite(length) || length <= 0.0)
        throw SimulationStoppingError("Singular reference frame in parameterized I-frame displacement.");
    return value->times(1.0/length);
}

void DispIesJeqsIes::calcVector()
{
    rIeJeO = dispIeJeO->getVector();
    if (!rIeJeO)
        throw SimulationStoppingError("Update the shared world displacement before its I-frame projection.");
    aAOIe = FullMatrix<double>::With(3,3);
    for (size_t axis = 0; axis < 3; ++axis)
        aAOIe->atijputFullColumn(0,axis,referenceAxis(axis));
    rIeJeIe = aAOIe->transposeTimesFullColumn(rIeJeO);
}

ContactDetail::Vector DispIesJeqsIes::differential(const std::vector<size_t>& columns) const
{
    const auto world = [&]() -> ContactDetail::Vector {
        if (auto moving = std::dynamic_pointer_cast<DispIeqsJeqsO>(dispIeJeO)) return moving->differential(columns);
        if (auto stationary = std::dynamic_pointer_cast<DispIesJeqsO>(dispIeJeO)) return stationary->differential(columns);
        throw SimulationStoppingError("Expected a parameterized world displacement.");
    }();
    const auto reference = eFrmI->differential(columns);
    return {ContactDetail::dot(reference.tangent,world), ContactDetail::dot(reference.transverse,world),
            ContactDetail::dot(reference.normal,world)};
}

void DispIesJeqsIes::simUpdateAll()
{
    // System has already updated endpoint frames and the registered world object.
    calcVector();
    derivatives_.useEquationNumbers();
    if (derivatives_.numbered()) derivatives_.update(differential(coordinateIndices()));
}

void DispIesJeqsIes::calcpVectorpXJ() { simUpdateAll(); }
void DispIesJeqsIes::calcpVectorpEJ() { simUpdateAll(); }
void DispIesJeqsIes::calcppVectorpEJpEJ() { simUpdateAll(); }
FMatDsptr DispIesJeqsIes::getpVectorpXI() { return firstDerivative(Coordinate::XI); }
FMatDsptr DispIesJeqsIes::getppVectorpXIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIesJeqsIes::getpVectorpEI() { return firstDerivative(Coordinate::EI); }
FMatDsptr DispIesJeqsIes::getppVectorpEIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIesJeqsIes::getpVectorpXJ() { return firstDerivative(Coordinate::XJ); }
FMatDsptr DispIesJeqsIes::getppVectorpXJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIesJeqsIes::getpVectorpEJ() { return firstDerivative(Coordinate::EJ); }
FMatDsptr DispIesJeqsIes::getppVectorpEJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIesJeqsIes::getpVectorpSI() const { return firstDerivative(Coordinate::SI); }
FMatDsptr DispIesJeqsIes::getpVectorpSJ() const { return firstDerivative(Coordinate::SJ); }
FMatFColDsptr DispIesJeqsIes::getppVectorpXIpXI() { return secondDerivative(Coordinate::XI,Coordinate::XI); }
FMatFColDsptr DispIesJeqsIes::getppVectorpXIpEI() { return secondDerivative(Coordinate::XI,Coordinate::EI); }
FMatFColDsptr DispIesJeqsIes::getppVectorpEIpEI() { return secondDerivative(Coordinate::EI,Coordinate::EI); }
FMatFColDsptr DispIesJeqsIes::getppVectorpXIpXJ() { return secondDerivative(Coordinate::XI,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsIes::getppVectorpXIpEJ() { return secondDerivative(Coordinate::XI,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsIes::getppVectorpEIpXJ() { return secondDerivative(Coordinate::EI,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsIes::getppVectorpEIpEJ() { return secondDerivative(Coordinate::EI,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsIes::getppVectorpXJpXJ() { return secondDerivative(Coordinate::XJ,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsIes::getppVectorpXJpEJ() { return secondDerivative(Coordinate::XJ,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsIes::getppVectorpEJpEJ() { return secondDerivative(Coordinate::EJ,Coordinate::EJ); }
FMatDsptr DispIesJeqsIes::getppCompipEIpEI(size_t axis) { return secondComponent(axis,Coordinate::EI,Coordinate::EI); }
FMatDsptr DispIesJeqsIes::getppCompipEJpEJ(size_t axis) { return secondComponent(axis,Coordinate::EJ,Coordinate::EJ); }
FColDsptr DispIesJeqsIes::getpVectorpt() { return FullColumn<double>::With(3,0.0); }
FColDsptr DispIesJeqsIes::getppVectorptpt() { return FullColumn<double>::With(3,0.0); }
