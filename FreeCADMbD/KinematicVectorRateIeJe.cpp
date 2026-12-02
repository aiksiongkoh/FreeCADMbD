#include "KinematicVectorRateIeJe.h"
#include "EndFrame.h"

using namespace MbD;

namespace {
    template<class First, class Second>
    FMatDsptr derivativeForBody(SpatialContainerFrame* body, EndFrmsptr i, EndFrmsptr j,
                               First first, Second second)
    {
        FMatDsptr answer;
        if (i->has_qX() && i->getPartFrame() == body) answer = first();
        if (j->has_qX() && j->getPartFrame() == body) {
            auto term = second();
            if (term) answer = answer ? answer->plusFullMatrix(term) : term;
        }
        return answer;
    }
}

bool KinematicVectorRateIeJe::isKineIJ() { return false; }
bool KinematicVectorRateIeJe::isKinedotIJ() { return true; }

FMatDsptr KinematicVectorRateIeJe::getpVectorpX(SpatialContainerFrame* body)
{
    return derivativeForBody(body,eFrmI,eFrmJ,[&] { return getpVectorpXI(); },[&] { return getpVectorpXJ(); });
}

FMatDsptr KinematicVectorRateIeJe::getpVectorpE(SpatialContainerFrame* body)
{
    return derivativeForBody(body,eFrmI,eFrmJ,[&] { return getpVectorpEI(); },[&] { return getpVectorpEJ(); });
}

FMatDsptr KinematicVectorRateIeJe::getpVectorpXdot(SpatialContainerFrame* body)
{
    return derivativeForBody(body,eFrmI,eFrmJ,[&] { return getpVectorpXdotI(); },[&] { return getpVectorpXdotJ(); });
}

FMatDsptr KinematicVectorRateIeJe::getpVectorpEdot(SpatialContainerFrame* body)
{
    return derivativeForBody(body,eFrmI,eFrmJ,[&] { return getpVectorpEdotI(); },[&] { return getpVectorpEdotJ(); });
}
