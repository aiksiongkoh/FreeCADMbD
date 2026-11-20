#include "DirectionCosineConstraintIeqsJes.h"
#include "DirectionCosineIeqsJes.h"

using namespace MbD;

std::shared_ptr<DirectionCosineConstraintIeqsJes> DirectionCosineConstraintIeqsJes::With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
{
    auto result = std::make_shared<DirectionCosineConstraintIeqsJes>(i,j,axisI,axisJ);
    result->initialize();
    return result;
}

void DirectionCosineConstraintIeqsJes::initaAijIeJe()
{
    aAijIeJe = DirectionCosineIeqsJes::With(eFrmI,eFrmJ,axisI,axisJ);
    parameters_.frames(eFrmI,eFrmJ);
}

void DirectionCosineConstraintIeqsJes::simUpdateAll()
{
    aAijIeJe->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        parameters_.update(aAijIeJe->differential(parameters_.coordinateIndices()));
        DirectionCosineConstraintIeqJe::simUpdateAll();
    }
    else DirectionCosineConstraintIeJe::simUpdateAll(); // Values are valid before numbering.
}

void DirectionCosineConstraintIeqsJes::useEquationNumbers()
{
    DirectionCosineConstraintIeqJe::useEquationNumbers();
    aAijIeJe->useEquationNumbers();
    simUpdateAll();
}

void DirectionCosineConstraintIeqsJes::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    DirectionCosineConstraintIeqJe::fillPosICError(col);
}

void DirectionCosineConstraintIeqsJes::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    DirectionCosineConstraintIeqJe::fillPosICJacob(mat);
}

void DirectionCosineConstraintIeqsJes::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    DirectionCosineConstraintIeqJe::fillPosKineJacob(mat);
}

void DirectionCosineConstraintIeqsJes::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    DirectionCosineConstraintIeqJe::fillVelICJacob(mat);
}

void DirectionCosineConstraintIeqsJes::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    DirectionCosineConstraintIeqJe::fillAccICIterError(col);
}

void DirectionCosineConstraintIeqsJes::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    DirectionCosineConstraintIeqJe::fillpFpy(mat);
}

void DirectionCosineConstraintIeqsJes::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    DirectionCosineConstraintIeqJe::fillpFpydot(mat);
}

void DirectionCosineConstraintIeqsJes::addToJointTorqueJ(FColDsptr col)
{
    auto torqueI = FullColumn<double>::With(3,0);
    DirectionCosineConstraintIeqJe::addToJointTorqueI(torqueI);
    col->equalSelfPlus(torqueI->negated());
}
