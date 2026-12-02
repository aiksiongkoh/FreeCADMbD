#include "DispIesJeqsO.h"

using namespace MbD;
using Coordinate = DisplacementCoordinate;

std::shared_ptr<DispIesJeqsO> DispIesJeqsO::With(EndFrmsptr i, EndFrmsptr j)
{
    auto result = std::make_shared<DispIesJeqsO>(i,j);
    result->initialize();
    return result;
}

void DispIesJeqsO::initialize()
{
    Kinematic::initialize();
    frameI_ = std::dynamic_pointer_cast<EndFrame>(eFrmI);
    frameJ_ = std::dynamic_pointer_cast<EndFrame>(eFrmJ);
    if (!frameI_ || !frameJ_ || !frameI_->has_s() || !frameJ_->has_s()) throw SimulationStoppingError("DispIesJeqsO requires two parameterized end frames.");
    if (frameI_->root() != frameJ_->root()) throw SimulationStoppingError("Displacement frames must belong to the same system.");
    if (frameI_->has_qX() || !frameJ_->has_qX())
        throw SimulationStoppingError("DispIesJeqsO requires stationary I and moving J.");
    derivatives_.frames(frameI_,frameJ_);
}
void DispIesJeqsO::initializeGlobally() { simUpdateAll(); }
void DispIesJeqsO::useEquationNumbers() { simUpdateAll(); }
void DispIesJeqsO::calcVector() { DispIeJeO::calcVector(); }
void DispIesJeqsO::simUpdateAll()
{
    calcVector();
    derivatives_.useEquationNumbers();
    if (derivatives_.numbered()) derivatives_.update(differential(coordinateIndices()));
    if (derivatives_.numbered()) {
        prIeJeOpXJ = getpVectorpXJ();
        prIeJeOpEJ = getpVectorpEJ();
        pprIeJeOpEJpEJ = getppVectorpEJpEJ();
    }
}
ContactDetail::Vector DispIesJeqsO::differential(const std::vector<size_t>& columns) const
{
    const auto i = frameI_->differential(columns), j = frameJ_->differential(columns);
    return {j.position[0]-i.position[0],j.position[1]-i.position[1],j.position[2]-i.position[2]};
}

FMatDsptr DispIesJeqsO::getpVectorpXI() { return firstDerivative(Coordinate::XI); }
FMatDsptr DispIesJeqsO::getpVectorpEI() { return firstDerivative(Coordinate::EI); }
FMatDsptr DispIesJeqsO::getpVectorpXJ() { return firstDerivative(Coordinate::XJ); }
FMatDsptr DispIesJeqsO::getpVectorpEJ() { return firstDerivative(Coordinate::EJ); }
FMatDsptr DispIesJeqsO::getpVectorpSI() const { return firstDerivative(Coordinate::SI); }
FMatDsptr DispIesJeqsO::getpVectorpSJ() const { return firstDerivative(Coordinate::SJ); }
FMatFColDsptr DispIesJeqsO::getppVectorpXIpXI() { return secondDerivative(Coordinate::XI,Coordinate::XI); }
FMatFColDsptr DispIesJeqsO::getppVectorpXIpEI() { return secondDerivative(Coordinate::XI,Coordinate::EI); }
FMatFColDsptr DispIesJeqsO::getppVectorpEIpEI() { return secondDerivative(Coordinate::EI,Coordinate::EI); }
FMatFColDsptr DispIesJeqsO::getppVectorpXIpXJ() { return secondDerivative(Coordinate::XI,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsO::getppVectorpXIpEJ() { return secondDerivative(Coordinate::XI,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsO::getppVectorpEIpXJ() { return secondDerivative(Coordinate::EI,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsO::getppVectorpEIpEJ() { return secondDerivative(Coordinate::EI,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsO::getppVectorpXJpXJ() { return secondDerivative(Coordinate::XJ,Coordinate::XJ); }
FMatFColDsptr DispIesJeqsO::getppVectorpXJpEJ() { return secondDerivative(Coordinate::XJ,Coordinate::EJ); }
FMatFColDsptr DispIesJeqsO::getppVectorpEJpEJ() { return secondDerivative(Coordinate::EJ,Coordinate::EJ); }
FMatDsptr DispIesJeqsO::getppCompipEIpEI(size_t axis) { return secondComponent(axis,Coordinate::EI,Coordinate::EI); }
FMatDsptr DispIesJeqsO::getppCompipEJpEJ(size_t axis) { return secondComponent(axis,Coordinate::EJ,Coordinate::EJ); }
FColDsptr DispIesJeqsO::getpVectorpt() { return FullColumn<double>::With(3,0); }
FColDsptr DispIesJeqsO::getppVectorptpt() { return FullColumn<double>::With(3,0); }
FMatDsptr DispIesJeqsO::getppVectorpXIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIesJeqsO::getppVectorpEIpt() { return eFrmI->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }
FMatDsptr DispIesJeqsO::getppVectorpXJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,3) : nullptr; }
FMatDsptr DispIesJeqsO::getppVectorpEJpt() { return eFrmJ->has_qX() ? FullMatrix<double>::With(3,4) : nullptr; }

void DispIesJeqsO::calcpVectorpXJ() { simUpdateAll(); }
void DispIesJeqsO::calcpVectorpEJ() { simUpdateAll(); }
void DispIesJeqsO::calcppVectorpEJpEJ() { simUpdateAll(); }
