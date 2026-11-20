#include "CVCVContact.h"
#include "DirectionCosineConstraintIeJe.h"
#include "System.h"
#include <algorithm>
#include <array>
#include <cmath>

using namespace MbD;

namespace {
    void validateFrames(const EndFrmsptr& i, const EndFrmsptr& j) {
        if (!i || !j || i == j || i->sSize() != 1 || j->sSize() != 1)
            throw SimulationStoppingError("Curve-curve contact requires two distinct curve frames.");
        if (i->getPartFrame() == j->getPartFrame())
            throw SimulationStoppingError("Contact frames must have different supporting bodies.");
        if (!i->root() || i->root() != j->root())
            throw SimulationStoppingError("Contact frames must belong to the same system.");
    }
}

std::shared_ptr<CVCVContact> CVCVContact::With() {
    auto joint = std::make_shared<CVCVContact>();
    joint->initialize();
    return joint;
}

std::shared_ptr<CVCVContact> CVCVContact::With(const std::string& name) {
    auto joint = With();
    joint->name = name;
    return joint;
}

std::shared_ptr<CVCVContact> CVCVContact::With(EndFrmsptr i, EndFrmsptr j) {
    auto joint = With();
    joint->connectsItoJ(i,j);
    return joint;
}

void CVCVContact::connectsItoJ(EndFrmsptr i, EndFrmsptr j) {
    validateFrames(i,j);
    if (!constraints->empty() && (i != eFrmI || j != eFrmJ))
        throw SimulationStoppingError("Create a new curve-curve joint to change initialized contact frames.");
    eFrmI = i;
    eFrmJ = j;
}

void CVCVContact::initializeGlobally() {
    validateFrames(eFrmI,eFrmJ);
    if (constraints->empty()) {
        addConstraint(TranslationConstraintIeJe::With(eFrmI,eFrmJ,0));
        addConstraint(TranslationConstraintIeJe::With(eFrmI,eFrmJ,2));
        addConstraint(DirectionCosineConstraintIeJe::With(eFrmI,eFrmJ,2,0));
        addConstraint(DirectionCosineConstraintIeJe::With(eFrmI,eFrmJ,2,1));
        root()->hasChanged = true;
    } else ContactIJ::initializeGlobally();
}

void CVCVContact::prePosIC() {
    eFrmI->prePosIC();
    eFrmJ->prePosIC();
    ContactIJ::prePosIC();
}

double CVCVContact::contactForce() const {
    return -aFIeO()->dot(eFrmI->keO());
}

void CVCVContact::checkParameterUniqueness() const {
    if (!usesContactParameters()) return;

    // Differentiate the same four equations as initializeGlobally(), holding
    // body coordinates fixed. Reuse the contact frames' analytical derivatives.
    auto columns = eFrmI->coordinateIndices();
    for (auto column : eFrmJ->coordinateIndices())
        if (std::find(columns.begin(),columns.end(),column) == columns.end()) columns.push_back(column);
    const auto index = [&](const EndFrmsptr& frame) {
        return size_t(std::find(columns.begin(),columns.end(),frame->parameterIndex())-columns.begin());
    };
    const std::array<size_t,2> parameters{index(eFrmI),index(eFrmJ)};
    if (parameters[0] == parameters[1])
        throw SimulationStoppingError("Curve-curve contact requires distinct parameter equation numbers.");
    const auto i = eFrmI->differential(columns), j = eFrmJ->differential(columns);
    using namespace ContactDetail;
    const Vector delta{j.position[0]-i.position[0],j.position[1]-i.position[1],j.position[2]-i.position[2]};
    const std::array<Scalar,4> equations{dot(i.tangent,delta),dot(i.normal,delta),
        dot(i.normal,j.tangent),dot(i.normal,j.transverse)};

    // Arc-length columns remove the native parameters' units. Scale the
    // angular rows by the local radius of curvature to match the translation
    // rows, making the test invariant to uniform length and parameter scaling.
    const std::array<double,2> speeds{eFrmI->parameterScales()[0],eFrmJ->parameterScales()[0]};
    const auto curvature = [](const Frame& frame, size_t parameter, double speed) {
        return std::hypot(frame.normal[0].gradient[parameter],frame.normal[1].gradient[parameter],
                          frame.normal[2].gradient[parameter]) / speed;
    };
    const double curvatureScale = std::max(curvature(i,parameters[0],speeds[0]),
                                          curvature(j,parameters[1],speeds[1]));
    if (!std::isfinite(curvatureScale))
        throw SimulationStoppingError("Curve-curve contact has nonfinite parameter derivatives.");
    std::array<std::array<double,4>,2> gradient{};
    for (size_t column = 0; column < 2; ++column) {
        double norm = 0;
        for (size_t row = 0; row < 4; ++row) {
            auto value = equations[row].gradient[parameters[column]] / speeds[column];
            if (row >= 2 && curvatureScale > 0) value /= curvatureScale;
            if (!std::isfinite(value))
                throw SimulationStoppingError("Curve-curve contact has nonfinite parameter derivatives.");
            gradient[column][row] = value;
            norm = std::hypot(norm,value);
        }
        if (!std::isfinite(norm) || norm == 0)
            throw SimulationStoppingError("Curve-curve contact has nonunique or singular contact parameters.");
        for (auto& value : gradient[column]) value /= norm;
    }
    // The norm of all 2x2 minors is the sine of the angle between the two
    // normalized columns. Avoid subtracting nearly equal Gram determinants.
    double area = 0;
    for (size_t a = 0; a < 4; ++a)
        for (size_t b = a+1; b < 4; ++b)
            area = std::hypot(area,gradient[0][a]*gradient[1][b]-gradient[0][b]*gradient[1][a]);
    constexpr double rankTolerance = 1e-12; // Dimensionless relative column-independence threshold.
    if (!std::isfinite(area) || area <= rankTolerance)
        throw SimulationStoppingError("Curve-curve contact has nonunique or singular contact parameters.");
}

void CVCVContact::useEquationNumbers() {
    ContactIJ::useEquationNumbers();
    checkParameterUniqueness();
}

void CVCVContact::postPosIC() {
    checkParameterUniqueness();
    ContactIJ::postPosIC();
}

void CVCVContact::postStatic() {
    checkParameterUniqueness();
    ContactIJ::postStatic();
}

void CVCVContact::postDynStep() {
    checkParameterUniqueness();
    ContactIJ::postDynStep();
}
