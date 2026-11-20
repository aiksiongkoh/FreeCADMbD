#pragma once

#include "ContactDifferential.h"
#include "EndFrame.h"
#include "FullRow.h"

namespace MbD {
    enum class DirectionCosineCoordinate { EI, SI, EJ, SJ };

    // Owns the scalar derivative cache; frames own their contact geometry/state.
    class DirectionCosineDifferential {
    public:
        void frames(EndFrmsptr i, EndFrmsptr j, bool movingI, bool movingJ);
        void update(size_t axisI, size_t axisJ);
        bool numbered() const { return !columns_.empty(); }
        const std::vector<size_t>& coordinateIndices() const { return columns_; }
        const ContactDetail::Scalar& component() const;
        ContactDetail::Scalar differential(const std::vector<size_t>& columns, size_t axisI, size_t axisJ) const;
        FRowDsptr first(DirectionCosineCoordinate coordinate) const;
        FMatDsptr second(DirectionCosineCoordinate a, DirectionCosineCoordinate b) const;
    private:
        std::vector<size_t> blockIndices(DirectionCosineCoordinate coordinate) const;
        std::array<EndFrmsptr,2> frames_;
        std::vector<size_t> columns_;
        ContactDetail::Scalar component_{0,0};
    };
}
