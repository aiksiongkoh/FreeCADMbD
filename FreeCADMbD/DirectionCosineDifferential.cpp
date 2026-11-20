#include "DirectionCosineDifferential.h"
#include "EndFrames.h"
#include "EndFrameqs.h"
#include <algorithm>

using namespace MbD;

void DirectionCosineDifferential::frames(EndFrmsptr i, EndFrmsptr j, bool movingI, bool movingJ)
{
    if (!i || !j || !i->has_s() || !j->has_s())
        throw SimulationStoppingError("Parameterized direction cosine requires two contact frames.");
    if (i->has_qX() != movingI || j->has_qX() != movingJ)
        throw SimulationStoppingError("Incompatible stationary/moving direction-cosine frames.");
    const auto supported = [](const EndFrmsptr& frame) {
        return frame->has_qX() ? bool(std::dynamic_pointer_cast<EndFrameqs>(frame))
                              : bool(std::dynamic_pointer_cast<EndFrames>(frame));
    };
    if (!supported(i) || !supported(j))
        throw SimulationStoppingError("Unsupported parameterized direction-cosine frame type.");
    if (i->root() != j->root())
        throw SimulationStoppingError("Direction-cosine frames must belong to the same system.");
    if (i->getPartFrame() == j->getPartFrame())
        throw SimulationStoppingError("Parameterized direction-cosine frames must have different supports.");
    frames_ = {std::move(i),std::move(j)};
    columns_.clear();
}

ContactDetail::Scalar DirectionCosineDifferential::differential(
    const std::vector<size_t>& columns, size_t axisI, size_t axisJ) const
{
    if (axisI > 2 || axisJ > 2)
        throw SimulationStoppingError("Direction-cosine axes must be 0, 1, or 2.");
    const auto i = frames_[0]->differential(columns), j = frames_[1]->differential(columns);
    const auto axis = [](const ContactDetail::Frame& frame, size_t index) -> const ContactDetail::Vector& {
        return index == 0 ? frame.tangent : index == 1 ? frame.transverse : frame.normal;
    };
    return ContactDetail::dot(axis(i,axisI),axis(j,axisJ));
}

void DirectionCosineDifferential::update(size_t axisI, size_t axisJ)
{
    columns_.clear();
    for (const auto& frame : frames_) {
        if (frame->parameterIndex() == SIZE_MAX ||
            (frame->has_qX() && (frame->iqX() == SIZE_MAX || frame->iqE() == SIZE_MAX))) {
            columns_.clear();
            return;
        }
        for (auto column : frame->coordinateIndices())
            if (std::find(columns_.begin(),columns_.end(),column) == columns_.end()) columns_.push_back(column);
    }
    component_ = differential(columns_,axisI,axisJ);
}

const ContactDetail::Scalar& DirectionCosineDifferential::component() const
{
    if (!numbered()) throw SimulationStoppingError("Number contact coordinates before requesting direction-cosine derivatives.");
    return component_;
}

std::vector<size_t> DirectionCosineDifferential::blockIndices(DirectionCosineCoordinate coordinate) const
{
    const auto value = static_cast<size_t>(coordinate);
    if (value > 3) throw SimulationStoppingError("Invalid direction-cosine coordinate block.");
    const auto& frame = frames_[value/2];
    const bool parameter = value%2 != 0;
    if (!parameter && !frame->has_qX()) return {};
    component(); // Require a current, numbered cache.
    const auto start = parameter ? frame->parameterIndex() : frame->iqE();
    const auto count = parameter ? frame->sSize() : 4;
    std::vector<size_t> result;
    for (size_t k = 0; k < count; ++k) {
        const auto found = std::find(columns_.begin(),columns_.end(),start+k);
        if (found == columns_.end()) throw SimulationStoppingError("Stale direction-cosine equation numbering.");
        result.push_back(size_t(found-columns_.begin()));
    }
    return result;
}

FRowDsptr DirectionCosineDifferential::first(DirectionCosineCoordinate coordinate) const
{
    const auto indices = blockIndices(coordinate);
    if (indices.empty()) return nullptr;
    auto result = FullRow<double>::With(indices.size());
    for (size_t k = 0; k < indices.size(); ++k) result->atiput(k,component().gradient.at(indices[k]));
    return result;
}

FMatDsptr DirectionCosineDifferential::second(DirectionCosineCoordinate a, DirectionCosineCoordinate b) const
{
    const auto ai = blockIndices(a), bi = blockIndices(b);
    if (ai.empty() || bi.empty()) return nullptr;
    auto result = FullMatrix<double>::With(ai.size(),bi.size());
    for (size_t i = 0; i < ai.size(); ++i)
        for (size_t j = 0; j < bi.size(); ++j)
            result->atijput(i,j,component().hessian.at(ai[i]).at(bi[j]));
    return result;
}
