#include "TranslationConstraintIeqsJes.h"
#include "DispIeqsJeqsKeqs.h"
#include "EndFrames.h"
#include "EndFrameqs.h"

using namespace MbD;

std::shared_ptr<TranslationConstraintIeqsJes> TranslationConstraintIeqsJes::With(EndFrmsptr i, EndFrmsptr j, size_t axis)
{
    auto result = std::make_shared<TranslationConstraintIeqsJes>(i,j,axis);
    result->initialize();
    return result;
}

void TranslationConstraintIeqsJes::initialize()
{
    if (!eFrmI || !eFrmJ || axisI > 2 || !eFrmI->has_s() || !eFrmJ->has_s() ||
        eFrmI->has_qX() != true || eFrmJ->has_qX() != false)
        throw SimulationStoppingError("TranslationConstraintIeqsJes received incompatible frames or axis.");
    const auto supported = [](const EndFrmsptr& frame) {
        return frame->has_qX() ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
                              : bool(std::dynamic_pointer_cast<EndFrames>(frame));
    };
    if (!supported(eFrmI) || !supported(eFrmJ))
        throw SimulationStoppingError("Unsupported parameterized translation-constraint frame type.");
    ConstraintIeJe::initialize();
    initriIeJeIe();
    parameters_.frames(eFrmI,eFrmJ);
}

void TranslationConstraintIeqsJes::initializeGlobally()
{
    TranslationConstraintIeJe::initializeGlobally();
    simUpdateAll();
}

void TranslationConstraintIeqsJes::simUpdateAll()
{
    dispIeJeO->simUpdateAll();
    riIeJeIe->dispIeJeIe->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        const auto displacement = std::dynamic_pointer_cast<DispIeqsJeqsKeqs>(riIeJeIe->dispIeJeIe);
        if (!displacement || displacement->coordinateIndices() != parameters_.coordinateIndices())
            throw SimulationStoppingError("Translation constraint requires a matching parameterized displacement.");
        // K=I: the displacement already combines endpoint and reference-frame
        // derivatives in the same physical columns; do not add a second K block.
        parameters_.update(displacement->component(axisI));
        TranslationConstraintIeqJe::simUpdateAll();
    }
    else TranslationConstraintIeJe::simUpdateAll();
}

void TranslationConstraintIeqsJes::useEquationNumbers()
{
    TranslationConstraintIeqJe::useEquationNumbers();
    riIeJeIe->dispIeJeIe->useEquationNumbers();
    simUpdateAll();
}

void TranslationConstraintIeqsJes::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    TranslationConstraintIeqJe::fillPosICError(col);
}

void TranslationConstraintIeqsJes::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    TranslationConstraintIeqJe::fillPosICJacob(mat);
}

void TranslationConstraintIeqsJes::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    TranslationConstraintIeqJe::fillPosKineJacob(mat);
}

void TranslationConstraintIeqsJes::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    TranslationConstraintIeqJe::fillVelICJacob(mat);
}

void TranslationConstraintIeqsJes::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    TranslationConstraintIeqJe::fillAccICIterError(col);
}

void TranslationConstraintIeqsJes::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    TranslationConstraintIeqJe::fillpFpy(mat);
}

void TranslationConstraintIeqsJes::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    TranslationConstraintIeqJe::fillpFpydot(mat);
}

void TranslationConstraintIeqsJes::addToJointForceJ(FColDsptr col)
{
    auto forceI = FullColumn<double>::With(3,0);
    TranslationConstraintIeqJe::addToJointForceI(forceI);
    col->equalSelfMinus(forceI);
}

void TranslationConstraintIeqsJes::addToJointTorqueJ(FColDsptr col)
{
    auto forceI = FullColumn<double>::With(3,0), torqueI = FullColumn<double>::With(3,0);
    TranslationConstraintIeqJe::addToJointForceI(forceI);
    TranslationConstraintIeqJe::addToJointTorqueI(torqueI);
    col->equalSelfPlus(rIeJeO->cross(forceI)->minusFullColumn(torqueI));
}
