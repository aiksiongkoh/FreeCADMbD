#include "DispIeqsJeqsKeqs.h"
#include "DispIesJeqsO.h"

using namespace MbD;
using Coordinate = DisplacementCoordinate;

std::shared_ptr<DispIeqsJeqsKeqs> DispIeqsJeqsKeqs::With(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k)
{
    auto result = std::make_shared<DispIeqsJeqsKeqs>(i,j,k ? k : i);
    result->initialize();
    return result;
}
void DispIeqsJeqsKeqs::initialize()
{
    Kinematic::initialize();
    frameK_ = std::dynamic_pointer_cast<EndFrame>(eFrmK);
    if (!frameK_ || !frameK_->has_s()) throw SimulationStoppingError("DispIeqsJeqsKeqs requires a parameterized reference frame K.");
    DispIeJeKe::initialize();
    auto i = std::dynamic_pointer_cast<EndFrame>(eFrmI), j = std::dynamic_pointer_cast<EndFrame>(eFrmJ);
    if (!i || !j || !i->has_s() || !j->has_s() || i->root() != frameK_->root())
        throw SimulationStoppingError("Parameterized displacement frames must belong to the same system.");
    derivatives_.frames(i,j,frameK_);
}
std::shared_ptr<DispIeJeO> DispIeqsJeqsKeqs::worldDisplacement() const
{
    return dispIeJeO;
}
void DispIeqsJeqsKeqs::initializeGlobally() { calcVector(); }
void DispIeqsJeqsKeqs::useEquationNumbers() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcVector()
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
FColDsptr DispIeqsJeqsKeqs::referenceAxis(size_t axis) const
{
    auto value = eFrmK->aAjOe(axis);
    const auto length = value->length();
    if (!std::isfinite(length) || length <= 0) throw SimulationStoppingError("Singular reference frame in parameterized displacement.");
    return value->times(1/length);
}
void DispIeqsJeqsKeqs::simUpdateAll()
{
    dispIeJeO->simUpdateAll();
    calcVector();
    derivatives_.useEquationNumbers();
    if (derivatives_.numbered()) derivatives_.update(differential(coordinateIndices()));
    if (derivatives_.numbered()) {
        prIeJeKepXJ = getpVectorpXJ();
        prIeJeKepEJ = getpVectorpEJ();
        pprIeJeKepEJpEJ = getppVectorpEJpEJ();
        prIeJeKepXI = getpVectorpXI();
        prIeJeKepEI = getpVectorpEI();
        pprIeJeKepEIpEI = getppVectorpEIpEI();
        prIeJeKepEK = getpVectorpEK();
        pprIeJeKepXIpEK = getppVectorpXIpEK();
        pprIeJeKepEIpEK = getppVectorpEIpEK();
        pprIeJeKepXJpEK = getppVectorpXJpEK();
        pprIeJeKepEJpEK = getppVectorpEJpEK();
        pprIeJeKepEKpEK = getppVectorpEKpEK();
    }
}
ContactDetail::Vector DispIeqsJeqsKeqs::differential(const std::vector<size_t>& columns) const
{
    const auto displacement = [&]() -> ContactDetail::Vector {
        if (auto world = std::dynamic_pointer_cast<DispIeqsJeqsO>(dispIeJeO))
            return world->differential(columns);
        if (auto world = std::dynamic_pointer_cast<DispIesJeqsO>(dispIeJeO))
            return world->differential(columns);
        throw SimulationStoppingError("Expected a parameterized world displacement.");
    }();
    const auto k = frameK_->differential(columns);
    return {ContactDetail::dot(k.tangent,displacement), ContactDetail::dot(k.transverse,displacement),
            ContactDetail::dot(k.normal,displacement)};
}
FMatDsptr DispIeqsJeqsKeqs::getpVectorpXI() { return firstDerivative(Coordinate::XI); }
FMatDsptr DispIeqsJeqsKeqs::getpVectorpEI() { return firstDerivative(Coordinate::EI); }
FMatDsptr DispIeqsJeqsKeqs::getpVectorpXJ() { return firstDerivative(Coordinate::XJ); }
FMatDsptr DispIeqsJeqsKeqs::getpVectorpEJ() { return firstDerivative(Coordinate::EJ); }
FMatDsptr DispIeqsJeqsKeqs::getpVectorpEK() { return firstDerivative(Coordinate::EK); }
FMatDsptr DispIeqsJeqsKeqs::getpVectorpSI() const { return firstDerivative(Coordinate::SI); }
FMatDsptr DispIeqsJeqsKeqs::getpVectorpSJ() const { return firstDerivative(Coordinate::SJ); }
FMatDsptr DispIeqsJeqsKeqs::getpVectorpSK() const { return firstDerivative(Coordinate::SK); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXIpXI() { return secondDerivative(Coordinate::XI,Coordinate::XI); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXIpEI() { return secondDerivative(Coordinate::XI,Coordinate::EI); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpEIpEI() { return secondDerivative(Coordinate::EI,Coordinate::EI); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXIpXJ() { return secondDerivative(Coordinate::XI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXIpEJ() { return secondDerivative(Coordinate::XI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpEIpXJ() { return secondDerivative(Coordinate::EI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpEIpEJ() { return secondDerivative(Coordinate::EI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXJpXJ() { return secondDerivative(Coordinate::XJ,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXJpEJ() { return secondDerivative(Coordinate::XJ,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpEJpEJ() { return secondDerivative(Coordinate::EJ,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXIpEK() { return secondDerivative(Coordinate::XI,Coordinate::EK); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpEIpEK() { return secondDerivative(Coordinate::EI,Coordinate::EK); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpXJpEK() { return secondDerivative(Coordinate::XJ,Coordinate::EK); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpEJpEK() { return secondDerivative(Coordinate::EJ,Coordinate::EK); }
FMatFColDsptr DispIeqsJeqsKeqs::getppVectorpEKpEK() { return secondDerivative(Coordinate::EK,Coordinate::EK); }
FMatDsptr DispIeqsJeqsKeqs::getppCompipEIpEI(size_t axis) { return secondComponent(axis,Coordinate::EI,Coordinate::EI); }
FMatDsptr DispIeqsJeqsKeqs::getppCompipEJpEJ(size_t axis) { return secondComponent(axis,Coordinate::EJ,Coordinate::EJ); }
FColDsptr DispIeqsJeqsKeqs::getpVectorpt() { return FullColumn<double>::With(3,0); }
FColDsptr DispIeqsJeqsKeqs::getppVectorptpt() { return FullColumn<double>::With(3,0); }
FMatDsptr DispIeqsJeqsKeqs::getppVectorpXIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJeqsKeqs::getppVectorpEIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIeqsJeqsKeqs::getppVectorpXJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJeqsKeqs::getppVectorpEJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIeqsJeqsKeqs::getppVectorpEKpt() { return eFrmK->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }

void DispIeqsJeqsKeqs::calcpVectorpXJ() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcpVectorpEJ() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcppVectorpEJpEJ() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcpVectorpXI() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcpVectorpEI() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcppVectorpEIpEI() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcpVectorpEK() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcppVectorpXIpEK() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcppVectorpEIpEK() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcppVectorpXJpEK() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcppVectorpEJpEK() { simUpdateAll(); }
void DispIeqsJeqsKeqs::calcppVectorpEKpEK() { simUpdateAll(); }
