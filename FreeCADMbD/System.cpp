/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include<algorithm>
#include <array>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

#include "System.h"
#include "Part.h"
#include "PartFrame.h"
#include "AssemblyFrame.h"
#include "EndFrame.h"
#include "EndFrameq.h"
#include "EndFrames.h"
#include "JointIJ.h"
#include "ContactIJ.h"
#include "CVCVContact.h"
#include "LimitIJ.h"
#include "ForceTorqueIJ.h"
#include "SystemSolver.h"
#include "SymTime.h"
#include "PhysicalTime.h"
#include "ExternalSystem.h"
#include "PrescribedMotion.h"
#include "MotionSplineEvents.h"
#include "SimulationStoppingError.h"

using namespace MbD;

System::System(const std::string& str) : Item(str) {
    throw SimulationStoppingError("To be implemented.");
}

std::shared_ptr<System> System::With()
{
    auto inst = std::make_shared<System>();
    inst->initialize();
    return inst;
}

std::shared_ptr<System> System::With(const std::string& str)
{
    auto inst = std::make_shared<System>(str);
    inst->initialize();
    return inst;
}

void System::initialize()
{
    requireUnprepared();
    externalSystem = std::make_shared<ExternalSystem>();
    time = std::make_shared<SymTime>();
    if (!mbdUnits) throw SimulationStoppingError("Physical time requires system units.");
    physicalClock = PhysicalTime::With(time, mbdUnits->time);
    createAssemblyFrame();
    parts = std::make_shared<std::vector<std::shared_ptr<Part>>>();
    dispIeJeOs = std::make_shared<std::vector<std::shared_ptr<DispIeJeO>>>();
    dispIeJeIes = std::make_shared<std::vector<std::shared_ptr<DispIeJeIe>>>();
    dispIeJeKes = std::make_shared<std::vector<std::shared_ptr<DispIeJeKe>>>();
    joints = std::make_shared<std::vector<std::shared_ptr<JointIJ>>>();
    contacts = std::make_shared<std::vector<std::shared_ptr<ContactIJ>>>();
    motions = std::make_shared<std::vector<std::shared_ptr<PrescribedMotion>>>();
    limits = std::make_shared<std::vector<std::shared_ptr<LimitIJ>>>();
    forcesTorques = std::make_shared<std::vector<std::shared_ptr<ForceTorqueIJ>>>();
    fields = std::make_shared<std::vector<std::shared_ptr<ConstantGravity>>>();
    systemSolver = std::make_shared<SystemSolver>(this);
}

void System::createAssemblyFrame()
{
    asmFrame = AssemblyFrame::With();
    asmFrame->setAssembly(this);
}

System* System::root()
{
    return this;
}

void System::addPart(std::shared_ptr<Part> part)
{
    requireUnprepared();
    part->setSystem(this);
    parts->push_back(part);
}

void System::addJoint(std::shared_ptr<JointIJ> joint)
{
    requireUnprepared();
    for (const auto& end : {joint->geteFrmI(),joint->geteFrmJ()})
        if (end && end->has_s() && end->root() != this)
            throw SimulationStoppingError("Contact joint support belongs to a different system.");
    joint->owner = this;
    joints->push_back(joint);
}

void System::addContact(std::shared_ptr<ContactIJ> contact)
{
    requireUnprepared();
    for (const auto& end : {contact->geteFrmI(), contact->geteFrmJ()})
        if (end && end->has_s() && end->root() != this)
            throw SimulationStoppingError("Contact support belongs to a different system.");
    contact->owner = this;
    contacts->push_back(contact);
}

std::vector<std::shared_ptr<EndFrame>> System::contactEndFrames() const
{
    std::vector<std::shared_ptr<EndFrame>> result;
    auto collect = [&](const auto& joint) {
        if (!joint->usesContactParameters()) return;
        for (const auto& end : {joint->geteFrmI(), joint->geteFrmJ()}) {
            auto frame = std::dynamic_pointer_cast<EndFrame>(end);
            if (frame && frame->has_s() && std::find(result.begin(), result.end(), frame) == result.end()) result.push_back(frame);
        }
    };
    for (const auto& joint : *joints) collect(joint);
    for (const auto& contact : *contacts) collect(contact);
    return result;
}

size_t System::numberContactParameters(size_t first) const
{
    // Clear stale indices on registered frames whose contact has been removed.
    auto clear = [](std::shared_ptr<SpatialContainerFrame> support) {
        support->markerFramesDo([](MkrFrmsptr marker) {
            marker->endFramesDo([](EndFrmsptr end) {
                if (end->has_s()) end->parameterIndex(SIZE_MAX);
            });
        });
    };
    clear(asmFrame);
    for (const auto& part : *parts) clear(part->partFrame);
    for (const auto& frame : contactEndFrames()) {
        frame->parameterIndex(first);
        first += frame->sSize();
    }
    return first;
}

void System::addMotion(std::shared_ptr<PrescribedMotion> motion)
{
    requireUnprepared();
    motion->owner = this;
    motions->push_back(motion);
}

void System::addLimit(std::shared_ptr<LimitIJ> limit)
{
    requireUnprepared();
    limit->owner = this;
    limits->push_back(limit);
}

void System::addForceTorque(std::shared_ptr<ForceTorqueIJ> forTor)
{
    requireUnprepared();
    forTor->owner = this;
    forcesTorques->push_back(forTor);
    forTor->useUniqueDispIeJeO();
    forTor->useUniqueDispIeJeKe();
}

void System::addGravity(std::shared_ptr<ConstantGravity> grav)
{
    requireUnprepared();
    grav->owner = this;
    fields->push_back(grav);
}

CharacteristicDimensions System::candidateDimensions() const
{
    return CharacteristicDimensions::select(dimensionSamples(false));
}

double System::positionReferenceLength() const
{
    if (preparation == PreparationState::Prepared) return geometricReferenceLength;
    // Direct callers may request a report before any unit conversion.
    return CharacteristicDimensions::select(dimensionSamples(true)).length();
}

CharacteristicDimensions::Samples System::dimensionSamples(bool geometryOnly) const
{
    if (preparation == PreparationState::Prepared || preparation == PreparationState::Failed)
        throw SimulationStoppingError("Characteristic dimensions require the original SI graph.");
    if (!systemSolver || !time || !asmFrame || !parts || !joints || !contacts || !motions ||
        !limits || !forcesTorques || !fields)
        throw SimulationStoppingError("Characteristic dimensions require an initialized system.");

    // Only the fixed-joint component containing the assembly is grounded.
    using Frame = const SpatialContainerFrame*;
    std::unordered_map<Frame, std::vector<Frame>> fixedNeighbors;
    fixedNeighbors.try_emplace(asmFrame.get());
    for (const auto& part : *parts) {
        if (!part || !part->partFrame || part->system != this)
            throw SimulationStoppingError("Characteristic dimensions require a part frame in this system.");
        if (!fixedNeighbors.try_emplace(part->partFrame.get()).second)
            throw SimulationStoppingError("Duplicate part frame for '" + part->name + "'.");
    }
    const auto support = [&](const EndFrmsptr& end) -> Frame {
        if (!end || !end->getMarkerFrame()) return nullptr;
        const auto frame = end->getPartFrame();
        if (frame && !fixedNeighbors.contains(frame))
            throw SimulationStoppingError("Connector endpoint belongs to a different system.");
        return frame;
    };
    for (const auto& joint : *joints) {
        if (!joint) throw SimulationStoppingError("Missing joint in characteristic dimension query.");
        if (!joint->fixesRelativePose()) continue;
        const auto i = support(joint->geteFrmI());
        const auto j = support(joint->geteFrmJ());
        if (!i || !j)
            throw SimulationStoppingError("Fixed joint '" + joint->name + "' requires two attached endpoints.");
        fixedNeighbors.at(i).push_back(j);
        fixedNeighbors.at(j).push_back(i);
    }
    std::unordered_set<Frame> grounded{asmFrame.get()};
    std::vector<Frame> pending{asmFrame.get()};
    while (!pending.empty()) {
        const auto frame = pending.back();
        pending.pop_back();
        for (auto neighbor : fixedNeighbors.at(frame))
            if (grounded.insert(neighbor).second) pending.push_back(neighbor);
    }

    CharacteristicDimensions::Samples samples;
    samples.start = geometryOnly ? 0.0 : systemSolver->tstart;
    samples.end = geometryOnly ? 0.0 : systemSolver->tend;
    for (const auto& part : *parts) {
        const bool fixed = grounded.contains(part->partFrame.get());
        if (fixed || part->m == 0.0) {
            samples.bodies.push_back({part->m, std::nullopt, 0.0, 0.0, fixed});
            continue;
        }
        const auto radius = part->massDistributionRadius();
        if (geometryOnly) {
            samples.bodies.push_back({part->m, radius, 0.0, 0.0, false});
            continue;
        }
        const auto velocity = part->getqXdot();
        if (!velocity || velocity->size() != 3 || !part->partFrame->qEdotState)
            throw SimulationStoppingError("Part '" + part->name + "' requires initial velocity and angular rate.");
        const auto omega = part->getomeOpO();
        samples.bodies.push_back({part->m, radius,
            std::hypot(velocity->at(0), velocity->at(1), velocity->at(2)),
            std::hypot(omega->at(0), omega->at(1), omega->at(2))});
    }
    const auto connectors = connectorList();
    for (const auto& connector : *connectors) {
        if (!connector) throw SimulationStoppingError("Missing connector in characteristic dimension query.");
        for (const auto& end : {connector->geteFrmI(), connector->geteFrmJ()}) {
            const auto frame = support(end);
            samples.endpoints.push_back({frame ? end->inputMarkerOffset() : std::nullopt,
                                         grounded.contains(frame)});
        }
    }
    if (geometryOnly) return samples;
    std::array<double, 3> gravity{};
    for (const auto& field : *fields) {
        if (!field || !field->gXYZ || field->gXYZ->size() != gravity.size())
            throw SimulationStoppingError("Gravity field requires three acceleration components.");
        for (std::size_t axis = 0; axis < gravity.size(); ++axis)
            gravity[axis] += field->gXYZ->at(axis);
    }
    samples.gravity = std::hypot(gravity[0], gravity[1], gravity[2]);
    // Each motion contributes at most one rate, even when several axes share it.
    samples.driveFrequencies.reserve(motions->size());
    for (const auto& motion : *motions)
        samples.driveFrequencies.push_back(motion->characteristicAngularFrequency(*time));
    return samples;
}

void System::requireUnprepared() const
{
    if (preparation != PreparationState::Unprepared)
        throw SimulationStoppingError("This operation requires a fresh SI system.");
}

void System::requireUsablePreparation() const
{
    if (preparation == PreparationState::Failed || preparation == PreparationState::Preparing)
        throw SimulationStoppingError("Cannot use an incompletely prepared system. Rebuild from SI input.");
    if (preparation == PreparationState::Prepared) {
        if (!mbdUnits || mbdUnits->time != preparedUnits->time || mbdUnits->mass != preparedUnits->mass ||
            mbdUnits->length != preparedUnits->length || mbdUnits->angle != preparedUnits->angle)
            throw SimulationStoppingError("Characteristic units changed after system preparation.");
        mbdUnits->validate();
    }
}

void System::nondimensionalize()
{
    prepareDimensions(nullptr);
}

void System::nondimensionalize(const Units& prescribed)
{
    prepareDimensions(&prescribed);
}

void System::prepareDimensions(const Units* prescribed)
{
    requireUnprepared();
    if (!systemSolver || !externalSystem || !mbdUnits || physicalTime()->isFinalized())
        throw SimulationStoppingError("Prepare a fresh SI system before initialization.");
    preparation = PreparationState::Preparing;
    try {
        systemSolver->validateSimulationTimes();
        systemSolver->validateStepSizeLimits();
        const auto checkItems = [](const auto& items) {
            for (const auto& item : *items)
                if (!item) throw SimulationStoppingError("Cannot prepare a missing system item.");
        };
        checkItems(joints);
        checkItems(contacts);
        checkItems(motions);
        checkItems(limits);
        checkItems(forcesTorques);
        checkItems(fields);
        // ConstraintSet::initializeLocally follows a prescribed I frame for
        // the associated joint too. No other joint may inherit that motion.
        std::unordered_map<const MarkerFrame*, const PrescribedMotion*> driven;
        for (const auto& motion : *motions) {
            const auto i = motion->geteFrmI();
            if (!i || !i->getMarkerFrame()) continue;
            const auto* marker = i->getMarkerFrame();
            if (!driven.emplace(marker, motion.get()).second)
                throw SimulationStoppingError("Moving marker I '" + marker->name +
                    "' cannot be used by multiple prescribed motions.");
        }
        std::unordered_set<const MarkerFrame*> paired;
        for (const auto& joint : *joints) {
            const auto i = joint->geteFrmI();
            if (!i) continue;
            const auto* marker = i->getMarkerFrame();
            const auto found = driven.find(marker);
            if (found == driven.end()) continue;
            if (found->second->eFrmJ != joint->geteFrmJ() || !paired.insert(marker).second)
                throw SimulationStoppingError("Joint '" + joint->name + "' cannot reuse moving marker I '" +
                    marker->name + "'. Use a separate marker for each joint.");
        }
        // A parameterized frame may exist before its contact becomes active.
        std::unordered_map<EndFrame*, std::unique_ptr<ContactFrameState>> contactStates;
        const auto checkMarkers = [&](const auto& frame) {
            frame->markerFramesDo([&](const auto& marker) {
                if (!marker) throw SimulationStoppingError("Cannot prepare a missing marker frame.");
                marker->endFramesDo([&](const auto& end) {
                    if (!end || !end->has_s()) return;
                    if (end->getMarkerFrame() != marker.get())
                        throw SimulationStoppingError("Contact frame is registered on the wrong marker.");
                    contactStates.try_emplace(end.get());
                });
            });
        };
        checkMarkers(asmFrame);
        for (const auto& part : *parts) {
            if (!part || !part->partFrame || part->system != this)
                throw SimulationStoppingError("Preparation requires a part frame in this system.");
            checkMarkers(part->partFrame);
        }
        for (const auto& contact : *contacts) {
            if (!std::dynamic_pointer_cast<CVCVContact>(contact))
                throw SimulationStoppingError("Only curve-curve contacts support scaled preparation.");
            for (const auto& end : {contact->geteFrmI(), contact->geteFrmJ()})
                if (!contactStates.contains(end.get()))
                    throw SimulationStoppingError("Contact requires two registered parameterized frames.");
        }
        for (const auto& end : contactEndFrames())
            if (!contactStates.contains(end.get()))
                throw SimulationStoppingError("Unregistered contact frame during preparation.");

        std::shared_ptr<Units> units;
        if (prescribed) {
            prescribed->validate();
            units = std::make_shared<Units>(*prescribed);
        } else {
            selection = candidateDimensions();
            units = std::make_shared<Units>(selection->time(), selection->mass(),
                                            selection->length(), selection->angle());
        }
        units->validate();
        // Capture the SI geometry before prescribed or automatic scales change the graph.
        geometricReferenceLength = positionReferenceLength();
        if (systemSolver->diagnoseRemovedDerivatives) {
            // Use the same physical clock even when solver units are prescribed.
            try {
                systemSolver->diagnosticTimeScale = prescribed ? candidateDimensions().time() : units->time;
            }
            catch (const SimulationStoppingError&) {
                systemSolver->diagnosticTimeScale = 0.0;
            }
        }
        // Stage every geometry and both state snapshots before changing any SI inputs.
        for (auto& [end, state] : contactStates)
            state = end->scaledContactState(*units);
        systemSolver->nondimensionalizeTimes(units);
        systemSolver->nondimensionalizeMovementLimits(units);
        mbdUnits = units;
        finalizePhysicalTime();
        mbdTimeValue(systemSolver->tstart);

        asmFrame->nondimensionalizeMarkers(units);
        for (const auto& part : *parts) {
            part->nondimensionalize(units);
            part->partFrame->nondimensionalizeMarkers(units);
        }
        for (auto& [end, state] : contactStates)
            end->installContactState(std::move(state));
        for (const auto& field : *fields) field->nondimensionalize(units);
        for (const auto& joint : *joints) joint->nondimensionalize(units);
        for (const auto& limit : *limits) limit->nondimensionalize(units);
        // Prescribed motions install their scaled expressions during initialization.
        externalSystem->nondimensionalizeInputs(*this);
        for (const auto& load : *forcesTorques) load->nondimensionalize(units);
        preparedUnits = *units;
        preparation = PreparationState::Prepared;
    } catch (...) {
        preparation = PreparationState::Failed;
        selection.reset();
        // The assembly can hold the last shared references to this system.
        const auto keepAlive = weak_from_this().lock();
        externalSystem->discardFailedPreparation(*this);
        throw;
    }
}

void System::calcCharacteristicDimensions()
{
    requireUnprepared();
    // Direct callers can finalize the clock without converting the graph.
    if (!mbdUnits || mbdUnits->time != 1.0 || mbdUnits->mass != 1.0 ||
        mbdUnits->length != 1.0 || mbdUnits->angle != 1.0)
        throw SimulationStoppingError("Simulation preparation requires identity units.");
    finalizePhysicalTime();
}

void System::finalizePhysicalTime()
{
    if (!mbdUnits) throw SimulationStoppingError("Physical time requires system units.");
    mbdUnits->validate();
    const auto clock = physicalTime();
    if (!clock->isFinalized())
        clock->finalizeScale(mbdUnits->time);
    else if (clock->secondsPerUnit() != mbdUnits->time)
        throw SimulationStoppingError("System time units changed after physical time finalization.");
}

double System::calcCharacteristicTime() const
{
    return std::abs(systemSolver->hout);
}

double System::calcCharacteristicMass() const
{
    auto n = parts->size();
    double sumOfSquares = 0.0;
    for (size_t i = 0; i < n; i++)
    {
        auto mass = parts->at(i)->m;
        sumOfSquares += mass * mass;
    }
    auto rmsMass = std::sqrt(sumOfSquares / n);
    if (rmsMass <= 0) rmsMass = 1.0;
    return rmsMass;
}

double System::calcCharacteristicLength() const
{
    auto lengths = std::make_shared<std::vector<double>>();
    auto connectorList = this->connectorList();
    for (auto connector : *connectorList) {
        std::vector<EndFrmsptr> efrms = { connector->geteFrmI(), connector->geteFrmJ() };
        for (const EndFrmsptr& efrm : efrms) {
            auto xc = std::dynamic_pointer_cast<EndFrame>(efrm);
            auto efrmqc = std::dynamic_pointer_cast<EndFrameq>(efrm);
            if (efrmqc) {
                lengths->push_back(efrmqc->rpep()->length());
            }
            else {
                auto efrmc = std::dynamic_pointer_cast<EndFrame>(efrm);
                if (efrmc) {
                    lengths->push_back(efrmc->rOeO->length());
                }
                else {
                    throw SimulationStoppingError("To be implemented.");
                }
            }
        }
    }
    auto n = lengths->size();
    double sumOfSquares = std::accumulate(lengths->begin(), lengths->end(), 0.0, [](double sum, double l) { return sum + l * l; });
    auto rmsLength = std::sqrt(sumOfSquares / std::max(n, size_t(1)));
    if (rmsLength <= 0) rmsLength = 1.0;
    return rmsLength;
}

void System::runKINEMATIC(std::shared_ptr<System> self)
{
    runScheduled(self, ScheduledAnalysis::Kinematic, ScalingMode::Identity);
}

void System::runDYNAMIC(std::shared_ptr<System> self)
{
    runScheduled(self, ScheduledAnalysis::Dynamic, ScalingMode::Identity);
}

void System::runQUASISTATIC(std::shared_ptr<System> self)
{
    runScheduled(self, ScheduledAnalysis::QuasiStatic, ScalingMode::Identity);
}

void System::prepareForSimulation(ScalingMode mode)
{
    switch (mode) {
    case ScalingMode::Identity:
        nondimensionalize(Units());
        return;
    case ScalingMode::Automatic:
        // Preparation validates the SI schedule before selecting and installing scales.
        nondimensionalize();
        return;
    }
    throw SimulationStoppingError("Unknown simulation scaling mode.");
}

void System::runScheduled(std::shared_ptr<System> self, ScheduledAnalysis analysis, ScalingMode mode,
                          PositionAssemblyAttempt* initial)
{
    requireUnprepared();
    if (self.get() != this)
        throw SimulationStoppingError("Scheduled analysis requires the current system.");
    if (analysis != ScheduledAnalysis::Kinematic && analysis != ScheduledAnalysis::Dynamic &&
        analysis != ScheduledAnalysis::QuasiStatic)
        throw SimulationStoppingError("Unknown scheduled analysis.");

    initializeScheduledInput(self, mode);
    externalSystem->outputFor(INPUT);
    continueScheduled(analysis, initial);
}

void System::continueScheduled(ScheduledAnalysis analysis, PositionAssemblyAttempt* initial)
{
    // At a knot the initial velocity is the one in the direction of travel.
    std::optional<MotionSplineEvents> initialMotion;
    if (analysis == ScheduledAnalysis::Dynamic && systemSolver->tstart != systemSolver->tend) {
        initialMotion.emplace(*this);
        initialMotion->select(systemSolver->tstart, systemSolver->tend);
    }
    systemSolver->runAllIC(initial);
    if (initial && initial->outcome != PositionAssemblyAttempt::Outcome::Accepted) return;
    switch (analysis) {
    case ScheduledAnalysis::Kinematic:
        externalSystem->outputFor(INITIALCONDITION);
        systemSolver->runBasicKinematic();
        break;
    case ScheduledAnalysis::Dynamic:
        externalSystem->outputFor(INITIALCONDITION);
        initialMotion.reset();
        systemSolver->runBasicDynamic(initial != nullptr);
        break;
    case ScheduledAnalysis::QuasiStatic:
        systemSolver->runStaticIC();
        externalSystem->outputFor(STATIC);
        systemSolver->runQuasiStatic();
        break;
    }
    externalSystem->postMbDrun();
}

void System::initializeScheduledInput(std::shared_ptr<System> self, ScalingMode mode)
{
    requireUnprepared();
    if (self.get() != this)
        throw SimulationStoppingError("Scheduled input requires the current system.");
    externalSystem->preMbDrun(self);
    if (parts->empty()) {
        preparation = PreparationState::Failed;
        externalSystem->discardFailedPreparation(*this);
        throw SimulationStoppingError("Scheduled simulation requires at least one part.");
    }
    prepareForSimulation(mode);
    do {
        initializeLocally();
        initializeGlobally();
    } while (hasChanged);
    partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
}

void System::initializeLocally()
{
    requireUsablePreparation();
    // Repeated passes must retain the scale used to construct derivatives.
    finalizePhysicalTime();
    hasChanged = false;
    time->value = systemSolver->tstart;
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->initializeLocally();
        });
    systemSolver->initializeLocally();
}

void System::initializeGlobally()
{
    requireUsablePreparation();
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->initializeGlobally();
        });
    systemSolver->initializeGlobally();
}

void System::clear()
{
    requireUnprepared();
    name = std::string();
    createAssemblyFrame();
    parts->clear();
    dispIeJeOs->clear();
    dispIeJeIes->clear();
    dispIeJeKes->clear();
    joints->clear();
    contacts->clear();
    motions->clear();
    limits->clear();
    forcesTorques->clear();
    fields->clear();
}

void System::runPreDrag(std::shared_ptr<System> self)
{
    requireUnprepared();
    externalSystem->preMbDrun(self);
    while (true)
    {
        initializeLocally();
        initializeGlobally();
        if (!hasChanged) break;
    }
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->postInput();
        });
    systemSolver->runPreDrag();
    externalSystem->updateFromMbD();
}

void System::runDragStep(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts) const
{
    requireUnprepared();
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->postInput();
        });
    systemSolver->runDragStep(dragParts);
    externalSystem->updateFromMbD();
}

std::shared_ptr<std::vector<std::string>> System::discontinuitiesAtIC()
{
    auto types = std::make_shared<std::vector<DiscontinuityType>>();
    partsJointsMotionsLimitsForcesTorquesDo([&](auto item) { item->discontinuityAtICAddTo(types); });
    auto result = std::make_shared<std::vector<std::string>>();
    for (auto type : *types) {
        switch (type) {
        case LIFTOFF: result->push_back("LIFTOFF"); break;
        case TOUCHDOWN: result->push_back("TOUCHDOWN"); break;
        case REBOUND: result->push_back("REBOUND"); break;
        }
    }
    return result;
}

void System::jointsMotionsLimitsDo(const std::function<void(std::shared_ptr<ConstraintSet>)>& f) const
{
    for (const auto joint : *joints) f(joint);
    for (const auto contact : *contacts) f(contact);
    for (const auto motion : *motions) f(motion);
    for (const auto limit : *limits) f(limit);
}

void System::partsJointsMotionsLimitsDo(const std::function<void(std::shared_ptr<Item>)>& f) const
{
    f(asmFrame);
    for (const auto part : *parts) f(part);
    for (const auto dispIeJeO : *dispIeJeOs) f(dispIeJeO);
    for (const auto dispIeJeIe : *dispIeJeIes) f(dispIeJeIe);
    for (const auto dispIeJeKe : *dispIeJeKes) f(dispIeJeKe);
    for (const auto joint : *joints) f(joint);
    for (const auto contact : *contacts) f(contact);
    for (const auto motion : *motions) f(motion);
    for (const auto limit : *limits) f(limit);
}

void System::partsJointsMotionsLimitsForcesTorquesDo(const std::function<void(std::shared_ptr<Item>)>& f) const
{
    f(asmFrame);
    for (const auto part : *parts) f(part);
    for (const auto dispIeJeO : *dispIeJeOs) f(dispIeJeO);
    for (const auto dispIeJeIe : *dispIeJeIes) f(dispIeJeIe);
    for (const auto dispIeJeKe : *dispIeJeKes) f(dispIeJeKe);
    for (const auto joint : *joints) f(joint);
    for (const auto contact : *contacts) f(contact);
    for (const auto motion : *motions) f(motion);
    for (const auto limit : *limits) f(limit);
    for (const auto forceTorque : *forcesTorques) f(forceTorque);
    for (const auto field : *fields) f(field);
}

void System::logString(const std::string& str)
{
    externalSystem->logString(str);
}

std::shared_ptr<PhysicalTime> System::physicalTime() const
{
    if (!time || !physicalClock || !physicalClock->isClock(*time))
        throw SimulationStoppingError("Physical time requires the original solver clock.");
    return physicalClock;
}

void System::setPhysicalTime(double seconds) const
{
    mbdTimeValue(physicalTime()->solverTimeFor(seconds));
}

double System::mbdTimeValue() const
{
    return time->getValue();
}

void System::mbdTimeValue(double t) const
{
    time->setValue(t);
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> System::essentialConstraints() const
{
    auto essenConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
    partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) {
        item->fillEssenConstraints(essenConstraints);
        });
    return essenConstraints;
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> System::displacementConstraints() const
{
    auto dispConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
    jointsMotionsLimitsDo([&](std::shared_ptr<ConstraintSet> joint) {
        joint->fillDispConstraints(dispConstraints);
        });
    return dispConstraints;
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> System::perpendicularConstraints() const
{
    auto perpenConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
    jointsMotionsLimitsDo([&](std::shared_ptr<ConstraintSet> joint) {
        joint->fillPerpenConstraints(perpenConstraints);
        });
    return perpenConstraints;
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> System::allRedundantConstraints() const
{
    auto redunConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
    partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) {
        item->fillRedundantConstraints(redunConstraints);
        });
    return redunConstraints;
}

std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> System::allConstraints() const
{
    auto constraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
    partsJointsMotionsLimitsDo([&](std::shared_ptr<Item> item) {
        item->fillConstraints(constraints);
        });
    return constraints;
}

std::shared_ptr<std::vector<std::shared_ptr<Item>>> System::connectorList() const
{
    auto list = std::make_shared<std::vector<std::shared_ptr<Item>>>();
    list->insert(list->end(), joints->begin(), joints->end());
    list->insert(list->end(), contacts->begin(), contacts->end());
    list->insert(list->end(), motions->begin(), motions->end());
    list->insert(list->end(), limits->begin(), limits->end());
    list->insert(list->end(), forcesTorques->begin(), forcesTorques->end());
    return list;
}

double System::maximumMass() const
{
    auto maxPart = std::max_element(parts->begin(), parts->end(), [](auto a, auto b) { return a->m < b->m; });
    return maxPart->get()->m;
}

double System::maximumMomentOfInertia() const
{
    double max = 0.0;
    for (size_t i = 0; i < parts->size(); i++)
    {
        auto part = parts->at(i);
        for (size_t j = 0; j < 3; j++)
        {
            auto aJ = part->aJ;
            auto aJi = aJ->at(j);
            if (max < aJi) max = aJi;
        }
    }
    return max;
}

double System::translationLimit() const
{
    return systemSolver->translationLimit;
}

double System::rotationLimit() const
{
    return systemSolver->rotationLimit;
}

void System::outputFor(AnalysisType type) const
{
    requireUsablePreparation();
    externalSystem->outputFor(type);
}

bool System::limitsSatisfied() const
{
    return  std::all_of(limits->cbegin(), limits->cend(), [](auto limit) { return limit->satisfied(); });
}

void System::deactivateLimits()
{
    for (const auto limit : *limits) limit->deactivate();
}

void System::useKineTrialStepStats(std::shared_ptr<SolverStatistics> stats) const
{
    externalSystem->useKineTrialStepStats(stats, physicalTime()->secondsPerUnit());
}

void System::useDynTrialStepStats(std::shared_ptr<SolverStatistics> stats) const
{
    externalSystem->useDynTrialStepStats(stats, physicalTime()->secondsPerUnit());
}

std::shared_ptr<DispIeJeIe> System::useUniqueDispIeJeIe(std::shared_ptr<DispIeJeIe> displacement)
{
    displacement->owner = this;
    displacement->useUniqueDispIeJeO();
    auto& locals = *dispIeJeIes;
    auto it = std::find_if(locals.begin(), locals.end(), [&](auto local) { return local->hasSameEndFrms(displacement); });
    if (it == locals.end()) locals.push_back(displacement);
    else displacement = *it;
    displacement->owner = this;
    return displacement;
}
