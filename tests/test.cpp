#include "pch.h"
#include "NumericalChecks.h"
#include <gtest/gtest-spi.h>
#include <array>
#include <cmath>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numbers>
#include <sstream>
#include <CADSystem.h>
#include <ASMTAssembly.h>
#include <SimulationStoppingError.h>
#include <functional>
#include <ASMTPart.h>
#include <ASMTMarker.h>
#include <ASMTCurveMarker.h>
#include <ASMTIntermittentCurveCurveContact.h>
#include <ASMTPrincipalMassMarker.h>
#include <ASMTConstantGravity.h>
#include <ASMTTime.h>
#include <ASMTRefPoint.h>
#include <ASMTJoint.h>
#include <ASMTAngleJoint.h>
#include <ASMTParallelAxesJoint.h>
#include <AngleJoint.h>
#include <ASMTMotion.h>
#include <ASMTRotationLimit.h>
#include <ASMTTranslationLimit.h>
#include <RotationLimitIJ.h>
#include <TranslationLimitIJ.h>
#include <Constraint.h>
#include <System.h>
#include <ASMTRevoluteJoint.h>
#include <ASMTRotationalMotion.h>
#include <ASMTForceTorqueInLine.h>
#include <ASMTForceTorqueGeneral.h>
#include <ASMTGeneralMotion.h>
#include <MBDynSystem.h>
#include <MBDynRodJoint.h>
#include <ForceTorqueData.h>
#include <PosVelAccData.h>
#include <ASMTCVCVContact.h>
#include <GESpMatParPvPrecise.h>
#include <MomentOfInertiaSolver.h>
#include <BasicUserFunction.h>
#include <Constant.h>
#include <EulerAngles.h>
#include <ExactPendulum.h>
#include <BasicDAEIntegrator.h>
#include <DynIntegrator.h>
#include <SystemSolver.h>
#include <Part.h>
#include <SolverStatistics.h>
#include <ForceTorqueIJ.h>
#include <JointIJ.h>
#include <ASMTRefItem.h>
#include <CADSymbolicFunction.h>
#include <Product.h>
#include <Sum.h>
#include <stdexcept>

using namespace MbD;

namespace
{
    class CoutRedirect
    {
    public:
        explicit CoutRedirect(std::ostream &target)
            : oldBuffer(std::cout.rdbuf(target.rdbuf()))
        {
        }

        ~CoutRedirect()
        {
            std::cout.rdbuf(oldBuffer);
        }

        CoutRedirect(const CoutRedirect &) = delete;
        CoutRedirect &operator=(const CoutRedirect &) = delete;

    private:
        std::streambuf *oldBuffer;
    };

    struct PendulumRevJtDiffs
    {
        double tol = 0.0;
        double maxRightDiff = 0.0;
        double maxUpDiff = 0.0;
        double maxBryDiff = 0.0;
        double maxOmeDiff = 0.0;
        double maxAlpDiff = 0.0;
    };

    template <typename LengthFunction, typename OmegaNaturalFunction>
    PendulumRevJtDiffs pendulumRevJt_XYRegressionDiffs(const std::string &filename,
                                                       int idigit,
                                                       LengthFunction lengthFunction,
                                                       OmegaNaturalFunction omegaNaturalFunction)
    {
        // The ASMT files model pendulums swinging in the x-y plane about +z.
        // theta is measured counter-clockwise from the downward vertical.
        SCOPED_TRACE(::testing::Message() << filename << ", idigit=" << idigit);
        PendulumRevJtDiffs diffs;
        diffs.tol = std::pow(10.0, -idigit);
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + filename);
        auto simPara = assembly->simulationParameters;
        simPara->setAllTolForNDigit(idigit);
        auto pendulum = assembly->partNamed("/Assembly1/Part1");

        auto length = lengthFunction(pendulum);
        auto gravity = -assembly->constantGravity->g->at(1);
        auto theta0 = pendulum->rotationMatrix->bryantAngles()->at(2) + std::numbers::pi / 2.0;
        auto omega0 = pendulum->omega3D->at(2);
        auto exactPendulum = ExactPendulum(theta0, omega0, omegaNaturalFunction(gravity, length));
        size_t n = (simPara->tend - simPara->tstart) / simPara->hout;
        n = n + 2; // add count for input and initial time
        assembly->runDYNAMIC();

        EXPECT_EQ(n, assembly->times->size());
        EXPECT_EQ(n, pendulum->xs->size());
        EXPECT_EQ(n, pendulum->ys->size());
        EXPECT_EQ(n, pendulum->bryzs->size());
        EXPECT_EQ(n, pendulum->omezs->size());
        EXPECT_EQ(n, pendulum->alpzs->size());
        if (n != assembly->times->size() || n != pendulum->xs->size() || n != pendulum->ys->size() || n != pendulum->bryzs->size() || n != pendulum->omezs->size() || n != pendulum->alpzs->size())
        {
            diffs.maxRightDiff = std::numeric_limits<double>::max();
            diffs.maxUpDiff = std::numeric_limits<double>::max();
            diffs.maxBryDiff = std::numeric_limits<double>::max();
            diffs.maxOmeDiff = std::numeric_limits<double>::max();
            diffs.maxAlpDiff = std::numeric_limits<double>::max();
            return diffs;
        }

        for (size_t i = 1; i < n; i++)
        {
            SCOPED_TRACE(::testing::Message() << "sample=" << i << ", time=" << assembly->times->at(i));
            if (!std::isfinite(assembly->times->at(i))) {
                ADD_FAILURE() << "Nonfinite pendulum time";
                return diffs;
            }
            auto exactResult = exactPendulum.result(assembly->times->at(i));
            auto bryz = exactResult.theta - std::numbers::pi / 2.0;
            auto x = (length * std::sin(exactResult.theta)) - (length * std::cos(bryz));
            auto y = (-length * std::cos(exactResult.theta)) - (length * std::sin(bryz));
            regression::recordMaximum(diffs.maxRightDiff, std::abs(x - pendulum->xs->at(i)));
            regression::recordMaximum(diffs.maxUpDiff, std::abs(y - pendulum->ys->at(i)));
            regression::recordMaximum(diffs.maxBryDiff, std::abs(bryz - pendulum->bryzs->at(i)));
            auto omez = exactResult.omega;
            regression::recordMaximum(diffs.maxOmeDiff, std::abs(omez - pendulum->omezs->at(i)));
            auto alpz = exactResult.alpha;
            regression::recordMaximum(diffs.maxAlpDiff, std::abs(alpz - pendulum->alpzs->at(i)));
        }
        return diffs;
    }

    // Map each plane to XY coordinates, including the signed rotation axis.
    // Bryant-angle conventions need separate offsets and signs.
    void pointPendulumPlaneEquivalence(const std::string& plane,
                                       size_t rightAxis, size_t upAxis,
                                       size_t rotationAxis, size_t bryantAxis,
                                       double rotationSign, double angleSign, double angleOffset)
    {
        for (int idigit = 4; idigit <= 6; ++idigit)
        {
            SCOPED_TRACE(::testing::Message() << plane << ", idigit=" << idigit);
            const auto tol = std::pow(10.0, -idigit);
            auto xy = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
            auto other = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_" + plane + ".asmt");
            xy->simulationParameters->setAllTolForNDigit(idigit);
            other->simulationParameters->setAllTolForNDigit(idigit);
            auto pxy = xy->partNamed("/Assembly1/Part1");
            auto part = other->partNamed("/Assembly1/Part1");
            const auto theta = [=](double bryant)
            {
                return std::remainder(angleSign * bryant + angleOffset, 2.0 * std::numbers::pi);
            };
            const auto theta0 = pxy->rotationMatrix->bryantAngles()->at(2) + std::numbers::pi / 2.0;
            EXPECT_NEAR(theta0, theta(part->rotationMatrix->bryantAngles()->at(bryantAxis)), 1e-14);
            EXPECT_DOUBLE_EQ(pxy->omega3D->at(2), rotationSign * part->omega3D->at(rotationAxis));
            const auto length = pxy->principalMassMarker->position3D->at(0);
            EXPECT_DOUBLE_EQ(length, part->principalMassMarker->position3D->at(0));
            EXPECT_DOUBLE_EQ(xy->constantGravity->g->at(1), other->constantGravity->g->at(upAxis));
            EXPECT_DOUBLE_EQ(xy->simulationParameters->tend, other->simulationParameters->tend);
            EXPECT_DOUBLE_EQ(xy->simulationParameters->tstart, other->simulationParameters->tstart);
            EXPECT_DOUBLE_EQ(xy->simulationParameters->hout, other->simulationParameters->hout);
            ExactPendulum exact(theta0, pxy->omega3D->at(2), std::sqrt(-xy->constantGravity->g->at(1) / length));
            xy->runDYNAMIC();
            other->runDYNAMIC();
            ASSERT_TRUE(xy->simulationSucceeded()) << xy->simulationErrorMessage();
            ASSERT_TRUE(other->simulationSucceeded()) << other->simulationErrorMessage();
            const size_t n = static_cast<size_t>((xy->simulationParameters->tend - xy->simulationParameters->tstart) / xy->simulationParameters->hout) + 2;
            ASSERT_EQ(n, xy->times->size());
            ASSERT_EQ(n, other->times->size());
            const auto positions = std::array{part->xs, part->ys, part->zs};
            const auto angles = std::array{part->bryxs, part->bryys, part->bryzs};
            const auto omegas = std::array{part->omexs, part->omeys, part->omezs};
            const auto alphas = std::array{part->alpxs, part->alpys, part->alpzs};
            const auto bryants = angles.at(bryantAxis);
            const auto omega = omegas.at(rotationAxis);
            const auto alpha = alphas.at(rotationAxis);
            for (const auto& history : {pxy->xs, pxy->ys, pxy->zs, pxy->bryzs, pxy->omezs, pxy->alpzs,
                                       part->xs, part->ys, part->zs, bryants, omega, alpha})
            {
                ASSERT_EQ(n, history->size());
                for (size_t i = 1; i < n; ++i)
                    ASSERT_TRUE(std::isfinite(history->at(i))) << "sample=" << i;
            }
            PendulumRevJtDiffs between, analytic;
            for (size_t i = 1; i < n; ++i) // Exclude the unevaluated input state.
            {
                SCOPED_TRACE(::testing::Message() << "sample=" << i);
                ASSERT_TRUE(std::isfinite(xy->times->at(i)) && std::isfinite(other->times->at(i)));
                EXPECT_NEAR(xy->times->at(i), other->times->at(i), 1e-14);
                for (const auto& position : positions)
                    EXPECT_NEAR(position->at(i), 0.0, 5.0 * tol);
                regression::recordMaximum(between.maxRightDiff, std::abs(pxy->xs->at(i) - positions.at(rightAxis)->at(i)));
                regression::recordMaximum(between.maxUpDiff, std::abs(pxy->ys->at(i) - positions.at(upAxis)->at(i)));
                EXPECT_NEAR(pxy->zs->at(i), rotationSign * positions.at(rotationAxis)->at(i), 10.0 * tol);
                const auto thetaXY = pxy->bryzs->at(i) + std::numbers::pi / 2.0;
                const auto thetaOther = theta(bryants->at(i));
                const auto omegaOther = rotationSign * omega->at(i);
                const auto alphaOther = rotationSign * alpha->at(i);
                regression::recordMaximum(between.maxBryDiff, std::abs(thetaXY - thetaOther));
                regression::recordMaximum(between.maxOmeDiff, std::abs(pxy->omezs->at(i) - omegaOther));
                regression::recordMaximum(between.maxAlpDiff, std::abs(pxy->alpzs->at(i) - alphaOther));
                const auto reference = exact.result(other->times->at(i));
                regression::recordMaximum(analytic.maxBryDiff, std::abs(thetaOther - reference.theta));
                regression::recordMaximum(analytic.maxOmeDiff, std::abs(omegaOther - reference.omega));
                regression::recordMaximum(analytic.maxAlpDiff, std::abs(alphaOther - reference.alpha));
            }
            const auto report = [&](const std::string& label, const PendulumRevJtDiffs& d)
            {
                std::ostringstream message;
                message << std::setprecision(12) << "Pendulum comparison idigit=" << idigit << " " << label
                        << " theta=" << d.maxBryDiff << " omega=" << d.maxOmeDiff << " alpha=" << d.maxAlpDiff << '\n';
                std::cout << message.str();
            };
            report("XY-" + plane, between);
            report(plane + "-exact", analytic);
            // Preserve standalone analytic bounds; XY has its own regression.
            EXPECT_LE(analytic.maxBryDiff, 5.0 * tol);
            EXPECT_LE(analytic.maxOmeDiff, 50.0 * tol);
            EXPECT_LE(analytic.maxAlpDiff, 500.0 * tol);
            // Independent adaptive runs may use the sum of their error budgets.
            EXPECT_LE(between.maxRightDiff, 10.0 * tol);
            EXPECT_LE(between.maxUpDiff, 10.0 * tol);
            EXPECT_LE(between.maxBryDiff, 10.0 * tol);
            EXPECT_LE(between.maxOmeDiff, 100.0 * tol);
            EXPECT_LE(between.maxAlpDiff, 1000.0 * tol);
        }
    }
}

TEST(NumericalChecks, NonfiniteSamplesFailEvenBetweenValidPeaks)
{
    constexpr double infinity = std::numeric_limits<double>::infinity();
    for (double invalid : {std::numeric_limits<double>::quiet_NaN(), infinity, -infinity}) {
        SCOPED_TRACE(invalid);
        double peak = 0.0;
        EXPECT_TRUE(regression::recordMaximum(peak, 2.0));
        EXPECT_NONFATAL_FAILURE(regression::recordMaximum(peak, invalid), "Nonfinite maximum comparison");
        EXPECT_DOUBLE_EQ(2.0, peak);
        EXPECT_FALSE(regression::recordMaximum(peak, 1.0));
        EXPECT_FALSE(regression::recordMaximum(peak, 2.0));
        EXPECT_TRUE(regression::recordMaximum(peak, 3.0));
        EXPECT_DOUBLE_EQ(3.0, peak);
        EXPECT_NONFATAL_FAILURE(regression::recordMaximum(invalid, 1.0), "Nonfinite maximum comparison");
    }
}

TEST(NumericalChecks, RejectsOverflowInDerivedError)
{
    const double large = std::numeric_limits<double>::max();
    double peak = 0.0;
    EXPECT_TRUE(regression::recordMaximum(peak, large));
    const double error = std::abs(large - (-large));
    EXPECT_NONFATAL_FAILURE(regression::recordMaximum(peak, error), "Nonfinite maximum comparison");
    EXPECT_DOUBLE_EQ(large, peak);
}

TEST(NumericalChecks, LowerBoundsRequireFiniteOperands)
{
    constexpr double infinity = std::numeric_limits<double>::infinity();
    for (double invalid : {std::numeric_limits<double>::quiet_NaN(), infinity, -infinity}) {
        EXPECT_FALSE(regression::finiteGreaterThan(invalid, 1.0));
        EXPECT_FALSE(regression::finiteGreaterThan(1.0, invalid));
    }
    EXPECT_FALSE(regression::finiteGreaterThan(1.0, 1.0));
    EXPECT_TRUE(regression::finiteGreaterThan(std::nextafter(1.0, 2.0), 1.0));
}

TEST(FreeCADMbD, symbolicStr)
{
    auto constant = Constant::With(3.25);
    EXPECT_EQ("3.25", constant->str());
}

namespace {
    class GuardedSymbolicVariable : public CADSymbolicFunction {
    public:
        double getValue() override {
            ++evaluations;
            if (!ready) throw std::logic_error("Variable evaluated before initialization");
            return 5.0;
        }
        bool ready = false;
        size_t evaluations = 0;
    };
}

TEST(SymbolicSimplification, FoldedConstantsDoNotEvaluateDiscardedVariables)
{
    auto variable = std::make_shared<GuardedSymbolicVariable>();
    const auto zeroProduct = [&]() {
        return Symbolic::times(Constant::With(0), variable);
    };
    const auto sum = Symbolic::sum(Constant::With(1), zeroProduct());
    auto result = sum->simplified();
    ASSERT_TRUE(result->isConstant());
    EXPECT_DOUBLE_EQ(result->getValue(), 1);

    // Keep the nested product to exercise Product's recursive folding directly.
    auto product = std::make_shared<Product>();
    product->terms->push_back(Constant::With(2));
    product->terms->push_back(zeroProduct());
    result = product->simplifyUntil(product, std::make_shared<std::unordered_set<Symsptr>>());
    ASSERT_TRUE(result->isConstant());
    EXPECT_DOUBLE_EQ(result->getValue(), 0);
    EXPECT_EQ(variable->evaluations, 0);
}

TEST(SymbolicSimplification, RetainedVariablesAreEvaluatedOnlyWhenRequested)
{
    auto variable = std::make_shared<GuardedSymbolicVariable>();
    auto sum = Symbolic::sum(Constant::With(3), variable)->simplified();
    auto product = Symbolic::times(Constant::With(3), variable)->simplified();
    EXPECT_FALSE(sum->isConstant());
    EXPECT_FALSE(product->isConstant());
    EXPECT_EQ(variable->evaluations, 0);
    variable->ready = true;
    EXPECT_DOUBLE_EQ(sum->getValue(), 8);
    EXPECT_DOUBLE_EQ(product->getValue(), 15);
}

TEST(StepSizeLimits, RejectsNonfiniteNegativeZeroMaximumAndReversedBounds)
{
    auto solver = SystemSolver::With();
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    for (double value : {-0.1, -inf, inf, nan})
    {
        solver->hmin = value;
        solver->hmax = 1.0;
        EXPECT_THROW(solver->validateStepSizeLimits(), SimulationStoppingError);
        solver->hmin = 0.0;
        solver->hmax = value;
        EXPECT_THROW(solver->validateStepSizeLimits(), SimulationStoppingError);
    }
    solver->hmax = 0.0;
    EXPECT_THROW(solver->validateStepSizeLimits(), SimulationStoppingError);
    solver->hmax = 0.01;
    solver->hmin = std::nextafter(solver->hmax, inf);
    EXPECT_THROW(solver->validateStepSizeLimits(), SimulationStoppingError);
}

TEST(StepSizeLimits, AllowsZeroMinimumEqualBoundsAndIndependentOutputSpacing)
{
    auto solver = SystemSolver::With();
    solver->hmax = 0.01;
    for (double end : {1.0, -1.0})
    {
        solver->tend = end;
        for (double interval : {0.005, 0.04})
        {
            solver->hout = interval;
            solver->hmin = 0.0;
            EXPECT_NO_THROW(solver->validateStepSizeLimits());
            solver->hmin = solver->hmax;
            EXPECT_NO_THROW(solver->validateStepSizeLimits());
        }
    }
}

TEST(ProgressSeconds, SignedTrialTimesUseTheClockScaleWithoutChangingStatistics)
{
    auto model = System::With();
    auto solver = model->systemSolver;
    solver->tstart = solver->tend = 2.0;
    solver->translationLimit = 5.0;
    solver->rotationLimit = 0.25;
    model->nondimensionalize(Units(0.25, 4.0, 2.0, 1.0));
    auto stats = SolverStatistics::With();
    stats->istep = 7;
    stats->t = 4.0; // The trial starts at 1.0 s, distinct from the live clock.
    stats->h = -0.5;
    stats->order = 3;
    stats->corIterNo = 1;
    stats->truncError = 0.125;
    std::ostringstream output;
    {
        CoutRedirect capture(output);
        solver->useDynTrialStepStats(stats);
        solver->useKineTrialStepStats(stats);
    }
    EXPECT_EQ("7 t=1.0 s o=3 h=-0.125 s it=2 e=0.125\n"
              "7 t=1.0 s h=-0.125 s\n", output.str());
    EXPECT_EQ(4.0, stats->t);
    EXPECT_EQ(-0.5, stats->h);
    EXPECT_EQ(0.125, stats->truncError);
    EXPECT_EQ(8.0, model->mbdTimeValue());
}

TEST(ProgressSeconds, ScheduledKinematicAndQuasiStaticStepsShowOnlyPhysicalTimes)
{
    for (auto analysis : {ScheduledAnalysis::Kinematic, ScheduledAnalysis::QuasiStatic})
        for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
            SCOPED_TRACE(testing::Message() << "analysis " << static_cast<int>(analysis)
                                            << " mode " << static_cast<int>(mode));
            auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonKineXY.asmt");
            assembly->simulationParameters->tend = 0.12;
            assembly->simulationParameters->seterrorTol(1.0e-12);
            std::ostringstream output;
            {
                CoutRedirect capture(output);
                assembly->runScheduled(analysis, mode);
            }
            ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
            std::istringstream lines(output.str());
            std::string line;
            size_t checked = 0;
            while (std::getline(lines, line)) {
                const auto time = line.find(" t=");
                if (time == std::string::npos) continue;
                const auto step = line.find(" s h=");
                ASSERT_NE(std::string::npos, step) << line;
                EXPECT_TRUE(line.ends_with(" s")) << line;
                EXPECT_NEAR(0.04*checked, std::stod(line.substr(time+3)), 1.0e-14);
                EXPECT_NEAR(0.04, std::stod(line.substr(step+5)), 1.0e-14);
                ++checked;
            }
            EXPECT_GE(checked, 3u);
        }
}

TEST(StepSizeLimits, RejectsBeforeOutputAndRecoversWithZeroMinimum)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    auto parameters = assembly->simulationParameters;
    parameters->hmin = 0.02;
    parameters->hmax = 0.01;
    for (auto run : {&ASMTAssembly::runDYNAMIC, &ASMTAssembly::runKINEMATIC,
                     &ASMTAssembly::runQUASISTATIC})
    {
        std::invoke(run, assembly);
        ASSERT_TRUE(assembly->simulationFailed());
        EXPECT_NE(std::string::npos, assembly->simulationErrorMessage().find("hmin"));
        EXPECT_NE(std::string::npos, assembly->simulationErrorMessage().find("hmax"));
        EXPECT_TRUE(assembly->times->empty());
    }
    parameters->hmin = 0.0;
    parameters->hout = 0.04;
    parameters->tend = 0.08;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_EQ(4u, assembly->times->size());
    EXPECT_NEAR(0.08, assembly->times->back(), 1.0e-12);
}

TEST(StepSizeLimits, PreservesDynamicStartupPolicy)
{
    // Dynamic startup uses the domain suggestions without the regular step bounds.
    auto system = System::With();
    auto dynamics = DynIntegrator::With();
    dynamics->setSystem(system->systemSolver.get());
    dynamics->hmin = 0.01;
    dynamics->hmax = 0.1;
    EXPECT_DOUBLE_EQ(0.001, dynamics->suggestSmallerOrAcceptFirstStepSize(0.001));
    EXPECT_DOUBLE_EQ(0.2, dynamics->suggestSmallerOrAcceptFirstStepSize(0.2));
}

TEST(StepSizeLimits, NoIntegrationBoundsRequiredForInitialConditionsOrDragging)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    assembly->simulationParameters->tend = assembly->simulationParameters->tstart;
    assembly->simulationParameters->hmax = 0.0;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_EQ(2u, assembly->times->size());

    auto drag = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/runPreDragBackhoe1.asmt");
    drag->simulationParameters->hmax = 0.0;
    drag->runPreDrag();
    EXPECT_TRUE(drag->simulationSucceeded()) << drag->simulationErrorMessage();
}

TEST(SimulationTimes, RejectsInvalidSchedulesBeforeOutputAndAllowsInitialConditionsOnly)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    auto parameters = assembly->simulationParameters;
    parameters->hout = 0.0;
    for (auto run : {&ASMTAssembly::runDYNAMIC, &ASMTAssembly::runKINEMATIC,
                     &ASMTAssembly::runQUASISTATIC})
    {
        std::invoke(run, assembly);
        ASSERT_TRUE(assembly->simulationFailed());
        EXPECT_NE(std::string::npos, assembly->simulationErrorMessage().find("hout"));
        EXPECT_TRUE(assembly->times->empty());
    }
    parameters->tend = parameters->tstart;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_EQ(2u, assembly->times->size());
    EXPECT_DOUBLE_EQ(parameters->tstart, assembly->times->back());

    auto drag = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/runPreDragBackhoe1.asmt");
    drag->simulationParameters->hout = 0.0;
    drag->runPreDrag();
    EXPECT_TRUE(drag->simulationSucceeded()) << drag->simulationErrorMessage();
}

TEST(SimulationTimes, RejectsNonfiniteTimesInvalidIntervalsAndUnrepresentableFirstOutput)
{
    auto solver = SystemSolver::With();
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double largest = std::numeric_limits<double>::max();
    for (double value : {inf, -inf, nan})
    {
        solver->tstart = value;
        EXPECT_THROW(solver->validateSimulationTimes(), SimulationStoppingError);
        solver->tstart = 0.0;
        solver->tend = value;
        EXPECT_THROW(solver->validateSimulationTimes(), SimulationStoppingError);
        solver->tend = 1.0;
    }
    for (double interval : {0.0, -0.1, inf, -inf, nan})
    {
        solver->hout = interval;
        EXPECT_THROW(solver->validateSimulationTimes(), SimulationStoppingError);
    }
    for (double direction : {1.0, -1.0})
    {
        solver->tstart = direction * 1000.0;
        solver->tend = direction * 1001.0;
        solver->hout = 1.0e-14;
        EXPECT_THROW(solver->validateSimulationTimes(), SimulationStoppingError);
        solver->tstart = direction * (largest / 2.0);
        solver->tend = direction * largest;
        solver->hout = largest;
        EXPECT_THROW(solver->validateSimulationTimes(), SimulationStoppingError);
    }
}

TEST(SimulationTimes, OutputAdvancesInBothDirectionsUntilRoundingPreventsProgress)
{
    for (double direction : {1.0, -1.0})
    {
        auto solver = SystemSolver::With();
        solver->tstart = 0.0;
        solver->hout = 1.0e-17;
        solver->tend = direction * solver->hout;
        ASSERT_NO_THROW(solver->validateSimulationTimes());
        solver->initializeLocally();
        auto output = DynIntegrator::With();
        output->setSystem(solver.get());
        output->IntegratorInterface::initializeGlobally();
        EXPECT_TRUE(output->hasScheduledOutput());
        EXPECT_DOUBLE_EQ(solver->tend, output->tout);
        output->advanceOutputTime();
        EXPECT_DOUBLE_EQ(direction * 2.0e-17, output->tout);
        EXPECT_FALSE(output->hasScheduledOutput());

        output->tout = direction * 9007199254740991.0;
        output->hout = 1.0;
        output->advanceOutputTime();
        EXPECT_EQ(direction * 9007199254740992.0, output->tout);
        EXPECT_THROW(output->advanceOutputTime(), SimulationStoppingError);
        EXPECT_EQ(direction * 9007199254740992.0, output->tout);
        output->hout = 2.0;
        output->advanceOutputTime();
        EXPECT_EQ(direction * 9007199254740994.0, output->tout);
        output->hout = std::numeric_limits<double>::max();
        output->tout = direction * output->hout;
        EXPECT_THROW(output->advanceOutputTime(), SimulationStoppingError);
        EXPECT_EQ(direction * output->hout, output->tout);
    }
}

TEST(SimulationTimes, RejectedStepsAndRetriesPreserveHistory)
{
    auto step = BasicDAEIntegrator::With();
    step->t = 1000.0;
    step->tnew = 1000.25;
    step->h = 0.25;
    step->order = 1;
    step->orderNew = 2;
    step->tpast->push_back(step->t);
    const auto history = *step->tpast;
    for (double h : {0.0, -0.25, 1.0e-14, std::numeric_limits<double>::infinity(),
                     std::numeric_limits<double>::quiet_NaN()})
    {
        step->hnew = h;
        EXPECT_THROW(step->incrementTime(), SimulationStoppingError);
        EXPECT_THROW(step->changeTime(), SimulationStoppingError);
        EXPECT_EQ(history, *step->tpast);
        EXPECT_EQ(0u, step->istep);
        EXPECT_EQ(1u, step->order);
        EXPECT_DOUBLE_EQ(0.25, step->h);
        EXPECT_DOUBLE_EQ(1000.25, step->tnew);
        EXPECT_TRUE(step->ypast->empty());
    }
}

TEST(SimulationTimes, KinematicsUsesPositiveIntervalsForwardAndBackward)
{
    for (double direction : {1.0, -1.0})
    {
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
        assembly->simulationParameters->tstart = 0.0;
        assembly->simulationParameters->tend = direction * 0.25;
        assembly->simulationParameters->hout = 0.125;
        assembly->runKINEMATIC();
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_EQ(4u, assembly->times->size());
        EXPECT_DOUBLE_EQ(direction * 0.125, assembly->times->at(2));
        EXPECT_DOUBLE_EQ(direction * 0.25, assembly->times->at(3));
    }
}

TEST(ASMTInputState, ExactIndependentCopiesWithoutSolverOrHistories)
{
    auto assembly = ASMTAssembly::With();
    auto part = ASMTPart::With();
    assembly->addPart(part);
    EXPECT_FALSE(assembly->hasInputState());
    EXPECT_THROW(assembly->updateFromInputState(), SimulationStoppingError);
    const auto clock = assembly->asmtTime;
    clock->setValue(1.25);
    assembly->setPosition3D(7.0, 8.0, 9.0);
    part->setPosition3D(0.1, 0.2, 0.3);
    part->setRotationMatrix(0.6, -0.8, 0.0, 0.8, 0.6, 0.0, 0.0, 0.0, 1.0);
    part->setVelocity3D(4.0, -5.0, 6.0);
    part->setOmega3D(0.5, 0.25, -0.125);
    part->acceleration3D->at(1) = -9.81;
    part->alpha3D->at(0) = -3.0;
    assembly->storeInputState();
    ASSERT_TRUE(assembly->hasInputState());
    ASSERT_TRUE(part->hasInputState());
    part->principalMassMarker->mass = 8.0;
    assembly->simulationParameters->tstart = 2.5;
    for (int attempt = 0; attempt < 3; ++attempt) {
        assembly->clearSimulationResults();
        assembly->position3D->at(0) = 19.0;
        clock->setValue(5.0);
        part->position3D->at(1) = 7.0;
        part->rotationMatrix->at(0)->at(1) = 0.0;
        part->velocity3D->at(1) = 0.0;
        part->omega3D->at(2) = 0.0;
        part->acceleration3D->at(1) = 0.0;
        part->alpha3D->at(0) = 0.0;
        assembly->updateFromInputState();
        EXPECT_EQ(clock, assembly->asmtTime);
        EXPECT_EQ(1.25, clock->getValue());
        EXPECT_EQ(7.0, assembly->position3D->at(0));
        EXPECT_EQ(0.2, part->position3D->at(1));
        EXPECT_EQ(-0.8, part->rotationMatrix->at(0)->at(1));
        EXPECT_EQ(-5.0, part->velocity3D->at(1));
        EXPECT_EQ(-0.125, part->omega3D->at(2));
        EXPECT_EQ(-9.81, part->acceleration3D->at(1));
        EXPECT_EQ(-3.0, part->alpha3D->at(0));
        EXPECT_EQ(8.0, part->principalMassMarker->mass);
        EXPECT_EQ(2.5, assembly->simulationParameters->tstart);
        EXPECT_FALSE(assembly->mbdSystem);
        EXPECT_TRUE(assembly->times->empty());
    }
}

TEST(ASMTInputState, FailedCaptureAndIncompatibleRestoreAreAtomic)
{
    auto assembly = ASMTAssembly::With();
    auto first = ASMTPart::With(), second = ASMTPart::With();
    assembly->addPart(first);
    assembly->addPart(second);
    first->setPosition3D(1.0,0.0,0.0);
    second->setPosition3D(2.0,0.0,0.0);
    assembly->storeInputState();
    first->position3D->at(0) = 4.0;
    second->velocity3D->at(1) = std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW(assembly->storeInputState(), SimulationStoppingError);
    assembly->parts->back() = ASMTPart::With();
    assembly->asmtTime->setValue(8.0);
    EXPECT_FALSE(assembly->hasInputState());
    EXPECT_THROW(assembly->updateFromInputState(), SimulationStoppingError);
    EXPECT_EQ(4.0, first->position3D->at(0));
    EXPECT_EQ(8.0, assembly->asmtTime->getValue());
    assembly->parts->back() = second;
    std::swap(assembly->parts->front(),assembly->parts->back());
    ASSERT_TRUE(assembly->hasInputState());
    assembly->updateFromInputState();
    EXPECT_EQ(1.0, first->position3D->at(0));
    EXPECT_EQ(2.0, second->position3D->at(0));
    EXPECT_EQ(0.0, second->velocity3D->at(1));
    first->storeInputState();
    EXPECT_FALSE(assembly->hasInputState());
}

TEST(ASMTInputState, RestoresCurveParametersAndEngagementButKeepsRestitutionEdits)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/camfollower_spline.asmt");
    auto contact = std::dynamic_pointer_cast<ASMTIntermittentCurveCurveContact>(assembly->constraintSets->front());
    ASSERT_TRUE(contact);
    auto marker = std::dynamic_pointer_cast<ASMTCurveMarker>(contact->markerI);
    ASSERT_TRUE(marker);
    const double initial = marker->parameter;
    assembly->storeInputState();
    marker->parameter += 0.5;
    contact->initiallyInContact(false);
    contact->coefficientOfRestitution(0.75);
    std::swap(contact->markerI,contact->markerJ);
    EXPECT_THROW(assembly->updateFromInputState(), SimulationStoppingError);
    EXPECT_FALSE(contact->initiallyInContact());
    EXPECT_EQ(initial+0.5, marker->parameter);
    std::swap(contact->markerI,contact->markerJ);
    assembly->updateFromInputState();
    EXPECT_TRUE(contact->initiallyInContact());
    EXPECT_EQ(initial, marker->parameter);
    EXPECT_EQ(0.75, contact->coefficientOfRestitution().value());
}

TEST(ASMTInputState, ExplicitRestoreReproducesSIInputAcrossScalingModes)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/springdamper.asmt");
    const auto part = assembly->parts->front();
    const auto saved = *assembly->itimes;
    const double height = part->position3D->at(1), speed = part->velocity3D->at(1);
    assembly->simulationParameters->tend = 0.12;
    std::ostringstream log;
    CoutRedirect capture(log);
    for (auto mode : {ScalingMode::Automatic, ScalingMode::Identity}) {
        assembly->runScheduled(ScheduledAnalysis::Dynamic, mode);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_TRUE(assembly->hasInputState());
        EXPECT_NE(height, part->position3D->at(1));
        const auto times = *assembly->times;
        const auto solution = *part->ys;
        assembly->updateFromInputState();
        EXPECT_EQ(height, part->position3D->at(1));
        EXPECT_EQ(speed, part->velocity3D->at(1));
        EXPECT_EQ(times, *assembly->times);
        EXPECT_EQ(solution, *part->ys);
        EXPECT_EQ(saved, *assembly->itimes);
    }
    part->velocity3D->at(1) = -2.0;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->updateFromInputState();
    EXPECT_EQ(-2.0, part->velocity3D->at(1));
}

TEST(ASMTInputState, FailedAutomaticPreparationLeavesInputAvailableWithoutMbD)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/pistonKineXY.asmt");
    const auto part = assembly->parts->front();
    const double x = part->position3D->at(0);
    assembly->simulationParameters->translationLimit = 0.0;
    assembly->runScheduled(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationFailed());
    ASSERT_FALSE(assembly->mbdSystem);
    ASSERT_TRUE(assembly->hasInputState());
    part->position3D->at(0) = x + 1.0;
    assembly->updateFromInputState();
    EXPECT_EQ(x, part->position3D->at(0));
    EXPECT_TRUE(assembly->simulationFailed());
    EXPECT_TRUE(assembly->times->empty());
}

TEST(ASMTInitiallyAssembledState, DynamicSolutionIsIndependentOfInputHistoryAndSolver)
{
    std::ostringstream log;
    CoutRedirect capture(log);
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/springdamper.asmt");
        auto part = assembly->parts->front();
        assembly->simulationParameters->tend = 0.12;
        assembly->asmtTime->setValue(1.25);
        part->acceleration3D->at(1) = 55.0;
        EXPECT_FALSE(assembly->hasInitiallyAssembledState());
        assembly->runScheduled(ScheduledAnalysis::Dynamic, mode);
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_TRUE(assembly->hasInitiallyAssembledState());
        ASSERT_TRUE(part->hasInitiallyAssembledState());
        constexpr double height = 0.72970303805189;
        constexpr double acceleration = (100.0*(1.0-height) + 10.0*3.0)/2.7553207130286 - 9.81;
        const auto times = *assembly->times;
        const auto heights = *part->ys;
        EXPECT_NE(height, heights.back());
        std::dynamic_pointer_cast<PosVelAccData>(part->dataSeries->at(1))->rFfF->at(1) = 7.0;
        assembly->updateFromInitiallyAssembledState();
        EXPECT_EQ(times, *assembly->times);
        EXPECT_EQ(heights, *part->ys);
        assembly->clearSimulationResults();
        assembly->deleteMbD();
        assembly->mbdSystem.reset();
        for (int i = 0; i < 2; ++i) {
            assembly->updateFromInputState();
            EXPECT_EQ(1.25, assembly->asmtTime->getValue());
            EXPECT_EQ(55.0, part->acceleration3D->at(1));
            assembly->updateFromInitiallyAssembledState();
            EXPECT_EQ(0.0, assembly->asmtTime->getValue());
            EXPECT_NEAR(height, part->position3D->at(1), 1.0e-10);
            EXPECT_NEAR(-3.0, part->velocity3D->at(1), 1.0e-10);
            EXPECT_NEAR(acceleration, part->acceleration3D->at(1), 1.0e-8);
            part->position3D->at(1) = 8.0;
        }
    }
}

TEST(ASMTInitiallyAssembledState, QuasiStaticCapturesFirstEquilibrium)
{
    std::ostringstream log;
    CoutRedirect capture(log);
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/springsStatic.asmt");
    assembly->simulationParameters->tend = 0.0;
    assembly->simulationParameters->seterrorTol(1.0e-12);
    for (auto& part : *assembly->parts) part->position3D->at(1) += 0.05;
    assembly->runScheduled(ScheduledAnalysis::QuasiStatic, ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    const auto slider = assembly->parts->front();
    constexpr double equilibrium = 1.0 - 2.7553207130286*9.81/100.0;
    assembly->updateFromInputState();
    EXPECT_PRED2(regression::finiteGreaterThan, std::abs(slider->position3D->at(1) - equilibrium), 1.0e-3);
    assembly->updateFromInitiallyAssembledState();
    EXPECT_NEAR(equilibrium, slider->position3D->at(1), 1.0e-9);
}

TEST(ASMTInitiallyAssembledState, LaterStopPreservesInitialSolutionAndFailedSetupClearsIt)
{
    class StoppingAssembly final : public ASMTAssembly
    {
    public:
        void updateFromMbD() override
        {
            ASMTAssembly::updateFromMbD();
            if (times->size() == 3) throw SimulationStoppingError("Stopped after first step");
        }
    };
    std::ostringstream log;
    CoutRedirect capture(log);
    auto assembly = std::make_shared<StoppingAssembly>();
    assembly->initialize();
    auto lines = ASMTAssembly::linesFromFile(std::string(TEST_DATA_PATH)+"/ASMT/pistonKineXY.asmt");
    assembly->readStringNoSpacesOffTopEqualOrThrow(lines, "Assembly");
    assembly->parseASMT(lines);
    assembly->simulationParameters->seterrorTol(1.0e-12);
    assembly->runScheduled(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
    ASSERT_EQ("Stopped after first step", assembly->simulationErrorMessage());
    const auto slider = assembly->partNamed("/Assembly1/Part3");
    ASSERT_TRUE(slider);
    assembly->updateFromInitiallyAssembledState();
    EXPECT_TRUE(assembly->simulationFailed());
    EXPECT_NEAR(std::sqrt(1.3*1.3 - 0.8*0.8), slider->position3D->at(1), 1.0e-7);
    EXPECT_NEAR(0.8*2.0*std::acos(-1.0), slider->velocity3D->at(1), 1.0e-6);
    assembly->simulationParameters->translationLimit = 0.0;
    assembly->runScheduled(ScheduledAnalysis::Kinematic, ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationFailed());
    EXPECT_TRUE(assembly->hasInputState());
    EXPECT_FALSE(assembly->hasInitiallyAssembledState());
    EXPECT_FALSE(slider->hasInitiallyAssembledState());
    EXPECT_THROW(assembly->updateFromInitiallyAssembledState(), SimulationStoppingError);
}

TEST(ASMTInitiallyAssembledState, InitialImpactRestoresSolvedEngagementAndCurveParameter)
{
    std::ostringstream log;
    CoutRedirect capture(log);
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/camfollower_contact.asmt");
    auto maintained = std::dynamic_pointer_cast<ASMTCVCVContact>(assembly->constraintSets->back());
    ASSERT_TRUE(maintained);
    auto contact = ASMTIntermittentCurveCurveContact::With();
    contact->name = "IntermittentContact";
    contact->owner = assembly.get();
    contact->setMarkerI(maintained->markerI);
    contact->setMarkerJ(maintained->markerJ);
    contact->initiallyInContact(false);
    contact->coefficientOfRestitution(0.0);
    assembly->constraintSets->back() = contact;
    auto marker = std::dynamic_pointer_cast<ASMTCurveMarker>(contact->markerI);
    ASSERT_TRUE(marker);
    marker->parameter += 0.001;
    const double inputParameter = marker->parameter;
    auto follower = assembly->partNamed("/CamFollower/Follower");
    follower->setPosition3D(0.0, 0.5, 0.0);
    follower->setVelocity3D(0.0, -3.0, 0.0);
    assembly->simulationParameters->tend = 0.02;
    assembly->simulationParameters->hout = 0.01;
    assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    assembly->updateFromInputState();
    EXPECT_FALSE(contact->initiallyInContact());
    EXPECT_EQ(inputParameter, marker->parameter);
    EXPECT_EQ(-3.0, follower->velocity3D->at(1));
    assembly->updateFromInitiallyAssembledState();
    EXPECT_TRUE(contact->initiallyInContact());
    EXPECT_NEAR(0.5*std::acos(-1.0), marker->parameter, 1.0e-7);
    EXPECT_NEAR(0.0, follower->velocity3D->at(1), 1.0e-7);
}

TEST(ASMTScheduledStart, PreviousInputReplaysAcrossModesAndDoesNotBecomeTheDefault)
{
    using Start = ASMTAssembly::StartState;
    std::ostringstream log;
    CoutRedirect capture(log);
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/springdamper.asmt");
    auto part = assembly->parts->front();
    assembly->simulationParameters->tend = 0.12;
    assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity, Start::Current);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    const auto first = assembly->mbdSystem;
    part->velocity3D->at(1) = -2.0;
    assembly->simulationParameters->tend = 0.06;
    assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Automatic, Start::PreviousInput);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_NE(first, assembly->mbdSystem);
    EXPECT_NEAR(0.06, assembly->times->back(), 1.0e-12);
    EXPECT_NEAR(0.72970303805189, part->ys->at(1), 1.0e-10);
    EXPECT_NEAR(-3.0, part->vys->at(1), 1.0e-10);
    part->velocity3D->at(1) = -2.0;
    assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_NEAR(-2.0, part->vys->at(1), 1.0e-10);
}

TEST(ASMTScheduledStart, InitiallyAssembledEquilibriumBecomesTheNewInput)
{
    using Start = ASMTAssembly::StartState;
    std::ostringstream log;
    CoutRedirect capture(log);
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/springsStatic.asmt");
    assembly->simulationParameters->tend = 0.0;
    assembly->simulationParameters->seterrorTol(1.0e-12);
    for (auto& part : *assembly->parts) part->position3D->at(1) += 0.05;
    assembly->runQUASISTATIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    auto slider = assembly->parts->front();
    constexpr double equilibrium = 1.0 - 2.7553207130286*9.81/100.0;
    assembly->updateFromInputState();
    EXPECT_PRED2(regression::finiteGreaterThan, std::abs(slider->position3D->at(1) - equilibrium), 1.0e-3);
    assembly->runScheduled(ScheduledAnalysis::QuasiStatic, ScalingMode::Automatic, Start::InitiallyAssembled);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_NEAR(equilibrium, slider->ys->at(0), 1.0e-9);
    slider->position3D->at(1) = 8.0;
    assembly->updateFromInputState();
    EXPECT_NEAR(equilibrium, slider->position3D->at(1), 1.0e-9);
}

TEST(ASMTScheduledStart, RejectedSelectionPreservesStateResultsAndGraphForRetry)
{
    using Start = ASMTAssembly::StartState;
    std::ostringstream log;
    CoutRedirect capture(log);
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/pistonKineXY.asmt");
    const auto run = [&](Start start) {
        assembly->runScheduled(ScheduledAnalysis::Kinematic, ScalingMode::Automatic, start);
    };
    for (auto start : {Start::PreviousInput, Start::InitiallyAssembled}) {
        run(start);
        ASSERT_TRUE(assembly->simulationFailed());
        EXPECT_FALSE(assembly->simulationErrorMessage().empty());
        EXPECT_FALSE(assembly->mbdSystem);
        EXPECT_FALSE(assembly->hasInputState());
    }
    assembly->simulationParameters->seterrorTol(1.0e-12);
    run(Start::Current);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    const auto graph = assembly->mbdSystem;
    const auto times = *assembly->times;
    auto original = assembly->parts->back();
    auto first = assembly->parts->front();
    const auto heights = *first->ys;
    first->position3D->at(1) = 8.0;
    assembly->asmtTime->setValue(2.0);
    assembly->parts->back() = ASMTPart::With();
    for (auto start : {Start::PreviousInput, Start::InitiallyAssembled}) {
        run(start);
        EXPECT_TRUE(assembly->simulationFailed());
        EXPECT_EQ(graph, assembly->mbdSystem);
        EXPECT_EQ(times, *assembly->times);
        EXPECT_EQ(heights, *first->ys);
        EXPECT_EQ(8.0, first->position3D->at(1));
        EXPECT_EQ(2.0, assembly->asmtTime->getValue());
    }
    assembly->parts->back() = original;
    ASSERT_TRUE(assembly->hasInputState());
    ASSERT_TRUE(assembly->hasInitiallyAssembledState());
    run(Start::InitiallyAssembled);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_TRUE(assembly->simulationErrorMessage().empty());
    EXPECT_NE(graph, assembly->mbdSystem);
}

TEST(SimulationStatus, StopsAreRecordedAndRetryClearsTheDiagnostic)
{
    using State = ASMTAssembly::SimulationState;
    class StoppingAssembly final : public ASMTAssembly
    {
    public:
        bool stop = true;
        void updateFromMbD() override
        {
            EXPECT_EQ(State::Running, simulationState());
            EXPECT_TRUE(simulationErrorMessage().empty());
            ASMTAssembly::updateFromMbD();
            if (stop) throw SimulationStoppingError("Stopped after output");
        }
    };
    auto assembly = std::make_shared<StoppingAssembly>();
    assembly->initialize();
    auto lines = ASMTAssembly::linesFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
    assembly->readStringNoSpacesOffTopEqualOrThrow(lines, "Assembly");
    assembly->parseASMT(lines);
    EXPECT_EQ(State::NotStarted, assembly->simulationState());
    EXPECT_FALSE(assembly->simulationSucceeded());
    EXPECT_FALSE(assembly->simulationFailed());
    const auto part = assembly->parts->front();
    const double initialX = part->position3D->at(0);
    assembly->runDYNAMIC();
    EXPECT_EQ(State::Failed, assembly->simulationState());
    EXPECT_TRUE(assembly->simulationFailed());
    EXPECT_FALSE(assembly->simulationSucceeded());
    EXPECT_EQ("Stopped after output", assembly->simulationErrorMessage());
    ASSERT_EQ(1u, assembly->times->size());
    EXPECT_DOUBLE_EQ(assembly->simulationParameters->tstart, assembly->times->front());

    ASSERT_TRUE(assembly->hasInputState());
    part->position3D->at(0) = initialX + 1.0;
    assembly->updateFromInputState();
    EXPECT_EQ(initialX, part->position3D->at(0));
    EXPECT_EQ(1u, assembly->times->size());
    EXPECT_EQ("Stopped after output", assembly->simulationErrorMessage());

    assembly->stop = false;
    const auto referenceCount = assembly->itimes->size();
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    EXPECT_EQ(102u, assembly->times->size());
    EXPECT_EQ(referenceCount, assembly->itimes->size());
    EXPECT_EQ(102u, assembly->parts->front()->xs->size());
    EXPECT_EQ(102u, assembly->joints->front()->cFIO->size());
    EXPECT_NEAR(2.0, assembly->times->back(), 1.0e-12);
    EXPECT_EQ(State::Completed, assembly->simulationState());
    EXPECT_FALSE(assembly->simulationFailed());
    EXPECT_TRUE(assembly->simulationErrorMessage().empty());

    // A stop following a complete run exposes only the new, partial history.
    assembly->stop = true;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationFailed());
    EXPECT_EQ("Stopped after output", assembly->simulationErrorMessage());
    ASSERT_EQ(1u, assembly->times->size());
    EXPECT_DOUBLE_EQ(assembly->simulationParameters->tstart, assembly->times->front());
    EXPECT_EQ(1u, assembly->dataSeries->size());
    EXPECT_EQ(1u, assembly->parts->front()->xs->size());
    EXPECT_EQ(1u, assembly->joints->front()->cTIO->size());
}

TEST(SavedResults, MatchesPhaseAndPhysicalTimeInEitherDirection)
{
    struct ReferenceAssembly : ASMTAssembly {
        using ASMTItem::savedResultFor;
    };
    ReferenceAssembly assembly;
    auto& saved = *assembly.dataSeriesIn;
    auto& times = *assembly.times;
    *assembly.itimes = {0.0, 0.0, 0.02, 0.04};
    for (size_t i = 0; i < 4; ++i)
        saved.push_back(PosVelAccData::With());
    auto append = [&](double t) {
        times.push_back(t);
        assembly.dataSeries->push_back(PosVelAccData::With());
    };
    EXPECT_FALSE(assembly.savedResultFor(INPUT));
    append(0.0);
    EXPECT_EQ(saved[0], assembly.savedResultFor(INPUT));
    append(0.0);
    EXPECT_EQ(saved[1], assembly.savedResultFor(INITIALCONDITION));
    EXPECT_EQ(saved[1], assembly.savedResultFor(STATIC));
    EXPECT_FALSE(assembly.savedResultFor(DYNAMIC));
    append(0.01);
    EXPECT_FALSE(assembly.savedResultFor(DYNAMIC));
    append(std::nextafter(0.02, 0.0));
    EXPECT_EQ(saved[2], assembly.savedResultFor(DYNAMIC));
    append(std::nextafter(0.04, 1.0));
    EXPECT_EQ(saved[3], assembly.savedResultFor(DYNAMIC));
    append(0.05);
    EXPECT_FALSE(assembly.savedResultFor(DYNAMIC));

    *assembly.itimes = {1.0, 1.0, 0.9, 0.8};
    times.back() = 0.85;
    EXPECT_FALSE(assembly.savedResultFor(DYNAMIC));
    times.back() = 0.8;
    EXPECT_EQ(saved[3], assembly.savedResultFor(DYNAMIC));
    EXPECT_FALSE(assembly.savedResultFor(INITIALCONDITION));
    saved.pop_back();
    EXPECT_FALSE(assembly.savedResultFor(DYNAMIC));
    assembly.itimes->clear();
    EXPECT_FALSE(assembly.savedResultFor(DYNAMIC));
}

TEST(SavedResults, AppliedForceReportsDifferencesOnlyAtSharedTimes)
{
    auto assembly = ASMTAssembly::With();
    assembly->mbdSystem = System::With();
    auto force = ASMTForceTorqueInLine::With();
    force->owner = assembly.get();
    auto sample = [](double x) {
        auto data = ForceTorqueData::With();
        data->aFIO = FullColumn<double>::With(3, 0.0);
        data->aFIO->at(0) = x;
        data->aTIO = FullColumn<double>::With(3, 0.0);
        return data;
    };
    *assembly->itimes = {0.0, 0.0, 0.02, 0.04};
    *force->dataSeriesIn = {sample(0.0), sample(0.0), sample(2.0), sample(4.0)};
    *assembly->times = {0.0, 0.0, 0.01};
    *force->dataSeries = {sample(0.0), sample(0.0), sample(1.0)};
    std::ostringstream diagnostics;
    CoutRedirect redirect(diagnostics);
    force->compareResults2(DYNAMIC);
    EXPECT_TRUE(diagnostics.str().empty());
    assembly->times->push_back(0.02);
    force->dataSeries->push_back(sample(2.0));
    force->compareResults2(DYNAMIC);
    EXPECT_TRUE(diagnostics.str().empty());
    force->dataSeries->back() = sample(3.0);
    force->compareResults2(DYNAMIC);
    EXPECT_NE(std::string::npos, diagnostics.str().find("FIOx"));
}

TEST(SavedResults, FilePendulumRetainsReferencesAcrossDenserAndCoarserRuns)
{
    auto assembly = ASMTAssembly::assemblyFromFile(
        std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
    const auto savedTimes = *assembly->itimes;
    const auto part = assembly->parts->at(0);
    const auto joint = assembly->joints->at(0);
    const auto savedPart = *part->dataSeriesIn;
    const auto savedJoint = *joint->dataSeriesIn;
    ASSERT_EQ(102u, savedTimes.size());
    for (size_t intervals : {200u, 50u}) {
        const double interval = 2.0 / intervals;
        assembly->simulationParameters->hout = interval;
        assembly->runDYNAMIC();
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_EQ(intervals + 2, assembly->times->size());
        EXPECT_EQ(intervals + 2, part->dataSeries->size());
        EXPECT_EQ(intervals + 2, joint->dataSeries->size());
        for (size_t i = 0; i <= intervals; ++i)
            EXPECT_NEAR(i * interval, assembly->times->at(i + 1), 1.0e-12);
        EXPECT_EQ(savedTimes, *assembly->itimes);
        EXPECT_EQ(savedPart, *part->dataSeriesIn);
        EXPECT_EQ(savedJoint, *joint->dataSeriesIn);
    }
}

TEST(SimulationStatus, ConsecutiveRunsReplaceCalculatedHistoryAndKeepReferenceData)
{
    auto assembly = ASMTAssembly::assemblyFromFile(
        std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
    auto part = assembly->parts->at(0);
    auto joint = assembly->joints->at(0);
    const auto referenceTimes = *assembly->itimes;
    const auto referencePart = *part->dataSeriesIn;
    const auto referenceJoint = *joint->dataSeriesIn;
    ASSERT_FALSE(referenceTimes.empty());
    ASSERT_FALSE(referencePart.empty());
    ASSERT_FALSE(referenceJoint.empty());
    const auto times = assembly->times;
    const auto positions = part->xs;
    const auto forces = joint->cFIO;

    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_EQ(102u, times->size());
    assembly->simulationParameters->tend = 1.0;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    // Input state plus 51 samples at 0.02 second intervals, including both ends.
    ASSERT_EQ(52u, times->size());
    for (size_t i = 1; i < times->size(); ++i)
        EXPECT_NEAR(0.02 * (i - 1), times->at(i), 1.0e-12);
    EXPECT_EQ(52u, assembly->dataSeries->size());
    EXPECT_EQ(52u, part->dataSeries->size());
    EXPECT_EQ(52u, positions->size());
    EXPECT_EQ(52u, joint->dataSeries->size());
    EXPECT_EQ(52u, forces->size());
    EXPECT_EQ(52u, joint->cTIO->size());

    const auto pose = part->position3D;
    ASMTSpatialContainer& container = *assembly;
    container.clearSimulationResults();
    container.clearSimulationResults();
    EXPECT_TRUE(times->empty());
    EXPECT_TRUE(assembly->dataSeries->empty());
    EXPECT_TRUE(part->dataSeries->empty());
    EXPECT_TRUE(positions->empty());
    EXPECT_TRUE(joint->dataSeries->empty());
    EXPECT_TRUE(forces->empty());
    EXPECT_TRUE(joint->cTIO->empty());
    EXPECT_EQ(pose, part->position3D);
    EXPECT_EQ(referenceTimes, *assembly->itimes);
    EXPECT_EQ(referencePart, *part->dataSeriesIn);
    EXPECT_EQ(referenceJoint, *joint->dataSeriesIn);
}

TEST(SimulationStatus, AllEntryPointsRecordStopsAndPropagateUnexpectedErrors)
{
    class FailingAssembly final : public ASMTAssembly
    {
    public:
        bool unexpected = false;
        void createMbD() override
        {
            EXPECT_EQ(SimulationState::Running, simulationState());
            EXPECT_TRUE(simulationErrorMessage().empty());
            if (unexpected) throw std::logic_error("Unexpected error");
            throw SimulationStoppingError("Setup failed");
        }
    };
    auto assembly = std::make_shared<FailingAssembly>();
    assembly->initialize();
    for (auto run : {&ASMTAssembly::runDYNAMIC, &ASMTAssembly::runKINEMATIC,
                     &ASMTAssembly::runQUASISTATIC, &ASMTAssembly::runPreDrag})
    {
        std::invoke(run, assembly);
        EXPECT_TRUE(assembly->simulationFailed());
        EXPECT_EQ("Setup failed", assembly->simulationErrorMessage());
    }
    assembly->unexpected = true;
    EXPECT_THROW(assembly->runDYNAMIC(), std::logic_error);
    EXPECT_TRUE(assembly->simulationFailed());
    EXPECT_EQ("Unexpected error", assembly->simulationErrorMessage());
}

TEST(FreeCADMbD, simplePendulumXY)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/simplePendulumXYa.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

namespace
{
    // Upper slider branch: 0.8 cos(w t) + 1.3 cos(theta) = 0, with lengths in metres.
    // Differentiate twice for the connecting rod's z angular acceleration in rad/s^2.
    double pistonRodAlphaZ(double seconds)
    {
        constexpr double k = 0.8 / 1.3;
        constexpr double w = 2.0 * std::numbers::pi;
        const double c = std::cos(w * seconds);
        const double s = std::sqrt(1.0 - k * k * c * c);
        return -k * w * w * c * (1.0 - k * k) / (s * s * s);
    }

    enum class PistonCheck { Regression, UnrestrictedDiagnostic };

    void comparePistonAtDigits(int idigit, PistonCheck check)
    {
        SCOPED_TRACE(::testing::Message() << "digits=" << idigit);
        auto pistonKineXY = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonKineXY.asmt");
        auto pistonDynXY = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonDynXY.asmt");
        auto report = pistonKineXY->reportComparisonWith(pistonDynXY);
        EXPECT_TRUE(report.empty());

        pistonKineXY->simulationParameters->setAllTolForNDigit(idigit);
        pistonKineXY->runKINEMATIC();
        auto conrodKine = pistonKineXY->partNamed("/Assembly1/Part2");

        pistonDynXY->simulationParameters->setAllTolForNDigit(idigit);
        const bool diagnostic = check == PistonCheck::UnrestrictedDiagnostic;
        // Limit second-derivative interpolation error to meet the four-digit output budget.
        if (idigit == 4 && !diagnostic)
            pistonDynXY->simulationParameters->hmax = 0.008; // seconds
        pistonDynXY->runDYNAMIC();
        auto conrodDyn = pistonDynXY->partNamed("/Assembly1/Part2");
        ASSERT_NE(conrodKine, nullptr);
        ASSERT_NE(conrodDyn, nullptr);

        double tol = std::pow(10.0, -idigit);
        auto compareRows = [diagnostic](const std::string &label, FRowDsptr row, FRowDsptr otherRow, double tol)
        {
            SCOPED_TRACE(label);
            ASSERT_NE(row, nullptr);
            ASSERT_NE(otherRow, nullptr);
            ASSERT_EQ(row->size(), 27u);
            ASSERT_EQ(otherRow->size(), 27u);
            auto diffRow = row->minusFullRow(otherRow);
            auto maxDiff = diffRow->maxMagnitude();
            ASSERT_TRUE(std::isfinite(maxDiff));
            size_t worst = 0;
            for (size_t i = 1; i < diffRow->size(); ++i)
                if (std::abs(diffRow->at(i)) > std::abs(diffRow->at(worst))) worst = i;
            if (diagnostic) {
                std::cout << "Piston " << label << " sample=" << worst
                          << " maxDiff=" << maxDiff << " limit=" << tol << '\n';
                return;
            }
            EXPECT_LE(maxDiff, tol) << "sample=" << worst
                << " kinematic=" << row->at(worst) << " dynamic=" << otherRow->at(worst);
        };

        ASSERT_TRUE(pistonKineXY->simulationSucceeded()) << pistonKineXY->simulationErrorMessage();
        const bool completed = pistonDynXY->simulationSucceeded();
        if (!completed) {
            const auto& message = pistonDynXY->simulationErrorMessage();
            ASSERT_GT(idigit, 4) << message;
            ASSERT_TRUE(pistonDynXY->simulationFailed()) << message;
            // A singular matrix also mentions demanding tolerances in its follow-up advice.
            const auto reason = message.substr(0, message.find_first_of("\r\n"));
            const char* expected = idigit == 5
                ? "MbD: Step size is prevented from going below the user specified minimum."
                : "MbD: Check to see if the error tolerance is too demanding.";
            ASSERT_EQ(reason, expected) << message;
        }

        // A permitted stop retains only the input and the solved initial condition.
        const size_t dynamicRows = completed ? 27u : 2u;
        ASSERT_NE(pistonKineXY->times, nullptr);
        ASSERT_NE(pistonDynXY->times, nullptr);
        ASSERT_NE(conrodKine->xs, nullptr);
        ASSERT_NE(conrodDyn->xs, nullptr);
        ASSERT_NE(conrodKine->alpzs, nullptr);
        ASSERT_NE(conrodDyn->alpzs, nullptr);
        ASSERT_EQ(pistonKineXY->times->size(), 27u);
        ASSERT_EQ(conrodKine->xs->size(), 27u);
        ASSERT_EQ(conrodKine->alpzs->size(), 27u);
        ASSERT_EQ(pistonDynXY->times->size(), dynamicRows);
        ASSERT_EQ(conrodDyn->xs->size(), dynamicRows);
        ASSERT_EQ(conrodDyn->alpzs->size(), dynamicRows);

        // Row zero is the unsolved input. Check each solved sample at its scheduled SI time.
        double peakDynError = 0.0;
        for (size_t i = 1; i < 27; ++i) {
            const double seconds = 0.04 * (i - 1);
            SCOPED_TRACE(::testing::Message() << "sample=" << i << " t=" << seconds);
            const double exact = pistonRodAlphaZ(seconds);
            EXPECT_NEAR(pistonKineXY->times->at(i), seconds, 1.0e-13);
            EXPECT_NEAR(conrodKine->alpzs->at(i), exact, 100 * tol);
            if (i >= dynamicRows) continue;
            EXPECT_NEAR(pistonDynXY->times->at(i), seconds, 1.0e-13);
            const double error = std::abs(conrodDyn->alpzs->at(i) - exact);
            ASSERT_TRUE(std::isfinite(error));
            regression::recordMaximum(peakDynError, error);
            if (!diagnostic) EXPECT_LE(error, 100 * tol);
        }
        if (diagnostic)
            std::cout << "Piston unrestricted peak dynamic alpha_z error=" << peakDynError << " rad/s^2\n";

        if (idigit == 4) {
            compareRows("xs", conrodKine->xs, conrodDyn->xs, 1 * tol);
            compareRows("ys", conrodKine->ys, conrodDyn->ys, 1 * tol);
            compareRows("zs", conrodKine->zs, conrodDyn->zs, 1 * tol);
            compareRows("bryxs", conrodKine->bryxs, conrodDyn->bryxs, 1 * tol);
            compareRows("bryys", conrodKine->bryys, conrodDyn->bryys, 1 * tol);
            compareRows("bryzs", conrodKine->bryzs, conrodDyn->bryzs, 1 * tol);
            compareRows("vxs", conrodKine->vxs, conrodDyn->vxs, 10 * tol);
            compareRows("vys", conrodKine->vys, conrodDyn->vys, 10 * tol);
            compareRows("vzs", conrodKine->vzs, conrodDyn->vzs, 10 * tol);
            compareRows("omexs", conrodKine->omexs, conrodDyn->omexs, 10 * tol);
            compareRows("omeys", conrodKine->omeys, conrodDyn->omeys, 10 * tol);
            compareRows("omezs", conrodKine->omezs, conrodDyn->omezs, 10 * tol);
            compareRows("axs", conrodKine->axs, conrodDyn->axs, 100 * tol);
            compareRows("ays", conrodKine->ays, conrodDyn->ays, 100 * tol);
            compareRows("azs", conrodKine->azs, conrodDyn->azs, 100 * tol);
            compareRows("alpxs", conrodKine->alpxs, conrodDyn->alpxs, 100 * tol);
            compareRows("alpys", conrodKine->alpys, conrodDyn->alpys, 100 * tol);
            compareRows("alpzs", conrodKine->alpzs, conrodDyn->alpzs, 100 * tol);
        }
    }
}

TEST(FreeCADMbD, comparePistonKineDynXY)
{
    for (int idigit = 4; idigit <= 8; ++idigit)
        comparePistonAtDigits(idigit, PistonCheck::Regression);
}

TEST(FreeCADMbD, DISABLED_PistonUnrestrictedStepDiagnostic)
{
    comparePistonAtDigits(4, PistonCheck::UnrestrictedDiagnostic);
}

TEST(FreeCADMbD, comparePointPendulumRevJt_XY)
{
    auto assemblyXY = ASMTAssembly::pointPendulumRevJt_XY();
    assemblyXY->runDYNAMIC();
    auto assemblyXYfile = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pointPendulumRevJt_XY.asmt");
    assemblyXYfile->runDYNAMIC();
    std::string report;
    report = assemblyXY->reportComparisonWith(assemblyXYfile);
    EXPECT_TRUE(report.empty());
    auto pendulumXY = assemblyXY->partNamed("/Assembly1/Part1");
    auto pendulumXYfile = assemblyXYfile->partNamed("/Assembly1/Part1");

    auto compareRows = [](const std::string &label, FRowDsptr row, FRowDsptr otherRow)
    {
        SCOPED_TRACE(label);
        ASSERT_NE(row, nullptr);
        ASSERT_NE(otherRow, nullptr);
        ASSERT_EQ(row->size(), otherRow->size());
        auto diffRow = row->minusFullRow(otherRow);
        EXPECT_LE(diffRow->maxMagnitude(), 1.0e-12);
    };
    compareRows("xs", pendulumXY->xs, pendulumXYfile->xs);
    compareRows("ys", pendulumXY->ys, pendulumXYfile->ys);
    compareRows("zs", pendulumXY->zs, pendulumXYfile->zs);
    compareRows("bryxs", pendulumXY->bryxs, pendulumXYfile->bryxs);
    compareRows("bryys", pendulumXY->bryys, pendulumXYfile->bryys);
    compareRows("bryzs", pendulumXY->bryzs, pendulumXYfile->bryzs);
    compareRows("vxs", pendulumXY->vxs, pendulumXYfile->vxs);
    compareRows("vys", pendulumXY->vys, pendulumXYfile->vys);
    compareRows("vzs", pendulumXY->vzs, pendulumXYfile->vzs);
    compareRows("omexs", pendulumXY->omexs, pendulumXYfile->omexs);
    compareRows("omeys", pendulumXY->omeys, pendulumXYfile->omeys);
    compareRows("omezs", pendulumXY->omezs, pendulumXYfile->omezs);
    compareRows("axs", pendulumXY->axs, pendulumXYfile->axs);
    compareRows("ays", pendulumXY->ays, pendulumXYfile->ays);
    compareRows("azs", pendulumXY->azs, pendulumXYfile->azs);
    compareRows("alpxs", pendulumXY->alpxs, pendulumXYfile->alpxs);
    compareRows("alpys", pendulumXY->alpys, pendulumXYfile->alpys);
    compareRows("alpzs", pendulumXY->alpzs, pendulumXYfile->alpzs);
}

TEST(FreeCADMbD, pointPendulumRevJt_XZInitialAcceleration)
{
    auto assembly = ASMTAssembly::pointPendulumRevJt_XZ();
    assembly->simulationParameters->tend = 0.0;
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    auto pendulum = assembly->partNamed("/Assembly1/Part1");
    ASSERT_GE(pendulum->alpys->size(), 2u);
    // The horizontal 0.2 m arm points along +X and gravity acts along -Z.
    EXPECT_NEAR(9.81 / 0.2, pendulum->alpys->at(1), 1.0e-10);
}

TEST(FreeCADMbD, pointPendulumRevJt_XY)
{
    auto assemblyXY = ASMTAssembly::pointPendulumRevJt_XY();
    assemblyXY->runDYNAMIC();
    auto pendulumXY = assemblyXY->partNamed("/Assembly1/Part1");
    auto length = pendulumXY->principalMassMarker->position3D->at(0);
    auto gravity = -assemblyXY->constantGravity->g->at(1);
    auto theta0 = pendulumXY->bryzs->at(1) + std::numbers::pi / 2.0;
    auto omega0 = pendulumXY->omezs->at(1);
    auto omega_n = std::sqrt(gravity / length);
    auto exactPendulum = ExactPendulum(theta0, omega0, omega_n);
    auto simParaXY = assemblyXY->simulationParameters;
    size_t n = (simParaXY->tend - simParaXY->tstart) / simParaXY->hout;
    n = n + 2; // add count for input and initial time
    auto tol = std::sqrt(simParaXY->errorTol);
    auto theDiffs = FullRow<double>::With();
    auto omeDiffs = FullRow<double>::With();
    auto alpDiffs = FullRow<double>::With();
    double time, bryz, theXY, omeXY, alpXY;
    for (size_t i = 1; i < n; i++)
    {
        time = assemblyXY->times->at(i);
        auto exactResult = exactPendulum.result(time);
        bryz = pendulumXY->bryzs->at(i); // -pi < bryz <= pi
        if (bryz <= 0.0)
        {
            theXY = bryz + (std::numbers::pi / 2.0);
        }
        else
        {
            theXY = bryz - (3.0 * std::numbers::pi / 2.0);
        }
        theDiffs->push_back(theXY - exactResult.theta);
        omeXY = pendulumXY->omezs->at(i);
        omeDiffs->push_back(omeXY - exactResult.omega);
        alpXY = pendulumXY->alpzs->at(i);
        alpDiffs->push_back(alpXY - exactResult.alpha);
    }
    auto maxTheDiff = theDiffs->maxMagnitude();
    auto maxOmeDiff = omeDiffs->maxMagnitude();
    auto maxAlpDiff = alpDiffs->maxMagnitude();
    EXPECT_LE(maxTheDiff, 5.0 * tol);
    EXPECT_LE(maxOmeDiff, 50.0 * tol);
    EXPECT_LE(maxAlpDiff, 500.0 * tol);
}

TEST(FreeCADMbD, pointPendulumRevJt_YZ)
{
    auto assemblyYZ = ASMTAssembly::pointPendulumRevJt_YZ();
    assemblyYZ->runDYNAMIC();
    auto pendulumYZ = assemblyYZ->partNamed("/Assembly1/Part1");
    auto length = pendulumYZ->principalMassMarker->position3D->at(0);
    auto gravity = -assemblyYZ->constantGravity->g->at(2);
    auto theta0 = pendulumYZ->bryxs->at(1);
    auto omega0 = pendulumYZ->omexs->at(1);
    auto omega_n = std::sqrt(gravity / length);
    auto exactPendulum = ExactPendulum(theta0, omega0, omega_n);
    auto simParaYZ = assemblyYZ->simulationParameters;
    size_t n = (simParaYZ->tend - simParaYZ->tstart) / simParaYZ->hout;
    n = n + 2; // add count for input and initial time
    auto tol = std::sqrt(simParaYZ->errorTol);
    auto theDiffs = FullRow<double>::With();
    auto omeDiffs = FullRow<double>::With();
    auto alpDiffs = FullRow<double>::With();
    double time, bryx, theYZ, omeYZ, alpYZ;
    for (size_t i = 1; i < n; i++)
    {
        time = assemblyYZ->times->at(i);
        auto exactResult = exactPendulum.result(time);
        bryx = pendulumYZ->bryxs->at(i); // -pi < bryx <= pi
        if (bryx <= 0.0)
        {
            theYZ = bryx;
        }
        else
        {
            theYZ = bryx;
        }
        theDiffs->push_back(theYZ - exactResult.theta);
        omeYZ = pendulumYZ->omexs->at(i);
        omeDiffs->push_back(omeYZ - exactResult.omega);
        alpYZ = pendulumYZ->alpxs->at(i);
        alpDiffs->push_back(alpYZ - exactResult.alpha);
    }
    auto maxTheDiff = theDiffs->maxMagnitude();
    auto maxOmeDiff = omeDiffs->maxMagnitude();
    auto maxAlpDiff = alpDiffs->maxMagnitude();
    EXPECT_LE(maxTheDiff, 5.0 * tol);
    EXPECT_LE(maxOmeDiff, 50.0 * tol);
    EXPECT_LE(maxAlpDiff, 500.0 * tol);
}

TEST(FreeCADMbD, pointPendulumRevJt_ZX)
{
    auto assemblyZX = ASMTAssembly::pointPendulumRevJt_ZX();
    assemblyZX->runDYNAMIC();
    auto pendulumZX = assemblyZX->partNamed("/Assembly1/Part1");
    auto length = pendulumZX->principalMassMarker->position3D->at(0);
    auto gravity = -assemblyZX->constantGravity->g->at(0);
    auto theta0 = pendulumZX->bryzs->at(1) + std::numbers::pi;
    auto omega0 = pendulumZX->omeys->at(1);
    auto omega_n = std::sqrt(gravity / length);
    auto exactPendulum = ExactPendulum(theta0, omega0, omega_n);
    auto simParaZX = assemblyZX->simulationParameters;
    size_t n = (simParaZX->tend - simParaZX->tstart) / simParaZX->hout;
    n = n + 2; // add count for input and initial time
    auto tol = std::sqrt(simParaZX->errorTol);
    auto theDiffs = FullRow<double>::With();
    auto omeDiffs = FullRow<double>::With();
    auto alpDiffs = FullRow<double>::With();
    double time, bryz, theZX, omeZX, alpZX;
    for (size_t i = 1; i < n; i++)
    {
        time = assemblyZX->times->at(i);
        auto exactResult = exactPendulum.result(time);
        bryz = pendulumZX->bryzs->at(i); // -pi < bryz <= pi
        if (bryz <= 0.0)
        {
            theZX = bryz + std::numbers::pi;
        }
        else
        {
            theZX = bryz - std::numbers::pi;
        }
        theDiffs->push_back(theZX - exactResult.theta);
        omeZX = pendulumZX->omeys->at(i);
        omeDiffs->push_back(omeZX - exactResult.omega);
        alpZX = pendulumZX->alpys->at(i);
        alpDiffs->push_back(alpZX - exactResult.alpha);
    }
    auto maxTheDiff = theDiffs->maxMagnitude();
    auto maxOmeDiff = omeDiffs->maxMagnitude();
    auto maxAlpDiff = alpDiffs->maxMagnitude();
    EXPECT_LE(maxTheDiff, 5.0 * tol);
    EXPECT_LE(maxOmeDiff, 50.0 * tol);
    EXPECT_LE(maxAlpDiff, 500.0 * tol);
}

TEST(FreeCADMbD, bryantAnglesReconstructRotation)
{
    const double halfPi = std::numbers::pi / 2.0;
    for (double x : {-2.4, 0.0, 0.7}) {
        for (double y : {-2.0, -halfPi, -halfPi + 5e-13, -halfPi + 1e-8,
                         0.0, halfPi - 1e-8, halfPi - 5e-13, halfPi, 2.0}) {
            for (double z : {-0.8, 0.0, 1.3}) {
                SCOPED_TRACE(::testing::Message() << x << ", " << y << ", " << z);
                auto matrix = FullMatrix<double>::rotatex(x)->timesFullMatrix(
                    FullMatrix<double>::rotatey(y)->timesFullMatrix(FullMatrix<double>::rotatez(z)));
                auto angles = matrix->bryantAngles();
                angles->calc();
                for (size_t row = 0; row < 3; ++row)
                    for (size_t col = 0; col < 3; ++col)
                        EXPECT_NEAR(matrix->at(row)->at(col), angles->aA->at(row)->at(col), 2e-12);
                if (std::abs(std::cos(y)) <= 1e-12)
                    EXPECT_EQ(0.0, angles->at(2));
            }
        }
    }
}

TEST(FreeCADMbD, bryantAnglesYZSingularityWithMatrixDrift)
{
    // Matrix captured from the YZ pendulum at t=0.86. R02 drift must
    // not cause atan2(-R12, R22) to interpret roundoff as a rotation.
    auto matrix = FullMatrix<double>::With(ListListD{
        {-2.0816681711721685e-17, 0.0, 0.99999998492675446},
        {0.58869519393157632, 0.80835508193823646, 0.0},
        {-0.80835508193823657, 0.58869519393157632, -2.0816681711721685e-17}});
    auto angles = matrix->bryantAngles();
    EXPECT_NEAR(std::atan2(matrix->at(1)->at(0), -matrix->at(2)->at(0)), angles->at(0), 1e-12);
    EXPECT_DOUBLE_EQ(std::numbers::pi / 2.0, angles->at(1));
    EXPECT_EQ(0.0, angles->at(2));
    angles->calc();
    for (size_t row = 0; row < 3; ++row)
        for (size_t col = 0; col < 3; ++col)
            EXPECT_NEAR(matrix->at(row)->at(col), angles->aA->at(row)->at(col), 3e-8);
}

TEST(FreeCADMbD, simplePendulumExactMotion)
{
    constexpr auto length = 1.0;
    constexpr auto gravity = 9.81;
    constexpr auto theta0 = std::numbers::pi / 2.0;
    const auto omegaNatural = std::sqrt(gravity / length);
    const auto modulus = std::sin(theta0 / 2.0);
    const auto period = 4.0 * std::comp_ellint_1(modulus) / omegaNatural;

    auto exactPendulum = ExactPendulum(theta0, 0.0, omegaNatural);

    auto exactResult = exactPendulum.result(0.0);
    EXPECT_NEAR(theta0, exactResult.theta, 1.0e-12);
    EXPECT_NEAR(1.0, length * std::sin(exactResult.theta), 1.0e-12);
    EXPECT_NEAR(0.0, -length * std::cos(exactResult.theta), 1.0e-12);
    EXPECT_NEAR(0.0, exactResult.time, 1.0e-12);
    EXPECT_NEAR(theta0, exactResult.theta0, 1.0e-12);
    EXPECT_NEAR(0.0, exactResult.omega0, 1.0e-12);
    EXPECT_NEAR(omegaNatural, exactResult.omega_n, 1.0e-12);
    EXPECT_NEAR(0.0, exactResult.omega, 1.0e-12);
    EXPECT_NEAR(-omegaNatural * omegaNatural * std::sin(theta0), exactResult.alpha, 1.0e-12);

    exactResult = exactPendulum.result(period / 4.0);
    EXPECT_NEAR(period / 4.0, exactResult.time, 1.0e-12);
    EXPECT_NEAR(0.0, exactResult.theta, 1.0e-12);
    EXPECT_NEAR(-2.0 * omegaNatural * modulus, exactResult.omega, 1.0e-12);
    EXPECT_NEAR(0.0, exactResult.alpha, 1.0e-12);
    EXPECT_NEAR(0.0, length * std::sin(exactResult.theta), 1.0e-12);
    EXPECT_NEAR(-1.0, -length * std::cos(exactResult.theta), 1.0e-12);

    exactResult = exactPendulum.result(period);
    EXPECT_NEAR(theta0, exactResult.theta, 1.0e-12);
    EXPECT_NEAR(1.0, length * std::sin(exactResult.theta), 1.0e-12);
    EXPECT_NEAR(0.0, -length * std::cos(exactResult.theta), 1.0e-12);
}

TEST(FreeCADMbD, exactPendulumClass)
{
    constexpr auto theta0 = std::numbers::pi / 2.0;
    constexpr auto omega0 = 0.0;
    constexpr auto omega_n = 1.0;

    auto exactPendulum = ExactPendulum(theta0, omega0, omega_n);

    auto exactResult = exactPendulum.result(0.0);
    EXPECT_EQ(ExactPendulum::Mode::Oscillation, exactResult.mode);
    EXPECT_NEAR(0.0, exactResult.time, 1.0e-12);
    EXPECT_NEAR(theta0, exactResult.theta0, 1.0e-12);
    EXPECT_NEAR(omega0, exactResult.omega0, 1.0e-12);
    EXPECT_NEAR(omega_n, exactResult.omega_n, 1.0e-12);
    EXPECT_NEAR(theta0, exactResult.theta, 1.0e-12);
    EXPECT_NEAR(omega0, exactResult.omega, 1.0e-12);
    EXPECT_NEAR(-omega_n * omega_n * std::sin(theta0), exactResult.alpha, 1.0e-12);
}

TEST(FreeCADMbD, exactPendulumInitialAngularVelocity)
{
    constexpr auto theta0 = std::numbers::pi / 6.0;
    constexpr auto omega0 = -0.25;
    constexpr auto omega_n = 1.0;

    auto exactPendulum = ExactPendulum(theta0, omega0, omega_n);

    auto exactResult = exactPendulum.result(0.0);
    EXPECT_EQ(ExactPendulum::Mode::Oscillation, exactResult.mode);
    EXPECT_NEAR(0.0, exactResult.time, 1.0e-12);
    EXPECT_NEAR(theta0, exactResult.theta0, 1.0e-12);
    EXPECT_NEAR(omega0, exactResult.omega0, 1.0e-12);
    EXPECT_NEAR(omega_n, exactResult.omega_n, 1.0e-12);
    EXPECT_NEAR(theta0, exactResult.theta, 1.0e-12);
    EXPECT_NEAR(omega0, exactResult.omega, 1.0e-12);
    EXPECT_NEAR(-omega_n * omega_n * std::sin(theta0), exactResult.alpha, 1.0e-12);
}

TEST(FreeCADMbD, exactPendulumJacobiReference)
{
    // Independent 10-decimal reference: https://dlmf.nist.gov/22.20#ii
    constexpr double k = 0.65, u = 0.8;
    constexpr double sn = 0.6950642165, cn = 0.7189476580, dn = 0.8921234349;
    const auto oscillation = ExactPendulum(0.0, 2.0 * k, 1.0).result(u);
    EXPECT_NEAR(2.0 * std::asin(k * sn), oscillation.theta, 2e-10);
    EXPECT_NEAR(2.0 * k * cn, oscillation.omega, 2e-10);
    const auto rotation = ExactPendulum(0.0, 2.0 / k, 1.0).result(k * u);
    EXPECT_EQ(ExactPendulum::Mode::Rotation, rotation.mode);
    EXPECT_NEAR(2.0 * std::atan2(sn, cn), rotation.theta, 2e-10);
    EXPECT_NEAR(2.0 * dn / k, rotation.omega, 2e-10);
}

TEST(FreeCADMbD, exactPendulumAgainstNumericalIntegration)
{
    // RK4 integrates the physical ODE independently of elliptic functions.
    // Cover both directions, negative times, rotation, and both sides of h=1.
    const double initialStates[][2] = {
        {0.7, 0.4}, {0.7, -0.4}, {0.3, 3.0}, {0.3, -3.0},
        {0.0, 2.0 * std::sqrt(1.0 - 1e-8)},
        {0.0, 2.0 * std::sqrt(1.0 + 1e-8)}, {0.0, 2.0}
    };
    for (const auto &initial : initialStates) {
        for (double endTime : {-2.0, 2.0}) {
            SCOPED_TRACE(::testing::Message() << initial[0] << ", " << initial[1] << ", t=" << endTime);
            double theta = initial[0], omega = initial[1];
            const double dt = endTime / 2000.0;
            for (int i = 0; i < 2000; ++i) {
                const double t1 = omega, w1 = -std::sin(theta);
                const double t2 = omega + dt * w1 / 2.0, w2 = -std::sin(theta + dt * t1 / 2.0);
                const double t3 = omega + dt * w2 / 2.0, w3 = -std::sin(theta + dt * t2 / 2.0);
                const double t4 = omega + dt * w3, w4 = -std::sin(theta + dt * t3);
                theta += dt * (t1 + 2.0 * t2 + 2.0 * t3 + t4) / 6.0;
                omega += dt * (w1 + 2.0 * w2 + 2.0 * w3 + w4) / 6.0;
            }
            const ExactPendulum pendulum(initial[0], initial[1], 1.0);
            const auto result = pendulum.result(endTime);
            EXPECT_NEAR(0.0, std::remainder(result.theta - theta, 2.0 * std::numbers::pi), 1e-9);
            EXPECT_NEAR(omega, result.omega, 1e-9);
            const double energy = std::pow(std::sin(result.theta / 2.0), 2) + std::pow(result.omega / 2.0, 2);
            EXPECT_NEAR(pendulum.energy(), energy, 1e-12);
        }
    }
}

TEST(FreeCADMbD, exactPendulumMultiplePeriods)
{
    for (double k : {1e-5, 0.65, 0.999999}) {
        const ExactPendulum pendulum(0.0, 2.0 * k, 1.0);
        const double period = 4.0 * std::comp_ellint_1(k);
        for (double cycles : {-100.0, -1.0, 0.0, 1.0, 100.0}) {
            const auto result = pendulum.result(cycles * period);
            EXPECT_NEAR(0.0, result.theta, 1e-10);
            EXPECT_NEAR(2.0 * k, result.omega, 1e-12);
            const auto turningPoint = pendulum.result((cycles + 0.25) * period);
            EXPECT_NEAR(2.0 * std::asin(k), turningPoint.theta, 1e-10);
            EXPECT_NEAR(0.0, turningPoint.omega, 1e-10);
        }
    }
}

TEST(FreeCADMbD, daeCorrectorRoundoffConvergence)
{
    // A stiff BDF row amplifies position roundoff into momentum corrections.
    // Supply its Jacobian directly so each convergence guard is exercised.
    class FixedJacobianCorrector : public DAECorrector {
    public:
        void fillPyPx() override {}
    } corrector;
    auto integrator = BasicDAEIntegrator::With();
    integrator->corAbsTol = FullColumn<double>::With(2, 1e-12);
    corrector.setSystem(integrator.get());
    corrector.x = FullColumn<double>::With(2, 1.0);
    corrector.y = FullColumn<double>::With(2, 0.0);
    corrector.pypx = std::make_shared<SparseMatrix<double>>(2, 2);
    corrector.pypx->atijput(0, 0, 1.0);
    corrector.pypx->atijput(0, 1, -1e6);
    corrector.pypx->atijput(1, 1, 1.0);
    corrector.dxNorms = std::make_shared<std::vector<double>>(2, 10.0);
    corrector.dxNorm = 10.0;
    corrector.iterNo = 1;
    corrector.y->at(0) = 1e-10;
    corrector.y->at(1) = 1e-16;
    EXPECT_TRUE(corrector.isConverged());

    // A small residual in one equation cannot hide another unsatisfied row.
    corrector.y->at(1) = 1e-10;
    EXPECT_FALSE(corrector.isConverged());
    corrector.y->at(1) = 1e-16;
    corrector.y->at(0) = 1e-7;
    EXPECT_FALSE(corrector.isConverged());
    corrector.y->at(0) = 1e-10;

    corrector.iterNo = 0;
    EXPECT_FALSE(corrector.isConverged());
    corrector.iterNo = 1;
    corrector.dxNorms->at(0) = 100.0; // Still converging: keep iterating.
    EXPECT_FALSE(corrector.isConverged());
    corrector.dxNorms->at(0) = 10.0;
    corrector.y->at(0) = std::numeric_limits<double>::quiet_NaN();
    EXPECT_FALSE(corrector.isConverged());
    corrector.y->at(0) = 1e-10;
    corrector.pypx->atijput(0, 1, std::numeric_limits<double>::infinity());
    EXPECT_FALSE(corrector.isConverged());
}

TEST(FreeCADMbD, pointPendulumRevJtXYRegression)
{
    for (int idigit = 4; idigit <= 6; idigit++)
    {
        auto diffs = pendulumRevJt_XYRegressionDiffs(
            "pointPendulumRevJt_XY.asmt",
            idigit,
            [](const auto &pendulum)
            { return pendulum->principalMassMarker->position3D->at(0); },
            [](double gravity, double length)
            { return std::sqrt(gravity / length); });
        EXPECT_LE(diffs.maxRightDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxUpDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxBryDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxOmeDiff, 50.0 * diffs.tol);
        EXPECT_LE(diffs.maxAlpDiff, 500.0 * diffs.tol);
    }
}

TEST(FreeCADMbD, pointPendulumRevJtXYYZEquivalence)
{
    // XY x->y, y->z, z->x; theta = bryx.
    pointPendulumPlaneEquivalence("YZ", 1, 2, 0, 0, 1.0, 1.0, 0.0);
}

TEST(FreeCADMbD, pointPendulumRevJtXYZXEquivalence)
{
    // XY x->z, y->x, z->y; theta = wrapped(bryz + pi).
    pointPendulumPlaneEquivalence("ZX", 2, 0, 1, 2, 1.0, 1.0, std::numbers::pi);
}

TEST(FreeCADMbD, pointPendulumRevJtXYZYEquivalence)
{
    // XY x->z, y->y, z->-x; theta = pi/2 - bryx.
    pointPendulumPlaneEquivalence("ZY", 2, 1, 0, 0, -1.0, -1.0, std::numbers::pi / 2.0);
}

TEST(FreeCADMbD, pointPendulumRevJtXYYXEquivalence)
{
    // XY x->y, y->x, z->-z; theta = wrapped(bryz + pi).
    pointPendulumPlaneEquivalence("YX", 1, 0, 2, 2, -1.0, 1.0, std::numbers::pi);
}

TEST(FreeCADMbD, pointPendulumRevJtXYXZEquivalence)
{
    // XY x->x, y->z, z->-y; theta = bryz + pi/2.
    pointPendulumPlaneEquivalence("XZ", 0, 2, 1, 2, -1.0, 1.0, std::numbers::pi / 2.0);
}

TEST(FreeCADMbD, line2PendulumRevJtXYRegression)
{
    for (int idigit = 4; idigit <= 6; idigit++)
    {
        auto diffs = pendulumRevJt_XYRegressionDiffs(
            "linePendulumRevJt_XY.asmt",
            idigit,
            [](const auto &pendulum)
            { return 2.0 * pendulum->principalMassMarker->position3D->at(0); },
            [](double gravity, double length)
            { return std::sqrt(3.0 * gravity / (2.0 * length)); });
        EXPECT_LE(diffs.maxRightDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxUpDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxBryDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxOmeDiff, 20.0 * diffs.tol);
        EXPECT_LE(diffs.maxAlpDiff, 300.0 * diffs.tol);
    }
}

TEST(FreeCADMbD, linePendulumRevJtXZRegression)
{
    std::array<double, 4> coarseErrors{};
    for (int idigit : {4, 6}) {
        SCOPED_TRACE(::testing::Message() << "idigit=" << idigit);
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/linePendulumRevJt_XZ.asmt");
        ASSERT_EQ(1u, assembly->parts->size());
        ASSERT_EQ(1u, assembly->joints->size());
        auto pendulum = assembly->parts->front();
        auto joint = assembly->joints->front();
        ASSERT_NE(nullptr, joint->markerI);
        ASSERT_NE(nullptr, joint->markerJ);
        EXPECT_EQ("/Assembly1/Marker1", joint->markerI->fullName(""));
        EXPECT_EQ("/Assembly1/Part1/Marker1", joint->markerJ->fullName(""));
        ASSERT_EQ(102u, assembly->itimes->size());
        EXPECT_DOUBLE_EQ(2.0, assembly->itimes->back());
        EXPECT_EQ(102u, pendulum->dataSeriesIn->size());
        EXPECT_EQ(102u, joint->dataSeriesIn->size());

        // About the fixed pivot: I_p = I_cm + m*d^2 and theta'' = -m*g*d/I_p*sin(theta).
        // theta is measured from downward -z toward +x, so omega_y = -theta'.
        const auto mass = pendulum->principalMassMarker->mass;
        const auto distance = pendulum->principalMassMarker->position3D->at(0);
        const auto inertia = pendulum->principalMassMarker->momentOfInertias->at(1) + mass * distance * distance;
        const auto gravity = -assembly->constantGravity->g->at(2);
        ASSERT_PRED2(regression::finiteGreaterThan, inertia, 0.0);
        ASSERT_PRED2(regression::finiteGreaterThan, gravity, 0.0);
        const auto exact = ExactPendulum(std::numbers::pi / 2.0, 0.0, std::sqrt(mass * gravity * distance / inertia));
        // Keep the file's 1e-8 default first; tighten to 1e-12 to verify convergence.
        if (idigit == 6) assembly->simulationParameters->setAllTolForNDigit(idigit);
        const auto tol = std::pow(10.0, -idigit);
        std::array<double, 4> errors{};
        assembly->runDYNAMIC(); // This catches solver errors internally; completion must be checked.
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_EQ(102u, assembly->times->size());
        EXPECT_NEAR(2.0, assembly->times->back(), 1.0e-12);
        ASSERT_EQ(assembly->times->size(), pendulum->omeys->size());
        ASSERT_EQ(assembly->times->size(), pendulum->alpys->size());
        for (size_t i = 1; i < assembly->times->size(); ++i) {
            SCOPED_TRACE(::testing::Message() << "sample=" << i << ", time=" << assembly->times->at(i));
            ASSERT_TRUE(std::isfinite(assembly->times->at(i)));
            auto expected = exact.result(assembly->times->at(i));
            auto rotation = pendulum->getRotationMatrix(i);
            regression::recordMaximum(errors[0], std::abs(std::sin(expected.theta) - rotation->at(0)->at(0)));
            regression::recordMaximum(errors[0], std::abs(-std::cos(expected.theta) - rotation->at(2)->at(0)));
            EXPECT_NEAR(0.0, rotation->at(1)->at(0), 1.0e-10);
            regression::recordMaximum(errors[1], std::abs(-expected.omega - pendulum->omeys->at(i)));
            regression::recordMaximum(errors[2], std::abs(-expected.alpha - pendulum->alpys->at(i)));
            EXPECT_NEAR(0.0, pendulum->xs->at(i), 1.0e-6);
            EXPECT_NEAR(0.0, pendulum->ys->at(i), 1.0e-10);
            EXPECT_NEAR(0.0, pendulum->zs->at(i), 1.0e-6);
            // The bar starts horizontal and stationary: kinetic + gravitational energy is zero.
            const auto energy = 0.5 * inertia * std::pow(pendulum->omeys->at(i), 2) +
                mass * gravity * distance * rotation->at(2)->at(0);
            regression::recordMaximum(errors[3], std::abs(energy) / (mass * gravity * distance));
        }
        std::cout << "XZ pendulum idigit=" << idigit << " max direction/omega/alpha/relative-energy errors: "
            << errors[0] << ", " << errors[1] << ", " << errors[2] << ", " << errors[3] << '\n';
        // Match the tolerance scaling used by the existing XY pendulum regressions.
        EXPECT_LE(errors[0], 5.0 * tol);
        EXPECT_LE(errors[1], 20.0 * tol);
        EXPECT_LE(errors[2], 300.0 * tol);
        EXPECT_LE(errors[3], 5.0 * tol);
        if (idigit == 4) coarseErrors = errors;
        else for (size_t i = 0; i < errors.size(); ++i) EXPECT_LT(errors[i], 0.2 * coarseErrors[i]);
    }
}

TEST(FreeCADMbD, blockPendulumRevJtXYRegression)
{
    constexpr auto width = 0.02;
    for (int idigit = 4; idigit <= 6; idigit++)
    {
        auto diffs = pendulumRevJt_XYRegressionDiffs(
            "blockPendulumRevJt_XY.asmt",
            idigit,
            [](const auto &pendulum)
            { return 2.0 * pendulum->principalMassMarker->position3D->at(0); },
            [width](double gravity, double length)
            {
                return std::sqrt((6.0 * gravity * length) / ((4.0 * length * length) + (width * width)));
            });
        EXPECT_LE(diffs.maxRightDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxUpDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxBryDiff, 5.0 * diffs.tol);
        EXPECT_LE(diffs.maxOmeDiff, 20.0 * diffs.tol);
        EXPECT_LE(diffs.maxAlpDiff, 200.0 * diffs.tol);
    }
}

TEST(FreeCADMbD, 00compoundPendulum)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/CompoundPendulumX.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, runCADSystemSinglePendulum)
{
    auto cadSystem = CADSystem::With();
    EXPECT_NO_THROW(cadSystem->runSinglePendulum());
}

TEST(FreeCADMbD, runPreDragBackhoe1)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/runPreDragBackhoe1.asmt");
    assembly->runDraggingLog(std::string(TEST_DATA_PATH) + "/ASMT/draggingBackhoe1.log");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, runPreDragBackhoe2)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/runPreDragBackhoe2.asmt");
    assembly->runDraggingLog(std::string(TEST_DATA_PATH) + "/ASMT/draggingBackhoe2.log");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, runPreDragBackhoe3)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/runPreDragBackhoe3.asmt");
    assembly->runDraggingLog(std::string(TEST_DATA_PATH) + "/ASMT/draggingBackhoe3.log");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, pistonAllowZRotation)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonAllowZRotation.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, RevRevJt)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/RevRevJt.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, RevCylJt)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/RevCylJt.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, CylSphJt)
{
    const auto file = std::string(TEST_DATA_PATH) + "/ASMT/CylSphJt.asmt";
    // The original widely separated starting positions close on the first attempt.
    auto original = ASMTAssembly::runDynFile(file);
    ASSERT_TRUE(original->simulationSucceeded()) << original->simulationErrorMessage();
    ASSERT_EQ(1u, original->positionAttempts().size());
    EXPECT_GT(original->positionAttempts().front().limitedUpdates, 0u);
    EXPECT_EQ(original->positionAttempts().back().outcome, PositionAssemblyAttempt::Outcome::Accepted);

    auto legacy = ASMTAssembly::assemblyFromFile(file);
    legacy->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
    ASSERT_TRUE(legacy->simulationSucceeded()) << legacy->simulationErrorMessage();
    EXPECT_EQ(legacy->times->size(), 12u);

    // Identity frames: place marker J two units along marker I's X axis.
    auto assembly = ASMTAssembly::assemblyFromFile(file);
    auto fixed = assembly->partNamed("/OndselAssembly/part32#Body001");
    auto moving = assembly->partNamed("/OndselAssembly/part32#Body002");
    const auto joint = assembly->joints->at(1);
    const auto i = joint->markerI->position3D;
    const auto j = joint->markerJ->position3D;
    moving->setPosition3D(fixed->position3D->at(0) + i->at(0) + 2.0 - j->at(0),
                          fixed->position3D->at(1) + i->at(1) - j->at(1),
                          moving->position3D->at(2));
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_FALSE(assembly->times->empty());
    EXPECT_NEAR(1.0, assembly->times->back(), 1.0e-12);
}

TEST(FreeCADMbD, SphSphJt)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/SphSphJt.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, Gears)
{
    auto assembly = ASMTAssembly::readWriteDynFile(std::string(TEST_DATA_PATH) + "/ASMT/Gears.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, anglejoint)
{
    for (const auto prefix : {"/ASMT/", "/ASMT/converted/"}) {
        for (const auto file : {"anglejoint.asmt", "__cubes.asmt"}) {
            const auto path = std::string(TEST_DATA_PATH) + prefix + file;
            SCOPED_TRACE(path);
            for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
                auto assembly = ASMTAssembly::assemblyFromFile(path);
                ASSERT_EQ(assembly->joints->size(), 2u);
                // The converted file can list the fixed joint in a different position.
                size_t matched = 0;
                for (const auto& joint : *assembly->joints) {
                    if (std::string(file) == "anglejoint.asmt") {
                        if (std::dynamic_pointer_cast<ASMTParallelAxesJoint>(joint)) ++matched;
                    } else if (auto angle = std::dynamic_pointer_cast<ASMTAngleJoint>(joint)) {
                        EXPECT_DOUBLE_EQ(angle->theIzJz, std::numbers::pi / 18.0);
                        ++matched;
                    }
                }
                ASSERT_EQ(matched, 1u);
                assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, mode);
                ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
                ASSERT_EQ(assembly->positionAttempts().size(), 1u);
                const auto& attempt = assembly->positionAttempts().front();
                ASSERT_TRUE(attempt.report);
                EXPECT_TRUE(attempt.report->withinTolerance());
                EXPECT_EQ(attempt.removed, 0u);
            }
        }
    }
}

TEST(FreeCADMbD, AngleJointStopsBeforePositionAssemblyAtEitherEndpoint)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/__cubes.asmt");
    auto joint = std::dynamic_pointer_cast<ASMTAngleJoint>(assembly->joints->back());
    ASSERT_TRUE(joint);
    joint->theIzJz = 0.0;
    assembly->runScheduled(ScheduledAnalysis::Dynamic, ScalingMode::Identity);
    ASSERT_TRUE(assembly->simulationFailed());
    EXPECT_NE(assembly->simulationErrorMessage().find("ParallelAxesJoint"), std::string::npos);

    joint->theIzJz = std::numbers::pi;
    assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationFailed());
    EXPECT_NE(assembly->simulationErrorMessage().find("ParallelAxesJoint"), std::string::npos);
    ASSERT_EQ(assembly->positionAttempts().size(), 1u);
    EXPECT_EQ(assembly->positionAttempts().front().outcome, PositionAssemblyAttempt::Outcome::NotStarted);
}

TEST(FreeCADMbD, AngleJointRejectsOnlyExactEndpointsAndNonfiniteTargets)
{
    constexpr double pi = std::numbers::pi;
    auto joint = AngleJoint::With("test");
    for (double angle : {0.0, -0.0, pi, -pi, 2.0 * pi, std::numeric_limits<double>::infinity(),
                         std::numeric_limits<double>::quiet_NaN()}) {
        joint->theIzJz = angle;
        EXPECT_THROW(joint->initializeGlobally(), SimulationStoppingError);
        EXPECT_TRUE(joint->constraints->empty());
    }
    for (double angle : {1.0e-10, pi / 2.0, std::nextafter(pi, 0.0), std::nextafter(pi, 4.0)})
        EXPECT_NO_THROW(AngleJoint::validateAngle(angle, "test"));
}

TEST(FreeCADMbD, constvel)
{
    auto assembly = ASMTAssembly::readWriteDynFile(std::string(TEST_DATA_PATH) + "/ASMT/constvel.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, rackscrew)
{
    auto assembly = ASMTAssembly::readWriteDynFile(std::string(TEST_DATA_PATH) + "/ASMT/rackscrew.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, planarbug)
{
    auto assembly = ASMTAssembly::readWriteDynFile(std::string(TEST_DATA_PATH) + "/ASMT/planarbug.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, cirpendu2)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/cirpendu2.asmt"); // Under constrained. Testing ICKine.
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, quasikine)
{
    auto assembly = ASMTAssembly::runKineFile(std::string(TEST_DATA_PATH) + "/ASMT/quasikine.asmt"); // Under constrained. Testing ICKine.
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, asmtLegacyTreePullerMatchesCanonicalModel)
{
    const std::string root = TEST_DATA_PATH;
    const auto legacy = ASMTAssembly::assemblyFromFile(root + "/legacy/TreePuller2.asmt");
    const auto canonical = ASMTAssembly::assemblyFromFile(root + "/ASMT/TreePuller2.asmt");
    ASSERT_EQ(6u, legacy->parts->size());
    ASSERT_EQ(8u, legacy->joints->size());
    ASSERT_EQ(1u, legacy->motions->size());

    const auto checkTolerances = [](const ASMTSimulationParameters& parameters, double expected) {
        EXPECT_EQ(parameters.errorTol, expected);
        EXPECT_EQ(parameters.errorTolPosKine, expected);
        EXPECT_EQ(parameters.errorTolAccKine, expected);
        EXPECT_EQ(parameters.corAbsTol, expected);
        EXPECT_EQ(parameters.corRelTol, expected);
        EXPECT_EQ(parameters.intAbsTol, expected);
        EXPECT_EQ(parameters.intRelTol, expected);
    };
    ASSERT_NE(legacy->simulationParameters, nullptr);
    ASSERT_NE(canonical->simulationParameters, nullptr);
    checkTolerances(*legacy->simulationParameters, 1.0e-8);
    checkTolerances(*canonical->simulationParameters, 1.0e-6);

    // The legacy export predates the active models' tolerance change.
    // Align only this setting in memory for the full model comparison.
    legacy->simulationParameters->seterrorTol(canonical->simulationParameters->errorTol);
    const auto differences = legacy->reportComparisonWith(canonical);
    EXPECT_TRUE(differences.empty()) << differences;
}

TEST(FreeCADMbD, asmtStrictIndentationRejectsBeforeParsing)
{
    std::vector<std::string> empty;
    EXPECT_THROW(ASMTAssembly::With()->parseASMT(empty), std::invalid_argument);
    std::vector<std::string> truncated{"\tPosition3D"};
    EXPECT_THROW(ASMTAssembly::With()->parseASMT(truncated), std::invalid_argument);
    auto valid = ASMTAssembly::linesFromFile(std::string(TEST_DATA_PATH) + "/ASMT/TreePuller2.asmt");
    valid.erase(valid.begin()); // Assembly was consumed by the caller.
    const std::vector<std::pair<std::string, int>> cases{
        {"\tName", -1},
        {"\t\t\t\tName", 1}, // PrincipalMassMarker field
        {"\t\t\t\t\tMarkers", -1},
        {"\t\t\t\t\t\tMarker", -1},
        {"\t\tInLineForceTorque", 1},
        {"\t\t\t\tMomentOfInertias", -1},
    };
    for (const auto& [target, delta] : cases) {
        auto lines = valid;
        auto it = std::find(lines.begin(), lines.end(), target);
        ASSERT_NE(lines.end(), it) << target;
        const auto index = static_cast<size_t>(it - lines.begin());
        if (delta < 0) it->erase(0, 1); else it->insert(0, 1, '\t');
        const auto malformed = lines;
        auto assembly = ASMTAssembly::With();
        assembly->name = "NotParsed";
        try {
            assembly->parseASMT(lines);
            FAIL() << "Malformed indentation accepted for " << target;
        }
        catch (const std::invalid_argument& error) {
            EXPECT_NE(std::string::npos, std::string(error.what()).find("line " + std::to_string(index + 3)));
            EXPECT_NE(std::string::npos, std::string(error.what()).find("leading tabs"));
        }
        EXPECT_EQ(malformed, lines);
        EXPECT_EQ("NotParsed", assembly->name);
    }
    for (const auto& replacement : {std::string(" Name"), std::string("\tName ")}) {
        auto lines = valid;
        *std::find(lines.begin(), lines.end(), "\tName") = replacement;
        EXPECT_THROW(ASMTAssembly::With()->parseASMT(lines), std::invalid_argument);
    }
    // Values and saved-result rows must obey nesting too, not just keywords.
    auto rows = ASMTAssembly::linesFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    rows.erase(rows.begin());
    auto position = std::find(rows.begin(), rows.end(), "\tPosition3D");
    ASSERT_NE(rows.end(), position);
    (position + 1)->insert(0, 1, '\t');
    EXPECT_THROW(ASMTAssembly::With()->parseASMT(rows), std::invalid_argument);
    rows = ASMTAssembly::linesFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    rows.erase(rows.begin());
    auto series = std::find(rows.begin(), rows.end(), "TimeSeries");
    ASSERT_NE(rows.end(), series);
    (series + 2)->insert(0, 1, '\t');
    EXPECT_THROW(ASMTAssembly::With()->parseASMT(rows), std::invalid_argument);
}

TEST(FreeCADMbD, asmtStrictIndentationChecksFileRoot)
{
    const auto path = std::filesystem::current_path() / "asmt-strict-root-test.asmt";
    {
        std::ofstream os(path);
        os << "OndselSolver\n\tAssembly\n";
    }
    EXPECT_THROW(ASMTAssembly::assemblyFromFile(path.string()), std::invalid_argument);
    std::filesystem::remove(path);
}

TEST(FreeCADMbD, asmtStrictIndentationLoadsConvertedModelsAndEmptyMotionJoint)
{
    size_t count = 0;
    for (const auto& entry : std::filesystem::directory_iterator(std::string(TEST_DATA_PATH) + "/ASMT/converted")) {
        if (entry.path().extension() != ".asmt") continue;
        SCOPED_TRACE(entry.path().string());
        EXPECT_NO_THROW(ASMTAssembly::assemblyFromFile(entry.path().string()));
        ++count;
    }
    EXPECT_GT(count, 0u);
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/runPreDrag.asmt");
    ASSERT_EQ(2u, assembly->limits->size());
    for (const auto& limit : *assembly->limits) {
        EXPECT_TRUE(limit->motionJoint.empty());
        EXPECT_NE(nullptr, limit->markerI);
        EXPECT_NE(nullptr, limit->markerJ);
    }
}

TEST(FreeCADMbD, asmtStrictIndentationWriterRoundTrip)
{
    for (const auto& name : {"robot", "mcpherson"}) {
        SCOPED_TRACE(name);
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/" + name + ".asmt");
        const std::string expression = " -3500.0d +\t1000.0d*sin(6.0d*pi*time) \t ";
        for (const auto& force : *assembly->forcesTorques) {
            if (auto general = std::dynamic_pointer_cast<ASMTForceTorqueGeneral>(force)) {
                general->aFIeKe->at(0) = expression;
                general->aTIeKe->at(0) = "0.123d";
                general->markerKSign = "J";
            }
        }
        const auto path = std::filesystem::current_path() / (std::string("asmt-strict-roundtrip-") + name + ".asmt");
        assembly->outputFile(path.string());
        auto reloaded = ASMTAssembly::assemblyFromFile(path.string());
        EXPECT_TRUE(assembly->reportComparisonWith(reloaded).empty()) << assembly->reportComparisonWith(reloaded);
        for (const auto& motion : *reloaded->motions) {
            if (auto general = std::dynamic_pointer_cast<ASMTGeneralMotion>(motion)) {
                EXPECT_EQ((std::vector<size_t>{1, 2, 3}), *general->rotationOrder);
            }
        }
        for (const auto& force : *reloaded->forcesTorques) {
            if (auto general = std::dynamic_pointer_cast<ASMTForceTorqueGeneral>(force)) {
                EXPECT_EQ(expression, general->aFIeKe->at(0));
                EXPECT_EQ("0.123d", general->aTIeKe->at(0));
                EXPECT_EQ("J", general->markerKSign);
            }
        }
        std::filesystem::remove(path);
    }
}

TEST(FreeCADMbD, mbdynRodForceResultExport)
{
    const std::vector<std::string> models{
        "/MBDyn/markers.mbd",
        "/MBDyn/General force using Rod joint/Bungee/MBDCase.mbd"};
    for (const auto& model : models) {
        SCOPED_TRACE(model);
        auto system = MBDynSystem::fromFile(std::string(TEST_DATA_PATH) + model);
        // Avoid MBDynSystem::runDYNAMIC's companion-file writes beside fixtures.
        system->createASMT();
        auto assembly = system->asmtAssembly();
        const auto end = assembly->simulationParameters->tend;
        const auto expectedCount = static_cast<size_t>(std::llround(
            (end - assembly->simulationParameters->tstart) / assembly->simulationParameters->hout)) + 2;
        assembly->runDYNAMIC();
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        ASSERT_TRUE(assembly->mbdSystem && assembly->mbdSystem->selectedDimensions());
        ASSERT_EQ(assembly->positionAttempts().size(), 1u);
        ASSERT_EQ(expectedCount, assembly->times->size());
        EXPECT_NEAR(end, assembly->times->back(), 1.0e-12);
        size_t rodCount = 0;
        for (const auto& joint : *system->joints) {
            auto rod = std::dynamic_pointer_cast<MBDynRodJoint>(joint);
            if (!rod) continue;
            ++rodCount;
            auto force = std::dynamic_pointer_cast<ASMTForceTorqueInLine>(rod->asmtItem);
            ASSERT_NE(nullptr, force);
            ASSERT_EQ(expectedCount, force->dataSeries->size());
            double peakForce = 0.0;
            auto markerPosition = [](const std::shared_ptr<ASMTMarker>& marker, size_t i) {
                // Only bodies have sampled poses. Marker/ref-point offsets are
                // fixed data, so do not ask them for nonexistent sampled poses.
                auto* ref = static_cast<ASMTRefItem*>(marker->owner);
                auto* body = ref->partOrAssembly();
                auto local = ref->position3D->plusFullColumn(ref->rotationMatrix->timesFullColumn(marker->position3D));
                // Use the recorded matrix, avoiding a lossy reconstruction from
                // Bryant angles near the bungee model's Euler singularity.
                auto pose = std::static_pointer_cast<PosVelAccData>(body->dataSeries->at(i));
                return pose->rFfF->plusFullColumn(pose->aAFf->timesFullColumn(local));
            };
            for (size_t i = 0; i < expectedCount; ++i) {
                SCOPED_TRACE(::testing::Message() << "sample=" << i);
                // Independent constitutive check: F_I = k(l-l0) (r_J-r_I)/l.
                // The zero-twist rod has no applied couple at its marker.
                auto delta = markerPosition(force->markerJ, i)->minusFullColumn(markerPosition(force->markerI, i));
                auto length = delta->length();
                ASSERT_PRED2(regression::finiteGreaterThan, length, 0.0);
                auto analytic = delta->times(rod->stiffness * (length - rod->rodLength) / length);
                auto data = std::dynamic_pointer_cast<ForceTorqueData>(force->dataSeries->at(i));
                ASSERT_NE(nullptr, data);
                const auto magnitude = analytic->length();
                ASSERT_TRUE(std::isfinite(magnitude));
                for (size_t axis = 0; axis < 3; ++axis) {
                    EXPECT_NEAR(analytic->at(axis), data->aFIO->at(axis), 1.0e-6 * std::max(1.0, magnitude));
                    EXPECT_NEAR(0.0, data->aTIO->at(axis), 1.0e-12);
                }
                regression::recordMaximum(peakForce, data->aFIO->length());
            }
            if (model.find("Bungee") != std::string::npos) EXPECT_GT(peakForce, 1.0);

            const auto file = std::filesystem::current_path() / "mbdyn-rod-force-export-test.asmt";
            std::string firstExport;
            for (int repeat = 0; repeat < 2; ++repeat) {
                // The serializer must rebuild these caches from actual records;
                // neither empty caches nor repeated exports may lose samples.
                if (repeat == 0) { force->cFIO->clear(); force->cTIO->clear(); }
                { std::ofstream os(file); os << std::setprecision(17); force->storeOnTimeSeries(os); }
                std::ifstream input(file);
                std::string text((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
                if (repeat == 0) firstExport = text; else EXPECT_EQ(firstExport, text);
                std::istringstream rows(text);
                std::string line;
                ASSERT_TRUE(static_cast<bool>(std::getline(rows, line))); // Series header.
                const std::array<std::string, 6> labels{"FXonI", "FYonI", "FZonI", "TXonI", "TYonI", "TZonI"};
                for (size_t row = 0; row < labels.size(); ++row) {
                    ASSERT_TRUE(static_cast<bool>(std::getline(rows, line)));
                    std::istringstream values(line);
                    std::string label;
                    values >> label;
                    EXPECT_EQ(labels[row], label);
                    double value;
                    size_t count = 0;
                    while (values >> value) {
                        ASSERT_LT(count, expectedCount);
                        EXPECT_TRUE(std::isfinite(value));
                        auto record = std::static_pointer_cast<ForceTorqueData>(force->dataSeries->at(count));
                        const auto reference = row < 3 ? record->aFIO->at(row) : record->aTIO->at(row - 3);
                        EXPECT_DOUBLE_EQ(reference, value);
                        ++count;
                    }
                    EXPECT_EQ(expectedCount, count);
                }
            }
            std::filesystem::remove(file);
        }
        ASSERT_EQ(1u, rodCount);
        const auto file = std::filesystem::current_path() / "mbdyn-rod-assembly-export-test.asmt";
        assembly->outputFile(file.string());
        auto loaded = ASMTAssembly::assemblyFromFile(file.string());
        ASSERT_EQ(1u, loaded->forcesTorques->size());
        EXPECT_EQ(expectedCount, loaded->forcesTorques->front()->dataSeriesIn->size());
        EXPECT_EQ(expectedCount, loaded->itimes->size());
        std::filesystem::remove(file);
    }
}

TEST(FreeCADMbD, asmtLimitsResolveMarkersDuringRead)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonWithLimits.asmt");
    ASSERT_EQ(2u, assembly->limits->size());
    auto rotation = std::dynamic_pointer_cast<ASMTRotationLimit>(assembly->limits->at(0));
    auto translation = std::dynamic_pointer_cast<ASMTTranslationLimit>(assembly->limits->at(1));
    ASSERT_NE(nullptr, rotation);
    ASSERT_NE(nullptr, translation);
    EXPECT_EQ(assembly.get(), rotation->owner);
    EXPECT_EQ(assembly.get(), translation->owner);
    ASSERT_NE(nullptr, rotation->markerI);
    ASSERT_NE(nullptr, rotation->markerJ);
    ASSERT_NE(nullptr, translation->markerI);
    ASSERT_NE(nullptr, translation->markerJ);
    EXPECT_EQ("/Assembly1/Marker2", rotation->markerI->fullName(""));
    EXPECT_EQ("/Assembly1/Part1/Marker1", rotation->markerJ->fullName(""));
    EXPECT_EQ("/Assembly1/Part3/Marker2", translation->markerI->fullName(""));
    EXPECT_EQ("/Assembly1/Marker1", translation->markerJ->fullName(""));
    EXPECT_EQ("0.0", rotation->limit);
    EXPECT_EQ("=>", rotation->type);
    EXPECT_EQ("1.2", translation->limit);
    EXPECT_EQ("=<", translation->type);
}

TEST(FreeCADMbD, asmtLimitsRegisterOnceAndStayOutOfInactiveEquations)
{
    for (const auto* file : {"/ASMT/pistonWithLimits.asmt", "/ASMT/converted/pistonWithLimits.asmt",
                             "/ASMT/runPreDrag.asmt", "/ASMT/converted/runPreDrag.asmt",
                             "/../FreeCADMbD/runPreDrag.asmt", "/../FreeCADMbD/runDragStep.asmt"}) {
        SCOPED_TRACE(file);
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + file);
        assembly->runPreDrag();
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        const auto system = assembly->mbdSystem;
        EXPECT_FALSE(system->selectedDimensions());
        EXPECT_TRUE(assembly->positionAttempts().empty());
        ASSERT_EQ(2u, system->limits->size());
        const auto count = system->allConstraints()->size();
        for (const auto& source : *assembly->limits) {
            auto limit = std::dynamic_pointer_cast<LimitIJ>(source->mbdObject);
            ASSERT_NE(nullptr, limit);
            EXPECT_EQ(system.get(), limit->owner);
            EXPECT_EQ(1, std::count(system->limits->begin(), system->limits->end(), limit));
            EXPECT_FALSE(limit->active);
            ASSERT_EQ(1u, limit->constraints->size());
            EXPECT_DOUBLE_EQ(1.0e-9, limit->tol);
            if (std::dynamic_pointer_cast<ASMTRotationLimit>(source)) {
                EXPECT_NE(nullptr, std::dynamic_pointer_cast<RotationLimitIJ>(limit));
                EXPECT_EQ("=>", limit->type);
                const bool piston = std::string(file).find("piston") != std::string::npos;
                EXPECT_NEAR(piston ? 0.0 : std::acos(-1.0) / 6.0, limit->limit, 1.0e-14);
            }
            else {
                EXPECT_NE(nullptr, std::dynamic_pointer_cast<TranslationLimitIJ>(limit));
                EXPECT_EQ("=<", limit->type);
                EXPECT_DOUBLE_EQ(1.2, limit->limit);
            }
            limit->activate();
            EXPECT_EQ(count + 1u, system->allConstraints()->size());
            limit->deactivate();
            EXPECT_EQ(count, system->allConstraints()->size());
        }
    }
}

TEST(FreeCADMbD, asmtDragEnforcesRotationAndTranslationLimits)
{
    for (const bool rotation : {true, false}) {
        SCOPED_TRACE(rotation);
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)
            + (rotation ? "/ASMT/runPreDrag.asmt" : "/ASMT/pistonWithLimits.asmt"));
        ASSERT_EQ(2u, assembly->limits->size());
        if (!rotation) assembly->limits->at(1)->setlimit("0.9");
        assembly->runPreDrag();
        ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
        const auto system = assembly->mbdSystem;
        const auto limit = std::dynamic_pointer_cast<LimitIJ>(assembly->limits->at(rotation ? 0 : 1)->mbdObject);
        ASSERT_NE(nullptr, limit);
        ASSERT_FALSE(limit->satisfied());
        const auto count = system->allConstraints()->size();
        auto parts = std::make_shared<std::vector<std::shared_ptr<ASMTPart>>>();
        parts->push_back(assembly->parts->front());
        assembly->runDragStep(parts);
        EXPECT_NEAR(0.0, limit->constraints->front()->aG, 1.0e-9);
        EXPECT_TRUE(system->limitsSatisfied());
        EXPECT_FALSE(limit->active);
        EXPECT_EQ(count, system->allConstraints()->size());
    }
}

TEST(FreeCADMbD, asmtInactiveLimitsAllowDynamicInitialization)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/pistonWithLimits.asmt");
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_EQ(2u, assembly->mbdSystem->limits->size());
    for (const auto& limit : *assembly->mbdSystem->limits) EXPECT_FALSE(limit->active);
}

TEST(FreeCADMbD, asmtFloatingPointOutput)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    EXPECT_DOUBLE_EQ(30.0, assembly->animationParameters->framesPerSecond);
    assembly->runDYNAMIC();
    const auto path = std::filesystem::current_path() / "asmt-float-output-test.asmt";
    assembly->outputFile(path.string());
    {
        std::ifstream output(path);
        ASSERT_TRUE(output.is_open());
        std::string actual((std::istreambuf_iterator<char>(output)), std::istreambuf_iterator<char>());
        EXPECT_NE(std::string::npos, actual.find("Number\tInput\t1\t2\t"));
        EXPECT_NE(std::string::npos, actual.find("X\t0.0\t0.0\t"));
    }
    // With simulation results present, serialization uses the first sample.
    assembly->xs->at(0) = 0.0;
    assembly->ys->at(0) = -2.0;
    assembly->zs->at(0) = 1.25;
    assembly->simulationParameters->tstart = -0.0;
    assembly->simulationParameters->tend = 42.0;
    assembly->simulationParameters->hmin = 1.0e-100;
    assembly->simulationParameters->hmax = 1.0e100;
    assembly->simulationParameters->hout = std::nextafter(1.0, 2.0);
    assembly->animationParameters->nframe = 42;
    assembly->animationParameters->framesPerSecond = 29.75;
    assembly->outputFile(path.string());
    std::ifstream output(path);
    ASSERT_TRUE(output.is_open());
    std::string actual((std::istreambuf_iterator<char>(output)), std::istreambuf_iterator<char>());
    EXPECT_NE(std::string::npos, actual.find("Position3D\n\t\t0.0\t-2.0\t1.25\n"));
    EXPECT_NE(std::string::npos, actual.find("\t\t1.0\t0.0\t0.0\n"));
    EXPECT_NE(std::string::npos, actual.find("tstart\n\t\t\t-0.0\n"));
    EXPECT_NE(std::string::npos, actual.find("tend\n\t\t\t42.0\n"));
    EXPECT_NE(std::string::npos, actual.find("hmin\n\t\t\t1.0e-100\n"));
    EXPECT_NE(std::string::npos, actual.find("hmax\n\t\t\t1.0e+100\n"));
    EXPECT_NE(std::string::npos, actual.find("hout\n\t\t\t1.0000000000000002\n"));
    EXPECT_NE(std::string::npos, actual.find("nframe\n\t\t\t42\n"));
    EXPECT_NE(std::string::npos, actual.find("framesPerSecond\n\t\t\t29.75\n"));
    EXPECT_EQ(std::string::npos, actual.find("\nTimeSeries\n"));
    auto reloaded = ASMTAssembly::assemblyFromFile(path.string());
    EXPECT_DOUBLE_EQ(assembly->simulationParameters->hout, reloaded->simulationParameters->hout);
    EXPECT_DOUBLE_EQ(1.0e-100, reloaded->simulationParameters->hmin);
    EXPECT_DOUBLE_EQ(1.0e100, reloaded->simulationParameters->hmax);
    EXPECT_DOUBLE_EQ(29.75, reloaded->animationParameters->framesPerSecond);
    EXPECT_TRUE(assembly->animationParameters->reportComparisonWith(reloaded->animationParameters).empty());
    reloaded->animationParameters->framesPerSecond = 29.5;
    EXPECT_NE(std::string::npos, assembly->animationParameters->reportComparisonWith(reloaded->animationParameters).find("framesPerSecond"));
    output.close();
    std::filesystem::remove(path);
}

TEST(FreeCADMbD, asmtSectionsOrderedByName)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    // Marker owners are observing pointers; retain the original parts while testing copies.
    auto originalParts = *assembly->parts;
    for (const auto& motion : *assembly->motions)
        motion->initMarkers();
    auto force = ASMTForceTorqueInLine::With();
    force->markerI = assembly->joints->front()->markerI;
    force->markerJ = assembly->joints->front()->markerJ;
    assembly->addForceTorque(force);

    const std::vector<std::string> inputNames{"Zulu", "Alpha2", "Alpha10", "alpha", "Alpha2"};
    const std::vector<std::string> expectedNames{"Alpha10", "Alpha2", "Alpha2", "Zulu", "alpha"};
    const auto path = std::filesystem::current_path() / "asmt-name-order-test.asmt";
    auto checkSection = [&](auto items, auto prototype, auto writeSection, size_t nameLevel = 2) {
        using ItemType = std::decay_t<decltype(*prototype)>;
        items->clear();
        for (const auto& name : inputNames) {
            auto item = std::make_shared<ItemType>(*prototype);
            item->setName(name);
            items->push_back(item);
        }
        auto original = *items;
        {
            std::ofstream os(path);
            writeSection(os);
        }
        std::ifstream is(path);
        std::vector<std::string> actualNames;
        std::string line;
        while (std::getline(is, line)) {
            if (line == std::string(nameLevel, '\t') + "Name" && std::getline(is, line)) {
                actualNames.push_back(line.substr(nameLevel + 1));
            }
        }
        EXPECT_EQ(expectedNames, actualNames);
        EXPECT_EQ(original, *items);
    };
    checkSection(assembly->parts, assembly->parts->front(), [&](auto& os) { assembly->storeOnLevelParts(os, 0); });
    auto joint = std::dynamic_pointer_cast<ASMTRevoluteJoint>(assembly->joints->front());
    auto motion = std::dynamic_pointer_cast<ASMTRotationalMotion>(assembly->motions->front());
    ASSERT_NE(nullptr, joint);
    ASSERT_NE(nullptr, motion);
    checkSection(assembly->joints, joint, [&](auto& os) { assembly->storeOnLevelJoints(os, 0); });
    checkSection(assembly->motions, motion, [&](auto& os) { assembly->storeOnLevelMotions(os, 0); });
    checkSection(assembly->forcesTorques, force, [&](auto& os) { assembly->storeOnLevelForceTorques(os, 0); });
    auto refPoint = assembly->refPoints->front();
    checkSection(refPoint->markers, refPoint->markers->front(), [&](auto& os) { refPoint->storeOnLevel(os, 0); }, 3);
    std::filesystem::remove(path);
}

TEST(FreeCADMbD, asmtCombinedOutputOrdersOriginalText)
{
    const std::string first = "\t\tPart\n\t\t\tName\n\t\t\t\tAlpha\n\t\t\tPosition3D\n\t\t\t\t1.234567890123456789e-10\n";
    const std::string last = "\t\tPart\n\t\t\tName\n\t\t\t\tZulu\n\t\t\tPosition3D\n\t\t\t\t9.876543210987654321e+10\n";
    const std::string header = "OndselSolver\nAssembly\n\tParts\n";
    const std::string results = "TimeSeries\ncalculated results\n";
    const auto inputPath = std::filesystem::current_path() / "asmt-name-order-input.asmt";
    {
        std::ofstream input(inputPath);
        input << header << last << first << "TimeSeries\nold results\n";
        std::ofstream calculated("tempAssembly.asmt");
        calculated << "unused initial conditions\n" << results;
    }
    auto assembly = ASMTAssembly::With();
    assembly->inFileName = inputPath.string();
    assembly->combineInputInitialConditionsWithCalculationResults();
    std::ifstream output("tempAssembly2.asmt");
    std::string actual((std::istreambuf_iterator<char>(output)), std::istreambuf_iterator<char>());
    EXPECT_EQ(header + first + last + results, actual);
    std::filesystem::remove(inputPath);
}

TEST(FreeCADMbD, piston)
{
    auto assembly = ASMTAssembly::readWriteDynFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, pistonDynRegression)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");

    assembly->runDYNAMIC();

    auto piston = assembly->partNamed("/Assembly1/Part3");
    ASSERT_EQ(27, assembly->times->size());
    ASSERT_EQ(27, piston->ys->size());

    const auto last = piston->ys->size() - 1;
    EXPECT_NEAR(1.0, assembly->times->at(last), 1.0e-12);
    EXPECT_NEAR(1.024695076596, piston->ys->at(last), 1.0e-7);
    EXPECT_NEAR(5.0265482457437, piston->vys->at(last), 1.0e-4);
    EXPECT_NEAR(24.65727399679, piston->ays->at(last), 2.0e-2);
    EXPECT_NEAR(-1.5707963267949, piston->bryxs->at(last), 1.0e-12);
}

TEST(FreeCADMbD, pistonKineRegression)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/piston.asmt");

    assembly->runKINEMATIC();

    auto piston = assembly->partNamed("/Assembly1/Part3");
    ASSERT_EQ(27, assembly->times->size());
    ASSERT_EQ(27, piston->ys->size());

    const auto last = piston->ys->size() - 1;
    EXPECT_NEAR(1.0, assembly->times->at(last), 1.0e-12);
    EXPECT_NEAR(1.024695076596, piston->ys->at(last), 1.0e-8);
    EXPECT_NEAR(5.0265482457437, piston->vys->at(last), 1.0e-5);
    EXPECT_NEAR(24.65727399679, piston->ays->at(last), 2.0e-3);
    EXPECT_NEAR(-1.5707963267949, piston->bryxs->at(last), 1.0e-12);
}

TEST(FreeCADMbD, SliderCrankCompressor)
{
    auto assembly = ASMTAssembly::readWriteDynFile(std::string(TEST_DATA_PATH) + "/ASMT/sliderCrankCompressor.asmt");
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_FALSE(assembly->times->empty());
    EXPECT_NEAR(1.0, assembly->times->back(), 1.0e-12);
}

TEST(FreeCADMbD, Springs)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/springs.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, SpringsQuasiStatic)
{
    auto assembly = ASMTAssembly::runQuasiStaticFile(std::string(TEST_DATA_PATH) + "/ASMT/springsStatic.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, Torsion)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/torsion.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, 00backhoeDyn)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/00backhoe.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, 00backhoeKine)
{
    auto assembly = ASMTAssembly::runKineFile(std::string(TEST_DATA_PATH) + "/ASMT/00backhoe.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, circular)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/circular.asmt"); // Needs checking
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, engine1)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/engine1.asmt"); // Needs checking
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, fourbar)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/fourbar.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}
TEST(FreeCADMbD, wobpump)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/wobpump.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, mcphersonX)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/mcphersonX.asmt");
    ASSERT_EQ(52u, assembly->times->size());
    EXPECT_NEAR(1.0, assembly->times->back(), 1.0e-12);
}

TEST(FreeCADMbD, mcphersonPrescribedMotions)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/mcpherson.asmt");
    ASSERT_EQ(52u, assembly->times->size()); // input state plus 51 output samples
    EXPECT_NEAR(1.0, assembly->times->back(), 1.0e-12);
    auto rack = assembly->partNamed("/mcpherson/rack");
    auto wheel = assembly->partNamed("/mcpherson/wheel");
    auto carrier = assembly->partNamed("/mcpherson/wheelasm");
    auto spin = std::find_if(assembly->joints->begin(), assembly->joints->end(), [](auto j) { return j->name == "Joint8"; });
    ASSERT_NE(assembly->joints->end(), spin);
    auto marker = (*spin)->markerI;
    auto ref = static_cast<ASMTRefItem*>(marker->owner);
    auto localAxis = ref->rotationMatrix->timesFullMatrix(marker->rotationMatrix)->timesFullColumn(std::make_shared<FullColumn<double>>(ListD{0.0, 0.0, 1.0}));
    for (size_t i = 1; i < assembly->times->size(); ++i) {
        const auto time = assembly->times->at(i);
        SCOPED_TRACE(::testing::Message() << "time=" << time);
        // Derivatives of the prescribed rack displacement, independently of stored results.
        EXPECT_NEAR(-0.05 + 0.1 * std::sin(2.0 * std::numbers::pi * time), rack->xs->at(i), 1.0e-5);
        EXPECT_NEAR(0.2 * std::numbers::pi * std::cos(2.0 * std::numbers::pi * time), rack->vxs->at(i), 1.0e-3);
        EXPECT_NEAR(-0.4 * std::numbers::pi * std::numbers::pi * std::sin(2.0 * std::numbers::pi * time), rack->axs->at(i), 2.0e-2);
        auto axis = carrier->getRotationMatrix(i)->timesFullColumn(localAxis);
        const auto relativeSpin = (wheel->omexs->at(i) - carrier->omexs->at(i)) * axis->at(0) +
            (wheel->omeys->at(i) - carrier->omeys->at(i)) * axis->at(1) +
            (wheel->omezs->at(i) - carrier->omezs->at(i)) * axis->at(2);
        EXPECT_NEAR(-12.0 * std::numbers::pi, relativeSpin, 1.0e-3);
    }
}

TEST(FreeCADMbD, mcphersonConstraintAndDamperJacobians)
{
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/mcpherson.asmt");
    assembly->simulationParameters->tend = 0.0; // initialize without integration
    assembly->runDYNAMIC();
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_FALSE(assembly->times->empty());
    auto system = assembly->mbdSystem->systemSolver;
    auto dynamics = DynIntegrator::With();
    dynamics->setSystem(system.get());
    dynamics->assignEquationNumbers();
    system->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->useEquationNumbers(); });
    dynamics->preRun();
    const auto n = dynamics->neqn;
    auto state = FullColumn<double>::With(n, 0.0);
    auto rate = FullColumn<double>::With(n, 0.0);
    dynamics->fillY(state);
    dynamics->fillYdot(rate);
    auto update = [&](auto q, auto v) {
        dynamics->y(q);
        dynamics->ydot(v);
        dynamics->updateForDAECorrector();
    };
    update(state, rate);
    std::vector<std::shared_ptr<Item>> targets;
    for (auto joint : *assembly->mbdSystem->joints) if (joint->name == "/mcpherson/Joint7") targets.push_back(joint);
    for (auto force : *assembly->mbdSystem->forcesTorques) if (force->name == "/mcpherson/Force1") targets.push_back(force);
    ASSERT_EQ(2u, targets.size());
    // Independently differentiate F(q, qdot), with dqdot/dq = alpha as in a BDF corrector.
    // These checks exercise every matrix entry for the affected joint and spring/damper.
    constexpr auto alpha = 10.0;
    // Balance central-difference truncation and roundoff at unit scale for small
    // nondimensional coordinates. Tiny absolute steps lose the residual difference.
    const double relativeStep = std::cbrt(std::numeric_limits<double>::epsilon());
    for (auto item : targets) {
        SCOPED_TRACE(item->name);
        auto jacobian = std::make_shared<SparseMatrix<double>>(n, n);
        auto rateJacobian = std::make_shared<SparseMatrix<double>>(n, n);
        item->fillpFpy(jacobian);
        item->fillpFpydot(rateJacobian);
        rateJacobian->magnifySelf(alpha);
        jacobian = jacobian->plusSparseMatrix(rateJacobian);
        double maxScaledError = 0.0;
        for (size_t j = 0; j < n; ++j) {
            ASSERT_TRUE(std::isfinite(state->at(j)) && std::isfinite(rate->at(j))) << "column=" << j;
            const auto step = relativeStep * std::max(std::abs(state->at(j)), 1.0);
            auto plusState = state->copy(), minusState = state->copy();
            auto plusRate = rate->copy(), minusRate = rate->copy();
            plusState->at(j) += step; minusState->at(j) -= step;
            plusRate->at(j) += alpha * step; minusRate->at(j) -= alpha * step;
            auto plus = FullColumn<double>::With(n, 0.0), minus = FullColumn<double>::With(n, 0.0);
            update(plusState, plusRate); item->fillDynError(plus);
            update(minusState, minusRate); item->fillDynError(minus);
            update(state, rate);
            for (size_t i = 0; i < n; ++i) {
                const auto row = jacobian->at(i);
                const auto found = row->find(j);
                const auto analytic = found == row->end() ? 0.0 : found->second;
                const auto numeric = (plus->at(i) - minus->at(i)) / (2.0 * step);
                const auto error = std::abs(analytic - numeric) / std::max({1.0, std::abs(analytic), std::abs(numeric)});
                ASSERT_TRUE(std::isfinite(error));
                regression::recordMaximum(maxScaledError, error);
            }
        }
        EXPECT_LT(maxScaledError, 1.0e-4);
    }
}

TEST(FreeCADMbD, torsionSprDmpTol8)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/torsionSprDmpTol8.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, springdamper2)
{
    auto assembly = ASMTAssembly::runDynFile(std::string(TEST_DATA_PATH) + "/ASMT/springdamper2.asmt");
    EXPECT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
}

TEST(FreeCADMbD, runOndselDoublePendulum)
{
    auto cadSystem = CADSystem::With();
    EXPECT_NO_THROW(cadSystem->runOndselDoublePendulum());
}

TEST(FreeCADMbD, runOndselPiston)
{
    auto cadSystem = CADSystem::With();
    cadSystem->runOndselPiston();
    auto crank = cadSystem->mbdSystem->parts->at(0);
    EXPECT_NEAR(2.0 * std::numbers::pi, crank->omeOpO()->at(2), 1.0e-10);
}

TEST(FreeCADMbD, runPiston)
{
    auto cadSystem = CADSystem::With();
    cadSystem->runPiston();
    auto crank = cadSystem->mbdSystem->parts->at(0);
    EXPECT_NEAR(2.0 * std::numbers::pi / 25.0, crank->omeOpO()->at(2), 1.0e-10);
}

TEST(FreeCADMbD, GESpMatParPvPrecise)
{
    auto matrix = std::make_shared<SparseMatrix<double>>(3, 3);
    matrix->atijput(0, 0, 1.0);
    matrix->atijput(0, 1, 1.0);
    matrix->atijput(1, 0, 1.0);
    matrix->atijput(1, 1, 1.0);
    matrix->atijput(1, 2, 1.0);
    matrix->atijput(2, 1, 1.0);
    matrix->atijput(2, 2, 1.0);
    auto rhs = std::make_shared<FullColumn<double>>(ListD{1, 2, 3});
    auto solution = GESpMatParPvPrecise::With()->solvewithsaveOriginal(matrix, rhs, true);
    ASSERT_NE(solution, nullptr);
    ASSERT_EQ(3u, solution->size());
    EXPECT_DOUBLE_EQ(-1.0, solution->at(0));
    EXPECT_DOUBLE_EQ(2.0, solution->at(1));
    EXPECT_DOUBLE_EQ(1.0, solution->at(2));
}

TEST(FreeCADMbD, MomentOfInertiaSolver)
{
    auto solver = MomentOfInertiaSolver::With();
    solver->setm(4.0);
    solver->setJPP(FullMatrix<double>::With(ListListD{{1, 0, 0}, {0, 2, 0}, {0, 0, 3}}));
    solver->setrPcmP(std::make_shared<FullColumn<double>>(ListD{0, 0, 0}));
    solver->setrPoP(std::make_shared<FullColumn<double>>(ListD{0, 0, 1}));
    solver->setAPo(FullMatrix<double>::With(ListListD{{0, -1, 0}, {1, 0, 0}, {0, 0, 1}}));
    solver->calc();

    // A 1 m offset along Z adds 4 kg m^2 to X and Y, then a quarter turn swaps them.
    const std::array moments{6.0, 5.0, 3.0};
    auto inertia = solver->getJoo();
    ASSERT_NE(inertia, nullptr);
    for (size_t i = 0; i < 3; ++i)
        for (size_t j = 0; j < 3; ++j)
            EXPECT_DOUBLE_EQ(i == j ? moments[i] : 0.0, inertia->at(i)->at(j));
}

TEST(FreeCADMbD, SymbolicParserTest)
{
    auto assm = ASMTAssembly::With();
    auto parser = SymbolicParser::With();
    parser->owner = assm.get();
    auto geoTime = assm->geoTime();
    parser->variables->insert(std::make_pair("time", geoTime));
    auto userFunc = std::make_shared<BasicUserFunction>("				-3500.0d + 1000.0d*sin(6.0d*pi*time) ", 1.0);
    parser->parseUserFunction(userFunc);
    ASSERT_EQ(1u, parser->stack->size());
    auto sym = parser->stack->top();
    geoTime->setValue(0.0);
    EXPECT_DOUBLE_EQ(-3500.0, sym->getValue());
    geoTime->setValue(1.0 / 12.0);
    EXPECT_NEAR(-2500.0, sym->getValue(), 1.0e-10);
}
