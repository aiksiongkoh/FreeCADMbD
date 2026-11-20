#include "DispIesJeqsKes.h"

using namespace MbD;
using Coordinate = DisplacementCoordinate;

std::shared_ptr<DispIesJeqsKes> DispIesJeqsKes::With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
{
    auto result = std::make_shared<DispIesJeqsKes>(i,j,k ? k : i);
    result->initialize();
    return result;
}
void DispIesJeqsKes::initialize()
{
    Kinematic::initialize();
    frameK_ = std::dynamic_pointer_cast<EndFrame>(eFrmK);
    if (!frameK_ || !frameK_->has_s()) throw SimulationStoppingError("DispIesJeqsKes requires a parameterized reference frame K.");
    DispIeJeKe::initialize();
    auto i = std::dynamic_pointer_cast<EndFrame>(eFrmI), j = std::dynamic_pointer_cast<EndFrame>(eFrmJ);
    if (!i || !j || !i->has_s() || !j->has_s() || i->root() != frameK_->root())
        throw SimulationStoppingError("Parameterized displacement frames must belong to the same system.");
    if (i->has_qX() || !j->has_qX() || frameK_->has_qX())
        throw SimulationStoppingError("DispIesJeqsKes requires stationary I and K and moving J.");
    derivatives_.frames(i,j,frameK_);
}
std::shared_ptr<DispIesJeqsO> DispIesJeqsKes::worldDisplacement() const
{
    auto world = std::dynamic_pointer_cast<DispIesJeqsO>(dispIeJeO);
    if (!world) throw SimulationStoppingError("Parameterized displacement requires DispIesJeqsO.");
    return world;
}
void DispIesJeqsKes::initializeGlobally() { calcVector(); }
void DispIesJeqsKes::useEquationNumbers() { simUpdateAll(); }
void DispIesJeqsKes::calcVector()
{
    // Contact orientation uses unit axes, including off the Euler normalization
    // manifold during Newton iteration, consistently with EndFrames::differential.
    dispIeJeO->calcVector();
    rIeJeO = dispIeJeO->getVector();
    aAOKe = FullMatrix<double>::With(3,3);
    for (size_t axis = 0; axis < 3; ++axis) {
        const auto value = referenceAxis(axis);
        aAOKe->atijputFullColumn(0,axis,value);
    }
    rIeJeKe = aAOKe->transposeTimesFullColumn(rIeJeO);
}
FColDsptr DispIesJeqsKes::referenceAxis(size_t axis) const
{
    auto value = eFrmK->aAjOe(axis);
    const auto length = value->length();
    if (!std::isfinite(length) || length <= 0) throw SimulationStoppingError("Singular reference frame in parameterized displacement.");
    return value->times(1/length);
}
void DispIesJeqsKes::simUpdateAll()
{
    dispIeJeO->simUpdateAll();
    calcVector();
    derivatives_.useEquationNumbers();
    if (derivatives_.numbered()) derivatives_.update(differential(coordinateIndices()));
    if (derivatives_.numbered()) {
        prIeJeKepXJ = getpVectorpXJ();
        prIeJeKepEJ = getpVectorpEJ();
        pprIeJeKepEJpEJ = getppVectorpEJpEJ();
    }
}
ContactDetail::Vector DispIesJeqsKes::differential(const std::vector<size_t>& columns) const
{
    const auto displacement = worldDisplacement()->differential(columns);
    const auto k = frameK_->differential(columns);
    return {ContactDetail::dot(k.tangent,displacement), ContactDetail::dot(k.transverse,displacement),
            ContactDetail::dot(k.normal,displacement)};
}
FMatDsptr DispIesJeqsKes::getpVectorpXI() { return firstDerivative(Coordinate::XI); }
FMatDsptr DispIesJeqsKes::getpVectorpEI() { return firstDerivative(Coordinate::EI); }
FMatDsptr DispIesJeqsKes::getpVectorpXJ() { return firstDerivative(Coordinate::XJ); }
FMatDsptr DispIesJeqsKes::getpVectorpEJ() { return firstDerivative(Coordinate::EJ); }
FMatDsptr DispIesJeqsKes::getpVectorpEK() { return firstDerivative(Coordinate::EK); }
FMatDsptr DispIesJeqsKes::getpVectorpSI() const { return firstDerivative(Coordinate::SI); }
FMatDsptr DispIesJeqsKes::getpVectorpSJ() const { return firstDerivative(Coordinate::SJ); }
FMatDsptr DispIesJeqsKes::getpVectorpSK() const { return firstDerivative(Coordinate::SK); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXIpXI() { return secondDerivative(Coordinate::XI,Coordinate::XI); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXIpEI() { return secondDerivative(Coordinate::XI,Coordinate::EI); }
FMatFColDsptr DispIesJeqsKes::getppVectorpEIpEI() { return secondDerivative(Coordinate::EI,Coordinate::EI); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXIpXJ() { return secondDerivative(Coordinate::XI,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXIpEJ() { return secondDerivative(Coordinate::XI,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsKes::getppVectorpEIpXJ() { return secondDerivative(Coordinate::EI,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsKes::getppVectorpEIpEJ() { return secondDerivative(Coordinate::EI,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXJpXJ() { return secondDerivative(Coordinate::XJ,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXJpEJ() { return secondDerivative(Coordinate::XJ,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsKes::getppVectorpEJpEJ() { return secondDerivative(Coordinate::EJ,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXIpEK() { return secondDerivative(Coordinate::XI,Coordinate::EK); }
FMatFColDsptr DispIesJeqsKes::getppVectorpEIpEK() { return secondDerivative(Coordinate::EI,Coordinate::EK); }
FMatFColDsptr DispIesJeqsKes::getppVectorpXJpEK() { return secondDerivative(Coordinate::XJ,Coordinate::EK); }
FMatFColDsptr DispIesJeqsKes::getppVectorpEJpEK() { return secondDerivative(Coordinate::EJ,Coordinate::EK); }
FMatFColDsptr DispIesJeqsKes::getppVectorpEKpEK() { return secondDerivative(Coordinate::EK,Coordinate::EK); }
FMatDsptr DispIesJeqsKes::getppCompipEIpEI(size_t axis) { return secondComponent(axis,Coordinate::EI,Coordinate::EI); }
FMatDsptr DispIesJeqsKes::getppCompipEJpEJ(size_t axis) { return secondComponent(axis,Coordinate::EJ,Coordinate::EJ); }
FColDsptr DispIesJeqsKes::getpVectorpt() { return FullColumn<double>::With(3,0); }
FColDsptr DispIesJeqsKes::getppVectorptpt() { return FullColumn<double>::With(3,0); }
FMatDsptr DispIesJeqsKes::getppVectorpXIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIesJeqsKes::getppVectorpEIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIesJeqsKes::getppVectorpXJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIesJeqsKes::getppVectorpEJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIesJeqsKes::getppVectorpEKpt() { return eFrmK->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }

void DispIesJeqsKes::calcpVectorpXJ() { simUpdateAll(); }
void DispIesJeqsKes::calcpVectorpEJ() { simUpdateAll(); }
void DispIesJeqsKes::calcppVectorpEJpEJ() { simUpdateAll(); }
