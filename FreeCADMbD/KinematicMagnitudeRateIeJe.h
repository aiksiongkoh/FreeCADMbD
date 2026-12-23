#pragma once

#include "KinematicScalarRateIeJe.h"
#include "KinematicVectorRateIeJe.h"

namespace MbD {
    // Magnitude of an owned material velocity or angular-velocity vector.
    // At zero magnitude the first derivative is defined as zero, matching the
    // legacy solver convention. Higher partials retain the base-class contract.
    class KinematicMagnitudeRateIeJe : public KinematicScalarRateIeJe {
    public:
        explicit KinematicMagnitudeRateIeJe(std::shared_ptr<KinematicVectorRateIeJe> vector);
        static std::shared_ptr<KinematicMagnitudeRateIeJe> With(std::shared_ptr<KinematicVectorRateIeJe> vector);
        void initialize() override;
        void initializeLocally() override;
        void initializeGlobally() override;
        void simUpdateAll() override;
        double value() override;
        FRowDsptr pvaluepX(SpatialContainerFrame* body) override;
        FRowDsptr pvaluepE(SpatialContainerFrame* body) override;
        FRowDsptr pvaluepXdot(SpatialContainerFrame* body) override;
        FRowDsptr pvaluepEdot(SpatialContainerFrame* body) override;
        FRowDsptr pvaluepXI() override;
        FRowDsptr pvaluepEI() override;
        FRowDsptr pvaluepXJ() override;
        FRowDsptr pvaluepEJ() override;
        FRowDsptr pvaluepEK() override;
        FRowDsptr pvaluepXdotI() override;
        FRowDsptr pvaluepXdotJ() override;
        FRowDsptr pvaluepEdotI() override;
        FRowDsptr pvaluepEdotJ() override;
        FRowDsptr pvaluepEdotK() override;
    private:
        void requireCurrentResult() const;
        FRowDsptr projected(FMatDsptr jacobian) const;
        std::shared_ptr<KinematicVectorRateIeJe> vector_;
        FColDsptr direction_;
        double magnitude_ = 0;
        bool current_ = false;
    };
}
