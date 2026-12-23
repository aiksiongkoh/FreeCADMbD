#include "ContactFrameState.h"
#include "Units.h"
#include "EndFrame.h"
#include "MarkerFrameq.h"
#include "SpatialContainerFrame.h"
#include "PartFrame.h"
#include <algorithm>
#include <cmath>

using namespace MbD;
using namespace MbD::ContactDetail;

namespace {
    void checkValues(const std::vector<double>& values, size_t n) {
        if (values.size() != n || !std::all_of(values.begin(), values.end(), [](double x) { return std::isfinite(x); }))
            throw SimulationStoppingError("Contact parameters and derivatives must have the correct size and be finite.");
    }
    FColDsptr column(const ContactVector& v) { return std::make_shared<FullColumn<double>>(std::vector<double>{v[0], v[1], v[2]}); }
    ContactGeometryEvaluation checkedEvaluation(const ContactGeometry& geometry, const std::vector<double>& s) {
        checkValues(s,geometry.dimension());
        auto e = geometry.evaluate(s);
        const auto n = s.size();
        auto checkVector = [](const ContactVector& v) {
            for (double value : v)
                if (!std::isfinite(value)) throw SimulationStoppingError("Contact geometry derivatives must be finite.");
        };
        auto checkDimension = [n](size_t size) {
            if (size != n) throw SimulationStoppingError("Invalid contact geometry derivative dimension.");
        };
        checkVector(e.position);
        checkDimension(e.first.size()); checkDimension(e.second.size()); checkDimension(e.third.size());
        for (size_t i = 0; i < n; ++i) {
            checkVector(e.first[i]); checkDimension(e.second[i].size()); checkDimension(e.third[i].size());
            for (size_t j = 0; j < n; ++j) {
                checkVector(e.second[i][j]); checkDimension(e.third[i][j].size());
                for (size_t k = 0; k < n; ++k) checkVector(e.third[i][j][k]);
            }
        }
        if (n == 1 && (e.position[2] != 0 || e.first[0][2] != 0 || e.second[0][0][2] != 0 || e.third[0][0][0][2] != 0))
            throw SimulationStoppingError("Contact curve geometry must lie in the local XY plane.");
        const auto tangent = column(e.first[0]);
        const auto transverse = n == 1 ? column({0,0,1}) : column(e.first[1]);
        const auto speed = tangent->length(), area = tangent->cross(transverse)->length();
        if (!std::isfinite(speed) || speed <= 0 || !std::isfinite(area) || area <= 0)
            throw SimulationStoppingError("Singular contact geometry parameterization.");
        return e;
    }
}

ContactFrameState::ContactFrameState(EndFrame& frame, std::shared_ptr<const ContactGeometry> geometry,
                                   std::vector<double> parameters)
    : frame_(frame), geometry_(std::move(geometry)), parameters_(std::move(parameters)),
      rates_(parameters_.size(),0), accelerations_(parameters_.size(),0),
      evaluation_(parameters_.size())
{
    if (!geometry_ || (geometry_->dimension() != 1 && geometry_->dimension() != 2))
        throw SimulationStoppingError("Contact state requires one- or two-parameter geometry.");
    evaluation_ = checkedEvaluation(*geometry_,parameters_);
}
std::unique_ptr<ContactFrameState> ContactFrameState::nondimensionalized(const Units& units) const
{
    if (parameterIndex_ != SIZE_MAX)
        throw SimulationStoppingError("Convert contact geometry before equation numbering.");
    auto next = std::make_unique<ContactFrameState>(*this);
    if (units.length != 1.0 || units.time != 1.0 || units.mass != 1.0)
        next->geometry_ = geometry_->nondimensionalized(units);
    if (!next->geometry_ || next->geometry_->dimension() != sSize())
        throw SimulationStoppingError("Scaled contact geometry must preserve its parameter count.");

    const auto scaleRates = [&](std::vector<double>& values) {
        for (auto& value : values) {
            const double scaled = value * units.time;
            if (!std::isfinite(scaled) || (value != 0.0 && scaled == 0.0))
                throw SimulationStoppingError("Contact parameter derivative cannot be represented in solver units.");
            value = scaled;
        }
    };
    for (auto* rates : {&next->rates_, &next->acceptedRates_}) scaleRates(*rates);
    for (auto* accelerations : {&next->accelerations_, &next->acceptedAccelerations_}) {
        scaleRates(*accelerations);
        scaleRates(*accelerations);
    }
    next->evaluation_ = checkedEvaluation(*next->geometry_, parameters_);
    if (!acceptedParameters_.empty() && acceptedParameters_ != parameters_)
        checkedEvaluation(*next->geometry_, acceptedParameters_);
    return next;
}

void ContactFrameState::setParameters(const std::vector<double>& v) {
    checkValues(v, sSize());
    if (v == parameters_) return;
    auto next = checkedEvaluation(*geometry_,v);
    parameters_ = v;
    evaluation_ = std::move(next);
}
void ContactFrameState::setParameterRates(const std::vector<double>& v) { checkValues(v, sSize()); rates_ = v; }
void ContactFrameState::setParameterAccelerations(const std::vector<double>& v) { checkValues(v, sSize()); accelerations_ = v; }

std::vector<double> ContactFrameState::parameterScales() const {
    const auto& e = evaluation_;
    std::vector<double> scales;
    for (const auto& derivative : e.first) {
        const auto speed = column(derivative)->length();
        if (!std::isfinite(speed) || speed <= 0) throw SimulationStoppingError("Singular contact parameter scale.");
        scales.push_back(speed);
    }
    return scales;
}

void ContactFrameState::updateLocalFrame()
{
    const auto& e = evaluation_;
    auto tangent = column(e.first[0]);
    const auto length = tangent->length();
    if (!std::isfinite(length) || length <= 0) throw SimulationStoppingError("Singular contact tangent.");
    tangent = tangent->times(1 / length);
    auto transverse = sSize() == 1 ? std::make_shared<FullColumn<double>>(std::vector<double>{0, 0, 1}) : column(e.first[1]);
    auto normal = tangent->cross(transverse);
    const auto normalLength = normal->length();
    if (!std::isfinite(normalLength) || normalLength <= 0) throw SimulationStoppingError("Singular contact normal.");
    normal = normal->times(1 / normalLength);
    transverse = normal->cross(tangent);
    frame_.rmem = column(e.position);
    for (size_t i = 0; i < 3; ++i) {
        frame_.aAme->atijput(i, 0, tangent->at(i));
        frame_.aAme->atijput(i, 1, transverse->at(i));
        frame_.aAme->atijput(i, 2, normal->at(i));
    }

}

void ContactFrameState::prePosIC() { parameterIndex_ = SIZE_MAX; }
void ContactFrameState::prePosKine() { prePosIC(); }
void ContactFrameState::preStatic() { prePosIC(); std::fill(rates_.begin(), rates_.end(), 0); }
void ContactFrameState::preAccIC() { std::fill(accelerations_.begin(), accelerations_.end(), 0); }
void ContactFrameState::postPosIC() {
    acceptedParameters_ = parameters_; acceptedRates_ = rates_; acceptedAccelerations_ = accelerations_;
}
void ContactFrameState::postDynStep() { postPosIC(); }
void ContactFrameState::storeDynState() { /* The DAE integrator stores packed parameter history. */ }
void ContactFrameState::restoreAcceptedState() {
    parameters_ = acceptedParameters_; rates_ = acceptedRates_; accelerations_ = acceptedAccelerations_;
    evaluation_ = checkedEvaluation(*geometry_,parameters_);
    frame_.simUpdateAll();
}

void ContactFrameState::write(FColDsptr col, const std::vector<double>& values) const {
    if (parameterIndex_ == SIZE_MAX) return; // Registered geometry not participating in a contact.
    for (size_t i = 0; i < sSize(); ++i) col->atiput(parameterIndex_ + i, values[i]);
}
void ContactFrameState::read(FColDsptr col, std::vector<double>& values) {
    if (parameterIndex_ == SIZE_MAX) return;
    std::vector<double> next(sSize());
    for (size_t i = 0; i < sSize(); ++i) next[i] = col->at(parameterIndex_ + i);
    checkValues(next, sSize());
    if (&values == &parameters_) { setParameters(next); return; }
    values = std::move(next);
}
void ContactFrameState::fillqsu(FColDsptr c) { write(c, parameters_); }
void ContactFrameState::fillqsulam(FColDsptr c) { write(c, parameters_); }
void ContactFrameState::fillqsudot(FColDsptr c) { write(c, rates_); }
void ContactFrameState::fillqsuddotlam(FColDsptr c) { write(c, accelerations_); }
void ContactFrameState::fillpqsumu(FColDsptr c) { write(c, parameters_); }
void ContactFrameState::fillpqsumudot(FColDsptr c) { write(c, rates_); }
void ContactFrameState::setqsu(FColDsptr c) { read(c, parameters_); }
void ContactFrameState::setqsulam(FColDsptr c) { read(c, parameters_); }
void ContactFrameState::setqsudot(FColDsptr c) { read(c, rates_); }
void ContactFrameState::setqsudotlam(FColDsptr c) { read(c, rates_); }
void ContactFrameState::setqsuddotlam(FColDsptr c) { read(c, accelerations_); }
void ContactFrameState::setpqsumu(FColDsptr c) { read(c, parameters_); }
void ContactFrameState::setpqsumudot(FColDsptr c) { read(c, rates_); }
void ContactFrameState::setpqsumuddot(FColDsptr c) { read(c, accelerations_); }
void ContactFrameState::fillqsuWeights(DiagMatDsptr mat) {
    if (parameterIndex_ != SIZE_MAX)
        for (size_t i = 0; i < sSize(); ++i) mat->atiput(parameterIndex_ + i, 0);
}
void ContactFrameState::fillqsudotWeights(DiagMatDsptr mat) { fillqsuWeights(mat); }

std::vector<size_t> ContactFrameState::coordinateIndices() const {
    std::vector<size_t> indices;
    if (frame_.has_qX()) {
        for (size_t i = 0; i < 3; ++i) indices.push_back(frame_.iqX() + i);
        for (size_t i = 0; i < 4; ++i) indices.push_back(frame_.iqE() + i);
    }
    if (parameterIndex_ == SIZE_MAX) throw SimulationStoppingError("Contact parameters have not been numbered.");
    for (size_t i = 0; i < sSize(); ++i) indices.push_back(parameterIndex_ + i);
    return indices;
}
std::vector<double> ContactFrameState::coordinateRates() const {
    std::vector<double> result;
    if (frame_.has_qX()) {
        const auto support = dynamic_cast<PartFrame*>(frame_.markerFrame->getPartFrame());
        const auto x = support->getqXdot(); const auto e = support->qEdotState;
        for (size_t i = 0; i < 3; ++i) result.push_back(x->at(i));
        for (size_t i = 0; i < 4; ++i) result.push_back(e->at(i));
    }
    result.insert(result.end(), rates_.begin(), rates_.end());
    return result;
}
std::vector<double> ContactFrameState::coordinateAccelerations() const {
    std::vector<double> result;
    if (frame_.has_qX()) {
        const auto support = dynamic_cast<PartFrame*>(frame_.markerFrame->getPartFrame());
        const auto x = support->getqXddot(), e = support->getqEddot();
        for (size_t i = 0; i < 3; ++i) result.push_back(x->at(i));
        for (size_t i = 0; i < 4; ++i) result.push_back(e->at(i));
    }
    result.insert(result.end(), accelerations_.begin(), accelerations_.end());
    return result;
}

Frame ContactFrameState::differential(const std::vector<size_t>& columns) const
{
    const auto& e = evaluation_;
    const size_t n = columns.size();
    auto index = [&](size_t global) {
        auto it = std::find(columns.begin(), columns.end(), global);
        if (it == columns.end()) throw SimulationStoppingError("Missing contact coordinate column.");
        return size_t(it - columns.begin());
    };
    std::vector<size_t> si;
    for (size_t i = 0; i < sSize(); ++i) si.push_back(index(parameterIndex_ + i));
    auto local = [&](int derivative) {
        Vector r{Scalar(0,n), Scalar(0,n), Scalar(0,n)};
        for (size_t k = 0; k < 3; ++k) {
            r[k].value = derivative < 0 ? e.position[k] : e.first.at(derivative)[k];
            for (size_t i = 0; i < sSize(); ++i) {
                r[k].gradient[si[i]] = derivative < 0 ? e.first.at(i)[k] : e.second.at(derivative).at(i)[k];
                for (size_t j = 0; j < sSize(); ++j)
                    r[k].hessian[si[i]][si[j]] = derivative < 0 ? e.second.at(i).at(j)[k]
                        : e.third.at(derivative).at(i).at(j)[k];
            }
        }
        return r;
    };
    auto moving = dynamic_cast<MarkerFrameq*>(frame_.markerFrame);
    std::array<size_t,3> xi{};
    std::array<size_t,4> ei{};
    if (frame_.has_qX()) {
        for (size_t i = 0; i < 3; ++i) xi[i] = index(frame_.iqX()+i);
        for (size_t i = 0; i < 4; ++i) ei[i] = index(frame_.iqE()+i);
    }
    auto transform = [&](const Vector& v, bool point) {
        Vector r{Scalar(0,n), Scalar(0,n), Scalar(0,n)};
        for (size_t k = 0; k < 3; ++k) {
            if (point) {
                r[k].value = frame_.markerFrame->rOmO->at(k);
                if (frame_.has_qX()) {
                    r[k].gradient[xi[k]] = 1;
                    for (size_t i = 0; i < 4; ++i) {
                        r[k].gradient[ei[i]] = moving->prOmOpE->at(k)->at(i);
                        for (size_t j = 0; j < 4; ++j)
                            r[k].hessian[ei[i]][ei[j]] = moving->pprOmOpEpE->at(i)->at(j)->at(k);
                    }
                }
            }
            for (size_t axis = 0; axis < 3; ++axis) {
                Scalar a(frame_.markerFrame->aAOm->at(k)->at(axis), n);
                if (frame_.has_qX()) {
                    for (size_t i = 0; i < 4; ++i) {
                        a.gradient[ei[i]] = moving->pAOmpE->at(i)->at(k)->at(axis);
                        for (size_t j = 0; j < 4; ++j)
                            a.hessian[ei[i]][ei[j]] = moving->ppAOmpEpE->at(i)->at(j)->at(k)->at(axis);
                    }
                }
                r[k] = r[k] + a * v[axis];
            }
        }
        return r;
    };
    const auto tangent = unit(transform(local(0), false));
    const Vector z{Scalar(0,n), Scalar(0,n), Scalar(1,n)};
    const auto normal = unit(cross(tangent, transform(sSize() == 1 ? z : local(1), false)));
    return {transform(local(-1), true), tangent, cross(normal, tangent), normal};
}

FColDsptr ContactFrameState::contactVelocity() const {
    auto result = frame_.vOeO();
    const auto& e = evaluation_;
    for (size_t i = 0; i < sSize(); ++i)
        result->equalSelfPlus(frame_.markerFrame->aAOm->timesFullColumn(column(e.first[i]))->times(rates_[i]));
    return result;
}
