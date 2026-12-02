#include "DispIeqsJeqsO.h"

using namespace MbD;
using Coordinate = DisplacementCoordinate;

std::shared_ptr<DispIeqsJeqsO> DispIeqsJeqsO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<DispIeqsJeqsO>(i,j);
    result->initialize();
    return result;
}

void DispIeqsJeqsO::initialize()
{
    Kinematic::initialize();
    frameI_ = std::dynamic_pointer_cast<EndFrame>(eFrmI);
    frameJ_ = std::dynamic_pointer_cast<EndFrame>(eFrmJ);
    if (!frameI_ || !frameJ_ || !frameI_->has_s() || !frameJ_->has_s()) throw SimulationStoppingError("DispIeqsJeqsO requires two parameterized end frames.");
    if (frameI_->root() != frameJ_->root()) throw SimulationStoppingError("Displacement frames must belong to the same system.");
    derivatives_.frames(frameI_,frameJ_);
}
void DispIeqsJeqsO::initializeGlobally() { simUpdateAll(); }
void DispIeqsJeqsO::useEquationNumbers() { simUpdateAll(); }
void DispIeqsJeqsO::calcVector() { DispIeJeO::calcVector(); }
void DispIeqsJeqsO::simUpdateAll()
{
    calcVector();
    derivatives_.useEquationNumbers();
    if (derivatives_.numbered()) derivatives_.update(differential(coordinateIndices()));
    if (derivatives_.numbered()) {
        prIeJeOpXJ = getpVectorpXJ();
        prIeJeOpEJ = getpVectorpEJ();
        pprIeJeOpEJpEJ = getppVectorpEJpEJ();
        prIeJeOpXI = getpVectorpXI();
        prIeJeOpEI = getpVectorpEI();
        pprIeJeOpEIpEI = getppVectorpEIpEI();
    }
}
ContactDetail::Vector DispIeqsJeqsO::differential(const std::vector<size_t>& columns) const
{
    const auto i = frameI_->differential(columns), j = frameJ_->differential(columns);
    return {j.position[0]-i.position[0],j.position[1]-i.position[1],j.position[2]-i.position[2]};
}

FMatDsptr DispIeqsJeqsO::getpVectorpXI() { return firstDerivative(Coordinate::XI); }
FMatDsptr DispIeqsJeqsO::getpVectorpEI() { return firstDerivative(Coordinate::EI); }
FMatDsptr DispIeqsJeqsO::getpVectorpXJ() { return firstDerivative(Coordinate::XJ); }
FMatDsptr DispIeqsJeqsO::getpVectorpEJ() { return firstDerivative(Coordinate::EJ); }
FMatDsptr DispIeqsJeqsO::getpVectorpSI() const { return firstDerivative(Coordinate::SI); }
FMatDsptr DispIeqsJeqsO::getpVectorpSJ() const { return firstDerivative(Coordinate::SJ); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpXIpXI() { return secondDerivative(Coordinate::XI,Coordinate::XI); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpXIpEI() { return secondDerivative(Coordinate::XI,Coordinate::EI); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpEIpEI() { return secondDerivative(Coordinate::EI,Coordinate::EI); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpXIpXJ() { return secondDerivative(Coordinate::XI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpXIpEJ() { return secondDerivative(Coordinate::XI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpEIpXJ() { return secondDerivative(Coordinate::EI,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpEIpEJ() { return secondDerivative(Coordinate::EI,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpXJpXJ() { return secondDerivative(Coordinate::XJ,Coordinate::XJ); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpXJpEJ() { return secondDerivative(Coordinate::XJ,Coordinate::EJ); }
FMatFColDsptr DispIeqsJeqsO::getppVectorpEJpEJ() { return secondDerivative(Coordinate::EJ,Coordinate::EJ); }
FMatDsptr DispIeqsJeqsO::getppCompipEIpEI(size_t axis) { return secondComponent(axis,Coordinate::EI,Coordinate::EI); }
FMatDsptr DispIeqsJeqsO::getppCompipEJpEJ(size_t axis) { return secondComponent(axis,Coordinate::EJ,Coordinate::EJ); }
FColDsptr DispIeqsJeqsO::getpVectorpt() { return FullColumn<double>::With(3,0); }
FColDsptr DispIeqsJeqsO::getppVectorptpt() { return FullColumn<double>::With(3,0); }
FMatDsptr DispIeqsJeqsO::getppVectorpXIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJeqsO::getppVectorpEIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIeqsJeqsO::getppVectorpXJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIeqsJeqsO::getppVectorpEJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }

void DispIeqsJeqsO::calcpVectorpXJ() { simUpdateAll(); }
void DispIeqsJeqsO::calcpVectorpEJ() { simUpdateAll(); }
void DispIeqsJeqsO::calcppVectorpEJpEJ() { simUpdateAll(); }
void DispIeqsJeqsO::calcpVectorpXI() { simUpdateAll(); }
void DispIeqsJeqsO::calcpVectorpEI() { simUpdateAll(); }
void DispIeqsJeqsO::calcppVectorpEIpEI() { simUpdateAll(); }
