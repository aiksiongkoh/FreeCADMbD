#include "TranslationConstraintIeqsJeqs.h"
#include "DispIeqsJeqsKeqs.h"
#include "EndFrames.h"
#include "EndFrameqs.h"

using namespace MbD;

std::shared_ptr<TranslationConstraintIeqsJeqs> TranslationConstraintIeqsJeqs::With(EndFrmsptr i, EndFrmsptr j, size_t axis)
{
    auto result = std::make_shared<TranslationConstraintIeqsJeqs>(i,j,axis);
    result->initialize();
    return result;
}

void TranslationConstraintIeqsJeqs::initialize()
{
    if (!eFrmI || !eFrmJ || axisI > 2 || !eFrmI->has_s() || !eFrmJ->has_s() ||
        eFrmI->has_qX() != true || eFrmJ->has_qX() != true)
        throw SimulationStoppingError("TranslationConstraintIeqsJeqs received incompatible frames or axis.");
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

void TranslationConstraintIeqsJeqs::initializeGlobally()
{
    TranslationConstraintIeJe::initializeGlobally();
    simUpdateAll();
}

void TranslationConstraintIeqsJeqs::simUpdateAll()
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
        TranslationConstraintIeqJeq::simUpdateAll();
    }
    else TranslationConstraintIeJe::simUpdateAll();
}

void TranslationConstraintIeqsJeqs::useEquationNumbers()
{
    TranslationConstraintIeqJeq::useEquationNumbers();
    riIeJeIe->dispIeJeIe->useEquationNumbers();
    simUpdateAll();
}

void TranslationConstraintIeqsJeqs::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    TranslationConstraintIeqJeq::fillPosICError(col);
}

void TranslationConstraintIeqsJeqs::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    TranslationConstraintIeqJeq::fillPosICJacob(mat);
}

void TranslationConstraintIeqsJeqs::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    TranslationConstraintIeqJeq::fillPosKineJacob(mat);
}

void TranslationConstraintIeqsJeqs::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    TranslationConstraintIeqJeq::fillVelICJacob(mat);
}

void TranslationConstraintIeqsJeqs::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    TranslationConstraintIeqJeq::fillAccICIterError(col);
}

void TranslationConstraintIeqsJeqs::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    TranslationConstraintIeqJeq::fillpFpy(mat);
}

void TranslationConstraintIeqsJeqs::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    TranslationConstraintIeqJeq::fillpFpydot(mat);
}

void TranslationConstraintIeqsJeqs::addToJointForceJ(FColDsptr col)
{
    auto forceI = FullColumn<double>::With(3,0);
    TranslationConstraintIeqJeq::addToJointForceI(forceI);
    col->equalSelfMinus(forceI);
}

void TranslationConstraintIeqsJeqs::addToJointTorqueJ(FColDsptr col)
{
    auto force = FullColumn<double>::With(3,0);
    addToJointForceJ(force);
    const auto generalized = pGpEJ->transpose()->times(lam);
    const auto forceMoment = eFrmJ->getprOeOpE()->transposeTimesFullColumn(force);
    col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(
        generalized->minusFullColumn(forceMoment))->times(0.5));
}
