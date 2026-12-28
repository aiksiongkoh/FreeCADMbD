#include "pch.h"
#include "SparseMatrix.h"
#include "GESpMatParPvMarko.h"
#include "GESpMatParPvMarkoFast.h"
#include "GESpMatParPvPrecise.h"

#include <array>
#include <limits>
#include <map>
#include <string>

using namespace MbD;

namespace {
    const double nanValue = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();

    template<typename Operation>
    void expectNaNError(Operation operation) {
        try {
            operation();
            FAIL() << "Expected a simulation error for NaN.";
        } catch (const SimulationStoppingError& error) {
            EXPECT_NE(std::string(error.what()).find("NaN"), std::string::npos)
                << error.what();
        }
    }
}

TEST(ArrayNaNContract, ConditioningRejectsInvalidThresholdsBeforeMutation)
{
    FullColumn<double> values{1, -2};
    auto matrix = FullMatrix<double>::With({{1, 2}, {3, -4}});
    SparseRow<double> sparse(2);
    sparse.atiput(1, -2);
    for (double invalid : {-1.0, -infinity, infinity, nanValue}) {
        EXPECT_THROW(values.conditionSelfWithTol(invalid), SimulationStoppingError);
        EXPECT_THROW(matrix->conditionSelfWithTol(invalid), SimulationStoppingError);
        EXPECT_THROW(sparse.conditionedWithTol(invalid), SimulationStoppingError);
        EXPECT_THROW(sparse.timesconditionedWithTol(2, invalid), SimulationStoppingError);
        EXPECT_THROW(FullVector<double>().conditionSelfWithTol(invalid), SimulationStoppingError);
        EXPECT_THROW(FullMatrix<double>(0, 2).conditionSelfWithTol(invalid), SimulationStoppingError);
        EXPECT_THROW(SparseRow<double>().conditionedWithTol(invalid), SimulationStoppingError);
        EXPECT_EQ(values.to_CSV(), "1, -2\n");
        EXPECT_EQ(matrix->to_CSV(), "1, 2\n3, -4\n");
        EXPECT_DOUBLE_EQ(sparse.at(1), -2);
    }
    FullVector<double> unbounded{1, infinity};
    EXPECT_THROW(unbounded.conditionSelf(), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(unbounded.at(0), 1);
    unbounded.conditionSelfWithTol(2);
    EXPECT_DOUBLE_EQ(unbounded.at(0), 0);
    EXPECT_EQ(unbounded.at(1), infinity);
}

TEST(ArrayNaNContract, ConditioningKeepsEntriesAtTheThreshold)
{
    FullRow<double> dense{1, -2, 3};
    SparseRow<double> sparse(3);
    for (size_t i = 0; i < dense.size(); ++i) sparse.atiput(i, dense.at(i));
    dense.conditionSelfWithTol(2);
    EXPECT_EQ(dense.to_CSV(), "0, -2, 3\n");
    EXPECT_EQ(sparse.conditionedWithTol(2)->to_CSV(), "0, -2, 3\n");
    EXPECT_EQ(sparse.timesconditionedWithTol(-2, 4)->to_CSV(), "0, 4, -6\n");
    EXPECT_EQ(sparse.to_CSV(), "1, -2, 3\n");
}

TEST(ArrayNaNContract, MagnitudeQueriesRejectNaNThroughConcreteAndBaseViews)
{
    for (size_t index = 0; index < 3; ++index) {
        SCOPED_TRACE(index);
        FullVector<double> vector{-4, 0, 2};
        FullRow<double> row{-4, 0, 2};
        FullColumn<double> column{-4, 0, 2};
        DiagonalMatrix<double> diagonal{-4, 0, 2};
        SparseVector<double> sparseVector(3);
        auto dense = FullMatrix<double>::With({{-4, 0, 2}, {0, 0, 0}});
        SparseMatrix<double> sparse(2, 3);
        vector.at(index) = row.at(index) = column.at(index) = diagonal.at(index) = nanValue;
        sparseVector.atiput(index, nanValue);
        dense->atijput(1, index, nanValue);
        sparse.atijput(1, index, nanValue);
        FullVector<double>& columnBase = column;
        RowTypeMatrix<FRowDsptr>& denseBase = *dense;
        RowTypeMatrix<SpRowDsptr>& sparseBase = sparse;
        expectNaNError([&] { vector.maxMagnitude(); });
        expectNaNError([&] { row.maxMagnitude(); });
        expectNaNError([&] { columnBase.maxMagnitude(); });
        expectNaNError([&] { diagonal.maxMagnitude(); });
        expectNaNError([&] { sparseVector.maxMagnitude(); });
        expectNaNError([&] { denseBase.maxMagnitude(); });
        expectNaNError([&] { sparseBase.maxMagnitude(); });
        EXPECT_TRUE(std::isnan(vector.at(index)));
    }
    // An earlier infinite maximum must not hide a later NaN.
    FullVector<double> mixed{infinity, nanValue};
    expectNaNError([&] { mixed.maxMagnitude(); });
}

TEST(ArrayNaNContract, NormAndSquareQueriesRejectNaNWithoutChangingInput)
{
    FullVector<double> vector{3, nanValue};
    DiagonalMatrix<double> diagonal{3, nanValue};
    auto dense = FullMatrix<double>::With({{3, 0}, {0, nanValue}});
    SparseMatrix<double> sparse(2, 2);
    sparse.atijput(0, 0, 3); sparse.atijput(1, 1, nanValue);
    SparseVector<double> sparseVector(2);
    sparseVector.atiput(0, 3); sparseVector.atiput(1, nanValue);
    expectNaNError([&] { vector.length(); });
    expectNaNError([&] { vector.rootMeanSquare(); });
    expectNaNError([&] { vector.sumOfSquares(); });
    expectNaNError([&] { vector.normalizeSelf(); });
    expectNaNError([&] { diagonal.rootMeanSquare(); });
    expectNaNError([&] { diagonal.sumOfSquares(); });
    expectNaNError([&] { dense->rootMeanSquare(); });
    expectNaNError([&] { dense->sumOfSquares(); });
    expectNaNError([&] { sparse.rootMeanSquare(); });
    expectNaNError([&] { sparse.sumOfSquares(); });
    expectNaNError([&] { sparseVector.rootMeanSquare(); });
    expectNaNError([&] { sparseVector.sumOfSquares(); });
    EXPECT_DOUBLE_EQ(vector.at(0), 3);
    EXPECT_TRUE(std::isnan(vector.at(1)));
    EXPECT_EQ(sparseVector.size(), 2u);
    EXPECT_TRUE(std::isnan(sparseVector.at(1)));
}

TEST(ArrayNaNContract, SparseConditioningRejectsNaNAndPreservesSource)
{
    SparseRow<double> row(3);
    row.atiput(0, -4); row.atiput(2, nanValue);
    expectNaNError([&] { row.conditionedWithTol(1e-12); });
    expectNaNError([&] { row.timesconditionedWithTol(2, 1e-12); });
    expectNaNError([&] { row.timesconditionedWithTol(0, 1e-12); });
    EXPECT_EQ(row.n, 3u);
    EXPECT_EQ(row.size(), 2u);
    EXPECT_DOUBLE_EQ(row.at(0), -4);
    EXPECT_TRUE(std::isnan(row.at(2)));

    SparseRow<double> empty(3);
    expectNaNError([&] { empty.conditionedWithTol(nanValue); });
    expectNaNError([&] { empty.timesconditionedWithTol(nanValue, 0); });
    expectNaNError([&] { empty.timesconditionedWithTol(1, nanValue); });
    EXPECT_TRUE(empty.empty());

    row.atiput(2, 1e-15);
    auto conditioned = row.conditionedWithTol(1e-12);
    auto scaled = row.timesconditionedWithTol(-2, 1e-12);
    EXPECT_EQ(conditioned->n, 3u);
    EXPECT_EQ(conditioned->size(), 1u);
    EXPECT_DOUBLE_EQ(conditioned->at(0), -4);
    EXPECT_DOUBLE_EQ(scaled->at(0), 8);
    EXPECT_EQ(row.size(), 2u);
}

TEST(ArrayNaNContract, ScaledConditioningRejectsGeneratedNaN)
{
    SparseRow<double> infinite(1); infinite.atiput(0, infinity);
    SparseRow<double> zero(1); zero.atiput(0, 0);
    expectNaNError([&] { infinite.timesconditionedWithTol(0, 0); });
    expectNaNError([&] { zero.timesconditionedWithTol(infinity, 0); });
    EXPECT_EQ(infinite.at(0), infinity);
    EXPECT_DOUBLE_EQ(zero.at(0), 0);
}

TEST(ArrayNaNContract, ValidMagnitudesAndInfinityBehaviorArePreserved)
{
    FullVector<double> vector{-3, 0, 4};
    DiagonalMatrix<double> diagonal{-3, 4};
    auto dense = FullMatrix<double>::With({{-3, 0}, {0, 4}});
    SparseRow<double> row(2); row.atiput(0, -3); row.atiput(1, 4);
    SparseMatrix<double> sparse(2, 2); sparse.atijput(0, 0, -3); sparse.atijput(1, 1, 4);
    EXPECT_DOUBLE_EQ(vector.maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(diagonal.maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(dense->maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(row.maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(sparse.maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(vector.sumOfSquares(), 25);
    EXPECT_DOUBLE_EQ(vector.length(), 5);
    EXPECT_DOUBLE_EQ(FullVector<double>{}.maxMagnitude(), 0);
    vector.at(2) = infinity; diagonal.at(1) = infinity;
    row.atiput(1, infinity); dense->atijput(1, 1, infinity); sparse.atijput(1, 1, infinity);
    EXPECT_EQ(vector.maxMagnitude(), infinity);
    EXPECT_EQ(diagonal.maxMagnitude(), infinity);
    EXPECT_EQ(dense->maxMagnitude(), infinity);
    EXPECT_EQ(row.maxMagnitude(), infinity);
    EXPECT_EQ(sparse.maxMagnitude(), infinity);
    EXPECT_EQ(vector.length(), infinity);
    EXPECT_EQ(row.conditionedWithTol(1e-12)->at(1), infinity);
}

TEST(SparseElimination, RejectsEmptyDimensionsBeforeAndAfterValidSolves)
{
    const std::shared_ptr<MatrixSolver> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        for (bool save : {false, true}) {
            for (auto shape : {std::pair{0u, 0u}, std::pair{0u, 1u}, std::pair{1u, 0u}}) {
                auto empty = std::make_shared<SparseMatrix<double>>(shape.first, shape.second);
                auto rhs = std::make_shared<FullColumn<double>>(shape.first);
                EXPECT_THROW(solver->solvewithsaveOriginal(empty, rhs, save), SimulationStoppingError);
            }
            auto matrix = std::make_shared<SparseMatrix<double>>(1, 1);
            matrix->atijput(0, 0, 2.0);
            auto rhs = std::make_shared<FullColumn<double>>(ListD{6.0});
            auto solution = solver->solvewithsaveOriginal(matrix, rhs, save);
            ASSERT_NE(solution, nullptr);
            ASSERT_EQ(solution->size(), 1u);
            EXPECT_DOUBLE_EQ(solution->at(0), 3.0);
        }
    }
}

namespace {
    void checkPivotOrder(const std::shared_ptr<GESpMatParPv>& solver,
                         const SpMatDsptr& matrix, ListD rhs,
                         const std::array<size_t, 4>& order)
    {
        SCOPED_TRACE(typeid(*solver).name());
        for (bool save : {false, true}) {
            SCOPED_TRACE(save);
            auto b = std::make_shared<FullColumn<double>>(rhs);
            solver->preSolvewithsaveOriginal(matrix, b, save);
            // Track the conditioned rows, since only the precise solver records rowOrder.
            const auto& rows = *solver->matrixA;
            const std::array<SpRowDsptr, 4> original{rows.at(0), rows.at(1), rows.at(2), rows.at(3)};
            for (size_t p = 0; p < order.size(); ++p) {
                solver->doPivoting(p);
                ASSERT_EQ(rows.at(p), original.at(order[p])) << "pivot " << p;
                solver->forwardEliminateWithPivot(p);
            }
            solver->backSubstituteIntoDU();
            const std::array<double, 4> expected{2, 3, 5, 7};
            for (size_t i = 0; i < expected.size(); ++i) {
                EXPECT_EQ(solver->answerX->at(i), expected.at(i));
                if (save) EXPECT_EQ(b->at(i), rhs.begin()[i]);
            }
        }
    }
}

TEST(SparseElimination, EqualScaledScoresKeepFirstRowFoundFromBottom)
{
    auto matrix = std::make_shared<SparseMatrix<double>>(4, 4);
    matrix->atijput(0, 0, 1);  matrix->atijput(0, 3, 1);
    matrix->atijput(1, 1, 1);
    matrix->atijput(2, 0, -2); matrix->atijput(2, 2, 2);
    matrix->atijput(3, 3, 1);
    // Rows 3 and 1 lack column 0. Rows 2 and 0 tie after scaling.
    const ListD rhs{9, 3, 6, 7};
    const std::array<size_t, 4> order{2, 1, 0, 3};
    checkPivotOrder(GESpMatParPvMarko::With(), matrix, rhs, order);
    checkPivotOrder(GESpMatParPvMarkoFast::With(), matrix, rhs, order);
    checkPivotOrder(GESpMatParPvPrecise::With(), matrix, rhs, order);
}

TEST(SparseElimination, MarkowitzAndPreciseRetainDistinctPivotOrders)
{
    auto matrix = std::make_shared<SparseMatrix<double>>(4, 4);
    matrix->atijput(0, 1, 1);
    for (size_t j = 0; j < 4; ++j) matrix->atijput(1, j, 1);
    matrix->atijput(2, 2, 1);
    matrix->atijput(3, 0, 1); matrix->atijput(3, 3, 2);
    // Row 1 has the larger scaled magnitude (1 vs 1/2), but its four entries
    // give it a lower Markowitz score than row 3 (1/16 vs 1/8).
    const ListD rhs{3, 17, 5, 16};
    checkPivotOrder(GESpMatParPvMarko::With(), matrix, rhs, {3, 0, 2, 1});
    checkPivotOrder(GESpMatParPvMarkoFast::With(), matrix, rhs, {3, 0, 2, 1});
    checkPivotOrder(GESpMatParPvPrecise::With(), matrix, rhs, {1, 0, 2, 3});
}

TEST(SparseElimination, OrderedUpdatesPreserveGapsAndExplicitZeros)
{
    using Entries = std::map<size_t, double>;
    const std::shared_ptr<GESpMatParPv> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        // Start after pivot selection so conditioning cannot remove the stored zero.
        auto matrix = std::make_shared<SparseMatrix<double>>(8, 8);
        const auto entries = [&](size_t i) -> Entries& { return *matrix->at(i); };
        const Entries pivot{{1, 2}, {2, 3}, {4, 0}, {6, 5}};
        entries(1) = pivot;
        entries(2) = {{1, -2}, {4, 2}, {6, 1}, {7, -2}};
        entries(3) = {{1, 4}, {2, 6}, {3, -1}, {5, 7}};
        entries(4) = {{1, 1}};
        auto rhs = std::make_shared<FullColumn<double>>(ListD{0, 4, 1, 10, 3, 0, 0, 0});
        solver->matrixA = matrix;
        solver->rightHandSideB = rhs;
        solver->rowPositionsOfNonZerosInPivotColumn =
            std::make_shared<std::vector<size_t>>(std::initializer_list<size_t>{4, 3, 2});
        solver->markowitzPivotColCount = 3;

        solver->forwardEliminateWithPivot(1);

        // Factors -1, 2 and 1/2 exercise insertion before, between and after existing columns.
        EXPECT_EQ(entries(1), pivot);
        EXPECT_EQ(entries(2), (Entries{{2, 3}, {4, 2}, {6, 6}, {7, -2}}));
        EXPECT_EQ(entries(3), (Entries{{2, 0}, {3, -1}, {4, 0}, {5, 7}, {6, -10}}));
        EXPECT_EQ(entries(4), (Entries{{2, -1.5}, {4, 0}, {6, -2.5}}));
        EXPECT_EQ(rhs->at(1), 4);
        EXPECT_EQ(rhs->at(2), 5);
        EXPECT_EQ(rhs->at(3), 2);
        EXPECT_EQ(rhs->at(4), 1);
    }
}

TEST(SparseElimination, DiagonalPivotOnlyRemovesPivotColumnAndUpdatesRightHandSide)
{
    auto solver = GESpMatParPvMarkoFast::With();
    auto matrix = std::make_shared<SparseMatrix<double>>(2, 2);
    matrix->atijput(0, 0, 2);
    matrix->atijput(1, 0, 4);
    matrix->atijput(1, 1, 3);
    solver->matrixA = matrix;
    solver->rightHandSideB = std::make_shared<FullColumn<double>>(ListD{4, 2});
    solver->rowPositionsOfNonZerosInPivotColumn = std::make_shared<std::vector<size_t>>(1, 1);
    solver->markowitzPivotColCount = 1;

    solver->forwardEliminateWithPivot(0);

    ASSERT_EQ(matrix->at(1)->size(), 1u);
    EXPECT_EQ(matrix->at(1)->at(1), 3);
    EXPECT_EQ(solver->rightHandSideB->at(1), -6);
}

TEST(ArrayNaNContract, MarkowitzSolversReportNaNAndRecoverWithValidInput)
{
    const std::shared_ptr<MatrixSolver> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        auto matrix = std::make_shared<SparseMatrix<double>>(2, 2);
        matrix->atijput(0, 0, 1); matrix->atijput(1, 0, nanValue); matrix->atijput(1, 1, 2);
        auto rhs = std::make_shared<FullColumn<double>>(ListD{2, 6});
        expectNaNError([&] { solver->solvewithsaveOriginal(matrix, rhs, true); });
        EXPECT_TRUE(std::isnan(matrix->at(1)->at(0)));
        EXPECT_DOUBLE_EQ(rhs->at(0), 2);
        matrix->at(1)->erase(0);
        auto solution = solver->solvewithsaveOriginal(matrix, rhs, true);
        ASSERT_NE(solution, nullptr);
        EXPECT_DOUBLE_EQ(solution->at(0), 2);
        EXPECT_DOUBLE_EQ(solution->at(1), 3);
    }
}
