#include "AtPointConstraintIeqsJeqs.h"
#include "DispIeqsJeqsO.h"
#include "EndFrames.h"
#include "EndFrameqs.h"

using namespace MbD;

std::shared_ptr<AtPointConstraintIeqsJeqs> AtPointConstraintIeqsJeqs::With(EndFrmsptr i, EndFrmsptr j, size_t axis)
{
    auto result = std::make_shared<AtPointConstraintIeqsJeqs>(i,j,axis);
    result->initialize();
    return result;
}

void AtPointConstraintIeqsJeqs::initialize()
{
    if (!eFrmI || !eFrmJ || axis > 2 || !eFrmI->has_s() || !eFrmJ->has_s() ||
        eFrmI->has_qX() != true || eFrmJ->has_qX() != true)
        throw SimulationStoppingError("AtPointConstraintIeqsJeqs received incompatible frames or axis.");
    const auto supported = [](const EndFrmsptr& frame) {
        return frame->has_qX() ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
                              : bool(std::dynamic_pointer_cast<EndFrames>(frame));
    };
    if (!supported(eFrmI) || !supported(eFrmJ))
        throw SimulationStoppingError("Unsupported parameterized at-point frame type.");
    ConstraintIeJe::initialize(); // The displacement factory supplies the parameterized quantity.
    parameters_.frames(eFrmI,eFrmJ);
}

void AtPointConstraintIeqsJeqs::initializeGlobally()
{
    AtPointConstraintIeJe::initializeGlobally();
    simUpdateAll(); // Body Hessians depend on the contact parameters.
}

void AtPointConstraintIeqsJeqs::simUpdateAll()
{
    dispIeJeO->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        const auto displacement = std::dynamic_pointer_cast<DispIeqsJeqsO>(dispIeJeO);
        if (!displacement || displacement->coordinateIndices() != parameters_.coordinateIndices())
            throw SimulationStoppingError("At-point constraint requires a matching parameterized displacement.");
        parameters_.update(displacement->component(axis));
        AtPointConstraintIeqJeq::simUpdateAll();
        calcpGpXI();
        calcppGpEIpEI();
        calcpGpXJ();
        calcppGpEJpEJ();
    }
    else AtPointConstraintIeJe::simUpdateAll(); // Values remain available before numbering.
}

void AtPointConstraintIeqsJeqs::useEquationNumbers()
{
    AtPointConstraintIeqJeq::useEquationNumbers();
    dispIeJeO->useEquationNumbers();
    simUpdateAll();
}

void AtPointConstraintIeqsJeqs::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    AtPointConstraintIeqJeq::fillPosICError(col);
}

void AtPointConstraintIeqsJeqs::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    AtPointConstraintIeqJeq::fillPosICJacob(mat);
}

void AtPointConstraintIeqsJeqs::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    AtPointConstraintIeqJeq::fillPosKineJacob(mat);
}

void AtPointConstraintIeqsJeqs::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    AtPointConstraintIeqJeq::fillVelICJacob(mat);
}

void AtPointConstraintIeqsJeqs::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    AtPointConstraintIeqJeq::fillAccICIterError(col);
}

void AtPointConstraintIeqsJeqs::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    AtPointConstraintIeqJeq::fillpFpy(mat);
}

void AtPointConstraintIeqsJeqs::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    AtPointConstraintIeqJeq::fillpFpydot(mat);
}

void AtPointConstraintIeqsJeqs::addToJointForceJ(FColDsptr col)
{
    col->atiplusNumber(axis,lam);
}

void AtPointConstraintIeqsJeqs::addToJointTorqueJ(FColDsptr col)
{
    auto force = FullColumn<double>::With(3,0);
    addToJointForceJ(force);
    const auto generalized = pGpEJ->transpose()->times(lam);
    const auto forceMoment = eFrmJ->getprOeOpE()->transposeTimesFullColumn(force);
    col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(
        generalized->minusFullColumn(forceMoment))->times(0.5));
}
