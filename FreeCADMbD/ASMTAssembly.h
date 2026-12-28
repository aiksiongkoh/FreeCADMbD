/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/

#pragma once
#include <cstddef>
#include <fstream>    
#include <optional>

#include "ASMTSpatialContainer.h"
//Required for initialization
#include "ASMTConstantGravity.h"
#include "ASMTSimulationParameters.h"
#include "ASMTAnimationParameters.h"
#include "System.h"
#include "PositionAssemblyReport.h"

namespace MbD {
    class ASMTPart;
    class ASMTKinematicIJ;
    class ASMTConstraintSet;
    class ASMTForceTorque;
    class ASMTJoint;
    class ASMTMotion;
    class ASMTLimit;
    class SystemSolver;
    class ASMTItemIJ;
    class MBDynSystem;
    class ASMTTime;

    class ASMTAssembly : public ASMTSpatialContainer
    {
        //
    public:
        struct SimplePendulumMotion
        {
            // theta is measured from the downward vertical in the x-y plane.
            double theta = 0.0;
            // omega is d(theta)/dt about the +z axis.
            double omega = 0.0;
            // Bob position relative to the pivot: x right, y up.
            double x = 0.0;
            double y = 0.0;
            // Bob velocity components in the same x-y frame.
            double vx = 0.0;
            double vy = 0.0;
        };

        ASMTAssembly() {}
        static constexpr size_t resultComparisonDigits = 3;
        static std::shared_ptr<ASMTAssembly> With();
        void initialize() override;
        void clearSimulationResults() override;
        static void runSinglePendulumSuperSimplified();
        static void runSinglePendulumSuperSimplified2();
        static void runSinglePendulumSimplified();
        static void runSinglePendulum();
        static std::shared_ptr<ASMTAssembly> pointPendulumRevJt_XY();
        static std::shared_ptr<ASMTAssembly> pointPendulumRevJt_YZ();
        static std::shared_ptr<ASMTAssembly> pointPendulumRevJt_ZX();
        static std::shared_ptr<ASMTAssembly> pointPendulumRevJt_XZ();
        static std::shared_ptr<ASMTAssembly> pointPendulumRevJt_YX();
        static SimplePendulumMotion exactSimplePendulumMotion(double time, double length, double gravity, double initialTheta, double initialOmega = 0.0);
        static std::shared_ptr<ASMTAssembly> assemblyFromFile(const std::string& str);
        static std::shared_ptr<ASMTAssembly> runDynFile(const std::string& fileName);
        static std::shared_ptr<ASMTAssembly> runKineFile(const std::string& fileName);
        static std::shared_ptr<ASMTAssembly> runQuasiStaticFile(const std::string& fileName);
        static std::shared_ptr<ASMTAssembly> runDraggingTest();
        static std::vector<std::string> linesFromFile(const std::string& fileName);
        static std::shared_ptr<ASMTAssembly> readWriteKineFile(const std::string& fileName);
        static std::shared_ptr<ASMTAssembly> readWriteDynFile(const std::string& fileName);
        static std::shared_ptr<ASMTAssembly> readWriteDynFile(const std::string& infilename, const std::string& outfilename);
        static std::shared_ptr<ASMTAssembly> readWriteReadDynFile(const std::string& fileName);

        ASMTAssembly* root() override;
        void setNotes(const std::string& str);
        void parseASMT(std::vector<std::string>& lines) override;
        void readNotes(std::vector<std::string>& lines);
        void readParts(std::vector<std::string>& lines);
        void readPart(std::vector<std::string>& lines);
        void readKinematicIJs(std::vector<std::string>& lines);
        void readKinematicIJ(std::vector<std::string>& lines);
        void readConstraintSets(std::vector<std::string>& lines);
        void readJoints(std::vector<std::string>& lines);
        void readMotions(std::vector<std::string>& lines);
        void readLimits(std::vector<std::string>& lines);
        void readGeneralConstraintSets(std::vector<std::string>& lines);
        void readForcesTorques(std::vector<std::string>& lines);
        void readConstantGravity(std::vector<std::string>& lines);
        void readSimulationParameters(std::vector<std::string>& lines);
        void readAnimationParameters(std::vector<std::string>& lines);
        void readSeries(std::vector<std::string>& lines);
        void readTimeSeries(std::vector<std::string>& lines);
        void readTimes(std::vector<std::string>& lines);
        void readAssemblySeries(std::vector<std::string>& lines);
        void readPartSeriesMany(std::vector<std::string>& lines);
        void readPartSeries(std::vector<std::string>& lines);
        void readJointSeriesMany(std::vector<std::string>& lines);
        void readJointSeries(std::vector<std::string>& lines);
        void readMotionSeriesMany(std::vector<std::string>& lines);
        void readMotionSeries(std::vector<std::string>& lines);
        void readForceTorqueSeries(std::vector<std::string>& lines);
        void readAllowRotationSeries(std::vector<std::string>& lines);
        void runDraggingLog(const std::string& chars);
        FColDsptr rOcmO() override;
        FColDsptr vOcmO() override;
        FColDsptr omeOpO() override;

        void outputFor(AnalysisType type);
        std::string reportComparisonWith(std::shared_ptr<ASMTItem> other) override;
        void preMbDrun(std::shared_ptr<System> mbdSys);
        void nondimensionalizeInputs(const System& model);
        void discardFailedPreparation(const System& model);
        void postMbDrun();
        std::shared_ptr<std::vector<std::shared_ptr<ASMTItemIJ>>> connectorList() const;
        void deleteMbD() override;
        void createMbD() override;
        void outputFile(std::string filename);
        void storeOnLevel(std::ofstream& os, size_t level) override;

        /* This function performs a one shot solve of the assembly.*/
        void solve();

        // Outcome of the latest simulation or drag initialization. Runtime only.
        enum class SimulationState { NotStarted, Running, Completed, Failed };
        SimulationState simulationState() const noexcept { return lastSimulationState; }
        bool simulationSucceeded() const noexcept { return lastSimulationState == SimulationState::Completed; }
        bool simulationFailed() const noexcept { return lastSimulationState == SimulationState::Failed; }
        const std::string& simulationErrorMessage() const noexcept { return lastSimulationError; }

        void runPreDrag();
        void runDragStep(std::shared_ptr<std::vector<std::shared_ptr<ASMTPart>>> dragParts) const;
        void runPostDrag();
        // Scheduled defaults use the current SI state, automatic scaling and verified position retry.
        void runKINEMATIC();
        void runDYNAMIC();
        void runQUASISTATIC();
        enum class StartState { Current, PreviousInput, InitiallyAssembled };
        // Explicit runScheduled selects scaling without enforcing verification or retry.
        // Both selections apply only to this run. The two-argument form uses Current.
        void runScheduled(ScheduledAnalysis analysis, ScalingMode mode);
        void runScheduled(ScheduledAnalysis analysis, ScalingMode mode, StartState start);
        void runScheduledWithPositionRetry(ScheduledAnalysis analysis, ScalingMode mode,
                                           StartState start = StartState::Current);
        const std::vector<PositionAssemblyAttempt>& positionAttempts() const { return attempts; }
        std::shared_ptr<ASMTSpatialContainer> spatialContainerAt(std::shared_ptr<ASMTAssembly> self, std::string& longname) const;
        std::shared_ptr<ASMTPart> partAt(const std::string& longname) const;
        std::shared_ptr<ASMTMarker> markerAt(std::string& longname) const;
        std::shared_ptr<ASMTJoint> jointAt(std::string& longname) const;
        std::shared_ptr<ASMTMotion> motionAt(std::string& longname) const;
        std::shared_ptr<ASMTForceTorque> forceTorqueAt(std::string& longname) const;
        std::shared_ptr<ASMTTime> geoTime() const;
        void updateFromMbD() override;
        std::shared_ptr<StateData> dataFromMbD() override;
        void compareResults2(AnalysisType type) override;
        void outputResults(AnalysisType type) override;
        void addTime(std::shared_ptr<ASMTTime> time);
        void addPart(std::shared_ptr<ASMTPart> part);
        void addJoint(std::shared_ptr<ASMTJoint> joint);
        void addMotion(std::shared_ptr<ASMTMotion> motion);
        void addForceTorque(std::shared_ptr<ASMTForceTorque> motion);
        void setConstantGravity(std::shared_ptr<ASMTConstantGravity> constantGravity);
        void setSimulationParameters(std::shared_ptr<ASMTSimulationParameters> simulationParameters);
        void setAnimationParameters(std::shared_ptr<ASMTAnimationParameters> animationParameters);
        std::shared_ptr<ASMTPart> partNamed(std::string partName) const;
        std::shared_ptr<ASMTPart> partPartialNamed(std::string partialName) const;
        void storeOnLevelNotes(std::ofstream& os, size_t level);
        void storeOnLevelParts(std::ofstream& os, size_t level);
        void storeOnLevelKinematicIJs(std::ofstream& os, size_t level);
        void storeOnLevelConstraintSets(std::ofstream& os, size_t level);
        void storeOnLevelForceTorques(std::ofstream& os, size_t level);
        void storeOnLevelJoints(std::ofstream& os, size_t level);
        void storeOnLevelMotions(std::ofstream& os, size_t level);
        void storeOnLevelGeneralConstraintSets(std::ofstream& os, size_t level);
        void storeOnTimeSeries(std::ofstream& os) override;
        void setinFileName(const std::string& str);
        void setoutFileName(const std::string& str);
        void storeInputState() override;
        bool hasInputState() const override;
        void updateFromInputState() override;
        bool hasInitiallyAssembledState() const override;
        void updateFromInitiallyAssembledState() override;
        void combineInputInitialConditionsWithCalculationResults();

        std::string inFileName = "";
        std::string outFileName = "";
        std::string notes = "(Text string: '' runs: (Core.RunArray runs: #() values: #()))";
        std::shared_ptr<std::vector<std::shared_ptr<ASMTPart>>> parts = std::make_shared<std::vector<std::shared_ptr<ASMTPart>>>();
        std::shared_ptr<std::vector<std::shared_ptr<ASMTKinematicIJ>>> kinematicIJs = std::make_shared<std::vector<std::shared_ptr<ASMTKinematicIJ>>>();
        std::shared_ptr<std::vector<std::shared_ptr<ASMTConstraintSet>>> constraintSets = std::make_shared<std::vector<std::shared_ptr<ASMTConstraintSet>>>();
        std::shared_ptr<std::vector<std::shared_ptr<ASMTJoint>>> joints = std::make_shared<std::vector<std::shared_ptr<ASMTJoint>>>();
        std::shared_ptr<std::vector<std::shared_ptr<ASMTMotion>>> motions = std::make_shared<std::vector<std::shared_ptr<ASMTMotion>>>();
        std::shared_ptr<std::vector<std::shared_ptr<ASMTLimit>>> limits = std::make_shared<std::vector<std::shared_ptr<ASMTLimit>>>();
        std::shared_ptr<std::vector<std::shared_ptr<ASMTForceTorque>>> forcesTorques = std::make_shared<std::vector<std::shared_ptr<ASMTForceTorque>>>();
        std::shared_ptr<ASMTConstantGravity> constantGravity = nullptr;
        std::shared_ptr<ASMTSimulationParameters> simulationParameters = nullptr;
        std::shared_ptr<ASMTAnimationParameters> animationParameters = nullptr;
        std::shared_ptr<std::vector<double>> itimes = std::make_shared<std::vector<double>>();
        std::shared_ptr<std::vector<double>> times = std::make_shared<std::vector<double>>();
        std::shared_ptr<ASMTTime> asmtTime;
        std::shared_ptr<System> mbdSystem = nullptr;
        MBDynSystem* mbdynItem = nullptr;

    protected:
        // Only after the initial position stack has unwound, with unchanged SI
        // model definitions. Rebuilds to the INPUT boundary without solving.
        void reconstructScheduledInput(std::shared_ptr<System> previous);

    private:
        // Keep the original result rows separate from the solver's calculated samples.
        std::vector<std::string> importedResultLines;
        std::string resultDefinition;
        void storeSimulationDefinition(std::ofstream& os, size_t level);
        std::string simulationDefinition();
        double synchronizeClock();
        void releaseSolverBindings();
        void verifyReconstructedInput();
        struct AssemblyState;
        using AssemblySnapshot = std::shared_ptr<const AssemblyState>;
        AssemblySnapshot assemblyInput, assemblyInitial;
        void storeState(StateKind kind);
        void storeInitiallyAssembledState();
        bool compatibleAssemblyState(const AssemblySnapshot& state) const;
        void restoreState(StateKind kind);
        void runSimulation(std::optional<ScheduledAnalysis> analysis, ScalingMode mode, StartState start,
                           bool allowPositionRetry = false);
        void runWithPositionRetry(ScheduledAnalysis analysis, ScalingMode mode);
        std::vector<PositionAssemblyAttempt> attempts;
        SimulationState lastSimulationState = SimulationState::NotStarted;
        std::string lastSimulationError;
    };
}

