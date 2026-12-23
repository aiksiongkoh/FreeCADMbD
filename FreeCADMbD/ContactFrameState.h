#pragma once
#include "ContactGeometry.h"
#include "ContactDifferential.h"
#include "FullMatrix.h"
#include "DiagonalMatrix.h"

namespace MbD {
    class EndFrame;
    // Owned by one end frame. The backward frame reference is non-owning.
    class ContactFrameState {
    public:
        ContactFrameState(EndFrame& frame, std::shared_ptr<const ContactGeometry> geometry,
                          std::vector<double> parameters);
        void updateLocalFrame();
        std::unique_ptr<ContactFrameState> nondimensionalized(const Units& units) const;

        size_t sSize() const { return parameters_.size(); }
        std::shared_ptr<const ContactGeometry> geometry() const { return geometry_; }
        size_t parameterIndex() const { return parameterIndex_; }
        void parameterIndex(size_t index) { parameterIndex_ = index; }
        const std::vector<double>& parameters() const { return parameters_; }
        const std::vector<double>& parameterRates() const { return rates_; }
        const std::vector<double>& parameterAccelerations() const { return accelerations_; }
        std::vector<double> parameterScales() const;
        void setParameters(const std::vector<double>& values);
        void setParameterRates(const std::vector<double>& values);
        void setParameterAccelerations(const std::vector<double>& values);

        void prePosIC();
        void prePosKine();
        void preStatic();
        void preAccIC();
        void postPosIC();
        void postDynStep();
        void storeDynState();
        void restoreAcceptedState();

        void fillqsu(FColDsptr col);
        void fillqsulam(FColDsptr col);
        void fillqsudot(FColDsptr col);
        void fillqsuddotlam(FColDsptr col);
        void fillpqsumu(FColDsptr col);
        void fillpqsumudot(FColDsptr col);
        void setqsu(FColDsptr col);
        void setqsulam(FColDsptr col);
        void setqsudot(FColDsptr col);
        void setqsudotlam(FColDsptr col);
        void setqsuddotlam(FColDsptr col);
        void setpqsumu(FColDsptr col);
        void setpqsumudot(FColDsptr col);
        void setpqsumuddot(FColDsptr col);
        // Parameter directions have zero physical mass and zero projection weight.
        void fillqsuWeights(DiagMatDsptr mat);
        void fillqsudotWeights(DiagMatDsptr mat);


        FColDsptr contactVelocity() const;
        std::vector<size_t> coordinateIndices() const;
        std::vector<double> coordinateRates() const;
        std::vector<double> coordinateAccelerations() const;
        ContactDetail::Frame differential(const std::vector<size_t>& columns) const;
    private:
        EndFrame& frame_;
        std::shared_ptr<const ContactGeometry> geometry_;
        std::vector<double> parameters_, rates_, accelerations_;
        void write(FColDsptr col, const std::vector<double>& values) const;
        void read(FColDsptr col, std::vector<double>& values);
        size_t parameterIndex_ = SIZE_MAX;
        std::vector<double> acceptedParameters_, acceptedRates_, acceptedAccelerations_;
        ContactGeometryEvaluation evaluation_;
    };
}
