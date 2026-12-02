/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#include<algorithm>

#include "System.h"
#include "Part.h"
#include "PartFrame.h"
#include "AssemblyFrame.h"
#include "EndFrame.h"
#include "EndFrameq.h"
#include "EndFrames.h"
#include "JointIJ.h"
#include "ContactIJ.h"
#include "LimitIJ.h"
#include "ForceTorqueIJ.h"
#include "SystemSolver.h"
#include "SymTime.h"
#include "ExternalSystem.h"
#include "PrescribedMotion.h"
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
    externalSystem = std::make_shared<ExternalSystem>();
    time = std::make_shared<SymTime>();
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
    part->setSystem(this);
    parts->push_back(part);
}

void System::addJoint(std::shared_ptr<JointIJ> joint)
{
    for (const auto& end : {joint->geteFrmI(),joint->geteFrmJ()})
        if (end && end->has_s() && end->root() != this)
            throw SimulationStoppingError("Contact joint support belongs to a different system.");
    joint->owner = this;
    joints->push_back(joint);
}

void System::addContact(std::shared_ptr<ContactIJ> contact)
{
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
    motion->owner = this;
    motions->push_back(motion);
}

void System::addLimit(std::shared_ptr<LimitIJ> limit)
{
    limit->owner = this;
    limits->push_back(limit);
}

void System::addForceTorque(std::shared_ptr<ForceTorqueIJ> forTor)
{
    forTor->owner = this;
    forcesTorques->push_back(forTor);
    forTor->useUniqueDispIeJeO();
    forTor->useUniqueDispIeJeKe();
}

void System::addGravity(std::shared_ptr<ConstantGravity> grav)
{
    grav->owner = this;
    fields->push_back(grav);
}

void System::calcCharacteristicDimensions()
{
    //mbdUnits are in SI units at input.
    auto unitTime = calcCharacteristicTime();
    auto unitMass = calcCharacteristicMass();
    auto unitLength = calcCharacteristicLength();
    auto unitAngle = 1.0;
    mbdUnits = std::make_shared<Units>(unitTime, unitMass, unitLength, unitAngle);
    mbdUnits = std::make_shared<Units>(1.0, 1.0, 1.0, 1.0);    //for debug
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
    externalSystem->preMbDrun(self);
    calcCharacteristicDimensions();
    while (true)
    {
        initializeLocally();
        initializeGlobally();
        if (!hasChanged) break;
    }
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->postInput();
        });
    externalSystem->outputFor(INPUT);
    systemSolver->runAllIC();
    externalSystem->outputFor(INITIALCONDITION);
    systemSolver->runBasicKinematic();
    externalSystem->postMbDrun();
}

void System::runDYNAMIC(std::shared_ptr<System> self)
{
    externalSystem->preMbDrun(self);
    calcCharacteristicDimensions();
    while (true)
    {
        initializeLocally();
        initializeGlobally();
        if (!hasChanged) break;
    }
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->postInput();
        });
    externalSystem->outputFor(INPUT);
    systemSolver->runAllIC();
    externalSystem->outputFor(INITIALCONDITION);
    systemSolver->runBasicDynamic();
    externalSystem->postMbDrun();
}

void System::runQUASISTATIC(std::shared_ptr<System> self)
{
    externalSystem->preMbDrun(self);
    calcCharacteristicDimensions();
    while (true)
    {
        initializeLocally();
        initializeGlobally();
        if (!hasChanged) break;
    }
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->postInput();
        });
    externalSystem->outputFor(INPUT);
    systemSolver->runAllIC();
    systemSolver->runStaticIC();
    externalSystem->outputFor(STATIC);
    systemSolver->runQuasiStatic();
    externalSystem->postMbDrun();
}

void System::initializeLocally()
{
    hasChanged = false;
    time->value = systemSolver->tstart;
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->initializeLocally();
        });
    systemSolver->initializeLocally();
}

void System::initializeGlobally()
{
    partsJointsMotionsLimitsForcesTorquesDo([&](std::shared_ptr<Item> item) {
        item->initializeGlobally();
        });
    systemSolver->initializeGlobally();
}

void System::clear()
{
    name = std::string();
    createAssemblyFrame();
    parts->clear();
    dispIeJeOs->clear();
    dispIeJeIes->clear();
    dispIeJeKes->clear();
    joints->clear();
    contacts->clear();
    motions->clear();
    forcesTorques->clear();
    fields->clear();
}

void System::runPreDrag(std::shared_ptr<System> self)
{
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
    externalSystem->useKineTrialStepStats(stats);
}

void System::useDynTrialStepStats(std::shared_ptr<SolverStatistics> stats) const
{
    externalSystem->useDynTrialStepStats(stats);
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
