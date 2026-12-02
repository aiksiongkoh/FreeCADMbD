#pragma once

#include "EndFrame.h"

namespace MbD {
    // Coordinate-role differentiation for total displacement/orientation rates.
    // Uses private local derivative columns; never changes equation numbering.
    class TotalVectorRateDifferential {
    public:
        TotalVectorRateDifferential(EndFrmsptr i, EndFrmsptr j, EndFrmsptr k = nullptr);
        EndFrmsptr referenceFrame() const { return roles_[2].frame; }
        void updateDisplacement();
        void updateOrientation();
        FColDsptr value() const;
        // role: I/J/K = 0/1/2; block: X/E/S = 0/1/2.
        FMatDsptr block(size_t role, size_t block, bool rate = false) const;
        FMatDsptr bodyBlock(SpatialContainerFrame* body, size_t block, bool rate = false) const;
    private:
        struct Role { EndFrmsptr frame; size_t offset; };
        using Matrix = std::array<ContactDetail::Vector,3>;
        struct FrameJet { ContactDetail::Vector position; Matrix rotation; };
        FrameJet frameJet(const Role& role) const;
        std::vector<double> rates() const;
        void storeDisplacement(const ContactDetail::Vector& displacement);
        void storeOrientation(const Matrix& rotation);
        std::array<Role,3> roles_;
        size_t n_;
        FColDsptr value_;
        std::array<std::vector<double>,3> coordinateJacobian_, rateJacobian_;
    };
}
