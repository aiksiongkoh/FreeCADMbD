#include "ASMTAssembly.h"
#include "ExternalSystem.h"
#include "Part.h"
#include "PartFrame.h"
#include "PosICNewtonRaphson.h"
#include "PositionAssemblyObservation.h"
#include "SimulationStoppingError.h"
#include "SystemSolver.h"
#include "Units.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace {
using namespace MbD;

// Exercise the actual root update with controlled, independently chosen increments.
struct PositionCorrection : testing::Test {
    std::shared_ptr<System> model = System::With();
    std::shared_ptr<PosICNewtonRaphson> solver = PosICNewtonRaphson::WithSafeguard();

    void SetUp() override
    {
        // Deliberately reverse the body order. Two parameter slots follow the bodies.
        for (size_t first : {10u, 3u}) {
            auto part = Part::With();
            model->addPart(part);
            part->iqE(first);
        }
        solver->setSystem(model->systemSolver.get());
        solver->nqsu = 16;
        solver->x = FullColumn<double>::With(18, 0.0);
        solver->dx = FullColumn<double>::With(18, 0.0);
    }

    void apply()
    {
        solver->VectorNewtonRaphson::calcdxNorm();
        solver->updatexold();
        solver->xEqualxoldPlusdx();
    }
};

TEST_F(PositionCorrection, PreservesZeroThresholdAndFullSteps)
{
    auto& d = *solver->dx;
    apply();
    EXPECT_EQ(solver->corrections().back().scale, 1.0);
    EXPECT_EQ(solver->corrections().back().appliedRms, 0.0);
    d[0] = 1024.0;
    d[17] = -4096.0;
    for (size_t i = 3; i < 7; ++i) d[i] = 0.125;
    d[13] = 0.25;
    apply();
    EXPECT_EQ(solver->corrections().back().scale, 1.0);
    for (size_t i = 0; i < d.size(); ++i) EXPECT_EQ(solver->x->at(i), d[i]);
    d[13] = std::nextafter(0.25, 1.0);
    apply();
    EXPECT_LT(solver->corrections().back().scale, 1.0);
}

TEST_F(PositionCorrection, OneFractionForAllBodiesParametersAndMultipliers)
{
    auto& d = *solver->dx;
    d[0] = 16.0;
    d[3] = 0.5;
    d[7] = -8.0;
    // Four components of magnitude 0.5 have Euclidean norm 1.0.
    for (size_t i = 10; i < 14; ++i) d[i] = i % 2 ? -0.5 : 0.5;
    d[14] = 4.0;
    d[15] = -2.0;
    d[16] = 32.0;
    d[17] = -64.0;
    solver->x->at(6) = 1.0;
    const auto original = d;
    apply();
    const auto step = solver->corrections().back();
    EXPECT_EQ(step.scale, 0.25);
    const double rms = std::sqrt((256.0 + 0.25 + 64.0 + 1.0 + 16.0 + 4.0 + 1024.0 + 4096.0) / 18.0);
    EXPECT_DOUBLE_EQ(step.fullRms, rms);
    EXPECT_DOUBLE_EQ(step.appliedRms, rms / 4.0);
    for (size_t i = 0; i < d.size(); ++i) {
        EXPECT_EQ(d[i], original.at(i));
        EXPECT_EQ(solver->x->at(i), (i == 6 ? 1.0 : 0.0) + original.at(i) / 4.0);
    }
    auto ordinary = PosICNewtonRaphson::With();
    ordinary->dx = solver->dx;
    ordinary->xold = solver->xold;
    ordinary->dxNorm = solver->dxNorm;
    EXPECT_THROW(ordinary->xEqualxoldPlusdx(), SimulationStoppingError);
    EXPECT_TRUE(ordinary->corrections().empty());
    ordinary->setSystem(model->systemSolver.get());
    ordinary->nqsu = solver->nqsu;
    ordinary->xEqualxoldPlusdx();
    ASSERT_EQ(ordinary->corrections().size(), 1u);
    EXPECT_EQ(ordinary->corrections().back().scale, 0.25);
    EXPECT_EQ(*ordinary->x, *solver->x);
}

TEST_F(PositionCorrection, HandlesQuaternionNormBeyondDoubleRange)
{
    const double largest = std::numeric_limits<double>::max();
    for (size_t i = 3; i < 7; ++i) solver->dx->at(i) = largest;
    solver->dx->at(17) = -largest;
    apply();
    const auto step = solver->corrections().back();
    EXPECT_GT(step.scale, 0.0);
    EXPECT_TRUE(std::isfinite(step.fullRms));
    for (size_t i = 3; i < 7; ++i) EXPECT_DOUBLE_EQ(solver->x->at(i), 0.125);
    EXPECT_DOUBLE_EQ(solver->x->at(17), -0.125);
}

TEST_F(PositionCorrection, RejectsInvalidStepsBeforeChangingRoot)
{
    const auto root = solver->x;
    auto& d = *solver->dx;
    for (size_t index : {0u, 5u, 15u, 17u}) {
        for (double invalid : {std::numeric_limits<double>::infinity(),
                               std::numeric_limits<double>::quiet_NaN()}) {
            d[index] = invalid;
            EXPECT_THROW(apply(), SimulationStoppingError);
        }
        d[index] = 0.0;
    }
    d[3] = 1.0;
    d[17] = std::numeric_limits<double>::denorm_min();
    EXPECT_THROW(apply(), SimulationStoppingError);
    d[3] = 0.0;
    root->at(17) = d[17] = std::numeric_limits<double>::max();
    EXPECT_THROW(apply(), SimulationStoppingError);
    d[17] = 0.0;
    model->parts->front()->iqE(SIZE_MAX);
    EXPECT_THROW(apply(), SimulationStoppingError);
    EXPECT_EQ(solver->x, root);
    EXPECT_TRUE(solver->corrections().empty());
}

TEST_F(PositionCorrection, ShortenedStepUpdatesDivergenceButCannotTerminate)
{
    // A single 0.5 increment diluted across 4096 entries has RMS 0.0078125.
    // At the third divergence the norm test alone would accept the numerical limit.
    solver->dx = FullColumn<double>::With(4096, 0.0);
    solver->x = FullColumn<double>::With(4096, 0.0);
    solver->dx->at(3) = 0.5;
    apply();
    solver->iterNo = 1;
    solver->nDivergence = 2;
    *solver->dxNorms = {0.0078125, solver->dxNorm};
    EXPECT_EQ(solver->dxNorm, 0.0078125);
    EXPECT_FALSE(solver->isConverged());
    EXPECT_EQ(solver->nDivergence, 3u);
    solver->dx->at(3) = 0.0;
    apply();
    ++solver->iterNo;
    solver->dxNorms->push_back(solver->dxNorm);
    EXPECT_TRUE(solver->isConverged());
}

TEST(SafeguardedPositionAssembly, OriginalCylSphClosesInBothModesWithoutRemovingEquations)
{
    for (auto mode : {ScalingMode::Identity, ScalingMode::Automatic}) {
        SCOPED_TRACE(static_cast<int>(mode));
        auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH) + "/ASMT/CylSphJt.asmt");
        assembly->storeInputState();
        assembly->clearSimulationResults();
        auto model = System::With();
        assembly->mbdSystem = model;
        model->externalSystem->asmtAssembly = assembly.get();
        model->externalSystem->preMbDrun(model);
        if (mode == ScalingMode::Automatic) model->nondimensionalize();
        else model->calcCharacteristicDimensions();
        do {
            model->initializeLocally();
            model->initializeGlobally();
        } while (model->hasChanged);
        model->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
        auto systemSolver = model->systemSolver;
        systemSolver->initializeLocally();
        systemSolver->initializeGlobally();
        const PositionAssemblyObservation observation(*model);
        auto solver = PosICNewtonRaphson::With();
        solver->setSystem(systemSolver.get());
        solver->run();
        ASSERT_FALSE(systemSolver->needToRedoPosIC());
        const auto report = observation.measure();
        ASSERT_TRUE(report.withinTolerance());
        EXPECT_EQ(report.equations.size(), 9u);
        EXPECT_TRUE(systemSolver->allRedundantConstraints()->empty());
        const auto& steps = solver->corrections();
        ASSERT_FALSE(steps.empty());
        EXPECT_TRUE(std::ranges::any_of(steps, [](auto step) { return step.scale < 1.0; }));
        EXPECT_EQ(steps.back().scale, 1.0);
        ASSERT_EQ(steps.size(), solver->dxNorms->size());
        for (size_t i = 0; i < steps.size(); ++i)
            EXPECT_EQ(steps[i].fullRms, solver->dxNorms->at(i));

        // Independent SI geometry from the file. The fixed cylinder axis is world Z.
        const double length = model->mbdUnits->length;
        const auto body = model->parts->at(1);
        const auto rotation = body->aAOp();
        const std::array<double, 3> j = {-22.68139865429635, -16.64244751954205, 5.0};
        const std::array<double, 2> center = {-50.97707939147949 + 24.73092618997876,
                                             -6.651639938354492 + 13.40888489553289};
        std::array<double, 2> delta{};
        for (size_t k = 0; k < 2; ++k) {
            delta[k] = length * body->getqX()->at(k) - center[k];
            for (size_t h = 0; h < 3; ++h) delta[k] += rotation->atij(k, h) * j[h];
        }
        EXPECT_NEAR(std::hypot(delta[0], delta[1]), 2.0, 1.0e-11);
    }
}
}
