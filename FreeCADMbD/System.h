/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
/*****************************************************************//**
 * \file   System.h
 * \brief  Multibody system of parts, joints, forces.
 * 
 * \author askoh
 * \date   May 2023
 *********************************************************************/

#pragma once

#include <optional>

//#include <memory>
//#include <vector>
//#include <functional>

#include "Item.h"
#include "MbDMath.h"
#include "ConstantGravity.h"
#include "Units.h"
#include "CharacteristicDimensions.h"
#include "DispIeJeO.h"
#include "DispIeJeKe.h"
#include "DispIeJeIe.h"

namespace MbD {
    enum class ScheduledAnalysis { Kinematic, Dynamic, QuasiStatic };
    enum class ScalingMode { Identity, Automatic };

    class Part;
    class AssemblyFrame;
    class JointIJ;
    class ContactIJ;
    class ConstraintSet;
    class LimitIJ;
    class SystemSolver;
    struct PositionAssemblyAttempt;
    class SymTime;
    class PhysicalTime;
    class Constraint;
    class PrescribedMotion;
    class ForceTorqueIJ;
    class ExternalSystem;
    class SolverStatistics;
    class EndFrames;

    class System : public Item
    {
        //ToDo: Needed members admSystem namedItems mbdTime parts jointsMotions forcesTorques sensors variables hasChanged mbdSystemSolver
    public:
        System() {}
        System(const std::string& str);
        static std::shared_ptr<System> With();
        static std::shared_ptr<System> With(const std::string& str);
        void initialize() override;

        void createAssemblyFrame();

        System* root() override;
        void initializeLocally() override;
        void initializeGlobally() override;
        void clear();
        std::shared_ptr<DispIeJeIe> useUniqueDispIeJeIe(std::shared_ptr<DispIeJeIe> displacement);
        void runPreDrag(std::shared_ptr<System> self);
        void runDragStep(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts) const;
        void runKINEMATIC(std::shared_ptr<System> self);
        void runDYNAMIC(std::shared_ptr<System> self);
        void runQUASISTATIC(std::shared_ptr<System> self);
        void runScheduled(std::shared_ptr<System> self, ScheduledAnalysis analysis, ScalingMode mode,
                          PositionAssemblyAttempt* initial = nullptr);
        void continueScheduled(ScheduledAnalysis analysis, PositionAssemblyAttempt* initial);
        // Build and initialize a fresh graph up to, but excluding, INPUT publication.
        void initializeScheduledInput(std::shared_ptr<System> self, ScalingMode mode);
        std::shared_ptr<std::vector<std::string>> discontinuitiesAtIC();
        void jointsMotionsLimitsDo(const std::function <void(std::shared_ptr<ConstraintSet>)>& f) const;
        // Lifecycle dependency order: assembly/parts -> world displacements ->
        // local displacements -> consumers. Preserve this order in both traversals.
        void partsJointsMotionsLimitsDo(const std::function <void(std::shared_ptr<Item>)>& f) const;
        void partsJointsMotionsLimitsForcesTorquesDo(const std::function <void(std::shared_ptr<Item>)>& f) const;
        void logString(const std::string& str) override;
        double mbdTimeValue() const;
        void mbdTimeValue(double t) const;
        std::shared_ptr<PhysicalTime> physicalTime() const;
        void setPhysicalTime(double seconds) const;
        std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> essentialConstraints() const;
        std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> displacementConstraints() const;
        std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> perpendicularConstraints() const;
        std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> allRedundantConstraints() const;
        std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> allConstraints() const;
        std::shared_ptr<std::vector<std::shared_ptr<Item>>> connectorList() const;
        void addPart(std::shared_ptr<Part> part);
        void addJoint(std::shared_ptr<JointIJ> joint);
        void addContact(std::shared_ptr<ContactIJ> contact);
        std::vector<std::shared_ptr<EndFrame>> contactEndFrames() const;
        size_t numberContactParameters(size_t first) const;
        void addMotion(std::shared_ptr<PrescribedMotion> motion);
        void addLimit(std::shared_ptr<LimitIJ> limit);
        void addForceTorque(std::shared_ptr<ForceTorqueIJ> forTor);
        void addGravity(std::shared_ptr<ConstantGravity> grav);
        // Query the assembled SI inputs before initialization. Leaves mbdUnits unchanged.
        CharacteristicDimensions candidateDimensions() const;
        double positionReferenceLength() const;
        enum class PreparationState { Unprepared, Preparing, Prepared, Failed };
        PreparationState preparationState() const { return preparation; }
        const std::optional<CharacteristicDimensions>& selectedDimensions() const { return selection; }
        // Opt-in preparation of a fresh, complete SI graph. Neither overload starts a solve.
        void nondimensionalize();
        void nondimensionalize(const Units& prescribed);
        void requireUsablePreparation() const;
        void calcCharacteristicDimensions();
        double calcCharacteristicTime() const;
        double calcCharacteristicMass() const;
        double calcCharacteristicLength() const;
        double maximumMass() const;
        double maximumMomentOfInertia() const;
        double translationLimit() const;
        double rotationLimit() const;
        void outputFor(AnalysisType type) const;
        bool limitsSatisfied() const;
        void deactivateLimits();
        void useKineTrialStepStats(std::shared_ptr<SolverStatistics> stats) const;
        void useDynTrialStepStats(std::shared_ptr<SolverStatistics> stats) const;

        std::shared_ptr<ExternalSystem> externalSystem;
        std::shared_ptr<AssemblyFrame> asmFrame;
        std::shared_ptr<std::vector<std::shared_ptr<Part>>> parts;
        std::shared_ptr<std::vector<std::shared_ptr<DispIeJeO>>> dispIeJeOs;  //Avoid duplication when used a lot.
        std::shared_ptr<std::vector<std::shared_ptr<DispIeJeIe>>> dispIeJeIes;
        std::shared_ptr<std::vector<std::shared_ptr<DispIeJeKe>>> dispIeJeKes;  //Avoid duplication when used a lot.
        std::shared_ptr<std::vector<std::shared_ptr<JointIJ>>> joints;
        std::shared_ptr<std::vector<std::shared_ptr<ContactIJ>>> contacts;
        std::shared_ptr<std::vector<std::shared_ptr<PrescribedMotion>>> motions;
        std::shared_ptr<std::vector<std::shared_ptr<LimitIJ>>> limits;
        std::shared_ptr<std::vector<std::shared_ptr<ForceTorqueIJ>>> forcesTorques;
        std::shared_ptr<std::vector<std::shared_ptr<ConstantGravity>>> fields;
        bool hasChanged = false;
        std::shared_ptr<SystemSolver> systemSolver;
        std::shared_ptr<Units> mbdUnits = Units::With();

        std::shared_ptr<SymTime> time;

    private:
        double geometricReferenceLength = 0.0;
        void prepareForSimulation(ScalingMode mode);
        void prepareDimensions(const Units* prescribed);
        CharacteristicDimensions::Samples dimensionSamples(bool geometryOnly) const;
        void requireUnprepared() const;
        PreparationState preparation = PreparationState::Unprepared;
        std::optional<CharacteristicDimensions> selection;
        std::optional<Units> preparedUnits;
        void finalizePhysicalTime();
        std::shared_ptr<PhysicalTime> physicalClock;
    };
}
