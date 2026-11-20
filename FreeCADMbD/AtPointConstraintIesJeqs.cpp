#include "AtPointConstraintIesJeqs.h"
#include "DispIesJeqsO.h"
#include "EndFrames.h"
#include "EndFrameqs.h"

using namespace MbD;

std::shared_ptr<AtPointConstraintIesJeqs> AtPointConstraintIesJeqs::With(EndFrmsptr i, EndFrmsptr j, size_t axis)
{
    auto result = std::make_shared<AtPointConstraintIesJeqs>(i,j,axis);
    result->initialize();
    return result;
}

void AtPointConstraintIesJeqs::initialize()
{
    if (!eFrmI || !eFrmJ || axis > 2 || !eFrmI->has_s() || !eFrmJ->has_s() ||
        eFrmI->has_qX() != false || eFrmJ->has_qX() != true)
        throw SimulationStoppingError("AtPointConstraintIesJeqs received incompatible frames or axis.");
    const auto supported = [](const EndFrmsptr& frame) {
        return frame->has_qX() ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
                              : bool(std::dynamic_pointer_cast<EndFrames>(frame));
    };
    if (!supported(eFrmI) || !supported(eFrmJ))
        throw SimulationStoppingError("Unsupported parameterized at-point frame type.");
    ConstraintIeJe::initialize(); // The displacement factory supplies the parameterized quantity.
    parameters_.frames(eFrmI,eFrmJ);
}

void AtPointConstraintIesJeqs::initializeGlobally()
{
    AtPointConstraintIeJe::initializeGlobally();
    simUpdateAll(); // Body Hessians depend on the contact parameters.
}

void AtPointConstraintIesJeqs::simUpdateAll()
{
    dispIeJeO->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        const auto displacement = std::dynamic_pointer_cast<DispIesJeqsO>(dispIeJeO);
        if (!displacement || displacement->coordinateIndices() != parameters_.coordinateIndices())
            throw SimulationStoppingError("At-point constraint requires a matching parameterized displacement.");
        parameters_.update(displacement->component(axis));
        AtPointConstraintIeJeq::simUpdateAll();
    }
    else AtPointConstraintIeJe::simUpdateAll(); // Values remain available before numbering.
}

void AtPointConstraintIesJeqs::useEquationNumbers()
{
    AtPointConstraintIeJeq::useEquationNumbers();
    dispIeJeO->useEquationNumbers();
    simUpdateAll();
}

void AtPointConstraintIesJeqs::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    AtPointConstraintIeJeq::fillPosICError(col);
}

void AtPointConstraintIesJeqs::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    AtPointConstraintIeJeq::fillPosICJacob(mat);
}

void AtPointConstraintIesJeqs::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    AtPointConstraintIeJeq::fillPosKineJacob(mat);
}

void AtPointConstraintIesJeqs::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    AtPointConstraintIeJeq::fillVelICJacob(mat);
}

void AtPointConstraintIesJeqs::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    AtPointConstraintIeJeq::fillAccICIterError(col);
}

void AtPointConstraintIesJeqs::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    AtPointConstraintIeJeq::fillpFpy(mat);
}

void AtPointConstraintIesJeqs::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    AtPointConstraintIeJeq::fillpFpydot(mat);
}

void AtPointConstraintIesJeqs::addToJointForceJ(FColDsptr col)
{
    col->atiplusNumber(axis,lam);
}

void AtPointConstraintIesJeqs::addToJointTorqueJ(FColDsptr col)
{
    auto force = FullColumn<double>::With(3,0);
    addToJointForceJ(force);
    const auto generalized = pGpEJ->transpose()->times(lam);
    const auto forceMoment = eFrmJ->getprOeOpE()->transposeTimesFullColumn(force);
    col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(
        generalized->minusFullColumn(forceMoment))->times(0.5));
}
