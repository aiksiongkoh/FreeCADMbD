/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include <iostream>    
#include <memory>
#include <typeinfo>
#include <assert.h>

#include "PrescribedMotion.h"
#include "EndFramet.h"
#include "EndFrameqt.h"
#include "MarkerFrame.h"
#include "EulerAngles.h"
#include "Constant.h"
#include "Reciprocal.h"
#include "System.h"
#include "SimulationStoppingError.h"
#include "SymbolicEvaluation.h"
#include <algorithm>
#include <cmath>

using namespace MbD;

std::shared_ptr<PrescribedMotion> PrescribedMotion::With(const std::string& str)
{
    auto inst = std::make_shared<PrescribedMotion>(str);
    inst->initialize();
    return inst;
}

void PrescribedMotion::initialize()
{
    ConstraintSet::initialize();
    dispIJIBlks = FullColumn<Symsptr>::With(3, Constant::With(0.0));
    eulerAngleIJJBlks = EulerAngles<Symsptr>::With(3, Constant::With(0.0));
}

std::optional<double> PrescribedMotion::componentFrequency(const SymTime& clock, Component kind,
                                                           std::size_t axis) const
{
    return combinedFrequency(clock, {kind}, axis);
}

std::optional<double> PrescribedMotion::combinedFrequency(const SymTime& clock,
    std::initializer_list<Component> components, std::optional<std::size_t> axis) const
{
    using Kind = detail::TimeDependence::Kind;
    double minimum = 0.0, maximum = 0.0;
    std::size_t varying = 0;
    bool affineAngle = false;
    bool unsupported = false;
    for (const auto component : components) {
        const bool angle = component == Component::Angle;
        const FullColumn<Symsptr>* block = angle ? eulerAngleIJJBlks.get() : dispIJIBlks.get();
        std::size_t i = axis.value_or(0);
        try {
            if (!block || block->size() != 3 || i >= block->size())
                throw SimulationStoppingError("Expected a three-component motion block.");
            const auto end = axis ? i + 1 : block->size();
            for (; i < end; ++i) {
                const auto form = detail::timeDependence(block->at(i), clock);
                if (form.kind == Kind::Constant) continue;
                if (form.kind == Kind::Unknown || (!angle && form.kind == Kind::Affine)) {
                    // Keep checking later components for malformed inputs.
                    unsupported = true;
                    continue;
                }
                const double rate = std::abs(form.rate.value());
                if (!std::isfinite(rate) || rate == 0.0)
                    throw SimulationStoppingError("Angular frequency is outside the positive finite range.");
                affineAngle = affineAngle || form.kind == Kind::Affine;
                minimum = varying == 0 ? rate : std::min(minimum, rate);
                maximum = std::max(maximum, rate);
                ++varying;
            }
        }
        catch (const SimulationStoppingError& error) {
            throw SimulationStoppingError("Motion '" + name + "' " + (angle ? "angle" : "displacement")
                + "[" + std::to_string(i) + "]: " + error.what());
        }
    }
    // A single changing Euler angle gives a spin. Multiple components must
    // all be sinusoids, with the whole range inside the relative tolerance.
    if (unsupported || varying == 0 || (affineAngle && varying > 1)) return std::nullopt;
    constexpr double relativeTolerance = 1.0e-12;
    if ((maximum - minimum) / maximum > relativeTolerance) return std::nullopt;
    return maximum;
}

std::shared_ptr<FullColumn<Symsptr>> PrescribedMotion::dimensionlessDisplacementBlocks() const
{
    if (!dispIJIBlks) return nullptr;

    // A connected frame can have a system before addMotion() sets our owner.
    auto* system = owner ? owner->root() : nullptr;
    if (!system && eFrmI && eFrmI->markerFrame && eFrmI->getPartFrame())
        system = eFrmI->root();
    if (!system || !system->mbdUnits)
        throw SimulationStoppingError("Motion '" + name + "' requires system units.");
    const double length = system->mbdUnits->length;
    if (!std::isfinite(length) || length <= 0.0)
        throw SimulationStoppingError("Motion '" + name + "' requires a finite positive length scale.");
    if (length == 1.0) return dispIJIBlks;

    if (dispIJIBlks->size() != 3)
        throw SimulationStoppingError("Motion '" + name + "' requires three displacement components.");
    // Keep the reciprocal symbolic so a tiny length need not have a representable inverse.
    const auto inverseLength = Reciprocal::With(Constant::With(length));
    auto scaled = std::make_shared<FullColumn<Symsptr>>(3);
    for (size_t i = 0; i < scaled->size(); ++i) {
        const auto& component = dispIJIBlks->at(i);
        if (!component)
            throw SimulationStoppingError("Motion '" + name + "' has a missing displacement component.");
        scaled->at(i) = Symbolic::times(component, inverseLength);
    }
    return scaled;
}

void PrescribedMotion::initMotions()
{
    auto eFrmIet = std::dynamic_pointer_cast<EndFramet>(eFrmI);
    auto eFrmIeqt = std::dynamic_pointer_cast<EndFrameqt>(eFrmI);
    if (eFrmIet && !eFrmIeqt) {
        eFrmIet->rmemBlks = dimensionlessDisplacementBlocks();
        eFrmIet->eulerAnglesBlks = eulerAngleIJJBlks;
    }
    else if (!eFrmIet && eFrmIeqt) {
        eFrmIeqt->rmemBlks = dimensionlessDisplacementBlocks();
        eFrmIeqt->eulerAnglesBlks = eulerAngleIJJBlks;
    }
}

void PrescribedMotion::connectsItoJ(EndFrmsptr frmi, EndFrmsptr frmj)
{
    if (!frmi) throw SimulationStoppingError("Motion '" + name + "' requires marker I.");
    // Before local initialization the original endpoint holds the moving
    // frame. Afterwards the marker contains the moving frame itself.
    const auto driven = [](const EndFrmsptr& end) {
        if (!end) return false;
        const auto* moving = dynamic_cast<const EndFrameq*>(end.get());
        return end->endFramet || (moving && moving->endFrameqt) ||
            dynamic_cast<const EndFramet*>(end.get()) || dynamic_cast<const EndFrameqt*>(end.get());
    };
    const auto* marker = frmi->getMarkerFrame();
    if (driven(frmi) || (marker && marker->endFrames &&
        std::any_of(marker->endFrames->begin(), marker->endFrames->end(), driven))) {
        const auto& markerName = marker ? marker->name : frmi->name;
        throw SimulationStoppingError("Motion '" + name + "' cannot reuse moving marker I '" +
            markerName + "'. Use a separate marker for each prescribed motion.");
    }
    ConstraintSet::connectsItoJ(frmi, frmj);
    eFrmI->initEndFrameqt();
}
