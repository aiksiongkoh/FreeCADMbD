#include "ContactParameterConstraint.h"
#include "EndFrame.h"
#include "SparseMatrix.h"
#include <algorithm>

using namespace MbD;

void ContactParameterConstraint::frames(EndFrmsptr i, EndFrmsptr j)
{
    frames_ = {std::move(i),std::move(j)};
    columns_.clear();
    parameter_.clear();
    ready_ = false;
}

bool ContactParameterConstraint::useEquationNumbers()
{
    ready_ = false;
    columns_.clear();
    parameter_.clear();
    for (const auto& frame : frames_) {
        if (frame->parameterIndex() == SIZE_MAX ||
            (frame->has_qX() && (frame->iqX() == SIZE_MAX || frame->iqE() == SIZE_MAX))) {
            columns_.clear();
            return false;
        }
        for (auto column : frame->coordinateIndices())
            if (std::find(columns_.begin(),columns_.end(),column) == columns_.end()) columns_.push_back(column);
    }
    parameter_.resize(columns_.size(),false);
    for (size_t a = 0; a < columns_.size(); ++a)
        for (const auto& frame : frames_)
            if (columns_[a] >= frame->parameterIndex() &&
                columns_[a]-frame->parameterIndex() < frame->sSize()) parameter_[a] = true;
    return true;
}

void ContactParameterConstraint::update(ContactDetail::Scalar differential)
{
    ready_ = false;
    const auto n = columns_.size();
    if (n == 0 || differential.gradient.size() != n || differential.hessian.size() != n ||
        std::any_of(differential.hessian.begin(),differential.hessian.end(),
                    [n](const auto& row) { return row.size() != n; }))
        throw SimulationStoppingError("Contact constraint differential does not match its equation columns.");
    differential_ = std::move(differential);
    ready_ = true;
}

void ContactParameterConstraint::requireNumbered() const
{
    if (!ready_ || columns_.empty())
        throw SimulationStoppingError("Number and update contact coordinates before assembling a parameterized constraint.");
}

void ContactParameterConstraint::addResidual(FColDsptr col, double multiplier) const
{
    requireNumbered();
    for (size_t a = 0; a < columns_.size(); ++a)
        if (parameter_[a]) col->atiplusNumber(columns_[a],multiplier*differential_.gradient[a]);
}

void ContactParameterConstraint::addJacobian(SpMatDsptr mat, size_t equation, double multiplier,
                                             bool row, bool transpose, bool hessian) const
{
    requireNumbered();
    for (size_t a = 0; a < columns_.size(); ++a) {
        if (parameter_[a]) {
            if (row) mat->atijplusNumber(equation,columns_[a],differential_.gradient[a]);
            if (transpose) mat->atijplusNumber(columns_[a],equation,differential_.gradient[a]);
        }
        if (hessian)
            for (size_t b = 0; b < columns_.size(); ++b)
                if (parameter_[a] || parameter_[b])
                    mat->atijplusNumber(columns_[a],columns_[b],multiplier*differential_.hessian[a][b]);
    }
}

std::vector<double> ContactParameterConstraint::coordinateValues(bool accelerations) const
{
    std::vector<double> result(columns_.size());
    for (const auto& frame : frames_) {
        const auto indices = frame->coordinateIndices();
        const auto values = accelerations ? frame->coordinateAccelerations() : frame->coordinateRates();
        for (size_t a = 0; a < indices.size(); ++a) {
            const auto found = std::find(columns_.begin(),columns_.end(),indices[a]);
            if (found == columns_.end()) throw SimulationStoppingError("Stale contact constraint equation numbering.");
            result[size_t(found-columns_.begin())] = values[a];
        }
    }
    return result;
}

void ContactParameterConstraint::addAccelerationError(FColDsptr col, size_t equation, double multiplier) const
{
    requireNumbered();
    addResidual(col,multiplier);
    const auto rates = coordinateValues(false), accelerations = coordinateValues(true);
    double sum = 0;
    for (size_t a = 0; a < columns_.size(); ++a) {
        if (parameter_[a]) sum += differential_.gradient[a]*accelerations[a];
        for (size_t b = 0; b < columns_.size(); ++b)
            if (parameter_[a] || parameter_[b]) sum += rates[a]*differential_.hessian[a][b]*rates[b];
    }
    col->atiplusNumber(equation,sum);
}
