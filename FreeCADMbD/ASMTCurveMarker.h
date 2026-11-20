#pragma once
#include "ASMTMarker.h"

namespace MbD {
    class ASMTCurveMarker : public ASMTMarker {
    public:
        static std::shared_ptr<ASMTCurveMarker> With();
        void parseASMT(std::vector<std::string>& lines) override;
        void createMbD() override;
        void storeOnLevel(std::ofstream& os, size_t level) override;
        std::string reportComparisonWith(std::shared_ptr<ASMTItem> other) override;
        double parameter = 0;
    };
}
