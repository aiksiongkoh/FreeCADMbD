#include "TranslationConstraintIesJeqs.h"
#include "DispIesJeqsKes.h"
#include "EndFrames.h"
#include "EndFrameqs.h"

using namespace MbD;

std::shared_ptr<TranslationConstraintIesJeqs> TranslationConstraintIesJeqs::With(EndFrmsptr i, EndFrmsptr j, size_t axis)
{
    auto result = std::make_shared<TranslationConstraintIesJeqs>(i,j,axis);
    result->initialize();
    return result;
}

void TranslationConstraintIesJeqs::initialize()
{
    if (!eFrmI || !eFrmJ || axisI > 2 || !eFrmI->has_s() || !eFrmJ->has_s() ||
        eFrmI->has_qX() != false || eFrmJ->has_qX() != true)
        throw SimulationStoppingError("TranslationConstraintIesJeqs received incompatible frames or axis.");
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

void TranslationConstraintIesJeqs::initializeGlobally()
{
    TranslationConstraintIeJe::initializeGlobally();
    simUpdateAll();
}

void TranslationConstraintIesJeqs::simUpdateAll()
{
    dispIeJeO->simUpdateAll();
    riIeJeIe->dispIeJeIe->simUpdateAll();
    if (parameters_.useEquationNumbers()) {
        const auto displacement = std::dynamic_pointer_cast<DispIesJeqsKes>(riIeJeIe->dispIeJeIe);
        if (!displacement || displacement->coordinateIndices() != parameters_.coordinateIndices())
            throw SimulationStoppingError("Translation constraint requires a matching parameterized displacement.");
        // K=I: the displacement already combines endpoint and reference-frame
        // derivatives in the same physical columns; do not add a second K block.
        parameters_.update(displacement->component(axisI));
        TranslationConstraintIeJeq::simUpdateAll();
    }
    else TranslationConstraintIeJe::simUpdateAll();
}

void TranslationConstraintIesJeqs::useEquationNumbers()
{
    TranslationConstraintIeJeq::useEquationNumbers();
    riIeJeIe->dispIeJeIe->useEquationNumbers();
    simUpdateAll();
}

void TranslationConstraintIesJeqs::fillPosICError(FColDsptr col)
{
    parameters_.addResidual(col,lam);
    TranslationConstraintIeJeq::fillPosICError(col);
}

void TranslationConstraintIesJeqs::fillPosICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,true);
    TranslationConstraintIeJeq::fillPosICJacob(mat);
}

void TranslationConstraintIesJeqs::fillPosKineJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,false);
    TranslationConstraintIeJeq::fillPosKineJacob(mat);
}

void TranslationConstraintIesJeqs::fillVelICJacob(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,true,false);
    TranslationConstraintIeJeq::fillVelICJacob(mat);
}

void TranslationConstraintIesJeqs::fillAccICIterError(FColDsptr col)
{
    parameters_.addAccelerationError(col,iG,lam);
    TranslationConstraintIeJeq::fillAccICIterError(col);
}

void TranslationConstraintIesJeqs::fillpFpy(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,true,false,true);
    TranslationConstraintIeJeq::fillpFpy(mat);
}

void TranslationConstraintIesJeqs::fillpFpydot(SpMatDsptr mat)
{
    parameters_.addJacobian(mat,iG,lam,false,true,false);
    TranslationConstraintIeJeq::fillpFpydot(mat);
}

void TranslationConstraintIesJeqs::addToJointForceJ(FColDsptr col)
{
    auto forceI = FullColumn<double>::With(3,0);
    TranslationConstraintIeJeq::addToJointForceI(forceI);
    col->equalSelfMinus(forceI);
}

void TranslationConstraintIesJeqs::addToJointTorqueJ(FColDsptr col)
{
    auto force = FullColumn<double>::With(3,0);
    addToJointForceJ(force);
    const auto generalized = pGpEJ->transpose()->times(lam);
    const auto forceMoment = eFrmJ->getprOeOpE()->transposeTimesFullColumn(force);
    col->equalSelfPlus(eFrmJ->aBOp()->timesFullColumn(
        generalized->minusFullColumn(forceMoment))->times(0.5));
}
