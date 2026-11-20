#include "EndFrameccq.h"
#include "SimulationStoppingError.h"

using namespace MbD;

std::shared_ptr<EndFrameccq> EndFrameccq::With()
{
    auto frame = std::make_shared<EndFrameccq>();
    frame->initialize();
    return frame;
}
std::shared_ptr<EndFrameccq> EndFrameccq::With(const std::string& name)
{
    auto frame = std::make_shared<EndFrameccq>(name);
    frame->initialize();
    return frame;
}
EndFrmsptr EndFrameccq::followEndFrame(EndFrmsptr)
{
    throw SimulationStoppingError("Following end-frame kinematics is not implemented.");
}
void EndFrameccq::setTargetFrame(EndFrmsptr)
{
    throw SimulationStoppingError("Following end-frame kinematics is not implemented.");
}