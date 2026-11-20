#pragma once
#include "EndFrameq.h"

namespace MbD {
    // Legacy following-frame type. q-dependent frame behavior comes from EndFrameq.
    class EndFrameccq : public EndFrameq {
    public:
        EndFrameccq() = default;
        explicit EndFrameccq(const std::string& str) : EndFrameq(str) {}
        static std::shared_ptr<EndFrameccq> With();
        static std::shared_ptr<EndFrameccq> With(const std::string& str);
        EndFrmsptr followEndFrame(EndFrmsptr frame) override;
        void setTargetFrame(EndFrmsptr frame) override;
        EndFrmsptr targetFrame;
    };
}