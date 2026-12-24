#include <gtest/gtest.h>
#include <array>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <locale>
#include "SparseMatrix.h"
#include "EulerAnglesDDot.h"
#include "EulerAngleszxzDDot.h"
#include "EulerParametersDDot.h"
#include "DifferenceOperator.h"
#include "StableBackwardDifference.h"
#include "StableStartingBDF.h"
#include "Constant.h"
#include "SymTime.h"
#include "Sum.h"

using namespace MbD;

namespace {
    using DenseRows = RowTypeMatrix<FRowDsptr>;
    using SparseRows = RowTypeMatrix<SpRowDsptr>;
    template<class Matrix>
    concept HasCountFactory = requires { Matrix::With(size_t{2}); };

    struct WithoutZero : DenseRows {
        double sumOfSquares() override { return 0; }
        double maxMagnitude() override { return 0; }
    };
    struct WithoutSum : DenseRows {
        void zeroSelf() override {}
        double maxMagnitude() override { return 0; }
    };
    struct WithoutMaximum : DenseRows {
        void zeroSelf() override {}
        double sumOfSquares() override { return 0; }
    };
    static_assert(std::is_abstract_v<DenseRows> && std::is_abstract_v<SparseRows>);
    static_assert(std::is_abstract_v<WithoutZero> && std::is_abstract_v<WithoutSum>);
    static_assert(std::is_abstract_v<WithoutMaximum>);
    static_assert(!HasCountFactory<DenseRows> && !HasCountFactory<SparseRows>);
    static_assert(HasCountFactory<FullMatrix<double>>);
    static_assert(!std::is_abstract_v<FullMatrix<double>> && !std::is_abstract_v<SparseMatrix<double>>);

    template<class Matrix>
    void expectMalformedMatrix(Matrix& matrix) {
        RowTypeMatrix<typename Matrix::value_type>& base = matrix;
        EXPECT_THROW(base.numberOfElements(), SimulationStoppingError);
        EXPECT_THROW(base.sumOfSquares(), SimulationStoppingError);
        EXPECT_THROW(base.maxMagnitude(), SimulationStoppingError);
        EXPECT_THROW(base.rootMeanSquare(), SimulationStoppingError);
        EXPECT_THROW(base.isZero(), SimulationStoppingError);
        EXPECT_THROW(base.to_CSV(), SimulationStoppingError);
        EXPECT_THROW(matrix.timesFullColumn(FullColumn<double>::With(2)), SimulationStoppingError);
        EXPECT_THROW(matrix.magnifySelf(3), SimulationStoppingError);
        EXPECT_THROW(matrix.negateSelf(), SimulationStoppingError);
        EXPECT_THROW(base.zeroSelf(), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(matrix.at(0)->at(0), 4);
    }
}

TEST(ArrayBoundaryContract, DenseOperationsRejectInvalidRowsBeforeMutationAndRecover) {
    auto matrix = FullMatrix<double>::With({{4, 0}, {0, -3}});
    auto other = FullMatrix<double>::identitysptr(2);
    for (auto row : {FullRow<double>::With(1), FullRow<double>::With(3), FRowDsptr{}}) {
        matrix->at(1) = row;
        expectMalformedMatrix(*matrix);
        EXPECT_THROW(matrix->conditionSelfWithTol(5), SimulationStoppingError);
        EXPECT_THROW(matrix->symLowerWithUpper(), SimulationStoppingError);
        EXPECT_THROW(matrix->transpose(), SimulationStoppingError);
        EXPECT_THROW(matrix->column(0), SimulationStoppingError);
        EXPECT_THROW(matrix->copy(), SimulationStoppingError);
        EXPECT_THROW(matrix->negated(), SimulationStoppingError);
        EXPECT_THROW(matrix->times(2), SimulationStoppingError);
        EXPECT_THROW(matrix->trace(), SimulationStoppingError);
        EXPECT_THROW(matrix->asDiagonalMatrix(), SimulationStoppingError);
        EXPECT_THROW(matrix->isDiagonal(), SimulationStoppingError);
        EXPECT_THROW(matrix->isDiagonalToWithin(0), SimulationStoppingError);
        EXPECT_THROW(other->equaltol(matrix, 0), SimulationStoppingError);
        EXPECT_THROW(other->plusFullMatrix(matrix), SimulationStoppingError);
        EXPECT_THROW(other->minusFullMatrix(matrix), SimulationStoppingError);
        EXPECT_THROW(other->plusFullMatrixtimes(matrix, 2), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(matrix->atij(0, 0), 4);
    }
    EXPECT_THROW(matrix->atijput(1, 0, 2), SimulationStoppingError);
    EXPECT_THROW(matrix->atitimes(1, 2), SimulationStoppingError);
    matrix->at(1) = FullRow<double>::With({0, -3});
    DenseRows& rows = *matrix;
    EXPECT_DOUBLE_EQ(rows.rootMeanSquare(), 2.5);
    EXPECT_DOUBLE_EQ(rows.maxMagnitude(), 4);
    EXPECT_DOUBLE_EQ(matrix->trace(), 1);
    rows.zeroSelf();
    EXPECT_TRUE(rows.isZero());
}

TEST(ArrayBoundaryContract, SparseOperationsRejectInvalidRowsAndOutOfRangeKeys) {
    auto matrix = std::make_shared<SparseMatrix<double>>(2, 2);
    matrix->atijput(0, 0, 4);
    auto other = std::make_shared<SparseMatrix<double>>(2, 2);
    for (auto row : {std::make_shared<SparseRow<double>>(1), std::make_shared<SparseRow<double>>(3), SpRowDsptr{}}) {
        matrix->at(1) = row;
        expectMalformedMatrix(*matrix);
        EXPECT_THROW(other->plusSparseMatrix(matrix), SimulationStoppingError);
    }
    EXPECT_THROW(matrix->atijplusNumber(1, 1, 1), SimulationStoppingError);
    auto row = std::make_shared<SparseRow<double>>(2);
    matrix->at(1) = row;
    (*row)[1] = -3;
    (*row)[2] = 0; // Even an explicit zero must have a valid index.
    expectMalformedMatrix(*matrix);
    EXPECT_THROW(matrix->atitimes(1, 7), SimulationStoppingError);
    EXPECT_THROW(matrix->atijplusDiagonalMatrix(0, 0, DiagonalMatrix<double>::With(2, 1)), SimulationStoppingError);
    EXPECT_EQ(matrix->at(0)->at(0), 4);
    EXPECT_EQ(row->at(1), -3);
    row->erase(2);
    SparseRows& rows = *matrix;
    EXPECT_DOUBLE_EQ(rows.sumOfSquares(), 25);
    EXPECT_DOUBLE_EQ(rows.rootMeanSquare(), 2.5);
    rows.zeroSelf();
    EXPECT_TRUE(rows.isZero());
    EXPECT_EQ(rows.ncol(), 2u);
}

TEST(ArrayBoundaryContract, ColumnSimplificationFoldsExpressionsAndRetainsLiveVariables) {
    auto time = std::make_shared<SymTime>();
    auto expression = std::make_shared<Sum>(Constant::With(2), Constant::With(3));
    FullColumn<Symsptr> source{time, expression, Symbolic::times(time, Constant::With(-2))};
    auto result = source.simplified();
    ASSERT_EQ(result->size(), 3u);
    EXPECT_EQ(result->at(0), time);
    EXPECT_TRUE(result->at(1)->isConstant());
    EXPECT_DOUBLE_EQ(result->at(1)->getValue(), 5);
    EXPECT_EQ(source.at(1), expression);
    for (double value : {-3.0, 0.0, 2.5}) {
        time->setValue(value);
        EXPECT_DOUBLE_EQ(result->at(2)->getValue(), -2 * value);
    }
    result->at(0).reset();
    EXPECT_EQ(source.at(0), time);
    source.at(2).reset();
    EXPECT_THROW(source.simplified(), SimulationStoppingError);
    EXPECT_EQ(source.at(1), expression);
    EXPECT_TRUE(FullColumn<Symsptr>().simplified()->empty());
    FullColumn<double> numeric{3, -4};
    auto copy = numeric.simplified();
    EXPECT_EQ(*copy, numeric);
    copy->at(0) = 8;
    EXPECT_EQ(numeric.at(0), 3);
}

TEST(ArrayBoundaryContract, ColumnChecksMissingTermsBeforeCallingSimplifiers) {
    struct Probe : SymTime {
        int calls = 0;
        Symsptr simplified() override {
            ++calls;
            return nullptr;
        }
    };
    auto probe = std::make_shared<Probe>();
    FullColumn<Symsptr> source{probe, nullptr};
    EXPECT_THROW(source.simplified(), SimulationStoppingError);
    EXPECT_EQ(probe->calls, 0);
    source.pop_back();
    EXPECT_THROW(source.simplified(), SimulationStoppingError);
    EXPECT_EQ(probe->calls, 1);
    EXPECT_EQ(source.at(0), probe);
}

TEST(ArrayBoundaryContract, BulkWritesCheckBothRangesBeforeMutation) {
    auto source = std::make_shared<FullColumn<double>>(ListD{2, 3});
    FullColumn<double> target{7, 8, 9};
    Array<double>& storage = target;
    EXPECT_THROW(storage.copyElementsFrom(nullptr), SimulationStoppingError);
    EXPECT_THROW(storage.copyElementsFrom(Array<double>::With(4)), SimulationStoppingError);
    EXPECT_THROW(storage.equalArrayAt(source, 0), SimulationStoppingError);
    EXPECT_THROW(target.equalFullColumnAt(source, std::numeric_limits<size_t>::max()), SimulationStoppingError);
    EXPECT_THROW(target.atiputFullColumn(2, source), SimulationStoppingError);
    EXPECT_THROW(target.atiplusFullColumn(2, source), SimulationStoppingError);
    EXPECT_THROW(target.atiminusFullColumn(2, source), SimulationStoppingError);
    EXPECT_THROW(target.atiplusFullColumntimes(2, source, 4), SimulationStoppingError);
    EXPECT_THROW(target.equalSelfPlusFullColumnAt(source, 1), SimulationStoppingError);
    EXPECT_THROW(target.equalSelfPlus(source), SimulationStoppingError);
    EXPECT_THROW(target.equalSelfMinus(source), SimulationStoppingError);
    EXPECT_THROW(target.equalSelfPlusFullVectortimes(source, 4), SimulationStoppingError);
    EXPECT_EQ(target, (FullColumn<double>{7, 8, 9}));
    target.atiputFullColumn(3, FullColumn<double>::With(0));
    target.atiplusFullColumntimes(1, source, 4);
    EXPECT_EQ(target, (FullColumn<double>{7, 16, 21}));

    FullRow<double> row{5, 6};
    EXPECT_THROW(row.atiplusFullRow(1, source->transpose()), SimulationStoppingError);
    EXPECT_THROW(row.equalSelfMinus(FullRow<double>::With(1, 1)), SimulationStoppingError);
    EXPECT_EQ(row, (FullRow<double>{5, 6}));
    DiagonalMatrix<double> diagonal{8, 9};
    EXPECT_THROW(diagonal.atiputDiagonalMatrix(1, DiagonalMatrix<double>::With(2, 3)), SimulationStoppingError);
    EXPECT_EQ(diagonal, (DiagonalMatrix<double>{8, 9}));
}

TEST(ArrayBoundaryContract, WeightedSeriesProducesIndependentColumnsForDifferentiation) {
    auto series = std::make_shared<std::vector<FColDsptr>>();
    auto weights = std::make_shared<FullColumn<double>>(ListD{2, -2});
    EXPECT_THROW(weights->dot(series), SimulationStoppingError);
    EXPECT_TRUE(FullColumn<double>::With(0)->dot(series)->empty());
    series->push_back(std::make_shared<FullColumn<double>>(ListD{4, 1, -2}));
    series->push_back(nullptr);
    EXPECT_THROW(weights->dot(series), SimulationStoppingError);
    series->at(1) = FullColumn<double>::With(4, 0);
    EXPECT_THROW(weights->transpose()->dot(series), SimulationStoppingError);
    series->at(1) = std::make_shared<FullColumn<double>>(ListD{1, 2, -5});
    series->push_back(nullptr); // Unused history.
    const FullColumn<double> expected{6, -2, 6};
    auto result = std::dynamic_pointer_cast<FullColumn<double>>(weights->dot(series));
    ASSERT_TRUE(result);
    EXPECT_EQ(*result, expected);
    DifferenceOperator difference;
    difference.operatorMatrix = FullMatrix<double>::With({{1, 0}, {2, -2}});
    auto derivative = difference.derivativewith(1, series);
    ASSERT_EQ(typeid(*derivative), typeid(FullColumn<double>));
    EXPECT_EQ(*derivative, expected);
    derivative->at(0) = 0;
    EXPECT_EQ(series->front()->at(0), 4);
}

TEST(ArrayBoundaryContract, StableDifferencesReturnColumnsForQuadraticMotion) {
    // Sample (t^2, 3t + 1) at t = 2, 1, 0 with unit spacing.
    auto present = std::make_shared<FullColumn<double>>(ListD{4, 7});
    auto past = std::make_shared<std::vector<FColDsptr>>();
    past->push_back(std::make_shared<FullColumn<double>>(ListD{1, 4}));
    past->push_back(std::make_shared<FullColumn<double>>(ListD{0, 1}));
    auto rates = std::make_shared<std::vector<FColDsptr>>();
    rates->push_back(std::make_shared<FullColumn<double>>(ListD{2, 3}));

    auto backward = StableBackwardDifference::With();
    backward->order = 2;
    backward->operatorMatrix = FullMatrix<double>::With({{-2, 0.5}, {-2, 1}});
    auto starting = StableStartingBDF::With();
    starting->order = 2;
    starting->operatorMatrix = FullMatrix<double>::With({{-2, -1}, {-2, -2}});
    for (size_t order : {1u, 2u}) {
        const auto expected = order == 1 ? FullColumn<double>{4, 3} : FullColumn<double>{2, 0};
        auto bdf = backward->derivativepresentpast(order, present, past);
        auto start = starting->derivativepresentpastpresentDerivativepastDerivative(
            order, present, past, nullptr, rates);
        ASSERT_EQ(typeid(*bdf), typeid(FullColumn<double>));
        ASSERT_EQ(typeid(*start), typeid(FullColumn<double>));
        EXPECT_EQ(*bdf, expected);
        EXPECT_EQ(*start, expected);
    }
}

TEST(ArrayBoundaryContract, DerivedProductsRespectDimensionsAndEmptyShapes) {
    FullColumn<double> column{1, 2};
    auto longer = std::make_shared<FullColumn<double>>(ListD{2, 3, 4});
    EXPECT_THROW(column.dot(longer), SimulationStoppingError);
    EXPECT_THROW(column.transposeTimesFullColumn(longer), SimulationStoppingError);
    EXPECT_THROW(longer->dot(FullColumn<double>::With(2)), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(column.dot(std::make_shared<FullColumn<double>>(ListD{3, -5})), -7);
    FullColumn<double> empty;
    FullRow<double> emptyRow;
    auto row = longer->transpose();
    EXPECT_EQ(empty.timesFullRowtimes(row, 2)->ncol(), 3u);
    EXPECT_EQ(emptyRow.transposeTimesFullRow(row)->ncol(), 3u);
    EXPECT_EQ(FullMatrix<double>::colTimesRowTimesScalar(empty.copy(), row, 2)->ncol(), 3u);
    auto sparseRow = std::make_shared<SparseRow<double>>(5);
    sparseRow->atiput(3, -2);
    EXPECT_EQ(SparseMatrix<double>::colTimesRowTimesScalar(empty.copy(), sparseRow, 2)->ncol(), 5u);
    auto outer = SparseMatrix<double>::colTimesRowTimesScalar(column.copy(), sparseRow, 3);
    EXPECT_EQ(outer->at(1)->at(3), -12);
    EXPECT_EQ(outer->at(1)->size(), 1u);
    EXPECT_THROW(row->timesTransposeFullMatrix(FullMatrix<double>::With(0, 2)), SimulationStoppingError);
    EXPECT_TRUE(row->timesTransposeFullMatrix(FullMatrix<double>::With(0, 3))->empty());
    auto rectangle = FullMatrix<double>::With({{1, 2, 3}, {3, 0, -1}});
    EXPECT_EQ(*row->timesTransposeFullMatrix(rectangle), (FullRow<double>{20, 2}));
    DiagonalMatrix<double> diagonal{1, 2};
    rectangle->at(1)->pop_back();
    EXPECT_THROW(diagonal.timesFullMatrix(rectangle), SimulationStoppingError);
    rectangle->at(1).reset();
    EXPECT_THROW(diagonal.timesFullMatrix(rectangle), SimulationStoppingError);
}

TEST(ArrayBoundaryContract, CrossProductsCheckThreeDimensionalOperandsInRelease) {
    FullColumn<double> axis{0, 0, 1};
    EXPECT_THROW(axis.cross(nullptr), SimulationStoppingError);
    EXPECT_THROW(FullMatrix<double>::tildeMatrix(nullptr), SimulationStoppingError);
    EXPECT_THROW(axis.cross(FullColumn<double>::With(4)), SimulationStoppingError);
    EXPECT_THROW(axis.crossMatrix(FullMatrix<double>::With(2, 0)), SimulationStoppingError);
    auto matrix = FullMatrix<double>::With({{2, 3}, {4, -1}, {5, 6}});
    auto result = axis.crossMatrix(matrix);
    EXPECT_EQ(*result->at(0), (FullRow<double>{-4, 1}));
    EXPECT_EQ(*result->at(1), (FullRow<double>{2, 3}));
    EXPECT_EQ(*result->at(2), (FullRow<double>{0, 0}));
    auto reverse = matrix->cross(axis.copy());
    EXPECT_EQ(*reverse->at(0), (FullRow<double>{4, -1}));
    EXPECT_EQ(*reverse->at(1), (FullRow<double>{-2, -3}));
    EXPECT_THROW(matrix->cross(nullptr), SimulationStoppingError);
    matrix->at(2).reset();
    EXPECT_THROW(axis.crossMatrix(matrix), SimulationStoppingError);
    EXPECT_THROW(matrix->cross(axis.copy()), SimulationStoppingError);
    EXPECT_THROW(matrix->timesFullColumn(FullColumn<double>::With(2)), SimulationStoppingError);
    EXPECT_THROW(matrix->timesFullMatrix(FullMatrix<double>::With(2, 1)), SimulationStoppingError);
    EXPECT_THROW(matrix->timesTransposeFullMatrix(FullMatrix<double>::With(1, 2)), SimulationStoppingError);
}

TEST(ArrayBoundaryContract, ProductsRejectMalformedRightOperandsEvenWithNoOutputRows) {
    FullRow<double> row{2, -3};
    auto empty = FullMatrix<double>::With(0, 2);
    auto left = FullMatrix<double>::With({{2, -3}, {1, 5}});
    auto right = FullMatrix<double>::identitysptr(2);
    auto sparse = std::make_shared<SparseMatrix<double>>(2, 2);
    right->at(1)->resize(1);
    sparse->at(1)->n = 1;
    for (int pass = 0; pass < 2; ++pass) {
        EXPECT_THROW(row.timesFullMatrix(right), SimulationStoppingError);
        EXPECT_THROW(row.timesTransposeFullMatrix(right), SimulationStoppingError);
        EXPECT_THROW(row.timesSparseMatrix(sparse), SimulationStoppingError);
        for (const auto& input : {empty, left}) {
            EXPECT_THROW(input->timesFullMatrix(right), SimulationStoppingError);
            EXPECT_THROW(input->timesTransposeFullMatrix(right), SimulationStoppingError);
            EXPECT_THROW(input->timesSparseMatrix(sparse), SimulationStoppingError);
        }
        right->at(1).reset();
        sparse->at(1).reset();
    }
}

TEST(ArrayBoundaryContract, SharedInputRowsProduceIndependentDenseResults) {
    auto left = FullMatrix<double>::With({{2, -3}, {0, 0}});
    left->at(1) = left->at(0);
    auto right = FullMatrix<double>::With({{4, 1, 2}, {-1, 2, 5}});
    auto product = left->timesFullMatrix(right);
    auto transposedProduct = left->timesTransposeFullMatrix(right->transpose());
    EXPECT_EQ(product->to_CSV(), "11, -4, -11\n11, -4, -11\n");
    EXPECT_EQ(transposedProduct->to_CSV(), product->to_CSV());
    auto sum = left->plusFullMatrix(right);
    auto difference = left->minusFullMatrix(right);
    auto scaled = left->times(-2);
    EXPECT_EQ(sum->to_CSV(), "6, -2\n1, -1\n");
    EXPECT_EQ(difference->to_CSV(), "-2, -4\n3, -5\n");
    EXPECT_EQ(scaled->to_CSV(), "-4, 6\n-4, 6\n");
    for (const auto& result : {product, transposedProduct, sum, difference, scaled}) {
        EXPECT_NE(result->at(0), result->at(1));
        result->atijput(0, 0, 99);
    }
    EXPECT_EQ(left->to_CSV(), "2, -3\n2, -3\n");
    EXPECT_EQ(right->to_CSV(), "4, 1, 2\n-1, 2, 5\n");
}

TEST(ArrayBoundaryContract, SparseProductsRetainExplicitAndCancelledZeros) {
    auto left = FullMatrix<double>::With({{1, -1, 0}, {2, 3, 1}});
    auto right = std::make_shared<SparseMatrix<double>>(3, 5);
    right->at(0)->atiput(1, 3);
    right->at(0)->atiput(3, 0);
    right->at(1) = right->at(0);
    right->at(2)->atiput(4, -7);
    const auto product = left->timesSparseMatrix(right);
    const auto row = left->at(0)->timesSparseMatrix(right);
    for (const auto& zeros : {row, product->at(0)}) {
        EXPECT_EQ(zeros->n, 5u);
        ASSERT_EQ(zeros->size(), 3u);
        EXPECT_DOUBLE_EQ(zeros->at(1), 0);
        EXPECT_DOUBLE_EQ(zeros->at(3), 0);
        EXPECT_DOUBLE_EQ(zeros->at(4), 0);
    }
    EXPECT_EQ(product->at(1)->to_CSV(), "0, 15, 0, 0, -7\n");
    EXPECT_DOUBLE_EQ(right->at(0)->at(1), 3);
}

TEST(ArrayBoundaryContract, DenseTimesSparsePreservesShapeAndIndependentRows) {
    auto left = FullMatrix<double>::With({{1, 2, -1}, {0, -2, 3}});
    auto right = std::make_shared<SparseMatrix<double>>(3, 4);
    right->atijput(0, 0, 4);
    right->atijput(1, 2, 5);
    right->atijput(2, 0, -2);
    auto product = left->timesSparseMatrix(right);
    ASSERT_EQ(product->nrow(), 2u);
    ASSERT_EQ(product->ncol(), 4u);
    EXPECT_EQ(product->at(0)->at(0), 6);
    EXPECT_EQ(product->at(0)->at(2), 10);
    EXPECT_EQ(product->at(1)->at(0), -6);
    EXPECT_EQ(product->at(1)->at(2), -10);
    EXPECT_EQ(product->at(0)->size(), 2u);
    product->atijput(0, 0, 99);
    EXPECT_EQ(right->at(0)->at(0), 4);
    EXPECT_EQ(product->at(1)->at(0), -6);

    auto empty = FullMatrix<double>::With(0, 3);
    EXPECT_EQ(empty->timesSparseMatrix(right)->ncol(), 4u);
    auto zero = FullMatrix<double>::With(2, 0)->timesSparseMatrix(
        std::make_shared<SparseMatrix<double>>(0, 4));
    EXPECT_EQ(zero->ncol(), 4u);
    EXPECT_TRUE(zero->at(0)->empty());
    EXPECT_TRUE(zero->at(1)->empty());
    EXPECT_THROW(left->timesSparseMatrix(nullptr), SimulationStoppingError);
    EXPECT_THROW(FullMatrix<double>::With(2, 2)->timesSparseMatrix(right), SimulationStoppingError);
    EXPECT_THROW(FullMatrix<double>::With(2, 4)->timesSparseMatrix(right), SimulationStoppingError);
    (*right->at(2))[4] = 1;
    EXPECT_THROW(left->timesSparseMatrix(right), SimulationStoppingError);
    EXPECT_THROW(empty->timesSparseMatrix(right), SimulationStoppingError);
}

TEST(ArrayBoundaryContract, RotationConversionsRejectEveryNonfiniteEntry) {
    for (double bad : {std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::infinity()}) {
        for (size_t i=0; i<3; ++i) for (size_t j=0; j<3; ++j) {
            auto matrix=FullMatrix<double>::identitysptr(3);
            matrix->atijput(i,j,bad);
            EXPECT_THROW(matrix->bryantAngles(),SimulationStoppingError);
            EXPECT_THROW(matrix->eulerAngles(),SimulationStoppingError);
            EXPECT_THROW(matrix->eulerAngleszxz(),SimulationStoppingError);
            EXPECT_THROW(matrix->asEulerParameters(),SimulationStoppingError);
        }
    }
}

TEST(ArrayBoundaryContract, QuaternionConstructionRejectsWrongDimensionsBeforeAllocation) {
    for (size_t count : {size_t(0),size_t(3),size_t(5),std::numeric_limits<size_t>::max()}) {
        EXPECT_THROW(static_cast<void>(EulerParameters<double>(count)),SimulationStoppingError);
        EXPECT_THROW(EulerParametersDot<double>(count,0),SimulationStoppingError);
        EXPECT_THROW(EulerParametersDDot<double>::With(count),SimulationStoppingError);
    }
    EXPECT_THROW((EulerParameters<double>{0,0,0,1,1}),SimulationStoppingError);
    EXPECT_THROW((EulerParametersDot<double>{0,0,0}),SimulationStoppingError);
    EXPECT_THROW((EulerParametersDDot<double>{0,0,0,0,0}),SimulationStoppingError);
}

TEST(ArrayBoundaryContract, QuaternionHessianActsOnEveryColumnOfRectangularInputs) {
    // Polarize A(q)v = (w^2 - r.r)v + 2r(r.v) + 2w(r cross v), q = (r,w).
    using Vector = std::array<double, 3>;
    using Quaternion = std::array<double, 4>;
    const auto rotate = [](Quaternion q, Vector v) {
        const auto [x,y,z,w] = q;
        const double scale = w*w - x*x - y*y - z*z;
        const double along = 2*(x*v[0] + y*v[1] + z*v[2]);
        return Vector{scale*v[0] + along*x + 2*w*(y*v[2] - z*v[1]),
                      scale*v[1] + along*y + 2*w*(z*v[0] - x*v[2]),
                      scale*v[2] + along*z + 2*w*(x*v[1] - y*v[0])};
    };
    using Parameters = EulerParameters<double>;
    for (size_t width : {0u, 1u, 2u, 3u, 5u}) {
        auto input = FullMatrix<double>::With(3, width);
        for (size_t k = 0; k < width; ++k) {
            input->atijput(0, k, k + 1.0);
            input->atijput(1, k, -2.0*k - 3.0);
            input->atijput(2, k, 5.0 - k);
        }
        auto blocks = Parameters::ppApEpEtimesMatrix(input);
        ASSERT_EQ(blocks->nrow(), 4u);
        ASSERT_EQ(blocks->ncol(), 4u);
        for (size_t i = 0; i < 4; ++i) for (size_t j = 0; j < 4; ++j) {
            auto block = blocks->atij(i,j);
            ASSERT_EQ(block->nrow(), 3u);
            ASSERT_EQ(block->numberOfElements(), 3*width);
            Quaternion a{}, b{}, both{};
            a[i] = b[j] = 1;
            ++both[i]; ++both[j];
            for (size_t k = 0; k < width; ++k) {
                Vector v{input->atij(0,k), input->atij(1,k), input->atij(2,k)};
                auto column = Parameters::ppApEpEtimesColumn(input->column(k))->atij(i,j);
                auto first = rotate(a,v), second = rotate(b,v), total = rotate(both,v);
                for (size_t r = 0; r < 3; ++r) {
                    const auto expected = total[r] - first[r] - second[r];
                    EXPECT_DOUBLE_EQ(block->atij(r,k), expected);
                    EXPECT_DOUBLE_EQ(column->at(r), expected);
                }
            }
        }
    }
}

TEST(ArrayBoundaryContract, QuaternionContractionsRequireTheCorrectInputSpace) {
    using Q = EulerParameters<double>;
    using Rate = EulerParametersDot<double>;
    auto q = Q::With({0,0,0,1});
    for (auto bad : {FColDsptr{}, FullColumn<double>::With(2), FullColumn<double>::With(4)}) {
        EXPECT_THROW(Q::ppApEpEtimesColumn(bad), SimulationStoppingError);
        EXPECT_THROW(Q::pBTpEtimesColumn(bad), SimulationStoppingError);
        EXPECT_THROW(Q::pCTpEtimesColumn(bad), SimulationStoppingError);
        EXPECT_THROW(Rate::FromqEOpAndOmegaOpO(q, bad), SimulationStoppingError);
    }
    for (auto bad : {FColDsptr{}, FullColumn<double>::With(3), FullColumn<double>::With(5)}) {
        EXPECT_THROW(Q::pBpEtimesColumn(bad), SimulationStoppingError);
        EXPECT_THROW(Q::pBpEtimesColumn(bad.get()), SimulationStoppingError);
        EXPECT_THROW(Q::pCpEtimesColumn(bad), SimulationStoppingError);
    }
    auto omega = std::make_shared<FullColumn<double>>(ListD{2,-4,6});
    EXPECT_THROW(Rate::FromqEOpAndOmegaOpO(nullptr, omega), SimulationStoppingError);
    auto rate = Rate::FromqEOpAndOmegaOpO(q, omega);
    EXPECT_EQ(*rate->copyComponents(), (FullColumn<double>{1,-2,3,0}));
    EXPECT_EQ(*rate->omeOpO(), *omega);
    for (auto bad : {FMatDsptr{}, FullMatrix<double>::With(2,3), FullMatrix<double>::With(4,3),
                     FullMatrix<double>::With(3), FullMatrix<double>::With({{1,2},{3,4},{5}})}) {
        EXPECT_THROW(Q::ppApEpEtimesMatrix(bad), SimulationStoppingError);
    }
}

TEST(ArrayBoundaryContract, QuaternionRateJacobiansMatchWorldAndLocalCrossProducts) {
    // B(q)d = w*u - s*r + r cross u, C(q)d reverses the cross product.
    // Here q=(r,w) and d=(u,s). Test every basis direction of q and
    // the transposed contractions against the corresponding scalar products.
    using Q = EulerParameters<double>;
    using Vector = std::array<double, 3>;
    auto d = std::make_shared<FullColumn<double>>(ListD{2,-3,4,5});
    auto v = std::make_shared<FullColumn<double>>(ListD{7,8,-9});
    for (int sign : {1, -1}) {
        auto direct = sign == 1 ? Q::pBpEtimesColumn(d) : Q::pCpEtimesColumn(d);
        auto transposed = sign == 1 ? Q::pBTpEtimesColumn(v) : Q::pCTpEtimesColumn(v);
        for (size_t j = 0; j < 4; ++j) {
            std::array<double,4> q{};
            q[j] = 1;
            const auto [x,y,z,w] = q;
            const auto apply = [&](double a, double b, double c, double s) {
                return Vector{w*a-s*x+sign*(y*c-z*b), w*b-s*y+sign*(z*a-x*c),
                              w*c-s*z+sign*(x*b-y*a)};
            };
            auto expected = apply(2,-3,4,5);
            for (size_t i = 0; i < 3; ++i)
                EXPECT_DOUBLE_EQ(direct->atij(i,j), expected[i]);
            for (size_t i = 0; i < 4; ++i) {
                auto basis = apply(i == 0, i == 1, i == 2, i == 3);
                EXPECT_DOUBLE_EQ(transposed->atij(i,j), 7*basis[0]+8*basis[1]-9*basis[2]);
            }
        }
    }
}

template<class Euler> void rejectsResizedCalculation(std::shared_ptr<Euler> object, size_t count) {
    // Deliberately bypass Euler interfaces through the existing public vector base.
    std::vector<double>& storage=*object;
    for (auto size : {count-1,count+1}) {
        storage.resize(size);
        EXPECT_THROW(object->calc(),SimulationStoppingError);
    }
}

TEST(ArrayBoundaryContract, AllEulerCalculationsRejectResizedStorage) {
    rejectsResizedCalculation(EulerAngles<double>::With(),3);
    rejectsResizedCalculation(EulerAnglesDot<double>::With(),3);
    rejectsResizedCalculation(EulerAnglesDDot<double>::With(),3);
    rejectsResizedCalculation(EulerAngleszxz<double>::With(),3);
    rejectsResizedCalculation(EulerAngleszxzDot<double>::With(),3);
    rejectsResizedCalculation(EulerAngleszxzDDot<double>::With(),3);
    rejectsResizedCalculation(EulerParameters<double>::With(),4);
    rejectsResizedCalculation(EulerParametersDot<double>::With(4),4);
    rejectsResizedCalculation(EulerParametersDDot<double>::With(),4);
    auto q=EulerParameters<double>::With({0,0,0,1});
    q->push_back(1);
    EXPECT_THROW(q->conditionSelf(),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(q->at(3),1);
    q->pop_back(); q->conditionSelf(); q->calc();
    EXPECT_DOUBLE_EQ(q->aA->atij(0,0),1);
}

TEST(ArrayBoundaryContract, EulerCalculationsRejectInvalidDependencies) {
    EXPECT_THROW(EulerAnglesDot<double>::With()->calc(),SimulationStoppingError);
    EXPECT_THROW(EulerAnglesDDot<double>::With()->calc(),SimulationStoppingError);
    EXPECT_THROW(EulerParametersDot<double>::With(4)->calc(),SimulationStoppingError);
    EXPECT_THROW(EulerParametersDDot<double>::With()->calc(),SimulationStoppingError);
    EXPECT_THROW(EulerParametersDDot<double>::With()->alpOpO(),SimulationStoppingError);
    EXPECT_THROW(EulerAngleszxzDot<double>::With()->calc(),SimulationStoppingError);
    EXPECT_THROW(EulerAngleszxzDDot<double>::With()->calc(),SimulationStoppingError);
}

TEST(ArrayBoundaryContract, EulerOrderAndExpressionsAreCheckedBeforeReplacingRotations) {
    struct Probe : Constant {
        Probe() : Constant(0) {}
        size_t reads = 0, differentiations = 0;
        double value = 0;
        double getValue() override { ++reads; return value; }
        Symsptr differentiateWRT(Symsptr) override { ++differentiations; return Constant::With(0); }
    };
    auto probe = std::make_shared<Probe>();
    auto angles = EulerAngles<Symsptr>::With(3, probe);
    angles->calc();
    auto orientation = angles->aA;
    auto elementary = angles->cA;
    probe->reads = 0;
    angles->axisOrder.reset();
    EXPECT_THROW(angles->calc(), SimulationStoppingError);
    for (auto order : {std::vector<size_t>{1,2}, {1,2,3,1}, {1,0,2}, {1,2,4}}) {
        angles->axisOrder = std::make_shared<std::vector<size_t>>(order);
        EXPECT_THROW(angles->calc(), SimulationStoppingError);
    }
    angles->setRotOrder(3,1,3);
    angles->at(2).reset();
    auto time = std::make_shared<SymTime>();
    EXPECT_THROW(angles->calc(), SimulationStoppingError);
    EXPECT_THROW(angles->differentiateWRT(time), SimulationStoppingError);
    EXPECT_EQ(probe->reads, 0u);
    EXPECT_EQ(probe->differentiations, 0u);
    angles->at(2) = probe;
    probe->value = std::numeric_limits<double>::infinity();
    EXPECT_THROW(angles->calc(), SimulationStoppingError);
    EXPECT_EQ(angles->aA, orientation);
    EXPECT_EQ(angles->cA, elementary);
    probe->value = 0;
    angles->calc();
    EXPECT_DOUBLE_EQ(angles->aA->atij(0,0), 1);
    auto rate = angles->differentiateWRT(time);
    rate->at(0) = probe;
    rate->at(2).reset();
    EXPECT_THROW(rate->calc(), SimulationStoppingError);
    EXPECT_THROW(rate->differentiateWRT(time), SimulationStoppingError);
    EXPECT_EQ(probe->differentiations, 3u);
    rate->at(2) = Constant::With(0);
    auto acceleration = rate->differentiateWRT(time);
    acceleration->at(1).reset();
    EXPECT_THROW(acceleration->calc(), SimulationStoppingError);
    acceleration->at(1) = Constant::With(0);
    acceleration->calc();
    EXPECT_TRUE(acceleration->alpF->isZero());
}

TEST(ArrayBoundaryContract, QuaternionDiagonalsPreserveNearlyCancellingSquares) {
    // Adjacent binary64 values around sqrt(1/2). The exact square difference
    // lies halfway between two doubles. The lower significand is even.
    constexpr double hi = 0x1.6a09e667f3bcdp-1;
    constexpr double lo = 0x1.6a09e667f3bccp-1;
    constexpr double difference = 0x1.6a09e667f3bccp-53;
    for (size_t i = 0; i < 4; ++i) {
        for (size_t j = 0; j < 4; ++j) {
            if (i == j) continue;
            for (double sign : {-1.0, 1.0}) {
                std::array<double, 4> q{};
                q[i] = hi;
                q[j] = sign * lo;
                auto rotation = EulerParameters<double>::With({q[0], q[1], q[2], q[3]});
                rotation->calcABC();
                for (size_t k = 0; k < 3; ++k) {
                    const bool positiveHi = i == k || i == 3;
                    const bool positiveLo = j == k || j == 3;
                    const double magnitude = positiveHi == positiveLo ? 1.0 : difference;
                    EXPECT_EQ(positiveHi ? magnitude : -magnitude, rotation->aA->atij(k, k))
                        << "indices " << i << ", " << j << ", sign " << sign << ", axis " << k;
                }
            }
        }
    }
}

TEST(ArrayBoundaryContract, QuaternionDiagonalsRetainNonUnitScaling) {
    auto rotation = EulerParameters<double>::With({1, -2, 3, -4});
    rotation->calcABC();
    // Squared length 30. Each diagonal is twice the sum of its two
    // positive squares minus the full squared length.
    EXPECT_EQ(4.0, rotation->aA->atij(0, 0));
    EXPECT_EQ(10.0, rotation->aA->atij(1, 1));
    EXPECT_EQ(20.0, rotation->aA->atij(2, 2));
}

TEST(ArrayBoundaryContract, QuaternionCacheFailuresPreserveEarlierBlocksAndAllowRepair) {
    auto q = EulerParameters<double>::With({0,0,0,1});
    q->calc();
    q->at(0) = 0.5;
    q->pApE->at(3)->at(2).reset();
    EXPECT_THROW(q->calc(), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(q->aB->atij(0,3), 0);
    EXPECT_THROW(q->calcpApE(), SimulationStoppingError);
    q->initialize();
    q->aC->at(2) = q->aC->at(1);
    EXPECT_THROW(q->calcABC(), SimulationStoppingError);
    q->initialize();
    q->calc();
    EXPECT_DOUBLE_EQ(q->aB->atij(0,3), -0.5);
    auto rate = EulerParametersDot<double>::With(4);
    rate->qE = q;
    rate->at(3) = 2;
    rate->pAdotpE->at(3).reset();
    EXPECT_THROW(rate->calc(), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(rate->aBdot->atij(0,0), 0);
    rate->initialize();
    rate->calc();
    auto acceleration = EulerParametersDDot<double>::With();
    acceleration->qEdot = rate;
    rate->aBdot.reset();
    EXPECT_THROW(acceleration->calc(), SimulationStoppingError);
    EXPECT_THROW(acceleration->alpOpO(), SimulationStoppingError);
    rate->initialize();
    rate->calc();
    acceleration->calc();
    EXPECT_TRUE(acceleration->alpOpO()->isZero());
}

TEST(ArrayBoundaryContract, UninitializedAndNonfiniteEulerObjectsRejectCalculation) {
    EulerAngles<double> angles;
    EXPECT_THROW(angles.calc(), SimulationStoppingError);
    angles.initialize();
    angles.calc();
    EulerParameters<double> q{1,2,3,4};
    EXPECT_THROW(q.calc(), SimulationStoppingError);
    q.initialize();
    q.calc();
    for (double bad : {std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::infinity()}) {
        q.at(3) = bad;
        EXPECT_THROW(q.conditionSelf(), SimulationStoppingError);
        EXPECT_DOUBLE_EQ(q.at(0), 1);
        EXPECT_THROW(q.calc(), SimulationStoppingError);
        angles.at(2) = bad;
        EXPECT_THROW(angles.calc(), SimulationStoppingError);
    }
    auto zxz = std::make_shared<EulerAngleszxz<double>>();
    EXPECT_THROW(zxz->calc(), SimulationStoppingError);
    zxz->initialize();
    zxz->calc();
    auto rate = EulerAngleszxzDot<double>::With();
    rate->phiThePsi = zxz;
    rate->psiAdot->at(2)->pop_back();
    EXPECT_THROW(rate->calc(), SimulationStoppingError);
    rate->initialize();
    rate->calc();
    auto acceleration = EulerAngleszxzDDot<double>::With();
    acceleration->phiThePsiDot = rate;
    acceleration->theAddot.reset();
    EXPECT_THROW(acceleration->calc(), SimulationStoppingError);
    acceleration->initialize();
    acceleration->calc();
    EXPECT_TRUE(acceleration->aAddot->isZero());
}

TEST(ArrayBoundaryContract, SparseWritesAndSumsRespectLogicalDimensions) {
    auto row=std::make_shared<SparseRow<double>>(2);
    EXPECT_THROW(row->atiput(2,7),SimulationStoppingError);
    EXPECT_THROW(row->atiplusNumber(7,3),SimulationStoppingError);
    EXPECT_THROW(row->atiminusNumber(std::numeric_limits<size_t>::max(),3),SimulationStoppingError);
    EXPECT_THROW(row->atiplusFullRow(1,FullRow<double>::With(2,9)),SimulationStoppingError);
    EXPECT_TRUE(row->empty());
    auto other=std::make_shared<SparseRow<double>>(4); other->atiput(3,5);
    EXPECT_THROW(row->plusSparseRow(other),SimulationStoppingError);
    other->n=2; // Simulate corruption through public storage.
    EXPECT_THROW(row->plusSparseRow(other),SimulationStoppingError);
    row->atiput(1,3);
    auto sum=row->plusSparseRow(row);
    EXPECT_EQ(sum->n,2); EXPECT_DOUBLE_EQ(sum->at(1),6);
    EXPECT_DOUBLE_EQ(row->at(1),3);
}

TEST(ArrayBoundaryContract, ProductDimensionsAreIndependentOfStoredZeros) {
    auto shortColumn=FullColumn<double>::With(1,3);
    auto longColumn=FullColumn<double>::With(3,3);
    FullRow<double> row{1,2}; FullVector<double> vector{1,2};
    EXPECT_THROW(row.timesFullColumn(longColumn),SimulationStoppingError);
    EXPECT_THROW(vector.dot(shortColumn),SimulationStoppingError);
    EXPECT_THROW(row.dot(longColumn),SimulationStoppingError);
    EXPECT_THROW(row.timesFullMatrix(FullMatrix<double>::With(3,2)),SimulationStoppingError);
    DiagonalMatrix<double> diagonal{2,3};
    EXPECT_THROW(diagonal.timesFullColumn(longColumn),SimulationStoppingError);
    EXPECT_THROW(diagonal.timesFullMatrix(FullMatrix<double>::With(3,2)),SimulationStoppingError);
    auto sparse=std::make_shared<SparseMatrix<double>>(2,4); sparse->atijput(0,0,2);
    EXPECT_THROW(sparse->timesFullColumn(shortColumn),SimulationStoppingError);
    EXPECT_THROW(sparse->at(0)->timesFullColumn(shortColumn),SimulationStoppingError);
    EXPECT_THROW(FullMatrix<double>::With(0,4)->timesFullColumn(shortColumn),SimulationStoppingError);
    auto compatible=FullColumn<double>::With(4,3);
    auto result=sparse->timesFullColumn(compatible);
    EXPECT_DOUBLE_EQ(result->at(0),6); EXPECT_DOUBLE_EQ(result->at(1),0);
    auto rectangle=FullMatrix<double>::With({{3,4,5},{6,7,8}});
    auto product=row.timesFullMatrix(rectangle);
    EXPECT_EQ(*product,(std::vector<double>{15,18,21}));
}

TEST(ArrayBoundaryContract, EmptyProductsAndMatrixShapesHaveDefinedResults) {
    FullRow<double> row;
    EXPECT_DOUBLE_EQ(row.timesFullColumn(FullColumn<double>::With()),0);
    auto matrix=FullMatrix<double>::With(0,3);
    EXPECT_EQ(matrix->ncol(),3); EXPECT_EQ(matrix->numberOfElements(),0);
    EXPECT_TRUE(std::isnan(matrix->rootMeanSquare()));
    auto transpose=matrix->transpose();
    EXPECT_EQ(transpose->nrow(),3); EXPECT_EQ(transpose->ncol(),0);
    EXPECT_EQ(transpose->transpose()->ncol(),3);
    EXPECT_EQ(matrix->copy()->ncol(),3);
    EXPECT_EQ(matrix->times(2)->ncol(),3);
    EXPECT_EQ(row.timesFullMatrix(matrix)->size(),3);
    auto product=transpose->timesFullMatrix(matrix);
    EXPECT_EQ(product->nrow(),3); EXPECT_EQ(product->ncol(),3);
    EXPECT_TRUE(product->isZero());
    auto sparse=std::make_shared<SparseMatrix<double>>(0,4);
    EXPECT_EQ(sparse->ncol(),4); EXPECT_EQ(sparse->numberOfElements(),0);
    EXPECT_TRUE(std::isnan(sparse->rootMeanSquare()));
    EXPECT_EQ(sparse->clonesptr()->ncol(),4);
    EXPECT_EQ(row.timesSparseMatrix(sparse)->n,4);
}

TEST(ArrayBoundaryContract, TolerantOrderingValidatesAllComponentsAndTolerance) {
    FullVector<double> empty;
    EXPECT_TRUE(empty.isIncreasingIfExceptionsAreLessThan(0));
    EXPECT_TRUE(empty.isDecreasingIfExceptionsAreLessThan(0));
    FullVector<double> values{2,std::numeric_limits<double>::quiet_NaN(),1};
    EXPECT_THROW(values.isIncreasingIfExceptionsAreLessThan(0),SimulationStoppingError);
    EXPECT_THROW(values.isDecreasingIfExceptionsAreLessThan(0),SimulationStoppingError);
    for (double bad : {-1.0,std::numeric_limits<double>::quiet_NaN(),std::numeric_limits<double>::infinity()}) {
        EXPECT_THROW(empty.isIncreasingIfExceptionsAreLessThan(bad),SimulationStoppingError);
        EXPECT_THROW(empty.isDecreasingIfExceptionsAreLessThan(bad),SimulationStoppingError);
    }
    FullVector<double> increasing{1,0.995,2};
    EXPECT_TRUE(increasing.isIncreasingIfExceptionsAreLessThan(.01));
    EXPECT_FALSE(increasing.isIncreasingIfExceptionsAreLessThan(.001));
}

TEST(ArrayBoundaryContract, OrderingChecksExactGapsAndAllNaNs) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    FullVector<double> unordered{2, 1, nan};
    EXPECT_THROW(unordered.isIncreasing(), SimulationStoppingError);
    FullVector<double> singleton{nan};
    EXPECT_THROW(singleton.isIncreasing(), SimulationStoppingError);
    const double inf = std::numeric_limits<double>::infinity();
    FullVector<double> sorted{-inf, 1, 1, inf, inf};
    EXPECT_TRUE(sorted.isIncreasing());
    EXPECT_TRUE(sorted.isIncreasingIfExceptionsAreLessThan(0));
    EXPECT_FALSE(sorted.isDecreasingIfExceptionsAreLessThan(std::numeric_limits<double>::max()));

    const double eps = std::numeric_limits<double>::epsilon();
    FullVector<double> down{1 + eps, 1}, up{1, 1 + eps};
    EXPECT_FALSE(down.isIncreasingIfExceptionsAreLessThan(0.75 * eps));
    EXPECT_FALSE(up.isDecreasingIfExceptionsAreLessThan(0.75 * eps));
    EXPECT_TRUE(down.isIncreasingIfExceptionsAreLessThan(eps));
    EXPECT_TRUE(up.isDecreasingIfExceptionsAreLessThan(eps));
    const double largest = std::numeric_limits<double>::max();
    FullVector<double> acrossZero{largest, -1};
    EXPECT_FALSE(acrossZero.isIncreasingIfExceptionsAreLessThan(largest));
    FullVector<double> equalGap{largest / 2, -largest / 2};
    EXPECT_TRUE(equalGap.isIncreasingIfExceptionsAreLessThan(largest));
}

TEST(ArrayBoundaryContract, EmptyBlocksRespectBothLogicalDimensions) {
    auto wide = std::make_shared<FullMatrix<double>>(0, 3);
    auto tall = std::make_shared<FullMatrix<double>>(3, 0);
    auto sparseWide = std::make_shared<SparseMatrix<double>>(0, 3);
    EXPECT_TRUE(wide->column(2)->empty());
    EXPECT_THROW(wide->column(3), std::out_of_range);
    EXPECT_THROW(tall->column(0), std::out_of_range);
    EXPECT_NO_THROW(wide->atijplusFullMatrix(0, 0, wide));
    EXPECT_THROW(wide->atijplusFullMatrix(0, 1, wide), SimulationStoppingError);
    EXPECT_THROW(wide->atijplusFullMatrix(1, 0, wide), SimulationStoppingError);
    SparseMatrix<double> dest(3, 4);
    EXPECT_NO_THROW(dest.atijplusFullMatrix(3, 1, wide));
    EXPECT_NO_THROW(dest.atijplusSparseMatrix(3, 1, sparseWide));
    EXPECT_NO_THROW(dest.atijplusTransposeFullMatrix(0, 4, wide));
    EXPECT_NO_THROW(dest.atijplusTransposeFullMatrix(3, 1, tall));
    EXPECT_THROW(dest.atijplusFullMatrix(3, 2, wide), SimulationStoppingError);
    EXPECT_THROW(dest.atijplusSparseMatrix(3, 2, sparseWide), SimulationStoppingError);
    EXPECT_THROW(dest.atijplusTransposeFullMatrix(1, 0, wide), SimulationStoppingError);
    EXPECT_THROW(dest.atijminusTransposeFullMatrix(0, 5, wide), SimulationStoppingError);
    EXPECT_THROW(dest.atijplusFullMatrix(0, std::numeric_limits<size_t>::max(), wide),
                 SimulationStoppingError);
    EXPECT_TRUE(dest.isZero());
}

TEST(ArrayBoundaryContract, DiagonalIdentitiesAddAndSubtractUnitEntries) {
    using Identity = const std::shared_ptr<const DiagonalMatrix<double>>;
    static_assert(std::is_same_v<decltype(DiagonalMatrix<double>::Identity3by3), Identity>);
    static_assert(std::is_same_v<decltype(DiagonalMatrix<double>::Identity4by4), Identity>);
    for (size_t n : {3, 4}) {
        auto id = n == 3 ? DiagonalMatrix<double>::Identity3by3 : DiagonalMatrix<double>::Identity4by4;
        static_assert(!std::is_assignable_v<decltype(id->at(0)), double>);
        ASSERT_TRUE(id);
        ASSERT_EQ(id->size(), n);
        SparseMatrix<double> matrix(n, n);
        matrix.atijplusDiagonalMatrix(0, 0, id);
        for (size_t i = 0; i < n; ++i) EXPECT_DOUBLE_EQ(matrix.at(i)->at(i), 1);
        EXPECT_DOUBLE_EQ(matrix.sumOfSquares(), static_cast<double>(n));
        matrix.atijminusDiagonalMatrix(0, 0, id);
        EXPECT_TRUE(matrix.isZero());
        for (double value : *id) EXPECT_DOUBLE_EQ(value, 1);
    }
}

TEST(ArrayBoundaryContract, DiagonalIdentityProducesIndependentWritableResults) {
    const auto id = DiagonalMatrix<double>::Identity3by3;
    ASSERT_TRUE(id);
    EXPECT_EQ(id->nrow(), 3u);
    EXPECT_EQ(id->ncol(), 3u);
    EXPECT_EQ(id->numberOfElements(), 9u);
    EXPECT_DOUBLE_EQ(id->sumOfSquares(), 3);
    EXPECT_DOUBLE_EQ(id->maxMagnitude(), 1);
    EXPECT_DOUBLE_EQ(id->rootMeanSquare(), std::sqrt(1.0 / 3));
    EXPECT_FALSE(id->isZero());
    auto scaled = id->times(2);
    constexpr double tol = std::numeric_limits<double>::epsilon();
    EXPECT_TRUE(scaled->equaltol(2.0, tol));
    scaled->atiputDiagonalMatrix(0, id);
    EXPECT_TRUE(scaled->equaltol(id, tol));
    scaled->zeroSelf();
    EXPECT_TRUE(scaled->isZero());
    EXPECT_TRUE(id->equaltol(1.0, tol));
}

TEST(ArrayBoundaryContract, ReadOnlySourcesSupportCopiesAndCSV) {
    const auto identity = DiagonalMatrix<double>::Identity4by4;
    Array<double> target(5, -2);
    target.copyElementsFrom(identity);
    EXPECT_EQ(target.to_CSV(), "1, 1, 1, 1, -2\n");
    FullColumn<double> slice(2);
    slice.equalArrayAt(identity, 2);
    slice.at(0) = 7;
    EXPECT_EQ(slice.to_CSV(), "7, 1\n");
    EXPECT_EQ(identity->to_CSV(), "1, 1, 1, 1\n");
    EXPECT_THROW(slice.equalArrayAt(identity, 3), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(slice.at(0), 7);

    std::shared_ptr<const FullMatrix<double>> source = FullMatrix<double>::With({{1, 2}, {3, 4}});
    const Array<FRowDsptr>& dense = *source;
    EXPECT_EQ(dense.to_CSV(), "1, 2\n3, 4\n");
    FullMatrix<double> copy(2, 2);
    copy.copyValuesFrom(source);
    EXPECT_EQ(copy.to_CSV(), dense.to_CSV());
    EXPECT_NE(copy.at(0), source->at(0));

    SparseMatrix<double> matrix(1, 3);
    matrix.at(0)->atiput(1, 2.5);
    const Array<SpRowDsptr>& sparse = matrix;
    EXPECT_EQ(sparse.to_CSV(), "0, 2.5, 0\n");
    matrix.at(0)->emplace(3, 5);
    EXPECT_THROW(sparse.to_CSV(), SimulationStoppingError);
}

TEST(ArrayBoundaryContract, ComponentStorageDoesNotRequireStreamInsertion) {
    struct Record { int tag; };
    auto records = Array<Record>::With(2);
    records->atiput(0, Record{7});
    records->atiput(1, Record{9});
    FullRow<Record> row(2);
    row.copyElementsFrom(records);
    row.swapElems(0, 1);
    EXPECT_EQ(row.at(0).tag, 9);
    EXPECT_EQ(records->at(0).tag, 7);
    EXPECT_THROW(records->to_CSV(), SimulationStoppingError);
    std::ostringstream out;
    EXPECT_THROW(row.printOn(out), SimulationStoppingError);
    SparseVector<Record> sparse(3);
    sparse.atiput(1, Record{42});
    EXPECT_EQ(sparse.at(1).tag, 42);
    EXPECT_THROW(sparse.to_CSV(), SimulationStoppingError);
    EXPECT_THROW(sparse.printOn(out), SimulationStoppingError);
}

TEST(ArrayBoundaryContract, SparseDoubleIndicesCheckUnsignedConversionBoundary) {
    const double limit = std::ldexp(1.0, std::numeric_limits<size_t>::digits);
    for (double invalid : {limit, std::nextafter(limit, std::numeric_limits<double>::infinity()),
                           std::numeric_limits<double>::max(), std::numeric_limits<double>::quiet_NaN()}) {
        const ListListD entries{{invalid, 1}};
        EXPECT_THROW(SparseRow<double>{entries}, SimulationStoppingError);
    }
    const double valid = std::min(std::floor(std::nextafter(limit, 0.0)), limit - 2.0);
    SparseRow<double> row(ListListD{{valid, 7}});
    const auto index = static_cast<size_t>(valid);
    EXPECT_EQ(row.numberOfElements(), index + 1);
    EXPECT_DOUBLE_EQ(row.at(index), 7);
}

TEST(ArrayBoundaryContract, CSVValidatesBeforeOpeningAndReportsFileErrors) {
    namespace fs = std::filesystem;
    const auto dir = fs::path(::testing::TempDir()) /
        ("mbd-csv-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    ASSERT_TRUE(fs::create_directory(dir));
    const auto file = (dir / "values.csv").string();
    FullVector<double> values{1.5, 2};
    std::as_const(values).outputCSV(file);
    SparseRow<double> row(2);
    row.emplace(1, 3.5);
    std::as_const(row).appendCSV(file);
    FullMatrix<double> broken(1);
    Array<FRowDsptr>& base = broken;
    EXPECT_THROW(base.outputCSV(file), SimulationStoppingError);
    row.emplace(2, 4);
    EXPECT_THROW(row.outputCSV(file), SimulationStoppingError);
    EXPECT_THROW(values.appendCSV((dir / "missing" / "file").string()), SimulationStoppingError);
    EXPECT_THROW(values.outputCSV(dir.string()), SimulationStoppingError);
    {
        std::ifstream input(file);
        std::stringstream content;
        content << input.rdbuf();
        EXPECT_EQ(content.str(), "1.5, 2\n\n0, 3.5\n\n");
    }
    EXPECT_TRUE(fs::remove(file));
    EXPECT_TRUE(fs::remove(dir));
}

TEST(ArrayBoundaryContract, CSVKeepsDecimalPointsUnderCommaLocale) {
    struct Comma : std::numpunct<char> {
        char do_decimal_point() const override { return ','; }
    };
    struct RestoreLocale {
        std::locale original;
        ~RestoreLocale() { std::locale::global(original); }
    } restore;
    std::locale::global(std::locale(restore.original, new Comma));
    FullVector<double> values{1.5, 2};
    SparseRow<double> row(2);
    row.emplace(1, 3.5);
    EXPECT_EQ(values.to_CSV(), "1.5, 2\n");
    EXPECT_EQ(row.to_CSV(), "0, 3.5\n");
}

TEST(ArrayBoundaryContract, DenseConditioningRejectsNaNBeforeMutation) {
    const double invalid=std::numeric_limits<double>::quiet_NaN();
    FullVector<double> vector{1,invalid};
    EXPECT_THROW(vector.conditionSelfWithTol(2),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(vector.at(0),1); EXPECT_TRUE(std::isnan(vector.at(1)));
    FullVector<double> finite{1,3};
    EXPECT_THROW(finite.conditionSelfWithTol(invalid),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(finite.at(0),1);
    FullVector<double> empty;
    EXPECT_THROW(empty.conditionSelfWithTol(invalid),SimulationStoppingError);
    auto matrix=FullMatrix<double>::With({{1,2},{3,invalid}});
    EXPECT_THROW(matrix->conditionSelfWithTol(4),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(matrix->atij(0,0),1);
    finite.conditionSelfWithTol(2);
    EXPECT_DOUBLE_EQ(finite.at(0),0); EXPECT_DOUBLE_EQ(finite.at(1),3);
}

TEST(ArrayBoundaryContract, QuaternionAccelerationMatchesAnalyticSingleAxisMotion) {
    // theta(t)=0.4+0.7*t+0.3*t^2, evaluated at t=0.
    const double half=.2, speed=.7, acceleration=.6;
    auto q=EulerParameters<double>::With({0,0,std::sin(half),std::cos(half)}); q->calc();
    auto dot=EulerParametersDot<double>::With(4); dot->qE=q;
    dot->at(2)=.5*speed*std::cos(half); dot->at(3)=-.5*speed*std::sin(half); dot->calc();
    auto ddot=EulerParametersDDot<double>::With(); ddot->qEdot=dot;
    ddot->at(2)=.5*acceleration*std::cos(half)-.25*speed*speed*std::sin(half);
    ddot->at(3)=-.5*acceleration*std::sin(half)-.25*speed*speed*std::cos(half);
    ddot->calc();
    auto alpha=ddot->alpOpO(); ASSERT_TRUE(alpha);
    EXPECT_NEAR(alpha->at(0),0,1e-14); EXPECT_NEAR(alpha->at(1),0,1e-14);
    EXPECT_NEAR(alpha->at(2),acceleration,1e-14);
}

TEST(ArrayBoundaryContract, QuaternionAccelerationIncludesMovingAxisContribution) {
    // Differentiate q=qx(x(t))*qy(y(t)) analytically at a nonidentity orientation.
    const double x=.4,y=-.3,xd=.7,yd=-.2,xdd=.6,ydd=.5;
    const double sx=std::sin(x/2),cx=std::cos(x/2),sy=std::sin(y/2),cy=std::cos(y/2);
    const double components[]={sx*cy,cx*sy,sx*sy,cx*cy};
    const double px[]={.5*cx*cy,-.5*sx*sy,.5*cx*sy,-.5*sx*cy};
    const double py[]={-.5*sx*sy,.5*cx*cy,.5*sx*cy,-.5*cx*sy};
    const double pxy[]={-.25*cx*sy,-.25*sx*cy,.25*cx*cy,.25*sx*sy};
    auto q=EulerParameters<double>::With({components[0],components[1],components[2],components[3]}); q->calc();
    auto dot=EulerParametersDot<double>::With(4); dot->qE=q;
    auto ddot=EulerParametersDDot<double>::With(); ddot->qEdot=dot;
    for (size_t i=0; i<4; ++i) {
        dot->at(i)=px[i]*xd+py[i]*yd;
        ddot->at(i)=px[i]*xdd+py[i]*ydd-.25*components[i]*(xd*xd+yd*yd)+2*pxy[i]*xd*yd;
    }
    dot->calc(); ddot->calc();
    auto alpha=ddot->alpOpO();
    EXPECT_NEAR(alpha->at(0),xdd,1e-14);
    EXPECT_NEAR(alpha->at(1),ydd*std::cos(x)-yd*xd*std::sin(x),1e-14);
    EXPECT_NEAR(alpha->at(2),ydd*std::sin(x)+yd*xd*std::cos(x),1e-14);
}

TEST(ArrayBoundaryContract, EulerAccelerationMatchesIndependentMovingAxisFormula) {
    // R=Rx(x)*Ry(y), alpha_F=(xdd, ydd*cos(x)-yd*xd*sin(x),
    //                                  ydd*sin(x)+yd*xd*cos(x)).
    const double x=.4,y=-.3,xd=.7,yd=-.2,xdd=.6,ydd=.5;
    auto angles=EulerAngles<double>::With(); angles->at(0)=x; angles->at(1)=y;
    auto dot=EulerAnglesDot<double>::With(); dot->aEulerAngles=angles.get(); dot->at(0)=xd; dot->at(1)=yd;
    auto ddot=EulerAnglesDDot<double>::With(); ddot->aEulerAnglesDot=dot.get(); ddot->at(0)=xdd; ddot->at(1)=ydd;
    ddot->calc(); ASSERT_TRUE(ddot->alpF); ASSERT_TRUE(ddot->alpf);
    const double ay=ydd*std::cos(x)-yd*xd*std::sin(x);
    const double az=ydd*std::sin(x)+yd*xd*std::cos(x);
    EXPECT_NEAR(ddot->alpF->at(0),xdd,1e-13);
    EXPECT_NEAR(ddot->alpF->at(1),ay,1e-13); EXPECT_NEAR(ddot->alpF->at(2),az,1e-13);
    // A^T*alpha using elementary inverse rotations, independently of matrix methods.
    const double by=std::cos(x)*ay+std::sin(x)*az;
    const double bz=-std::sin(x)*ay+std::cos(x)*az;
    EXPECT_NEAR(ddot->alpf->at(0),std::cos(y)*xdd-std::sin(y)*bz,1e-13);
    EXPECT_NEAR(ddot->alpf->at(1),by,1e-13);
    EXPECT_NEAR(ddot->alpf->at(2),std::sin(y)*xdd+std::cos(y)*bz,1e-13);
}
