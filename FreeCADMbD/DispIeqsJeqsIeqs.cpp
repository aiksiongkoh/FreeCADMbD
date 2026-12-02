/***************************************************************************
 *   Copyright (c) 2026 ASKOH.COM LLC.                                     *
 *                                                                         *
 *   This file is part of FreeCADMbD.                                      *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include "DispIeqsJeqsIeqs.h"
#include "DispIeqsJeqsO.h"
#include "DispIesJeqsO.h"
#include "EndFrameqs.h"
#include "EndFrames.h"
#include "SimulationStoppingError.h"
#include <cmath>
#include <typeinfo>

using namespace MbD;
using Coordinate = DisplacementCoordinate;

std::shared_ptr<DispIeqsJeqsIeqs> DispIeqsJeqsIeqs::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = DispIeJeIe::With(i,j);
    if (typeid(*result) != typeid(DispIeqsJeqsIeqs))
        throw SimulationStoppingError("DispIeqsJeqsIeqs received incompatible end frames.");
    return std::static_pointer_cast<DispIeqsJeqsIeqs>(result);
}

void DispIeqsJeqsIeqs::initialize()
{
    const auto supported = [](const EndFrmsptr& frame) {
        return frame && frame->has_s() && (frame->has_qX()
            ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
            : bool(std::dynamic_pointer_cast<EndFrames>(frame)));
    };
    if (!supported(eFrmI) || !supported(eFrmJ) || !eFrmI->has_qX() || !eFrmJ->has_qX())
        throw SimulationStoppingError("DispIeqsJeqsIeqs requires compatible parameterized endpoint supports.");
    if (eFrmI->root() != eFrmJ->root())
        throw SimulationStoppingError("Parameterized displacement frames must belong to the same system.");
    // Reject shared supports before creating any owned dependencies.
    derivatives_.frames(eFrmI,eFrmJ);
    initializeWorldDisplacement();
}

void DispIeqsJeqsIeqs::initializeGlobally() { simUpdateAll(); }
void DispIeqsJeqsIeqs::useEquationNumbers() { simUpdateAll(); }

FColDsptr DispIeqsJeqsIeqs::referenceAxis(size_t axis) const
{
    auto value = eFrmI->aAjOe(axis);
    const double length = value->length();
    if (!std::isfinite(length) || length <= 0.0)
        throw SimulationStoppingError("Singular reference frame in parameterized I-frame displacement.");
    return value->times(1.0/length);
}

void DispIeqsJeqsIeqs::calcVector()
{
    rIeJeO = dispIeJeO->getVector();
    if (!rIeJeO)
        throw SimulationStoppingError("Update the shared world displacement before its I-frame projection.");
    aAOIe = FullMatrix<double>::With(3,3);
    for (size_t axis = 0; axis < 3; ++axis)
        aAOIe->atijputFullColumn(0,axis,referenceAxis(axis));
    rIeJeIe = aAOIe->transposeTimesFullColumn(rIeJeO);
}

ContactDetail::Vector DispIeqsJeqsIeqs::differential(const std::vector<size_t>& columns) const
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

void DispIeqsJeqsIeqs::simUpdateAll()
{
    // System has already updated endpoint frames and the registered world object.
    calcVector();
    derivatives_.useEquationNumbers();
    if (derivatives_.numbered()) derivatives_.update(differential(coordinateIndices()));
}

void DispIeqsJeqsIeqs::calcpVectorpXI() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcpVectorpEI() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcppVectorpXIpEI() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcppVectorpEIpEI() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcpVectorpXJ() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcpVectorpEJ() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcppVectorpEIpXJ() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcppVectorpEIpEJ() { simUpdateAll(); }
void DispIeqsJeqsIeqs::calcppVectorpEJpEJ() { simUpdateAll(); }
FMatDsptr DispIeqsJeqsIeqs::getpVectorpXI() { return firstDerivative(Coordinate::XI); }
FMatDsptr DispIeqsJeqsIeqs::getppVectorpXIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJeqsIeqs::getpVectorpEI() { return firstDerivative(Coordinate::EI); }
FMatDsptr DispIeqsJeqsIeqs::getppVectorpEIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIeqsJeqsIeqs::getpVectorpXJ() { return firstDerivative(Coordinate::XJ); }
FMatDsptr DispIeqsJeqsIeqs::getppVectorpXJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJeqsIeqs::getpVectorpEJ() { return firstDerivative(Coordinate::EJ); }
FMatDsptr DispIeqsJeqsIeqs::getppVectorpEJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIeqsJeqsIeqs::getpVectorpSI() const { return firstDerivative(Coordinate::SI); }
FMatDsptr DispIeqsJeqsIeqs::getpVectorpSJ() const { return firstDerivative(Coordinate::SJ); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpXIpXI() { return secondDerivative(Coordinate::XI,Coordinate::XI); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpXIpEI() { return secondDerivative(Coordinate::XI,Coordinate::EI); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpEIpEI() { return secondDerivative(Coordinate::EI,Coordinate::EI); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpXIpXJ() { return secondDerivative(Coordinate::XI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpXIpEJ() { return secondDerivative(Coordinate::XI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpEIpXJ() { return secondDerivative(Coordinate::EI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpEIpEJ() { return secondDerivative(Coordinate::EI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpXJpXJ() { return secondDerivative(Coordinate::XJ,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpXJpEJ() { return secondDerivative(Coordinate::XJ,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsIeqs::getppVectorpEJpEJ() { return secondDerivative(Coordinate::EJ,Coordinate::EJ); }
FMatDsptr DispIeqsJeqsIeqs::getppCompipEIpEI(size_t axis) { return secondComponent(axis,Coordinate::EI,Coordinate::EI); }
FMatDsptr DispIeqsJeqsIeqs::getppCompipEJpEJ(size_t axis) { return secondComponent(axis,Coordinate::EJ,Coordinate::EJ); }
FColDsptr DispIeqsJeqsIeqs::getpVectorpt() { return FullColumn<double>::With(3,0.0); }
FColDsptr DispIeqsJeqsIeqs::getppVectorptpt() { return FullColumn<double>::With(3,0.0); }
