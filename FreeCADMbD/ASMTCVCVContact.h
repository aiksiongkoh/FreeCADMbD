#pragma once
#include "ASMTContact.h"

namespace MbD {
    class ASMTCVCVContact : public ASMTContact {
    public:
        static std::shared_ptr<ASMTCVCVContact> With();
        void parseASMT(std::vector<std::string>& lines) override;
        std::shared_ptr<ConstraintSet> mbdClassNew() override;
        void storeOnLevel(std::ofstream& os, size_t level) override;
    };
}
