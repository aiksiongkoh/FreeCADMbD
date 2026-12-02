/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIeqsJesIeqs.h"
#include "DispIeqsJeqsO.h"
#include "EndFrameqs.h"
#include "EndFrames.h"
#include "SimulationStoppingError.h"
#include <cmath>
#include <typeinfo>

using namespace MbD;
using Coordinate = DisplacementCoordinate;

std::shared_ptr<DispIeqsJesIeqs> DispIeqsJesIeqs::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = DispIeJeIe::With(i,j);
    if (typeid(*result) != typeid(DispIeqsJesIeqs))
        throw SimulationStoppingError("DispIeqsJesIeqs received incompatible end frames.");
    return std::static_pointer_cast<DispIeqsJesIeqs>(result);
}

void DispIeqsJesIeqs::initialize()
{
    const auto supported = [](const EndFrmsptr& frame) {
        return frame && frame->has_s() && (frame->has_qX()
            ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
            : bool(std::dynamic_pointer_cast<EndFrames>(frame)));
    };
    if (!supported(eFrmI) || !supported(eFrmJ) || !eFrmI->has_qX() || eFrmJ->has_qX())
        throw SimulationStoppingError("DispIeqsJesIeqs requires compatible parameterized endpoint supports.");
    if (eFrmI->root() != eFrmJ->root())
        throw SimulationStoppingError("Parameterized displacement frames must belong to the same system.");
    // Reject shared supports before creating any owned dependencies.
    derivatives_.frames(eFrmI,eFrmJ);
    initializeWorldDisplacement();
}

void DispIeqsJesIeqs::initializeGlobally() { simUpdateAll(); }
void DispIeqsJesIeqs::useEquationNumbers() { simUpdateAll(); }

FColDsptr DispIeqsJesIeqs::referenceAxis(size_t axis) const
{
    auto value = eFrmI->aAjOe(axis);
    const double length = value->length();
    if (!std::isfinite(length) || length <= 0.0)
        throw SimulationStoppingError("Singular reference frame in parameterized I-frame displacement.");
    return value->times(1.0/length);
}

void DispIeqsJesIeqs::calcVector()
{
    rIeJeO = dispIeJeO->getVector();
    if (!rIeJeO)
        throw SimulationStoppingError("Update the shared world displacement before its I-frame projection.");
    aAOIe = FullMatrix<double>::With(3,3);
    for (size_t axis = 0; axis < 3; ++axis)
        aAOIe->atijputFullColumn(0,axis,referenceAxis(axis));
    rIeJeIe = aAOIe->transposeTimesFullColumn(rIeJeO);
}

ContactDetail::Vector DispIeqsJesIeqs::differential(const std::vector<size_t>& columns) const
{
    const auto world = [&]() -> ContactDetail::Vector {
        if (auto moving = std::dynamic_pointer_cast<DispIeqsJeqsO>(dispIeJeO)) return moving->differential(columns);
        throw SimulationStoppingError("Expected a parameterized world displacement.");
    }();
    const auto reference = eFrmI->differential(columns);
    return {ContactDetail::dot(reference.tangent,world), ContactDetail::dot(reference.transverse,world),
            ContactDetail::dot(reference.normal,world)};
}

void DispIeqsJesIeqs::simUpdateAll()
{
    // System has already updated endpoint frames and the registered world object.
    calcVector();
    derivatives_.useEquationNumbers();
    if (derivatives_.numbered()) derivatives_.update(differential(coordinateIndices()));
}

void DispIeqsJesIeqs::calcpVectorpXI() { simUpdateAll(); }
void DispIeqsJesIeqs::calcpVectorpEI() { simUpdateAll(); }
void DispIeqsJesIeqs::calcppVectorpXIpEI() { simUpdateAll(); }
void DispIeqsJesIeqs::calcppVectorpEIpEI() { simUpdateAll(); }
FMatDsptr DispIeqsJesIeqs::getpVectorpXI() { return firstDerivative(Coordinate::XI); }
FMatDsptr DispIeqsJesIeqs::getppVectorpXIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJesIeqs::getpVectorpEI() { return firstDerivative(Coordinate::EI); }
FMatDsptr DispIeqsJesIeqs::getppVectorpEIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIeqsJesIeqs::getpVectorpXJ() { return firstDerivative(Coordinate::XJ); }
FMatDsptr DispIeqsJesIeqs::getppVectorpXJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJesIeqs::getpVectorpEJ() { return firstDerivative(Coordinate::EJ); }
FMatDsptr DispIeqsJesIeqs::getppVectorpEJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIeqsJesIeqs::getpVectorpSI() const { return firstDerivative(Coordinate::SI); }
FMatDsptr DispIeqsJesIeqs::getpVectorpSJ() const { return firstDerivative(Coordinate::SJ); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpXIpXI() { return secondDerivative(Coordinate::XI,Coordinate::XI); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpXIpEI() { return secondDerivative(Coordinate::XI,Coordinate::EI); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpEIpEI() { return secondDerivative(Coordinate::EI,Coordinate::EI); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpXIpXJ() { return secondDerivative(Coordinate::XI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpXIpEJ() { return secondDerivative(Coordinate::XI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpEIpXJ() { return secondDerivative(Coordinate::EI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpEIpEJ() { return secondDerivative(Coordinate::EI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpXJpXJ() { return secondDerivative(Coordinate::XJ,Coordinate::XJ); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpXJpEJ() { return secondDerivative(Coordinate::XJ,Coordinate::EJ); }
FMatFColDsptr DispIeqsJesIeqs::getppVectorpEJpEJ() { return secondDerivative(Coordinate::EJ,Coordinate::EJ); }
FMatDsptr DispIeqsJesIeqs::getppCompipEIpEI(size_t axis) { return secondComponent(axis,Coordinate::EI,Coordinate::EI); }
FMatDsptr DispIeqsJesIeqs::getppCompipEJpEJ(size_t axis) { return secondComponent(axis,Coordinate::EJ,Coordinate::EJ); }
FColDsptr DispIeqsJesIeqs::getpVectorpt() { return FullColumn<double>::With(3,0.0); }
FColDsptr DispIeqsJesIeqs::getppVectorptpt() { return FullColumn<double>::With(3,0.0); }
