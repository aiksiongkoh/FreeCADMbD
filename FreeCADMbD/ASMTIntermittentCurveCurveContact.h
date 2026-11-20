#pragma once

#include "ASMTContact.h"
#include <optional>

namespace MbD {
    // Intermittent, frictionless contact between two dedicated curve markers.
    // Geometry and initial curve parameters belong to their reference curves/markers.
    class ASMTIntermittentCurveCurveContact : public ASMTContact {
    public:
        static std::shared_ptr<ASMTIntermittentCurveCurveContact> With();
        void parseASMT(std::vector<std::string>& lines) override;
        std::shared_ptr<ConstraintSet> mbdClassNew() override;
        void storeOnLevel(std::ofstream& os, size_t level) override;
        std::string reportComparisonWith(std::shared_ptr<ASMTItem> other) override;

        bool initiallyInContact() const { return initiallyInContact_; }
        void initiallyInContact(bool value) { initiallyInContact_ = value; }
        const std::optional<double>& coefficientOfRestitution() const { return restitution_; }
        // Unset restitution preserves the solver's detection-only operation.
        void coefficientOfRestitution(std::optional<double> value);
    private:
        bool initiallyInContact_ = true;
        std::optional<double> restitution_;
    };
}
