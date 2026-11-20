#include "DirectionCosineConstraintIesJeqs.h"
#include "DirectionCosineIesJeqs.h"

using namespace MbD;

std::shared_ptr<DirectionCosineConstraintIesJeqs> DirectionCosineConstraintIesJeqs::With(EndFrmsptr i, EndFrmsptr j, size_t axisI, size_t axisJ)
{
    auto result = std::make_shared<DirectionCosineConstraintIesJeqs>(i,j,axisI,axisJ);
    result->initialize();
    return result;
}

void DirectionCosineConstraintIesJeqs::initaAijIeJe()
{
    aAijIeJe = DirectionCosineIesJeqs::With(eFrmI,eFrmJ,axisI,axisJ);
    parameters_.frames(eFrmI,eFrmJ);
}

void DirectionCosineConstraintIesJeqs::simUpdateAll()
{
    aAijIeJe->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        parameters_.update(aAijIeJe->differential(parameters_.coordinateIndices()));
        DirectionCosineConstraintIeJeq::simUpdateAll();
    }
    else DirectionCosineConstraintIeJe::simUpdateAll(); // Values are valid before numbering.
}

void DirectionCosineConstraintIesJeqs::useEquationNumbers()
{
    DirectionCosineConstraintIeJeq::useEquationNumbers();
    aAijIeJe->useEquationNumbers();
    simUpdateAll();
}

void DirectionCosineConstraintIesJeqs::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    DirectionCosineConstraintIeJeq::fillPosICError(col);
}

void DirectionCosineConstraintIesJeqs::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    DirectionCosineConstraintIeJeq::fillPosICJacob(mat);
}

void DirectionCosineConstraintIesJeqs::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    DirectionCosineConstraintIeJeq::fillPosKineJacob(mat);
}

void DirectionCosineConstraintIesJeqs::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    DirectionCosineConstraintIeJeq::fillVelICJacob(mat);
}

void DirectionCosineConstraintIesJeqs::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    DirectionCosineConstraintIeJeq::fillAccICIterError(col);
}

void DirectionCosineConstraintIesJeqs::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    DirectionCosineConstraintIeJeq::fillpFpy(mat);
}

void DirectionCosineConstraintIesJeqs::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    DirectionCosineConstraintIeJeq::fillpFpydot(mat);
}

void DirectionCosineConstraintIesJeqs::addToJointTorqueJ(FColDsptr col)
{
    const auto generalized = aAijIeJe->pvaluepEJ()->transpose()->times(lam);
    col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(generalized)->times(0.5));
}
