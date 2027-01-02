/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once

#include <memory>
#include <numbers>
#include <vector>
#include <functional> 
#include <set> 

#include "Solver.h"
#include "PositionAssemblyReport.h"
#include "System.h"
#include "LimitIJ.h"
#include "IntegratorInterface.h"
 //#include "Constraint.h"
 //#include "NewtonRaphson.h"
 //#include "QuasiIntegrator.h"

namespace MbD {
	class System;
	class Constraint;
	class Solver;
	class IntegratorInterface;
    class CollisionIntegrator;
    class IntermittentCVCVContact;

	class SystemSolver : public Solver
	{
		//system parts jointsMotions forcesTorques sensors variables icTypeSolver setsOfRedundantConstraints errorTolPosKine errorTolAccKine 
		//iterMaxPosKine iterMaxAccKine basicIntegrator tstartPasts tstart hmin hmax tend toutFirst hout direction corAbsTol corRelTol 
		//intAbsTol intRelTol iterMaxDyn orderMax translationLimit rotationLimit 
	public:
		SystemSolver() {}
		SystemSolver(System* x) : system(x) {}
		static std::shared_ptr<SystemSolver> With();
		void initialize() override;

		void run() override;
		void setSystem(Solver* sys) override;
		void initializeLocally() override;
		void validateSimulationTimes() const;
		void validateStepSizeLimits() const;
		void nondimensionalizeTimes(const std::shared_ptr<Units>& units);
		double secondsPerTimeUnit() const;
		void nondimensionalizeMovementLimits(const std::shared_ptr<Units>& units);
		double translationSpeedThreshold() const { return linearThreshold; }
		double rotationSpeedThreshold() const { return angularThreshold; }
		void initializeGlobally() override;
        void runAllIC(PositionAssemblyAttempt* initial = nullptr, bool verifyRestart = false);
        const std::optional<PositionAssemblyReport>& lastPositionAssemblyReport() const { return positionReport; }
		void runPosIC();
		void runVelIC();
		void runAccIC();
		void runStaticIC();
		bool needToRedoPosIC();
		void preCollision();
		void runCollisionDerivativeIC();
		void runBasicCollision();
		void runBasicKinematic();
		void runPreDrag();
		void runDragStep(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts);
		void runQuasiKinematic();
		void runQuasiStatic();
        void runBasicDynamic(bool verifyRestarts = false);
		void runPosKine();
		void runVelKine();
		void runAccKine();
		void runPosICDrag(std::shared_ptr<std::vector<std::shared_ptr<Part>>> dragParts);
		void runPosICDragLimit();
		void runPosICKine();
		void runVelICKine();
		void runAccICKine();
		void partsJointsMotionsLimitsDo(const std::function <void(std::shared_ptr<Item>)>& f);
		void logString(const std::string& str) override;
		std::shared_ptr<std::vector<std::shared_ptr<Part>>> parts();
		std::shared_ptr<std::vector<std::shared_ptr<LimitIJ>>> limits();
		size_t numberContactParameters(size_t first) const;
		//std::shared_ptr<std::vector<UHolder>> uHolders();
		std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> essentialConstraints();
		std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> displacementConstraints();
		std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> perpendicularConstraints();
		std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> allRedundantConstraints();
		std::shared_ptr<std::vector<std::shared_ptr<Constraint>>> allConstraints();

		virtual void postNewtonRaphson();
		void partsJointsMotionsLimitsForcesTorquesDo(const std::function <void(std::shared_ptr<Item>)>& f);
		void discontinuityBlock();
		double startTime();
		double outputStepSize();
		double maxStepSize();
		double minStepSize();
		double firstOutputTime();
        double scheduledOutputTime(size_t index) const;
        struct OutputInterval {
            double origin, duration, minimum, maximum, secondsPerUnit;
        };
        OutputInterval scheduledInterval(size_t index) const;
		double endTime();
		void settime(double tnew);
		void errorTol(double tol);
		double integrationRelativeTolerance();
		double integrationAbsoluteTolerance();
		double correctorRelativeTolerance();
		double correctorAbsoluteTolerance();

		void tstartPastsAddFirst(double t);
		void output();
		void time(double t);
		void useKineTrialStepStats(std::shared_ptr<SolverStatistics> stats);
		void useDynTrialStepStats(std::shared_ptr<SolverStatistics> stats);
		void useDAEStepStats(std::shared_ptr<SolverStatistics> stats);
		void deactivateLimits();
		bool limitsSatisfied();

		System* system = nullptr; //Use raw pointer when pointing backwards.
		std::shared_ptr<Solver> icTypeSolver;
		std::shared_ptr<std::vector<std::shared_ptr<std::set<std::string>>>> setsOfRedundantConstraints;

		double errorTolPosKine = 1.0e-6;
		double errorTolAccKine = 1.0e-6;
		size_t iterMaxPosKine = 25;
		size_t iterMaxAccKine = 25;
		std::shared_ptr <IntegratorInterface> basicIntegrator;
        std::shared_ptr<CollisionIntegrator> collisionIntegrator;
        std::shared_ptr<IntermittentCVCVContact> collisionJoint;
        double collisionMaxStep = 1.0;
		std::shared_ptr<std::vector<double>> tstartPasts = std::make_shared<std::vector<double>>();
		double tstart = 0.0;
		double tend = 25;
		double toutFirst = 0.0;
        size_t firstOutputIndex = 1;
		double hmin = 1.0e-9;
		double hmax = 1.0;
		double hout = 1.0e-1;
		double direction = 1;
		double corAbsTol = 0.0;
		double corRelTol = 0.0;
		double intAbsTol = 0.0;
		double intRelTol = 0.0;
		size_t iterMaxDyn = 0;
		size_t orderMax = 0;
		bool highAccuracy = false;
        // Opt-in warnings only. Geometric verification is always active.
        bool diagnoseRemovedDerivatives = false;
        double diagnosticTimeScale = 0.0;
        void verifyRemovedConstraints(bool solvedDerivatives);
        void verifyAcceptedState(bool solvedDerivatives);
		double translationLimit = 0.0;
		double rotationLimit = std::numbers::pi / 6.0;

	private:
        friend class ASMTAssembly;
        friend class DynIntegrator;
        std::shared_ptr<class TravelVerification> travelVerification;
        void runPositionPass(PositionAssemblyAttempt* initial);
        std::optional<PositionAssemblyReport> positionReport;
		// Numerical cutoffs for nondimensional part rates.
		static constexpr double linearThreshold = 1.0e-15;
		static constexpr double angularThreshold = 1.0e-15;
		bool movementLimitsClosed = false;
		bool timeConversionClosed = false;
		double scheduleTimeScale = 1.0;
        double startSeconds = 0.0, endSeconds = 0.0, intervalSeconds = 0.0;
        double minStepSeconds = 0.0, maxStepSeconds = 0.0;
	};
}

