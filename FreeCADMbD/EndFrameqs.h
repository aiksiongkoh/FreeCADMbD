#pragma once
#include "EndFrameq.h"

namespace MbD {
    // Body-dependent contact frame; state and geometry are composed in EndFrame.
    class EndFrameqs : public EndFrameq {
    public:
        void postDynOutput() override { simUpdateAll(); }
        void initializeGlobally() override {
            EndFrame::simUpdateAll();
            EndFrameq::initializeGlobally();
        }
        void simUpdateAll() override {
            EndFrameq::simUpdateAll();
            // Unlike a fixed offset, contact position and orientation depend on s.
            EndFrameq::initializeGlobally();
        }
    };
}
