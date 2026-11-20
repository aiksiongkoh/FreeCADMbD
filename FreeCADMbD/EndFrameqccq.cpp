#include "EndFrameqccq.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<EndFrameqccq> EndFrameqccq::With()
{
    auto inst = std::make_shared<EndFrameqccq>();
    inst->initialize();
    return inst;
}

void EndFrameqccq::setTargetFrame(EndFrmsptr targetFrm)
{
    throw SimulationStoppingError("Following end-frame kinematics is not implemented.");
}
