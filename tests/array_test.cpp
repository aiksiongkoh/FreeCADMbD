#include "pch.h"

#include "Constant.h"
#include "DiagonalMatrix.h"
#include "EulerParameters.h"
#include "EulerAngles.h"
#include "EulerAnglesDDot.h"
#include "IndependentVariable.h"
#include "SparseMatrix.h"
#include "SparseColumn.h"

#include <limits>
#include <array>
#include <numbers>
#include <sstream>
#include <string>

using namespace MbD;

TEST(ArrayContract, SmallSquaresCombineBeforeSubnormalRounding)
{
    // Each square is 2^-1076, one quarter of the least positive double.
    // Exact equality is intentional: a multi-ULP comparison would accept zero.
    const double tiny = std::ldexp(1.0, -538);
    const double expected = std::numeric_limits<double>::denorm_min();
    FullVector<double> vector{tiny, -tiny, tiny, -tiny};
    DiagonalMatrix<double> diagonal{tiny, -tiny, tiny, -tiny};
    auto matrix = FullMatrix<double>::With({{tiny, -tiny}, {-tiny, tiny}});
    SparseMatrix<double> sparse(4, 7);
    SparseRow<double> row(7);
    for (size_t i = 0; i < 4; ++i) {
        sparse.atijput(i, 6 - i, vector.at(i));
        row.atiput(6 - i, vector.at(i));
    }
    EXPECT_EQ(vector.sumOfSquares(), expected);
    EXPECT_EQ(diagonal.sumOfSquares(), expected);
    EXPECT_EQ(matrix->sumOfSquares(), expected);
    EXPECT_EQ(row.sumOfSquares(), expected);
    EXPECT_EQ(sparse.sumOfSquares(), expected);
    EXPECT_EQ(matrix->rootMeanSquare(), tiny);
    vector.pop_back();
    EXPECT_EQ(vector.sumOfSquares(), expected);
    vector.pop_back();
    EXPECT_EQ(vector.sumOfSquares(), 0.0); // Halfway, ties to even.
    sparse.atijput(3, 3, std::numeric_limits<double>::infinity());
    EXPECT_TRUE(std::isinf(sparse.sumOfSquares()));
    sparse.atijput(3, 3, std::numeric_limits<double>::quiet_NaN());
    EXPECT_THROW(sparse.sumOfSquares(), SimulationStoppingError);
}

TEST(ArrayContract, DoubleDenseOperationsUseScalarComponents)
{
    auto column = std::make_shared<FullColumn<double>>(std::initializer_list<double>{3, -4});
    auto row = column->transpose();
    FullVector<double>& vector = *column;
    EXPECT_DOUBLE_EQ(vector.sumOfSquares(), 25);
    EXPECT_DOUBLE_EQ(vector.maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(vector.rootMeanSquare(), std::sqrt(12.5));
    column->equalSelfPlus(column->times(2));
    EXPECT_EQ(*column, (FullColumn<double>{9, -12}));
    column->equalSelfMinus(row->transpose());
    EXPECT_EQ(*column, (FullColumn<double>{6, -8}));
    row->equalSelfMinus(row->times(2));
    row->equalSelfPlus(row->copy());
    EXPECT_EQ(*row, (FullRow<double>{-6, 8}));
    column->normalizeSelf();
    EXPECT_DOUBLE_EQ(column->at(0), 0.6);
    EXPECT_DOUBLE_EQ(column->at(1), -0.8);
    column->at(0) = 1;
    column->at(1) = std::numeric_limits<double>::epsilon() / 2;
    column->conditionSelf();
    EXPECT_EQ(column->at(1), 0);

    auto dense = FullMatrix<double>::With({{3,-4},{0,0}});
    RowTypeMatrix<FRowsptr<double>>& base = *dense;
    EXPECT_DOUBLE_EQ(base.sumOfSquares(), 25);
    EXPECT_DOUBLE_EQ(base.rootMeanSquare(), 2.5);
    auto identity = FullMatrix<double>::identitysptr(2);
    auto product = dense->timesFullMatrix(identity);
    EXPECT_EQ(*product->at(0), (FullRow<double>{3,-4}));
    EXPECT_EQ(*dense->negated()->at(0), (FullRow<double>{-3,4}));
    EXPECT_EQ(*dense->times(2)->at(0), (FullRow<double>{6,-8}));
    DiagonalMatrix<double> diagonal{3, -4};
    EXPECT_DOUBLE_EQ(diagonal.sumOfSquares(), 25);
    EXPECT_DOUBLE_EQ(diagonal.maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(diagonal.rootMeanSquare(), 2.5);
    EXPECT_EQ(*diagonal.times(2), (DiagonalMatrix<double>{6,-8}));
    EXPECT_EQ(*diagonal.timesFullMatrix(dense)->at(0), (FullRow<double>{9,-12}));
    base.zeroSelf();
    diagonal.zeroSelf();
    EXPECT_TRUE(base.isZero());
    EXPECT_TRUE(diagonal.isZero());
}

TEST(ArrayContract, DenseArithmeticChecksSourcePrefixesAndMissingComponents)
{
    FullRow<double> row{1,2};
    FullColumn<double> column{1,2};
    EXPECT_THROW(row.plusFullRow(nullptr), SimulationStoppingError);
    EXPECT_THROW(row.minusFullRow(FullRow<double>::With(1)), SimulationStoppingError);
    EXPECT_THROW(column.plusFullColumn(nullptr), SimulationStoppingError);
    EXPECT_THROW(column.minusFullColumn(FullColumn<double>::With(1)), SimulationStoppingError);
    EXPECT_THROW(column.plusFullColumntimes(nullptr, 2), SimulationStoppingError);
    EXPECT_EQ(*column.plusFullColumntimes(FullColumn<double>::With(3, 4), 2),
              (FullColumn<double>{9,10}));
    auto target = FullMatrix<FColDsptr>::With(2,1);
    auto source = FullMatrix<FColDsptr>::With(2,1);
    target->atijput(0,0,FullColumn<double>::With(1, 3));
    target->atijput(1,0,FullColumn<double>::With(1, 4));
    source->atijput(0,0,FullColumn<double>::With(1, 5));
    EXPECT_THROW(target->equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(source), SimulationStoppingError);
    EXPECT_EQ(target->atij(0,0)->at(0), 3);
    source->atijput(1,0,FullColumn<double>::With(1, 6));
    target->equalSelfPlus(source);
    EXPECT_EQ(target->atij(0,0)->at(0), 8);
    EXPECT_EQ(target->atij(1,0)->at(0), 10);
    EXPECT_THROW(FullColumn<Symsptr>(1).isZero(), SimulationStoppingError);
    EXPECT_THROW(DiagonalMatrix<Symsptr>(1).isZero(), SimulationStoppingError);
}

TEST(ArrayContract, StandaloneSparseOperationsRejectInvalidMapKeys)
{
    SparseRow<double> row(2);
    row.atiput(0, 3);
    row[2] = 0;
    SparseVector<double>& base = row;
    EXPECT_THROW(base.isZero(), SimulationStoppingError);
    EXPECT_THROW(base.sumOfSquares(), SimulationStoppingError);
    EXPECT_THROW(base.rootMeanSquare(), SimulationStoppingError);
    EXPECT_THROW(base.maxMagnitude(), SimulationStoppingError);
    EXPECT_THROW(base.to_CSV(), SimulationStoppingError);
    EXPECT_THROW(base.magnifySelf(2), SimulationStoppingError);
    EXPECT_THROW(base.zeroSelf(), SimulationStoppingError);
    EXPECT_THROW(row.conditionedWithTol(1), SimulationStoppingError);
    EXPECT_THROW(row.timesconditionedWithTol(2, 1), SimulationStoppingError);
    EXPECT_THROW(row.atiplusFullRow(0, FullRow<double>::With(2,1)), SimulationStoppingError);
    EXPECT_EQ(row.at(0), 3);
    EXPECT_EQ(row.size(), 2u);
    row.erase(2);
    EXPECT_EQ(base.sumOfSquares(), 9);
}

TEST(ArrayContract, FullVectorCountFactoryReturnsInitializedVector)
{
    auto values = FullVector<double>::With(2);
    static_assert(std::is_same_v<decltype(values), std::shared_ptr<FullVector<double>>>);
    ASSERT_EQ(values->size(), 2u);
    EXPECT_TRUE(values->isZero());
    values->at(0) = 3;
    values->at(1) = 4;
    EXPECT_DOUBLE_EQ(values->length(), 5);

    auto indices = FullVector<size_t>::With(3);
    static_assert(std::is_same_v<decltype(indices), std::shared_ptr<FullVector<size_t>>>);
    EXPECT_EQ(*indices, (FullVector<size_t>{0, 0, 0}));
    EXPECT_TRUE(FullVector<double>::With(0)->empty());
}

namespace {
    template<typename A>
    concept HasScaling = requires(A& array) { array.magnifySelf(2.0); };
    template<typename A>
    concept HasNegation = requires(A& array) { array.negateSelf(); };
    template<typename A>
    concept HasZeroTest = requires(A& array) { array.isZero(); };
    template<typename A>
    concept HasComparison = requires(A& array) { array.equaltol(0.0, 1e-12); };
    template<typename A>
    concept HasNorm = requires(A& array) { array.rootMeanSquare(); };
    template<typename A>
    concept HasZeroing = requires(A& array) { array.zeroSelf(); };
    template<typename A>
    concept HasSumOfSquares = requires(A& array) { array.sumOfSquares(); };
    template<typename A>
    concept HasMaxMagnitude = requires(A& array) { array.maxMagnitude(); };
    template<typename A>
    concept HasElementCount = requires(A& array) { array.numberOfElements(); };
    template<typename A>
    concept HasAmbiguousCopy = requires(A& array, std::shared_ptr<A> source) { array.copyFrom(source); };
    template<typename A>
    concept HasValueCopy = requires(A& array, std::shared_ptr<A> source) { array.copyValuesFrom(source); };

    // General storage must not promise arithmetic on either scalars or row pointers.
    static_assert(!HasScaling<Array<double>> && !HasScaling<Array<FRowDsptr>>);
    static_assert(!HasNegation<Array<double>> && !HasNegation<Array<FRowDsptr>>);
    static_assert(!HasZeroTest<Array<double>> && !HasZeroTest<Array<FRowDsptr>>);
    static_assert(!HasComparison<Array<double>> && !HasComparison<Array<FRowDsptr>>);
    static_assert(!HasNorm<Array<double>> && !HasNorm<Array<FRowDsptr>>);
    static_assert(!HasZeroing<Array<double>> && !HasSumOfSquares<Array<double>>);
    static_assert(!HasMaxMagnitude<Array<double>> && !HasElementCount<Array<double>>);
    static_assert(!HasScaling<FullColumn<FMatDsptr>>);
    static_assert(!HasComparison<FullColumn<FMatDsptr>>);
    static_assert(!HasScaling<FullMatrix<FColDsptr>>);
    static_assert(!HasComparison<FullMatrix<FColDsptr>>);
    static_assert(!HasAmbiguousCopy<Array<double>> && !HasAmbiguousCopy<FullMatrix<double>>);
    static_assert(!HasAmbiguousCopy<SparseMatrix<double>>);
    static_assert(HasValueCopy<FullMatrix<double>>);
    static_assert(!HasValueCopy<SparseMatrix<double>>);

    template<typename A>
    concept HasDot = requires(A& a, std::shared_ptr<A> p) { a.dot(p); };
    template<typename A>
    concept HasValueAddition = requires(A& a, std::shared_ptr<A> p) { a.equalSelfPlus(p); };
    template<typename A>
    concept HasNegatedCopy = requires(A& a) { a.negated(); };
    template<typename A>
    concept HasNormalization = requires(A& a) { a.normalizeSelf(); };
    template<typename A>
    concept HasLength = requires(A& a) { a.length(); };
    template<typename A>
    concept HasComponentAddition = requires(A& a) { a.atiplusNumber(0, 1); };
    template<typename A>
    concept HasTolerantOrdering = requires(A& a) { a.isIncreasingIfExceptionsAreLessThan(0.0); };
    template<typename A>
    concept HasPairComparison = requires(A& a, std::shared_ptr<A> p) { a.equaltol(p, 1e-12); };
    template<typename A>
    concept HasMatrixProduct = requires(A& a, std::shared_ptr<A> p) { a.timesFullMatrix(p); };
    template<typename A>
    concept HasColumnProduct = requires(A& a, std::shared_ptr<A> p) { a.transposeTimesFullColumn(p); };
    template<typename T>
    concept HasRowProduct = requires(FullRow<T>& a, FColsptr<T> p) { a.timesFullColumn(p); };
    template<typename A>
    consteval bool storageOnly()
    {
        return !HasScaling<A> && !HasNegation<A> && !HasComparison<A>
            && !HasNorm<A> && !HasZeroTest<A> && !HasDot<A>
            && !HasValueAddition<A> && !HasNegatedCopy<A>
            && !HasNormalization<A> && !HasLength<A>
            && !HasComponentAddition<A> && !HasTolerantOrdering<A>;
    }
    static_assert(storageOnly<FullVector<int>>());
    static_assert(storageOnly<FullRow<size_t>>());
    static_assert(storageOnly<FullColumn<size_t>>());
    static_assert(storageOnly<FullColumn<long long>>());
    static_assert(storageOnly<FullVector<bool>>());
    static_assert(storageOnly<DiagonalMatrix<int>>());
    static_assert(storageOnly<FullMatrix<int>>());
    static_assert(storageOnly<SparseVector<int>>());
    static_assert(storageOnly<SparseRow<int>>());
    static_assert(HasScaling<FullColumn<double>> && HasComparison<FullColumn<double>>);
    template<typename T>
    consteval bool rejectsScalarAlgebra()
    {
        return storageOnly<FullVector<T>>() && storageOnly<FullRow<T>>()
            && storageOnly<FullColumn<T>>() && storageOnly<FullMatrix<T>>()
            && storageOnly<DiagonalMatrix<T>>() && storageOnly<SparseVector<T>>()
            && storageOnly<SparseRow<T>>() && storageOnly<SparseColumn<T>>()
            && !HasRowProduct<T> && !HasColumnProduct<FullColumn<T>>
            && !HasMatrixProduct<FullMatrix<T>> && !HasPairComparison<FullMatrix<T>>
            && !HasNorm<RowTypeMatrix<FRowsptr<T>>> && !HasZeroTest<RowTypeMatrix<FRowsptr<T>>>
            && !HasSumOfSquares<SparseVector<T>> && !HasZeroing<SparseRow<T>>
            && !HasMaxMagnitude<SparseColumn<T>>
            && !requires { FullMatrix<T>::identitysptr(2); }
            && !requires { FullMatrix<T>::rotatex(T{}); }
            && !requires (FullColumn<T>& c) { c.times(T{}); }
            && !requires (SparseRow<T>& r) { r.conditionedWithTol(0); };
    }
    static_assert(rejectsScalarAlgebra<int>());
    static_assert(rejectsScalarAlgebra<size_t>());
    static_assert(!detail::StorageComponent<float> && !detail::StorageComponent<long double>);
    static_assert(detail::StorageComponent<double> && detail::StorageComponent<size_t>);
    static_assert(detail::StorageComponent<Symsptr> && detail::StorageComponent<FColDsptr>);
    static_assert(!detail::AlgebraComponent<float> && !detail::AlgebraComponent<long double>);
    static_assert(detail::AlgebraComponent<double> && detail::AlgebraComponent<Symsptr>);
    static_assert(HasDot<FullRow<double>> && HasValueAddition<FullMatrix<double>>);
    static_assert(HasZeroTest<FullColumn<Symsptr>>);
    static_assert(HasValueAddition<FullColumn<FMatDsptr>>);
    static_assert(HasValueAddition<FullRow<FColDsptr>>);
    static_assert(HasPairComparison<FullMatrix<double>> && !HasPairComparison<FullMatrix<size_t>>);
    static_assert(HasMatrixProduct<FullMatrix<double>> && !HasMatrixProduct<FullMatrix<size_t>>);
    static_assert(HasColumnProduct<FullColumn<double>> && !HasColumnProduct<FullColumn<size_t>>);
    static_assert(HasRowProduct<double> && !HasRowProduct<size_t>);
    static_assert(!HasNorm<RowTypeMatrix<FRowsptr<size_t>>>);
    static_assert(!HasZeroTest<RowTypeMatrix<SpRowsptr<size_t>>>);
    static_assert(HasValueCopy<FullMatrix<size_t>>);
}

namespace {
    template<typename T>
    void checkStorageOnly()
    {
        FullColumn<T> column{3, 4};
        FullVector<T>& vector = column;
        EXPECT_THROW(vector.zeroSelf(), SimulationStoppingError);
        EXPECT_THROW(vector.sumOfSquares(), SimulationStoppingError);
        EXPECT_THROW(vector.maxMagnitude(), SimulationStoppingError);
        EXPECT_THROW(vector.conditionSelf(), SimulationStoppingError);
        EXPECT_THROW(vector.conditionSelfWithTol(5), SimulationStoppingError);
        EXPECT_EQ(*column.transpose(), (FullRow<T>{3, 4}));
        EXPECT_EQ(column.clonesptr()->at(1), T{4});
        DiagonalMatrix<T> diagonal{3, 4};
        EXPECT_THROW(diagonal.zeroSelf(), SimulationStoppingError);
        EXPECT_THROW(diagonal.maxMagnitude(), SimulationStoppingError);
        EXPECT_THROW(diagonal.sumOfSquares(), SimulationStoppingError);
        EXPECT_EQ(diagonal.at(0), T{3});
        auto matrix = FullMatrix<T>::With(1, 2);
        matrix->atijput(0, 1, T{4});
        RowTypeMatrix<FRowsptr<T>>& rows = *matrix;
        EXPECT_THROW(rows.zeroSelf(), SimulationStoppingError);
        EXPECT_THROW(rows.sumOfSquares(), SimulationStoppingError);
        EXPECT_THROW(rows.maxMagnitude(), SimulationStoppingError);
        EXPECT_EQ(matrix->transpose()->atij(1, 0), T{4});
        auto empty = FullMatrix<T>::With(0, 3);
        EXPECT_THROW(empty->maxMagnitude(), SimulationStoppingError);
        SparseRow<T> sparse(3);
        sparse.atiput(1, T{3});
        EXPECT_EQ(sparse.clonesptr()->at(1), T{3});
    }
}

TEST(ArrayContract, IntegralComponentsRetainOnlyStorage)
{
    checkStorageOnly<int>();
    checkStorageOnly<size_t>();
}

TEST(IntegralArrayContract, SolverIndexStorageSupportsRangesCopiesAndPermutations)
{
    auto order = std::make_shared<FullColumn<size_t>>(std::initializer_list<size_t>{2, 0, 1});
    order->swapElems(0, 1);
    auto row = order->transpose();
    auto copied = row->copy();
    auto cloned = row->clonesptr();
    EXPECT_EQ(copied->at(1), 2u);
    EXPECT_EQ(cloned->at(1), 2u);
    row->swapElems(1, 2);
    EXPECT_TRUE(row->isIncreasing());
    EXPECT_FALSE(order->isIncreasing());
    EXPECT_EQ(copied->at(1), 2u);
    auto tail = std::make_shared<FullColumn<size_t>>(order->begin() + 1, order->end());
    EXPECT_EQ(tail->size(), 2u);
    EXPECT_EQ(tail->at(0), 2u);
    EXPECT_EQ(tail->at(1), 1u);
    auto destination = FullColumn<size_t>::With(3, 99);
    destination->copyElementsFrom(tail);
    EXPECT_EQ(destination->at(0), 2u);
    EXPECT_EQ(destination->at(1), 1u);
    EXPECT_EQ(destination->at(2), 99u);
    EXPECT_EQ(destination->numberOfElements(), 3u);
    EXPECT_EQ(tail->to_CSV(), "2, 1\n");
    auto columnCopy = order->copy();
    columnCopy->at(0) = 88;
    EXPECT_EQ(order->at(0), 0u);
}

TEST(IntegralArrayContract, BooleanStorageSwapsValues)
{
    Array<bool> values{true, false};
    values.swapElems(0, 1);
    EXPECT_FALSE(values.at(0));
    EXPECT_TRUE(values.at(1));
}

TEST(IntegralArrayContract, IntegralMatricesRetainStorageMessages)
{
    auto matrix = FullMatrix<size_t>::With({{1u, 2u}, {3u, 4u}});
    auto copy = matrix->copy();
    copy->atijput(0, 0, 9);
    EXPECT_EQ(matrix->atij(0, 0), 1u);
    EXPECT_EQ(matrix->transpose()->atij(1, 0), 2u);
    EXPECT_EQ(matrix->column(1)->at(1), 4u);
    EXPECT_EQ(matrix->numberOfElements(), 4u);
}

TEST(IntegralArrayContract, VirtualNumericalMessagesRejectIndexContainers)
{
    FullColumn<size_t> indices{0, 1};
    FullVector<size_t>& vector = indices;
    EXPECT_THROW(vector.zeroSelf(), SimulationStoppingError);
    EXPECT_THROW(vector.sumOfSquares(), SimulationStoppingError);
    EXPECT_THROW(vector.maxMagnitude(), SimulationStoppingError);
    EXPECT_THROW(vector.conditionSelf(), SimulationStoppingError);
    EXPECT_THROW(vector.conditionSelfWithTol(0), SimulationStoppingError);
    EXPECT_EQ(indices.at(1), 1u);
    DiagonalMatrix<size_t> diagonal{1, 2};
    EXPECT_THROW(diagonal.zeroSelf(), SimulationStoppingError);
    EXPECT_THROW(diagonal.sumOfSquares(), SimulationStoppingError);
    EXPECT_THROW(diagonal.maxMagnitude(), SimulationStoppingError);
    FullMatrix<size_t> full(1, 1);
    RowTypeMatrix<FRowsptr<size_t>>& fullBase = full;
    EXPECT_THROW(fullBase.zeroSelf(), SimulationStoppingError);
    EXPECT_THROW(fullBase.sumOfSquares(), SimulationStoppingError);
    EXPECT_THROW(fullBase.maxMagnitude(), SimulationStoppingError);
}

namespace {
    template<typename A>
    void checkRangeConstruction()
    {
        std::vector<double> values{1, 2, 3, 4};
        const auto& readOnly = values;
        A mutableRange(values.begin(), values.end());
        A constRange(readOnly.begin() + 1, readOnly.end() - 1);
        A emptyRange(readOnly.end(), readOnly.end());
        EXPECT_EQ(std::vector<double>(mutableRange.begin(), mutableRange.end()),
            (std::vector<double>{1, 2, 3, 4}));
        EXPECT_EQ(std::vector<double>(constRange.begin(), constRange.end()),
            (std::vector<double>{2, 3}));
        EXPECT_TRUE(emptyRange.empty());

        values.at(1) = 20;
        EXPECT_DOUBLE_EQ(mutableRange.at(1), 2);
        EXPECT_DOUBLE_EQ(constRange.at(0), 2);
        constRange.at(1) = 30;
        EXPECT_DOUBLE_EQ(values.at(2), 3);
    }
}

TEST(ArrayContract, RangeConstructorsAcceptMutableAndConstIterators)
{
    checkRangeConstruction<Array<double>>();
    checkRangeConstruction<FullVector<double>>();
    checkRangeConstruction<FullRow<double>>();
    checkRangeConstruction<FullColumn<double>>();
}

TEST(ArrayContract, RowRangeFactoryCopiesMutableAndConstRanges)
{
    std::vector<double> values{1, 2, 3, 4};
    const auto& readOnly = values;
    auto mutableRange = FullRow<double>::With(values.begin(), values.end());
    auto constRange = FullRow<double>::With(readOnly.begin() + 1, readOnly.end() - 1);
    auto emptyRange = FullRow<double>::With(readOnly.end(), readOnly.end());
    EXPECT_EQ(std::vector<double>(mutableRange->begin(), mutableRange->end()),
        (std::vector<double>{1, 2, 3, 4}));
    EXPECT_EQ(std::vector<double>(constRange->begin(), constRange->end()),
        (std::vector<double>{2, 3}));
    EXPECT_TRUE(emptyRange->empty());
    values.at(1) = 20;
    EXPECT_DOUBLE_EQ(mutableRange->at(1), 2);
    EXPECT_DOUBLE_EQ(constRange->at(0), 2);
    constRange->at(1) = 30;
    EXPECT_DOUBLE_EQ(values.at(2), 3);
}

TEST(ArrayContract, StorageRetainsElementOperations)
{
    auto source = std::make_shared<Array<std::string>>(std::initializer_list<std::string>{"a", "b", "c"});
    auto target = Array<std::string>::With(2);
    target->equalArrayAt(source, 1);
    target->swapElems(0, 1);
    EXPECT_EQ(target->at(0), "c");
    EXPECT_EQ(target->at(1), "b");
    target->atiput(0, "d");
    auto copy = Array<std::string>::With(2);
    copy->copyElementsFrom(target);
    EXPECT_EQ(copy->at(0), "d");
    EXPECT_EQ(copy->at(1), "b");
}

TEST(ArrayContract, VectorMessagesRetainScalarResults)
{
    auto column = std::make_shared<FullColumn<double>>(ListD{3, -4});
    std::shared_ptr<FullVector<double>> vector = column;
    EXPECT_DOUBLE_EQ(vector->sumOfSquares(), 25);
    EXPECT_DOUBLE_EQ(vector->maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(vector->rootMeanSquare(), std::sqrt(12.5));
    vector->negateSelf();
    EXPECT_DOUBLE_EQ(column->at(0), -3);
    EXPECT_DOUBLE_EQ(column->at(1), 4);
    vector->atitimes(1, 0.5);
    vector->magnifySelf(2);
    auto expected = std::make_shared<FullColumn<double>>(ListD{-6, 4});
    EXPECT_TRUE(vector->equaltol(expected, 1e-12));
    EXPECT_FALSE(vector->equaltol(std::shared_ptr<FullVector<double>>{}, 1e-12));
    EXPECT_FALSE(vector->equaltol(FullColumn<double>::With(1), 1e-12));
    vector->zeroSelf();
    EXPECT_TRUE(vector->isZero());
    EXPECT_TRUE(vector->equaltol(0.0, 1e-12));
}

TEST(ArrayContract, ElementCopySharesRowsThroughBothConcreteAndStorageTypes)
{
    auto source = FullMatrix<double>::With({{1, 2}, {3, 4}});
    auto direct = FullMatrix<double>::With(2, 2);
    auto throughBase = FullMatrix<double>::With(2, 2);
    direct->copyElementsFrom(source);
    Array<FRowDsptr>& storage = *throughBase;
    storage.copyElementsFrom(source);
    for (size_t i = 0; i < 2; ++i) {
        EXPECT_EQ(direct->at(i), source->at(i));
        EXPECT_EQ(throughBase->at(i), source->at(i));
    }
    source->atijput(0, 1, 17);
    EXPECT_DOUBLE_EQ(direct->at(0)->at(1), 17);
    EXPECT_DOUBLE_EQ(throughBase->at(0)->at(1), 17);
    throughBase->atijput(1, 0, -8);
    EXPECT_DOUBLE_EQ(source->at(1)->at(0), -8);
    storage.copyElementsFrom(throughBase); // Self-copy preserves the shared rows.
    EXPECT_EQ(throughBase->at(0), source->at(0));
}

TEST(ArrayContract, ValueCopyPreservesRowsAndDoesNotShareSourceRows)
{
    auto source = FullMatrix<double>::With({{1, 2}, {3, 4}});
    auto target = FullMatrix<double>::With({{9, 9, 9}, {9, 9, 9}, {9, 9, 9}});
    const std::array<FRowDsptr, 3> originalRows{target->at(0), target->at(1), target->at(2)};
    target->copyValuesFrom(source);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{1, 2, 9}, {3, 4, 9}, {9, 9, 9}}), 1e-12));
    for (size_t i = 0; i < 3; ++i) EXPECT_EQ(target->at(i), originalRows[i]);
    EXPECT_NE(target->at(0), source->at(0));
    EXPECT_NE(target->at(1), source->at(1));
    source->atijput(0, 0, 7);
    EXPECT_DOUBLE_EQ(target->at(0)->at(0), 1);
    target->atijput(1, 1, -5);
    EXPECT_DOUBLE_EQ(source->at(1)->at(1), 4);

    // The row-matrix view has exactly the same value-copy contract.
    RowTypeMatrix<FRowDsptr>& rows = *target;
    rows.copyValuesFrom(source);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{7, 2, 9}, {3, 4, 9}, {9, 9, 9}}), 1e-12));
    rows.copyValuesFrom(target);
    for (size_t i = 0; i < 3; ++i) EXPECT_EQ(target->at(i), originalRows[i]);
    EXPECT_EQ(target->nrow(), 3u);
    EXPECT_EQ(target->ncol(), 3u);
}

TEST(ArrayContract, DenseScalingVisitsSharedRowsOnce)
{
    auto row = FullRow<double>::With({1, 2});
    auto other = FullRow<double>::With({3, -4});
    auto matrix = FullMatrix<double>::With({row, other, row});
    matrix->magnifySelf(2);
    for (size_t i : {0u, 2u}) {
        EXPECT_EQ(matrix->at(i), row);
        EXPECT_DOUBLE_EQ(matrix->at(i)->at(0), 2);
        EXPECT_DOUBLE_EQ(matrix->at(i)->at(1), 4);
    }
    EXPECT_DOUBLE_EQ(other->at(0), 6);
    EXPECT_DOUBLE_EQ(other->at(1), -8);
    matrix->negateSelf();
    EXPECT_DOUBLE_EQ(row->at(0), -2);
    EXPECT_DOUBLE_EQ(row->at(1), -4);
    EXPECT_DOUBLE_EQ(other->at(0), -6);
    EXPECT_EQ(matrix->nrow(), 3u);
    EXPECT_EQ(matrix->ncol(), 2u);
}

TEST(ArrayContract, SparseScalingVisitsSharedRowsOnce)
{
    auto matrix = std::make_shared<SparseMatrix<double>>(3, 3);
    auto row = matrix->at(0);
    auto other = matrix->at(1);
    matrix->at(2) = row;
    matrix->atijput(0, 0, 1);
    matrix->atijput(0, 2, -2);
    matrix->atijput(1, 1, 3);
    matrix->magnifySelf(2);
    EXPECT_DOUBLE_EQ(row->at(0), 2);
    EXPECT_DOUBLE_EQ(row->at(2), -4);
    EXPECT_DOUBLE_EQ(other->at(1), 6);
    matrix->negateSelf();
    EXPECT_DOUBLE_EQ(row->at(0), -2);
    EXPECT_DOUBLE_EQ(row->at(2), 4);
    EXPECT_DOUBLE_EQ(other->at(1), -6);
    EXPECT_EQ(matrix->at(2), row);
    EXPECT_EQ(row->size(), 2u);
    EXPECT_EQ(other->size(), 1u);
    EXPECT_EQ(matrix->ncol(), 3u);
}

TEST(ArrayContract, ValueCopyRejectsCrossRowOverlapBeforeWriting)
{
    auto a = FullRow<double>::With({1, 2});
    auto b = FullRow<double>::With({3, 4});
    auto source = FullMatrix<double>::With({a, b});
    auto target = FullMatrix<double>::With({b, a});
    RowTypeMatrix<FRowDsptr>& rows = *target;
    EXPECT_THROW(rows.copyValuesFrom(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(a->at(0), 1);
    EXPECT_DOUBLE_EQ(a->at(1), 2);
    EXPECT_DOUBLE_EQ(b->at(0), 3);
    EXPECT_DOUBLE_EQ(b->at(1), 4);
    EXPECT_EQ(target->at(0), b);
    EXPECT_EQ(target->at(1), a);

    // A late overlap must also be detected before the independent first write.
    auto independent = FullRow<double>::With({9, 10});
    auto partialTarget = FullMatrix<double>::With({independent, a});
    EXPECT_THROW(partialTarget->copyValuesFrom(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(independent->at(0), 9);
    EXPECT_DOUBLE_EQ(independent->at(1), 10);
    EXPECT_DOUBLE_EQ(a->at(0), 1);
    EXPECT_NO_THROW(source->copyValuesFrom(source));
}

TEST(ArrayContract, ValueCopyRejectsRepeatedDestinationRowsBeforeWriting)
{
    auto source = FullMatrix<double>::With({{1, 2}, {3, 4}});
    auto row = FullRow<double>::With({9, 10});
    auto target = FullMatrix<double>::With({row, row});
    EXPECT_THROW(target->copyValuesFrom(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(row->at(0), 9);
    EXPECT_DOUBLE_EQ(row->at(1), 10);

    auto prefix = FullMatrix<double>::With({{1, 2}});
    EXPECT_THROW(target->copyValuesFrom(prefix), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(row->at(0), 9); // The trailing row must remain unchanged.
    EXPECT_DOUBLE_EQ(row->at(1), 10);
}

TEST(ArrayContract, ValueCopyAllowsSharedSourceRowsAndSameIndexOverlap)
{
    auto row = FullRow<double>::With({1, 2});
    auto source = FullMatrix<double>::With({row, row});
    auto target = FullMatrix<double>::With({{9, 10}, {11, 12}});
    EXPECT_NO_THROW(target->copyValuesFrom(source));
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{1, 2}, {1, 2}}), 1e-12));
    EXPECT_NE(target->at(0), target->at(1));

    auto other = FullRow<double>::With({3, 4});
    source = FullMatrix<double>::With({row, other});
    target->at(0) = row;
    EXPECT_NO_THROW(target->copyValuesFrom(source));
    EXPECT_DOUBLE_EQ(target->at(1)->at(0), 3);
    EXPECT_DOUBLE_EQ(target->at(1)->at(1), 4);
    EXPECT_EQ(target->at(0), row);
}

TEST(ArrayContract, ValueCopyChecksAllRowsBeforeWriting)
{
    auto source = FullMatrix<double>::With({{1, 2}, {3, 4}});
    auto target = FullMatrix<double>::With({{9, 10}, {11}});
    EXPECT_THROW(target->copyValuesFrom(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(target->at(0)->at(0), 9);
    EXPECT_DOUBLE_EQ(target->at(0)->at(1), 10);
    target->at(1).reset();
    EXPECT_THROW(target->copyValuesFrom(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(target->at(0)->at(0), 9);
    EXPECT_THROW(target->copyValuesFrom(nullptr), SimulationStoppingError);
}

TEST(ArrayContract, InPlaceArithmeticRejectsCrossRowOverlapBeforeWriting)
{
    auto a = FullRow<double>::With({1, 2});
    auto b = FullRow<double>::With({3, 4});
    auto target = FullMatrix<double>::With({a, b});
    auto source = FullMatrix<double>::With({b, a});
    EXPECT_THROW(target->equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(a->at(0), 1);
    EXPECT_DOUBLE_EQ(a->at(1), 2);
    EXPECT_DOUBLE_EQ(b->at(0), 3);
    EXPECT_DOUBLE_EQ(b->at(1), 4);
    EXPECT_EQ(target->at(0), a);
    EXPECT_EQ(target->at(1), b);

    auto independent = FullRow<double>::With({9, 10});
    source = FullMatrix<double>::With({independent, a});
    EXPECT_THROW(target->equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(a->at(0), 1); // Detect the later overlap before the first write.
    EXPECT_DOUBLE_EQ(a->at(1), 2);
    EXPECT_DOUBLE_EQ(b->at(0), 3);
    EXPECT_DOUBLE_EQ(b->at(1), 4);
}

TEST(ArrayContract, InPlaceArithmeticRejectsRepeatedDestinationRows)
{
    auto row = FullRow<double>::With({1, 2});
    auto target = FullMatrix<double>::With({row, row});
    auto source = FullMatrix<double>::With({{3, 4}, {5, 6}});
    EXPECT_THROW(target->equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(source), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(row->at(0), 1);
    EXPECT_DOUBLE_EQ(row->at(1), 2);
    EXPECT_EQ(target->at(0), row);
    EXPECT_EQ(target->at(1), row);
}

TEST(ArrayContract, InPlaceArithmeticPreservesSelfAndSameIndexOperations)
{
    auto target = FullMatrix<double>::With({{1, 2}, {3, 4}});
    const auto first = target->at(0);
    const auto second = target->at(1);
    target->equalSelfPlus(target);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{2, 4}, {6, 8}}), 1e-12));
    target->equalSelfMinus(target);
    EXPECT_TRUE(target->isZero());
    EXPECT_EQ(target->at(0), first);
    EXPECT_EQ(target->at(1), second);

    auto shared = FullRow<double>::With({1, 2});
    target = FullMatrix<double>::With({shared, FullRow<double>::With({3, 4})});
    auto source = FullMatrix<double>::With({shared, FullRow<double>::With({5, 6})});
    target->equalSelfPlus(source);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{2, 4}, {8, 10}}), 1e-12));
    target->equalSelfMinus(source);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{0, 0}, {3, 4}}), 1e-12));
    EXPECT_EQ(target->at(0), shared);
}

TEST(ArrayContract, InPlaceArithmeticAllowsRepeatedSourceRowsAndSourceSuffix)
{
    auto sourceRow = FullRow<double>::With({5, 6, 99});
    auto source = FullMatrix<double>::With({sourceRow, sourceRow, sourceRow});
    auto target = FullMatrix<double>::With({{1, 2}, {3, 4}});
    target->equalSelfPlus(source);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{6, 8}, {8, 10}}), 1e-12));
    target->equalSelfMinus(source);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{1, 2}, {3, 4}}), 1e-12));
    EXPECT_DOUBLE_EQ(sourceRow->at(0), 5);
    EXPECT_DOUBLE_EQ(sourceRow->at(1), 6);
    EXPECT_DOUBLE_EQ(sourceRow->at(2), 99);
}

TEST(ArrayContract, InPlaceArithmeticChecksAllDimensionsBeforeWriting)
{
    auto target = FullMatrix<double>::With({{1, 2}, {3, 4}});
    auto expected = FullMatrix<double>::With({{1, 2}, {3, 4}});
    auto source = FullMatrix<double>::With({{5, 6}, {7}});
    EXPECT_THROW(target->equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(source), SimulationStoppingError);
    EXPECT_TRUE(target->equaltol(expected, 1e-12));
    source->at(1).reset();
    EXPECT_THROW(target->equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(source), SimulationStoppingError);
    source->resize(1);
    EXPECT_THROW(target->equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(source), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfPlus(nullptr), SimulationStoppingError);
    EXPECT_THROW(target->equalSelfMinus(nullptr), SimulationStoppingError);
    EXPECT_TRUE(target->equaltol(expected, 1e-12));
}

TEST(ArrayContract, SparseElementCopyExplicitlySharesRowStorage)
{
    auto source = std::make_shared<SparseMatrix<double>>(2, 3);
    source->atijput(0, 2, 6);
    auto target = std::make_shared<SparseMatrix<double>>(2, 3);
    target->copyElementsFrom(source);
    EXPECT_EQ(target->at(0), source->at(0));
    EXPECT_EQ(target->at(1), source->at(1));
    Array<SpRowDsptr>& storage = *target;
    storage.copyElementsFrom(source);
    target->atijput(0, 2, -4);
    EXPECT_DOUBLE_EQ(source->at(0)->at(2), -4);
    EXPECT_EQ(source->at(0)->size(), 1u);
}

TEST(ArrayContract, DiagonalMessagesPreserveImplicitZeroCount)
{
    auto matrix = DiagonalMatrix<double>::With({3, -4});
    EXPECT_EQ(matrix->numberOfElements(), 4u);
    EXPECT_DOUBLE_EQ(matrix->rootMeanSquare(), 2.5);
    matrix->negateSelf();
    matrix->atitimes(1, 0.5);
    matrix->magnifySelf(2);
    EXPECT_TRUE(matrix->equaltol(DiagonalMatrix<double>::With({-6, 4}), 1e-12));
    EXPECT_FALSE(matrix->equaltol(std::shared_ptr<DiagonalMatrix<double>>{}, 1e-12));
    matrix->zeroSelf();
    EXPECT_TRUE(matrix->isZero());
    EXPECT_TRUE(matrix->equaltol(0.0, 1e-12));
}

TEST(ArrayContract, DenseMatrixNegationAndRowScalingPreserveRows)
{
    auto matrix = FullMatrix<double>::With({{3, 0, -4}, {0, 0, 0}});
    auto firstRow = matrix->at(0);
    RowTypeMatrix<FRowDsptr>& rows = *matrix;
    EXPECT_DOUBLE_EQ(rows.rootMeanSquare(), std::sqrt(25.0 / 6.0));
    EXPECT_FALSE(rows.isZero());
    matrix->negateSelf();
    matrix->atitimes(0, 2);
    EXPECT_EQ(matrix->at(0), firstRow);
    EXPECT_EQ(matrix->nrow(), 2u);
    EXPECT_EQ(matrix->ncol(), 3u);
    EXPECT_TRUE(matrix->equaltol(FullMatrix<double>::With({{-6, 0, 8}, {0, 0, 0}}), 1e-12));
    EXPECT_THROW(matrix->atitimes(2, 2), std::out_of_range);
    rows.zeroSelf();
    EXPECT_TRUE(rows.isZero());
    EXPECT_EQ(matrix->at(0), firstRow);
}

TEST(ArrayContract, SparseMatrixMessagesRespectImplicitAndExplicitZeros)
{
    auto matrix = std::make_shared<SparseMatrix<double>>(2, 3);
    auto firstRow = matrix->at(0);
    matrix->atijput(0, 0, 3);
    matrix->atijput(0, 2, -4);
    matrix->atijput(1, 1, 0); // A stored zero must not make isZero false.
    RowTypeMatrix<SpRowDsptr>& rows = *matrix;
    EXPECT_DOUBLE_EQ(rows.rootMeanSquare(), std::sqrt(25.0 / 6.0));
    EXPECT_FALSE(rows.isZero());
    matrix->negateSelf();
    matrix->atitimes(0, 2);
    EXPECT_DOUBLE_EQ(firstRow->at(0), -6);
    EXPECT_DOUBLE_EQ(firstRow->at(2), 8);
    EXPECT_EQ(firstRow->size(), 2u); // Scaling must not insert implicit entries.
    EXPECT_EQ(matrix->at(0), firstRow);
    EXPECT_EQ(matrix->ncol(), 3u);
    matrix->magnifySelf(0);
    EXPECT_TRUE(rows.isZero());
    EXPECT_EQ(firstRow->size(), 2u);
    matrix->atijput(1, 2, std::numeric_limits<double>::quiet_NaN());
    EXPECT_FALSE(rows.isZero());
    rows.zeroSelf();
    EXPECT_TRUE(rows.isZero());
    EXPECT_EQ(firstRow->size(), 0u);
}

TEST(ArrayContract, SymbolicAndNestedVectorZeroChecksDelegateToElements)
{
    FullColumn<Symsptr> expressions{Constant::With(0), Constant::With(0)};
    EXPECT_TRUE(expressions.isZero());
    expressions.at(1) = Constant::With(1);
    EXPECT_FALSE(expressions.isZero());

    auto matrix = FullMatrix<double>::With(2, 2);
    FullColumn<FMatDsptr> blocks{matrix};
    EXPECT_TRUE(blocks.isZero());
    matrix->atijput(1, 0, 2);
    EXPECT_FALSE(blocks.isZero());

    // Euler subclasses continue to receive the vector numerical messages.
    auto parameters = EulerParameters<double>::With({0, 0, 0, 1});
    EXPECT_DOUBLE_EQ(parameters->sumOfSquares(), 1);
    EXPECT_DOUBLE_EQ(parameters->rootMeanSquare(), 0.5);
}

TEST(EulerParametersContract, AxisAngleConstructionReturnsCalculatedCaches)
{
    const std::array<std::array<double, 3>, 4> axes{{
        {2, 0, 0}, {0, -3, 0}, {0, 0, 4}, {1, 2, -3}
    }};
    const std::array<double, 4> angles{0, -0.7, 1.2, std::numbers::pi};
    const auto skew = [](const std::array<double, 3>& v, size_t i, size_t j) {
        const double matrix[3][3]{{0, -v[2], v[1]}, {v[2], 0, -v[0]}, {-v[1], v[0], 0}};
        return matrix[i][j];
    };
    // Order-one inputs; allow rounding in normalization, trig and matrix products.
    constexpr double tolerance = 2e-14;
    for (const auto& axis : axes) {
        const double norm = std::sqrt(axis[0]*axis[0] + axis[1]*axis[1] + axis[2]*axis[2]);
        const std::array<double, 3> unit{axis[0]/norm, axis[1]/norm, axis[2]/norm};
        for (const double angle : angles) {
            SCOPED_TRACE(::testing::Message() << "axis=" << axis[0] << "," << axis[1] << "," << axis[2]
                                            << " angle=" << angle);
            const std::array<double, 3> v{unit[0]*std::sin(angle/2), unit[1]*std::sin(angle/2), unit[2]*std::sin(angle/2)};
            const double w = std::cos(angle/2);
            const auto makeAxis = [&] { return std::make_shared<FullColumn<double>>(ListD{axis[0], axis[1], axis[2]}); };
            const std::array<std::shared_ptr<EulerParameters<double>>, 2> orientations{
                std::make_shared<EulerParameters<double>>(makeAxis(), angle),
                EulerParameters<double>::With(makeAxis(), angle)
            };
            for (size_t construction = 0; construction < orientations.size(); ++construction) {
                SCOPED_TRACE(::testing::Message() << "factory=" << construction);
                const auto& orientation = orientations[construction];
                // Read immediately: no initialize(), calc(), or calcABC() repair.
                for (size_t i = 0; i < 3; ++i) {
                    EXPECT_NEAR(orientation->at(i), v[i], tolerance);
                    EXPECT_NEAR(orientation->aB->at(i)->at(3), -v[i], tolerance);
                    EXPECT_NEAR(orientation->aC->at(i)->at(3), -v[i], tolerance);
                    for (size_t j = 0; j < 3; ++j) {
                        const double identity = i == j ? 1.0 : 0.0;
                        // Independent Rodrigues rotation and quaternion velocity maps.
                        const double rotation = std::cos(angle)*identity + (1-std::cos(angle))*unit[i]*unit[j]
                                              + std::sin(angle)*skew(unit, i, j);
                        EXPECT_NEAR(orientation->aA->at(i)->at(j), rotation, tolerance);
                        EXPECT_NEAR(orientation->aB->at(i)->at(j), w*identity + skew(v, i, j), tolerance);
                        EXPECT_NEAR(orientation->aC->at(i)->at(j), w*identity - skew(v, i, j), tolerance);
                        // Differentiate R(q)=(w*w-v.v)I+2vv^T+2w[v]x without normalizing q.
                        for (size_t k = 0; k < 4; ++k) {
                            double derivative;
                            if (k == 3) {
                                derivative = 2*w*identity + 2*skew(v, i, j);
                            } else {
                                std::array<double, 3> basis{};
                                basis[k] = 1;
                                derivative = -2*v[k]*identity + 2*basis[i]*v[j] + 2*v[i]*basis[j]
                                           + 2*w*skew(basis, i, j);
                            }
                            EXPECT_NEAR(orientation->pApE->at(k)->at(i)->at(j), derivative, tolerance);
                        }
                    }
                }
                EXPECT_NEAR(orientation->at(3), w, tolerance);
            }
        }
    }
}

TEST(EulerAnglesDimensionContract, CountAndListConstructionRequireThreeComponents)
{
    const auto zero = Constant::With(0);
    const std::array<size_t, 6> invalidCounts{0, 1, 2, 4, 7, std::numeric_limits<size_t>::max()};
    for (const size_t count : invalidCounts) {
        SCOPED_TRACE(count);
        EXPECT_THROW(EulerAngles<double>(count, 0.0), SimulationStoppingError);
        EXPECT_THROW(EulerAngles<double>::With(count, 0.0), SimulationStoppingError);
        EXPECT_THROW(EulerAngles<Symsptr>(count, zero), SimulationStoppingError);
        EXPECT_THROW(EulerAngles<Symsptr>::With(count, zero), SimulationStoppingError);
    }
    EXPECT_THROW(EulerAngles<double>(std::initializer_list<double>{}), SimulationStoppingError);
    EXPECT_THROW(EulerAngles<double>(std::initializer_list<double>{1, 2}), SimulationStoppingError);
    EXPECT_THROW(EulerAngles<double>(std::initializer_list<double>{1, 2, 3, 4}), SimulationStoppingError);
    EXPECT_THROW(EulerAngles<Symsptr>(std::initializer_list<Symsptr>{zero, zero}), SimulationStoppingError);
    EXPECT_THROW(EulerAngles<Symsptr>(std::initializer_list<Symsptr>{zero, zero, zero, zero}), SimulationStoppingError);

    EulerAngles<double> numeric{0.1, 0.2, 0.3};
    EXPECT_EQ(numeric.size(), 3u);
    EXPECT_DOUBLE_EQ(numeric.at(2), 0.3);
    EulerAngles<Symsptr> symbolic{zero, zero, zero};
    EXPECT_EQ(symbolic.size(), 3u);
    EXPECT_EQ(symbolic.at(1), zero);
    auto initialized = EulerAngles<Symsptr>::With(3, zero);
    EXPECT_EQ(initialized->size(), 3u);
    EXPECT_EQ(initialized->at(0), zero);
    EXPECT_EQ(*initialized->axisOrder, (std::vector<size_t>{1, 2, 3}));
}

TEST(EulerAnglesDimensionContract, ColumnConversionRejectsInvalidDimensionsAndNull)
{
    EXPECT_THROW(EulerAngles<double>::With(FColDsptr{}), SimulationStoppingError);
    EXPECT_THROW(EulerAngles<Symsptr>::With(FColsptr<Symsptr>{}), SimulationStoppingError);
    for (const size_t count : {0u, 1u, 2u, 4u, 7u}) {
        SCOPED_TRACE(count);
        auto numeric = FullColumn<double>::With(count, 0.25);
        auto symbolic = FullColumn<Symsptr>::With(count, Constant::With(1));
        const std::vector<double> numericBefore(numeric->begin(), numeric->end());
        const std::vector<Symsptr> symbolicBefore(symbolic->begin(), symbolic->end());
        EXPECT_THROW(EulerAngles<double>::With(numeric), SimulationStoppingError);
        EXPECT_THROW(EulerAngles<Symsptr>::With(symbolic), SimulationStoppingError);
        EXPECT_EQ(std::vector<double>(numeric->begin(), numeric->end()), numericBefore);
        EXPECT_EQ(std::vector<Symsptr>(symbolic->begin(), symbolic->end()), symbolicBefore);
    }
    auto values = FullColumn<double>::With(3, 0.25);
    auto angles = EulerAngles<double>::With(values);
    EXPECT_EQ(angles->size(), 3u);
    for (size_t i = 0; i < 3; ++i) EXPECT_DOUBLE_EQ(angles->at(i), 0.25);
    angles->at(0) = 1;
    EXPECT_DOUBLE_EQ(values->at(0), 0.25);
}

namespace {
    class AngleDifferentiationProbe : public Constant {
    public:
        AngleDifferentiationProbe() : Constant(0) {}
        Symsptr differentiateWRT(Symsptr) override {
            ++calls;
            return Constant::With(0);
        }
        size_t calls = 0;
    };
}

TEST(EulerAnglesDimensionContract, ResizedAnglesRejectBeforeDifferentiatingAnyComponent)
{
    const auto variable = std::make_shared<IndependentVariable>();
    for (const size_t count : {0u, 1u, 2u, 4u, 7u}) {
        SCOPED_TRACE(count);
        auto probe = std::make_shared<AngleDifferentiationProbe>();
        auto angles = EulerAngles<Symsptr>::With(3, probe);
        std::vector<Symsptr>& storage = *angles;
        storage.resize(count, probe); // Exercise mutation through the public vector base.
        const auto before = storage;
        auto order = angles->axisOrder;
        EXPECT_THROW(angles->differentiateWRT(variable), SimulationStoppingError);
        EXPECT_EQ(probe->calls, 0u);
        EXPECT_EQ(storage, before);
        EXPECT_EQ(angles->axisOrder, order);
        storage.assign(3, probe);
        auto derivative = angles->differentiateWRT(variable);
        EXPECT_EQ(probe->calls, 3u);
        EXPECT_EQ(derivative->size(), 3u);
        EXPECT_EQ(derivative->aEulerAngles, angles.get());
    }
}

TEST(EulerAnglesDimensionContract, ResizedRatesRejectBeforeDifferentiatingAnyComponent)
{
    const auto variable = std::make_shared<IndependentVariable>();
    for (const size_t count : {0u, 1u, 2u, 4u, 7u}) {
        SCOPED_TRACE(count);
        auto probe = std::make_shared<AngleDifferentiationProbe>();
        auto rate = EulerAnglesDot<Symsptr>::With();
        std::vector<Symsptr>& storage = *rate;
        storage.assign(3, probe);
        storage.resize(count, probe);
        const auto before = storage;
        EXPECT_THROW(rate->differentiateWRT(variable), SimulationStoppingError);
        EXPECT_EQ(probe->calls, 0u);
        EXPECT_EQ(storage, before);
        storage.assign(3, probe);
        auto derivative = rate->differentiateWRT(variable);
        EXPECT_EQ(probe->calls, 3u);
        EXPECT_EQ(derivative->size(), 3u);
        EXPECT_EQ(derivative->aEulerAnglesDot, rate.get());
    }
}

TEST(EulerAnglesDimensionContract, ValidSymbolicDerivativeChainRetainsAnalyticalResults)
{
    auto variable = std::make_shared<IndependentVariable>();
    auto square = Symbolic::times(variable, variable);
    auto expressions = std::make_shared<FullColumn<Symsptr>>(
        std::initializer_list<Symsptr>{variable, square, Constant::With(5)});
    auto angles = EulerAngles<Symsptr>::With(expressions);
    angles->setRotOrder(3, 1, 3);
    auto rate = angles->differentiateWRT(variable);
    auto acceleration = rate->differentiateWRT(variable);
    EXPECT_EQ(rate->aEulerAngles, angles.get());
    EXPECT_EQ(acceleration->aEulerAnglesDot, rate.get());
    EXPECT_EQ(*angles->axisOrder, (std::vector<size_t>{3, 1, 3}));
    for (const double time : {-0.75, 0.0, 1.25}) {
        SCOPED_TRACE(time);
        variable->setValue(time);
        EXPECT_NEAR(rate->at(0)->getValue(), 1, 1e-12);
        EXPECT_NEAR(rate->at(1)->getValue(), 2*time, 1e-12);
        EXPECT_NEAR(rate->at(2)->getValue(), 0, 1e-12);
        EXPECT_NEAR(acceleration->at(0)->getValue(), 0, 1e-12);
        EXPECT_NEAR(acceleration->at(1)->getValue(), 2, 1e-12);
        EXPECT_NEAR(acceleration->at(2)->getValue(), 0, 1e-12);
        EXPECT_EQ(angles->at(1), square);
    }
}

namespace {
    void expectArrayPrinting(const Array<double>& array, const std::string& expected)
    {
        const std::vector<double> before(array.begin(), array.end());
        std::ostringstream direct;
        EXPECT_EQ(&array.printOn(direct), &direct);
        EXPECT_EQ(direct.str(), expected);
        std::ostringstream throughOperator;
        throughOperator << array;
        EXPECT_EQ(throughOperator.str(), expected);
        EXPECT_EQ(std::vector<double>(array.begin(), array.end()), before);
    }
}

TEST(ArrayPrintingContract, EmptyContainersPrintDelimitersThroughBaseInterface)
{
    expectArrayPrinting(FullVector<double>{}, "FullVec{}");
    expectArrayPrinting(FullRow<double>{}, "FullRow{}");
    expectArrayPrinting(FullColumn<double>{}, "FullCol{}");
    expectArrayPrinting(DiagonalMatrix<double>{}, "DiagMat[]");
    auto column = std::make_shared<FullColumn<double>>();
    expectArrayPrinting(*column->copyComponents(), "FullCol{}");
    expectArrayPrinting(*column->clonesptr(), "FullCol{}");
}

TEST(ArrayPrintingContract, SingletonAndMultipleElementsRetainExistingFormat)
{
    expectArrayPrinting(FullVector<double>{7}, "FullVec{7}");
    expectArrayPrinting(FullRow<double>{7}, "FullRow{7}");
    expectArrayPrinting(FullColumn<double>{7}, "FullCol{7}");
    expectArrayPrinting(DiagonalMatrix<double>{7}, "DiagMat[7]");
    expectArrayPrinting(FullVector<double>{-2, 0, 0.5}, "FullVec{-2, 0, 0.5}");
    expectArrayPrinting(FullRow<double>{-2, 0, 0.5}, "FullRow{-2, 0, 0.5}");
    expectArrayPrinting(FullColumn<double>{-2, 0, 0.5}, "FullCol{-2, 0, 0.5}");
    expectArrayPrinting(DiagonalMatrix<double>{-2, 0, 0.5}, "DiagMat[-2, 0, 0.5]");
}
