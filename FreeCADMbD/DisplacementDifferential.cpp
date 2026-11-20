#include "DisplacementDifferential.h"
#include <algorithm>

using namespace MbD;

void DisplacementDifferential::frames(std::shared_ptr<EndFrame> i, std::shared_ptr<EndFrame> j,
                                    std::shared_ptr<EndFrame> k)
{
    if (i && j && i->getPartFrame() == j->getPartFrame())
        throw SimulationStoppingError("Parameterized displacement frames I and J must belong to different bodies.");
    frames_ = {std::move(i),std::move(j),std::move(k)};
}

void DisplacementDifferential::useEquationNumbers()
{
    columns_.clear();
    for (const auto& frame : frames_) {
        if (!frame) continue;
        if (frame->parameterIndex() == SIZE_MAX
            || (frame->has_qX() && (frame->iqX() == SIZE_MAX || frame->iqE() == SIZE_MAX))) {
            // A registered displacement can outlive a removed contact.
            columns_.clear();
            return;
        }
        for (auto column : frame->coordinateIndices())
            if (std::find(columns_.begin(),columns_.end(),column) == columns_.end()) columns_.push_back(column);
    }
}

void DisplacementDifferential::update(ContactDetail::Vector components)
{
    for (const auto& component : components)
        if (component.gradient.size() != columns_.size())
            throw SimulationStoppingError("Displacement derivative columns do not match equation numbering.");
    components_ = std::move(components);
}

const ContactDetail::Scalar& DisplacementDifferential::component(size_t axis) const
{
    if (!numbered()) throw SimulationStoppingError("Number displacement coordinates before requesting derivatives.");
    return components_.at(axis);
}

std::vector<size_t> DisplacementDifferential::blockIndices(DisplacementCoordinate coordinate) const
{
    const auto value = static_cast<size_t>(coordinate);
    if (value > static_cast<size_t>(DisplacementCoordinate::SK))
        throw SimulationStoppingError("Invalid displacement coordinate block.");
    const auto& frame = frames_.at(value/3);
    if (!frame) return {};
    const auto kind = value%3;
    if (kind != 2 && !frame->has_qX()) return {};
    if (!numbered()) throw SimulationStoppingError("Number displacement coordinates before requesting derivatives.");
    const auto start = kind == 0 ? frame->iqX() : kind == 1 ? frame->iqE() : frame->parameterIndex();
    const auto count = kind == 0 ? 3 : kind == 1 ? 4 : frame->sSize();
    std::vector<size_t> result;
    for (size_t i = 0; i < count; ++i) {
        const auto found = std::find(columns_.begin(),columns_.end(),start+i);
        if (found == columns_.end()) throw SimulationStoppingError("Stale displacement equation numbering.");
        result.push_back(size_t(found-columns_.begin()));
    }
    return result;
}

FMatDsptr DisplacementDifferential::first(DisplacementCoordinate coordinate) const
{
    const auto indices = blockIndices(coordinate);
    if (indices.empty()) return nullptr; // Existing fixed-frame derivative convention.
    auto result = FullMatrix<double>::With(3,indices.size());
    for (size_t axis = 0; axis < 3; ++axis)
        for (size_t i = 0; i < indices.size(); ++i)
            result->atijput(axis,i,component(axis).gradient.at(indices[i]));
    return result;
}

FMatFColDsptr DisplacementDifferential::second(DisplacementCoordinate a, DisplacementCoordinate b) const
{
    const auto ai = blockIndices(a), bi = blockIndices(b);
    if (ai.empty() || bi.empty()) return nullptr;
    auto result = std::make_shared<FullMatrix<FColDsptr>>(ai.size(),bi.size());
    for (size_t i = 0; i < ai.size(); ++i)
        for (size_t j = 0; j < bi.size(); ++j) {
            auto value = FullColumn<double>::With(3);
            for (size_t axis = 0; axis < 3; ++axis) value->atiput(axis,component(axis).hessian.at(ai[i]).at(bi[j]));
            result->atijput(i,j,value);
        }
    return result;
}

FMatDsptr DisplacementDifferential::secondComponent(size_t axis, DisplacementCoordinate a,
                                                DisplacementCoordinate b) const
{
    const auto ai = blockIndices(a), bi = blockIndices(b);
    if (ai.empty() || bi.empty()) return nullptr;
    auto result = FullMatrix<double>::With(ai.size(),bi.size());
    const auto& hessian = component(axis).hessian;
    for (size_t i = 0; i < ai.size(); ++i)
        for (size_t j = 0; j < bi.size(); ++j) result->atijput(i,j,hessian.at(ai[i]).at(bi[j]));
    return result;
}

std::vector<double> DisplacementDifferential::values(bool accelerations) const
{
    if (!numbered()) throw SimulationStoppingError("Number displacement coordinates before requesting rates.");
    std::vector<double> result(columns_.size());
    for (const auto& frame : frames_) {
        if (!frame) continue;
        const auto indices = frame->coordinateIndices();
        const auto values = accelerations ? frame->coordinateAccelerations() : frame->coordinateRates();
        for (size_t i = 0; i < indices.size(); ++i) {
            const auto found = std::find(columns_.begin(),columns_.end(),indices[i]);
            if (found == columns_.end()) throw SimulationStoppingError("Stale displacement equation numbering.");
            result[size_t(found-columns_.begin())] = values[i];
        }
    }
    return result;
}
std::vector<double> DisplacementDifferential::coordinateRates() const { return values(false); }
std::vector<double> DisplacementDifferential::coordinateAccelerations() const { return values(true); }
