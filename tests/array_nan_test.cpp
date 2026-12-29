#include "pch.h"
#include "SparseMatrix.h"
#include "GESpMatParPvMarko.h"
#include "GESpMatParPvMarkoFast.h"
#include "GESpMatParPvPrecise.h"
#include "SingularMatrixError.h"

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

TEST(SparseElimination, SmallCoefficientsCanMakeUnitContributions)
{
    const std::shared_ptr<GESpMatParPv> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        for (double scale : {1.0, 0x1p-600, 0x1p600}) {
            SCOPED_TRACE(scale);
            for (double c : {0x1p-50, 0x1p-51, -0x1p-52}) {
                SCOPED_TRACE(c);
                for (bool lower : {false, true}) {
                    // x + c*y = 0 and y = 1/c. Reverse the variable and
                    // equation order to exercise elimination as well as substitution.
                    const size_t x = lower ? 1 : 0, y = 1 - x;
                    auto a = std::make_shared<SparseMatrix<double>>(2, 2);
                    a->atijput(x, x, scale); a->atijput(x, y, scale * c);
                    a->atijput(y, y, 1);
                    for (bool save : {false, true}) {
                        auto b = std::make_shared<FullColumn<double>>(2, 0.0);
                        b->at(y) = 1 / c;
                        auto answer = solver->solvewithsaveOriginal(a, b, save);
                        EXPECT_EQ(answer->at(x), -1);
                        EXPECT_EQ(answer->at(y), 1 / c);
                        EXPECT_EQ(answer->at(x) + c * answer->at(y), 0);
                        EXPECT_EQ(a->at(x)->at(y), scale * c);
                        if (save) {
                            EXPECT_EQ(b->at(x), 0);
                            EXPECT_EQ(b->at(y), 1 / c);
                        }
                    }
                }
            }
        }
    }
}

TEST(SparseElimination, RetainingSmallEntriesDoesNotRelaxPivotAcceptance)
{
    const std::shared_ptr<GESpMatParPv> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        auto a = std::make_shared<SparseMatrix<double>>(2, 2);
        a->atijput(0, 0, std::numeric_limits<double>::denorm_min());
        a->atijput(0, 1, 1);
        a->atijput(1, 0, -0.0); a->atijput(1, 1, 1);
        auto b = std::make_shared<FullColumn<double>>(2, 1.0);
        solver->preSolvewithsaveOriginal(a, b, true);
        EXPECT_EQ(solver->matrixA->at(0)->at(0), std::numeric_limits<double>::denorm_min());
        EXPECT_EQ(solver->matrixA->at(1)->count(0), 0u);
        EXPECT_THROW(solver->doPivoting(0), SingularMatrixError);
    }
}

TEST(SparseElimination, PartialPivotSolversScaleExtremeFiniteRowsWithoutOverflow)
{
    const std::shared_ptr<GESpMatParPv> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        constexpr double smallestNormal = std::numeric_limits<double>::min();
        for (double scale : {1e-310, smallestNormal, 1.0 / smallestNormal, 1e308,
                             std::numeric_limits<double>::max()}) {
            SCOPED_TRACE(scale);
            auto a = std::make_shared<SparseMatrix<double>>(2, 2);
            a->atijput(0, 0, scale); a->atijput(0, 1, scale);
            a->atijput(1, 0, scale); a->atijput(1, 1, -scale);
            for (bool save : {true, false}) {
                auto b = std::make_shared<FullColumn<double>>(ListD{scale, 0.0});
                auto x = solver->solvewithsaveOriginal(a, b, save);
                EXPECT_EQ(x->at(0), 0.5);
                EXPECT_EQ(x->at(1), 0.5);
                EXPECT_EQ(a->at(1)->at(1), -scale);
                if (save) EXPECT_EQ(b->at(0), scale);
            }
        }
    }
}

TEST(SparseElimination, MixedRowScalesPreserveBothEquations)
{
    const std::shared_ptr<GESpMatParPv> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        for (bool save : {true, false}) {
            for (double first : {1e-200, 1e200}) {
                SCOPED_TRACE(first);
                const double second = first < 1 ? 1e200 : 1e-200;
                // x + y = 1, x - y = 0, with independently scaled equations.
                auto a = std::make_shared<SparseMatrix<double>>(2, 2);
                a->atijput(0, 0, first); a->atijput(0, 1, first);
                a->atijput(1, 0, second); a->atijput(1, 1, -second);
                auto b = std::make_shared<FullColumn<double>>(ListD{first, 0.0});
                auto x = solver->solvewithsaveOriginal(a, b, save);
                EXPECT_EQ(x->at(0), 0.5);
                EXPECT_EQ(x->at(1), 0.5);
                EXPECT_EQ(a->at(0)->at(0), first);
                EXPECT_EQ(a->at(1)->at(1), -second);
                if (save) EXPECT_EQ(b->at(0), first);
            }
        }
    }
}

TEST(SparseElimination, LargeRightHandSidesRetainIndependentTinySolutions)
{
    const std::shared_ptr<GESpMatParPv> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    const double tiny = std::numeric_limits<double>::denorm_min();
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        for (bool save : {true, false}) {
            // The second pivot requires an intermediate right-hand side of 2e308.
            auto a = std::make_shared<SparseMatrix<double>>(3, 3);
            a->atijput(0, 0, 1); a->atijput(0, 1, 1);
            a->atijput(1, 0, 1); a->atijput(1, 1, -1);
            a->atijput(2, 2, 1);
            auto b = std::make_shared<FullColumn<double>>(ListD{1e308, -1e308, tiny});
            auto x = solver->solvewithsaveOriginal(a, b, save);
            EXPECT_EQ(x->at(0), 0.0);
            EXPECT_EQ(x->at(1), 1e308);
            EXPECT_EQ(x->at(2), tiny);
            if (save) {
                EXPECT_EQ(b->at(0), 1e308);
                EXPECT_EQ(b->at(1), -1e308);
                EXPECT_EQ(b->at(2), tiny);
            }

            // A normalized first equation has RHS 2e308, with two finite unknowns.
            a->atijput(0, 0, 0.5); a->atijput(0, 1, 0.5);
            b = std::make_shared<FullColumn<double>>(ListD{1e308, 0.0, 1.0});
            x = solver->solvewithsaveOriginal(a, b, save);
            EXPECT_EQ(x->at(0), 1e308);
            EXPECT_EQ(x->at(1), 1e308);
            EXPECT_EQ(x->at(2), 1.0);

            // Back substitution computes 1e308 - 2 * 1e308.
            a->atijput(0, 0, 1); a->atijput(0, 1, 2);
            a->at(1)->erase(0); a->atijput(1, 1, 1);
            b = std::make_shared<FullColumn<double>>(ListD{1e308, 1e308, 1.0});
            x = solver->solvewithsaveOriginal(a, b, save);
            EXPECT_EQ(x->at(0), -1e308);
            EXPECT_EQ(x->at(1), 1e308);

            // Sum cancelling terms before subtracting so the unit RHS survives.
            a->atijput(0, 1, 1); a->atijput(0, 2, 1);
            b = std::make_shared<FullColumn<double>>(ListD{1.0, 1e308, -1e308});
            x = solver->solvewithsaveOriginal(a, b, save);
            EXPECT_EQ(x->at(0), 1.0);
            EXPECT_EQ(x->at(1), 1e308);
            EXPECT_EQ(x->at(2), -1e308);
        }
    }
}

TEST(SparseElimination, RejectsUnrepresentableSolutionsAndRecovers)
{
    const std::shared_ptr<GESpMatParPv> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With(), GESpMatParPvPrecise::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        auto a = std::make_shared<SparseMatrix<double>>(1, 1);
        a->atijput(0, 0, 0.5);
        auto b = std::make_shared<FullColumn<double>>(ListD{1e308});
        EXPECT_THROW(solver->solvewithsaveOriginal(a, b, true), SimulationStoppingError);
        EXPECT_EQ(b->at(0), 1e308);
        b->at(0) = infinity;
        EXPECT_THROW(solver->solvewithsaveOriginal(a, b, true), SimulationStoppingError);
        b->at(0) = 3;
        auto x = solver->solvewithsaveOriginal(a, b, true);
        EXPECT_EQ(x->at(0), 6);
    }
}

TEST(SparseElimination, PrecisePreservesOrdinaryScalingAcrossExtremeSolves)
{
    auto solver = GESpMatParPvPrecise::With();
    for (bool save : {true, false}) {
        for (double scale : {0x1p1023, 8.0, 0x1p-1030, 8.0}) {
            SCOPED_TRACE(scale);
            auto a = std::make_shared<SparseMatrix<double>>(2, 2);
            a->atijput(0, 0, scale / 2); a->atijput(0, 1, scale);
            a->atijput(1, 0, 4); a->atijput(1, 1, -2);
            auto b = std::make_shared<FullColumn<double>>(ListD{scale, 3.0});
            auto x = solver->solvewithsaveOriginal(a, b, save);
            EXPECT_EQ(x->at(0), 1.0);
            EXPECT_EQ(x->at(1), 0.5);
            EXPECT_EQ(solver->rowOrder->at(0), 1u);
            EXPECT_EQ(solver->rowOrder->at(1), 0u);
            EXPECT_EQ(solver->pivotValues->at(0), 1.0);
            EXPECT_EQ(solver->pivotValues->at(1), 1.25);
            EXPECT_EQ(solver->rowScalings->at(0), 0.25);
            EXPECT_EQ(solver->rowScalings->at(1), scale == 8.0 ? 0.125 : 1.0);
            EXPECT_EQ(solver->matrixA->at(1)->at(1), scale == 8.0 ? 10.0 : 1.25);
            if (save) EXPECT_EQ(b->at(0), scale);
        }
    }
}

TEST(SparseElimination, MarkowitzUsesInclusiveScaledThresholdAndKeepsRejectedRowsForElimination)
{
    const std::shared_ptr<GESpMatParPvMarko> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        for (double ratio : {0.099, 0.1}) {
            auto a = std::make_shared<SparseMatrix<double>>(6, 6);
            // The first row has the larger raw pivot but the smaller scaled
            // magnitude. Its two entries beat six only when it qualifies.
            a->atijput(0, 0, -16 * ratio);
            a->atijput(0, 1, 16);
            for (size_t j = 0; j < 6; ++j) a->atijput(1, j, 1);
            for (size_t j = 2; j < 6; ++j) a->atijput(j, j, 1);
            auto b = std::make_shared<FullColumn<double>>(6, 1.0);
            solver->preSolvewithsaveOriginal(a, b, true);
            const auto expected = solver->matrixA->at(ratio < 0.1 ? 1 : 0);
            solver->doPivoting(0);
            EXPECT_EQ(solver->matrixA->at(0), expected);
            ASSERT_EQ(solver->markowitzPivotColCount, 1u);
            EXPECT_EQ(solver->rowPositionsOfNonZerosInPivotColumn->at(0), 1u);
            solver->forwardEliminateWithPivot(0);
            EXPECT_EQ(solver->matrixA->at(1)->count(0), 0u);
        }
    }
}

TEST(SparseElimination, MarkowitzRejectsTinyFillPivotEvenWhenTheAlternativeIsDense)
{
    const std::shared_ptr<GESpMatParPvMarko> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With()
    };
    for (const auto& solver : solvers) {
        SCOPED_TRACE(typeid(*solver).name());
        for (double delta : {0x1p-52, 5 * 0x1p-52}) {
            auto a = std::make_shared<SparseMatrix<double>>(60, 60);
            a->atijput(0, 0, 1); a->atijput(0, 1, 1);
            a->atijput(1, 0, 1); a->atijput(1, 1, 1 + delta); a->atijput(1, 2, 1);
            for (size_t j = 1; j < 60; ++j) a->atijput(2, j, 1);
            for (size_t j = 3; j < 60; ++j) a->atijput(j, j, 1);
            // The trailing identity forces x[3..] = 0. Subtract equation 3
            // from equation 2 and substitute x[0] = 2 - x[1].
            const double y = (2.0 - (3.3 - 2.3)) / (1.0 - delta);
            for (bool save : {false, true}) {
                auto b = std::make_shared<FullColumn<double>>(60, 0.0);
                b->at(0) = 2; b->at(1) = 3.3; b->at(2) = 2.3;
                const auto x = solver->solvewithsaveOriginal(a, b, save);
                constexpr double tol = 32 * std::numeric_limits<double>::epsilon();
                EXPECT_NEAR(x->at(0), 2 - y, tol);
                EXPECT_NEAR(x->at(1), y, tol);
                EXPECT_NEAR(x->at(2), 2.3 - y, tol);
                for (size_t j = 3; j < 60; ++j) EXPECT_EQ(x->at(j), 0.0);
                EXPECT_NEAR(x->at(1) + x->at(2), 2.3, tol);
            }
        }
    }
}

TEST(SparseElimination, MarkowitzComparesWideRowsWithoutUnderflow)
{
    const std::shared_ptr<GESpMatParPvMarko> solvers[] = {
        GESpMatParPvMarko::With(), GESpMatParPvMarkoFast::With()
    };
    // Only the first pivot is needed. Both scores underflow as doubles.
    auto a = std::make_shared<SparseMatrix<double>>(2, 1100);
    for (size_t j = 0; j < 1100; ++j) {
        if (j < 1099) a->atijput(0, j, 1);
        a->atijput(1, j, 1);
    }
    for (const auto& solver : solvers) {
        auto b = std::make_shared<FullColumn<double>>(2, 1.0);
        solver->preSolvewithsaveOriginal(a, b, true);
        const auto shorter = solver->matrixA->at(0);
        solver->doPivoting(0);
        EXPECT_EQ(solver->matrixA->at(0), shorter);
    }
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
