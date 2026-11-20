#include "AtPointConstraintIeqsJes.h"
#include "DispIeqsJeqsO.h"
#include "EndFrames.h"
#include "EndFrameqs.h"

using namespace MbD;

std::shared_ptr<AtPointConstraintIeqsJes> AtPointConstraintIeqsJes::With(EndFrmsptr i, EndFrmsptr j, size_t axis)
{
    auto result = std::make_shared<AtPointConstraintIeqsJes>(i,j,axis);
    result->initialize();
    return result;
}

void AtPointConstraintIeqsJes::initialize()
{
    if (!eFrmI || !eFrmJ || axis > 2 || !eFrmI->has_s() || !eFrmJ->has_s() ||
        eFrmI->has_qX() != true || eFrmJ->has_qX() != false)
        throw SimulationStoppingError("AtPointConstraintIeqsJes received incompatible frames or axis.");
    const auto supported = [](const EndFrmsptr& frame) {
        return frame->has_qX() ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
                              : bool(std::dynamic_pointer_cast<EndFrames>(frame));
    };
    if (!supported(eFrmI) || !supported(eFrmJ))
        throw SimulationStoppingError("Unsupported parameterized at-point frame type.");
    ConstraintIeJe::initialize(); // The displacement factory supplies the parameterized quantity.
    parameters_.frames(eFrmI,eFrmJ);
}

void AtPointConstraintIeqsJes::initializeGlobally()
{
    AtPointConstraintIeJe::initializeGlobally();
    simUpdateAll(); // Body Hessians depend on the contact parameters.
}

void AtPointConstraintIeqsJes::simUpdateAll()
{
    dispIeJeO->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        const auto displacement = std::dynamic_pointer_cast<DispIeqsJeqsO>(dispIeJeO);
        if (!displacement || displacement->coordinateIndices() != parameters_.coordinateIndices())
            throw SimulationStoppingError("At-point constraint requires a matching parameterized displacement.");
        parameters_.update(displacement->component(axis));
        AtPointConstraintIeqJe::simUpdateAll();
        calcpGpXI();
        calcppGpEIpEI();
    }
    else AtPointConstraintIeJe::simUpdateAll(); // Values remain available before numbering.
}

void AtPointConstraintIeqsJes::useEquationNumbers()
{
    AtPointConstraintIeqJe::useEquationNumbers();
    dispIeJeO->useEquationNumbers();
    simUpdateAll();
}

void AtPointConstraintIeqsJes::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    AtPointConstraintIeqJe::fillPosICError(col);
}

void AtPointConstraintIeqsJes::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    AtPointConstraintIeqJe::fillPosICJacob(mat);
}

void AtPointConstraintIeqsJes::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    AtPointConstraintIeqJe::fillPosKineJacob(mat);
}

void AtPointConstraintIeqsJes::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    AtPointConstraintIeqJe::fillVelICJacob(mat);
}

void AtPointConstraintIeqsJes::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    AtPointConstraintIeqJe::fillAccICIterError(col);
}

void AtPointConstraintIeqsJes::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    AtPointConstraintIeqJe::fillpFpy(mat);
}

void AtPointConstraintIeqsJes::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    AtPointConstraintIeqJe::fillpFpydot(mat);
}

void AtPointConstraintIeqsJes::addToJointForceJ(FColDsptr col)
{
    col->atiplusNumber(axis,lam);
}

void AtPointConstraintIeqsJes::addToJointTorqueJ(FColDsptr col)
{
    // Transfer the moving-side reaction wrench to the stationary endpoint.
    auto forceI = FullColumn<double>::With(3,0), torqueI = FullColumn<double>::With(3,0);
    AtPointConstraintIeqJe::addToJointForceI(forceI);
    AtPointConstraintIeqJe::addToJointTorqueI(torqueI);
    col->equalSelfPlus(rIeJeO->cross(forceI)->minusFullColumn(torqueI));
}
