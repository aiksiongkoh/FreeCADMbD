#include "EndFrames.h"
#include "EndFrameqs.h"
#include "MarkerFrameq.h"
#include "SpatialContainerFrame.h"
#include <algorithm>

using namespace MbD;

EndFrmsptr EndFrames::With(MkrFrmsptr marker,
    std::shared_ptr<const ContactGeometry> geometry, std::vector<double> parameters)
{
    if (!marker || !marker->getPartFrame() || !geometry || (geometry->dimension() != 1 && geometry->dimension() != 2))
        throw SimulationStoppingError("Contact frame requires a marker and one- or two-parameter geometry.");
    const auto& registered = *marker->getPartFrame()->markerFrames;
    if (!marker->root() || std::find(registered.begin(),registered.end(),marker) == registered.end())
        throw SimulationStoppingError("Register the contact marker with its system support before creating a contact frame.");

    EndFrmsptr frame;
    if (marker->has_qX()) {
        if (!std::dynamic_pointer_cast<MarkerFrameq>(marker))
            throw SimulationStoppingError("Moving contact support requires MarkerFrameq.");
        frame = std::make_shared<EndFrameqs>();
    }
    else frame = std::make_shared<EndFrames>();
    frame->initialize();
    frame->setMarkerFrame(marker.get());
    frame->contactState_ = std::make_unique<ContactFrameState>(*frame,std::move(geometry),std::move(parameters));
    frame->EndFrame::simUpdateAll(); // Body derivative caches are initialized later.
    frame->postPosIC();
    marker->addEndFrame(frame);
    return frame;
}
