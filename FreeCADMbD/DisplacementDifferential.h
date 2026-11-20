#pragma once

#include "ContactDifferential.h"
#include "EndFrames.h"

namespace MbD {
    enum class DisplacementCoordinate { XI, EI, SI, XJ, EJ, SJ, XK, EK, SK };

    // Storage and block extraction shared by the parameterized displacement
    // objects. Columns denote physical coordinates, not independent I/J/K roles.
    class DisplacementDifferential {
    public:
        // I and J must have different supports; K may share either support.
        void frames(std::shared_ptr<EndFrame> i, std::shared_ptr<EndFrame> j,
                    std::shared_ptr<EndFrame> k = nullptr);
        void useEquationNumbers();
        bool numbered() const { return !columns_.empty(); }
        void update(ContactDetail::Vector components);
        const std::vector<size_t>& coordinateIndices() const { return columns_; }
        const ContactDetail::Scalar& component(size_t axis) const;
        FMatDsptr first(DisplacementCoordinate coordinate) const;
        FMatFColDsptr second(DisplacementCoordinate a, DisplacementCoordinate b) const;
        FMatDsptr secondComponent(size_t axis, DisplacementCoordinate a, DisplacementCoordinate b) const;
        std::vector<double> coordinateRates() const;
        std::vector<double> coordinateAccelerations() const;
    private:
        std::vector<size_t> blockIndices(DisplacementCoordinate coordinate) const;
        std::vector<double> values(bool accelerations) const;
        std::array<std::shared_ptr<EndFrame>,3> frames_;
        std::vector<size_t> columns_;
        ContactDetail::Vector components_{ContactDetail::Scalar(0,0),ContactDetail::Scalar(0,0),ContactDetail::Scalar(0,0)};
    };
}
