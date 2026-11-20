#pragma once
#include "EndFrame.h"

namespace MbD {
    // Stationary support with a parameterized contact location.
    class EndFrames : public EndFrame {
    public:
        // Selects the stationary or moving specialization from the marker.
        static EndFrmsptr With(MkrFrmsptr marker,
            std::shared_ptr<const ContactGeometry> geometry, std::vector<double> parameters);
        void initializeGlobally() override { simUpdateAll(); }
        void postDynOutput() override { simUpdateAll(); }
    };
}
