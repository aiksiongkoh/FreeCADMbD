#include "DirectionCosineConstraintIeqsJeqs.h"
#include "DirectionCosineIeqsJeqs.h"

using namespace MbD;

std::shared_ptr<DirectionCosineConstraintIeqsJeqs> DirectionCosineConstraintIeqsJeqs::With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
{
    auto result = std::make_shared<DirectionCosineConstraintIeqsJeqs>(i,j,axisI,axisJ);
    result->initialize();
    return result;
}

void DirectionCosineConstraintIeqsJeqs::initaAijIeJe()
{
    aAijIeJe = DirectionCosineIeqsJeqs::With(eFrmI,eFrmJ,axisI,axisJ);
    parameters_.frames(eFrmI,eFrmJ);
}

void DirectionCosineConstraintIeqsJeqs::simUpdateAll()
{
    aAijIeJe->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        parameters_.update(aAijIeJe->differential(parameters_.coordinateIndices()));
        DirectionCosineConstraintIeqJeq::simUpdateAll();
    }
    else DirectionCosineConstraintIeJe::simUpdateAll(); // Values are valid before numbering.
}

void DirectionCosineConstraintIeqsJeqs::useEquationNumbers()
{
    DirectionCosineConstraintIeqJeq::useEquationNumbers();
    aAijIeJe->useEquationNumbers();
    simUpdateAll();
}

void DirectionCosineConstraintIeqsJeqs::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    DirectionCosineConstraintIeqJeq::fillPosICError(col);
}

void DirectionCosineConstraintIeqsJeqs::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    DirectionCosineConstraintIeqJeq::fillPosICJacob(mat);
}

void DirectionCosineConstraintIeqsJeqs::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    DirectionCosineConstraintIeqJeq::fillPosKineJacob(mat);
}

void DirectionCosineConstraintIeqsJeqs::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    DirectionCosineConstraintIeqJeq::fillVelICJacob(mat);
}

void DirectionCosineConstraintIeqsJeqs::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    DirectionCosineConstraintIeqJeq::fillAccICIterError(col);
}

void DirectionCosineConstraintIeqsJeqs::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    DirectionCosineConstraintIeqJeq::fillpFpy(mat);
}

void DirectionCosineConstraintIeqsJeqs::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    DirectionCosineConstraintIeqJeq::fillpFpydot(mat);
}

void DirectionCosineConstraintIeqsJeqs::addToJointTorqueJ(FColDsptr col)
{
    const auto generalized = aAijIeJe->pvaluepEJ()->transpose()->times(lam);
    col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(generalized)->times(0.5));
}
