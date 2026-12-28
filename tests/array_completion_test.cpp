#include "pch.h"
#include "SparseMatrix.h"
#include "EulerParameters.h"
#include "EulerAngles.h"

#include <array>
#include <limits>
#include <numbers>
#include <sstream>
#include <type_traits>

using namespace MbD;

namespace {
    using Matrix3 = std::array<std::array<double, 3>, 3>;
    Matrix3 multiply(const Matrix3& a, const Matrix3& b) {
        Matrix3 result{};
        for (size_t i=0;i<3;++i) for (size_t j=0;j<3;++j)
            for (size_t k=0;k<3;++k) result[i][j] += a[i][k]*b[k][j];
        return result;
    }
    Matrix3 rotation(size_t axis, double angle) {
        const double c=std::cos(angle), s=std::sin(angle);
        if (axis==1) return {{{1,0,0},{0,c,-s},{0,s,c}}};
        if (axis==2) return {{{c,0,s},{0,1,0},{-s,0,c}}};
        return {{{c,-s,0},{s,c,0},{0,0,1}}};
    }
    FMatDsptr matrix(const Matrix3& values) {
        auto result=FullMatrix<double>::With(3,3);
        for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j) result->atijput(i,j,values[i][j]);
        return result;
    }
    void expectMatrix(const FMatDsptr& actual, const Matrix3& expected) {
        for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j)
            EXPECT_NEAR(actual->atij(i,j),expected[i][j],2e-12);
    }
    template<typename A>
    concept HasSquareAccumulation = requires(const A& a, detail::ScaledSumOfSquares& sum) { a.accumulateSquares(sum); };
    static_assert(HasSquareAccumulation<FullRow<double>>);
    static_assert(!HasSquareAccumulation<FullRow<size_t>>);
    static_assert(!HasSquareAccumulation<SparseRow<size_t>>);
    static_assert(std::has_virtual_destructor_v<SparseVector<double>>);
}

TEST(ArrayCompletionContract, NormsAndRmsHandleExtremeFiniteValues)
{
    for(double value : {1e200,1e-300}) {
        SCOPED_TRACE(value);
        FullVector<double> vector{value};
        DiagonalMatrix<double> diagonal{value,0};
        auto dense=FullMatrix<double>::With({{value,0},{0,0}});
        SparseMatrix<double> sparse(2,2); sparse.atijput(0,0,value);
        EXPECT_NEAR(vector.length()/value,1,2e-15);
        EXPECT_NEAR(vector.rootMeanSquare()/value,1,2e-15);
        EXPECT_NEAR(diagonal.rootMeanSquare()/(value/2),1,2e-15);
        EXPECT_NEAR(dense->rootMeanSquare()/(value/2),1,2e-15);
        EXPECT_NEAR(sparse.rootMeanSquare()/(value/2),1,2e-15);
    }
    for(double scale : {std::numeric_limits<double>::max(),std::numeric_limits<double>::denorm_min()}) {
        FullVector<double> vector{scale,scale,0};
        if (scale == std::numeric_limits<double>::max()) EXPECT_TRUE(std::isinf(vector.length()));
        else EXPECT_GT(vector.length(),0);
        vector.normalizeSelf();
        EXPECT_NEAR(vector.at(0),std::sqrt(0.5),2e-15);
        EXPECT_NEAR(vector.at(1),std::sqrt(0.5),2e-15);
        EXPECT_DOUBLE_EQ(vector.at(2),0);
    }
    EXPECT_TRUE(std::isnan(FullVector<double>{}.rootMeanSquare()));
    EXPECT_TRUE(std::isnan(DiagonalMatrix<double>{}.rootMeanSquare()));
    EXPECT_TRUE(std::isnan(SparseVector<double>(0).rootMeanSquare()));
}

TEST(ArrayCompletionContract, InvalidNormalizationDoesNotMutateValues)
{
    FullVector<double> zero{0,0};
    EXPECT_THROW(zero.normalizeSelf(),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(zero.at(0),0);
    for(double invalid : {std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}) {
        FullVector<double> vector{2,invalid};
        EXPECT_THROW(vector.normalizeSelf(),SimulationStoppingError);
        EXPECT_DOUBLE_EQ(vector.at(0),2);
        if(std::isnan(invalid)) EXPECT_TRUE(std::isnan(vector.at(1)));
        else EXPECT_EQ(vector.at(1),invalid);
    }
}

TEST(ArrayCompletionContract, EulerConversionsReconstructIndependentRotations)
{
    const double pi=std::numbers::pi;
    for(double x : {-0.7,0.2}) for(double y : {-2.1,-pi/2,-0.4,0.0,0.6,pi/2,2.1}) for(double z : {-0.9,0.8}) {
        SCOPED_TRACE(::testing::Message()<<"XYZ "<<x<<','<<y<<','<<z);
        const auto expected=multiply(multiply(rotation(1,x),rotation(2,y)),rotation(3,z));
        auto angles=matrix(expected)->eulerAngles();
        EXPECT_EQ(*angles->axisOrder,(std::vector<size_t>{1,2,3}));
        angles->calc(); expectMatrix(angles->aA,expected);
    }
    for(double phi : {-2.4,0.3,2.0}) for(double theta : {0.0,1e-13,0.4,2.1,pi-1e-13,pi}) for(double psi : {-2.2,0.5,2.6}) {
        SCOPED_TRACE(::testing::Message()<<"ZXZ "<<phi<<','<<theta<<','<<psi);
        const auto expected=multiply(multiply(rotation(3,phi),rotation(1,theta)),rotation(3,psi));
        auto angles=matrix(expected)->eulerAngleszxz();
        EXPECT_EQ(*angles->axisOrder,(std::vector<size_t>{3,1,3}));
        EXPECT_GE(angles->at(1),0); EXPECT_LE(angles->at(1),pi);
        angles->calc(); expectMatrix(angles->aA,expected);
    }
    auto pureZ=matrix(rotation(3,0.7))->eulerAngles();
    EXPECT_NEAR(pureZ->at(0),0,1e-15);
    EXPECT_NEAR(pureZ->at(1),0,1e-15);
    EXPECT_NEAR(pureZ->at(2),0.7,1e-15);
    auto invalid=FullMatrix<double>::With(2,2);
    EXPECT_THROW(invalid->eulerAngles(),SimulationStoppingError);
    EXPECT_THROW(invalid->eulerAngleszxz(),SimulationStoppingError);
    invalid=FullMatrix<double>::With(3,3); invalid->at(1).reset();
    EXPECT_THROW(invalid->eulerAngles(),SimulationStoppingError);
}

TEST(ArrayCompletionContract, RelativeDiagonalityUsesTheUnroundedThreshold)
{
    // (1 + eps) * (1 - eps) is strictly below 1 but rounds to 1.
    const double eps = std::numeric_limits<double>::epsilon();
    auto matrix = FullMatrix<double>::With({{1 + eps, -1}, {0, 1}});
    EXPECT_FALSE(matrix->isDiagonalToWithin(1 - eps));
    EXPECT_TRUE(matrix->isDiagonalToWithin(1 - eps / 2));

    // Exact boundary and its two neighbors at widely separated scales.
    for (int exponent : {-1022, -200, 0, 500, 1023}) {
        SCOPED_TRACE(exponent);
        const double scale = std::ldexp(1.0, exponent);
        const double boundary = 0.75 * scale;
        matrix = FullMatrix<double>::With({{-scale, 0}, {boundary, 0}});
        EXPECT_TRUE(matrix->isDiagonalToWithin(0.75));
        matrix->atijput(1, 0, std::nextafter(boundary, scale));
        EXPECT_FALSE(matrix->isDiagonalToWithin(0.75));
        matrix->atijput(1, 0, std::nextafter(boundary, 0.0));
        EXPECT_TRUE(matrix->isDiagonalToWithin(0.75));
    }

    const double tiny = std::numeric_limits<double>::denorm_min();
    matrix = FullMatrix<double>::With({{3 * tiny, 2 * tiny}, {0, tiny}});
    EXPECT_FALSE(matrix->isDiagonalToWithin(0.5));
    EXPECT_TRUE(matrix->isDiagonalToWithin(0.75));
    EXPECT_FALSE(matrix->isDiagonal());
    matrix->atijput(0, 0, std::numeric_limits<double>::max());
    EXPECT_TRUE(matrix->isDiagonalToWithin(tiny));
    EXPECT_FALSE(matrix->isDiagonalToWithin(0));
}

TEST(ArrayCompletionContract, ExactAndRelativeDiagonalityCheckNonfiniteEntries)
{
    auto matrix = FullMatrix<double>::identitysptr(3);
    matrix->atijput(2, 2, std::numeric_limits<double>::infinity());
    EXPECT_FALSE(matrix->isDiagonal());
    EXPECT_FALSE(matrix->isDiagonalToWithin(1));
    matrix->atijput(2, 1, std::numeric_limits<double>::quiet_NaN());
    EXPECT_THROW(matrix->isDiagonal(), SimulationStoppingError);
    EXPECT_THROW(matrix->isDiagonalToWithin(1), SimulationStoppingError);
}

TEST(ArrayCompletionContract, DiagonalityChecksEveryMatrixDimension)
{
    for(size_t size : {1u,2u,3u,4u,7u}) {
        auto value=FullMatrix<double>::identitysptr(size);
        EXPECT_TRUE(value->isDiagonalToWithin(1e-6));
        if(size>1) {
            value->atijput(size-1,0,0.25);
            EXPECT_FALSE(value->isDiagonalToWithin(1e-6));
            value->atijput(size-1,0,1e-10);
            EXPECT_TRUE(value->isDiagonalToWithin(1e-6));
            EXPECT_FALSE(value->isDiagonalToWithin(0));
        }
    }
    EXPECT_FALSE(FullMatrix<double>::With(2,3)->isDiagonalToWithin(1e-6));
    auto value=FullMatrix<double>::identitysptr(2);
    EXPECT_THROW(value->isDiagonalToWithin(-1),SimulationStoppingError);
    value->atijput(0,0,std::numeric_limits<double>::quiet_NaN());
    EXPECT_THROW(value->isDiagonalToWithin(1e-6),SimulationStoppingError);
}

TEST(ArrayCompletionContract, AxisAngleValidatesAndPreservesItsInput)
{
    EXPECT_THROW(EulerParameters<double>::With(nullptr,0.8),SimulationStoppingError);
    for(size_t size : {0u,2u,4u}) {
        auto axis=FullColumn<double>::With(size,2);
        EXPECT_THROW(EulerParameters<double>::With(axis,0.8),SimulationStoppingError);
        for(double value : *axis) EXPECT_DOUBLE_EQ(value,2);
    }
    for(double magnitude : {std::numeric_limits<double>::max(),std::numeric_limits<double>::denorm_min()}) {
        auto axis=std::make_shared<FullColumn<double>>(ListD{magnitude,0,0});
        auto parameters=EulerParameters<double>::With(axis,0.8);
        EXPECT_DOUBLE_EQ(axis->at(0),magnitude);
        EXPECT_NEAR(parameters->at(0),std::sin(0.4),2e-15);
        EXPECT_NEAR(parameters->at(3),std::cos(0.4),2e-15);
        expectMatrix(parameters->aA,rotation(1,0.8));
    }
}

TEST(ArrayCompletionContract, SparseConstructionDefinesDimensionsAndRejectsMalformedEntries)
{
    SparseRow<double> empty;
    EXPECT_EQ(empty.numberOfElements(),0u);
    EXPECT_EQ(empty.to_CSV(),"");
    SparseRow<double> listed(ListListD{{3,2},{1,5}});
    EXPECT_EQ(listed.numberOfElements(),4u);
    EXPECT_DOUBLE_EQ(listed.at(3),2);
    SparseVector<double> paired(std::initializer_list<std::pair<const size_t,double>>{{4,2}});
    EXPECT_EQ(paired.numberOfElements(),5u);
    SparseMatrix<double> block(std::initializer_list<ListListD>{{{1,2}},{{4,4}}});
    EXPECT_EQ(block.ncol(),5u);
    EXPECT_EQ(block.at(1)->numberOfElements(),5u);
    EXPECT_EQ(block.numberOfElements(),10u);
    EXPECT_NEAR(block.rootMeanSquare(),std::sqrt(2.0),1e-15);
    const auto reject = [](ListListD entries) {
        EXPECT_THROW(SparseRow<double>{entries},SimulationStoppingError);
    };
    reject({{}}); reject({{0}}); reject({{0,1,2}});
    reject({{-1,2}}); reject({{0.5,2}});
    reject({{std::numeric_limits<double>::infinity(),2}});
    const auto max=std::numeric_limits<size_t>::max();
    const std::initializer_list<std::pair<const size_t,double>> impossible{{max,1}};
    EXPECT_THROW(SparseVector<double>{impossible},SimulationStoppingError);
    SparseVector<size_t> indices(std::initializer_list<std::initializer_list<size_t>>{{9007199254740993ULL,7}});
    EXPECT_EQ(indices.numberOfElements(),9007199254740994ULL);
    EXPECT_EQ(indices.at(9007199254740993ULL),7u);
    SparseMatrix<double> unrepresentable(2,max);
    EXPECT_THROW(unrepresentable.numberOfElements(),SimulationStoppingError);
}

TEST(ArrayCompletionContract, SparseBaseOwnershipRunsDerivedDestructors)
{
    struct Derived : SparseRow<double> {
        bool& destroyed;
        explicit Derived(bool& flag) : SparseRow<double>(1),destroyed(flag) {}
        ~Derived() override { destroyed=true; }
    };
    bool destroyed=false;
    { std::unique_ptr<SparseVector<double>> owned(new Derived(destroyed)); }
    EXPECT_TRUE(destroyed);
}

TEST(ArrayCompletionContract, DenseRowTimesSparseMatrixMatchesAnalyticProduct)
{
    auto row=FullRow<double>::With({2,-1,3});
    auto sparse=std::make_shared<SparseMatrix<double>>(3,4);
    sparse->atijput(0,0,1); sparse->atijput(0,3,2);
    sparse->atijput(1,1,4); sparse->atijput(2,0,5);
    auto result=row->timesSparseMatrix(sparse);
    EXPECT_EQ(result->numberOfElements(),4u);
    EXPECT_DOUBLE_EQ(result->at(0),17);
    EXPECT_DOUBLE_EQ(result->at(1),-4);
    EXPECT_EQ(result->find(2),result->end());
    EXPECT_DOUBLE_EQ(result->at(3),4);
    EXPECT_DOUBLE_EQ(sparse->at(2)->at(0),5);
    EXPECT_THROW(FullRow<double>::With(2)->timesSparseMatrix(sparse),SimulationStoppingError);
    EXPECT_THROW(row->timesSparseMatrix(nullptr),SimulationStoppingError);
    EXPECT_THROW(row->timesSparseMatrix(std::make_shared<SparseMatrix<double>>(3)),SimulationStoppingError);
}

TEST(ArrayCompletionContract, DenseBlockWritesRejectAliasesBeforeMutation)
{
    auto a=FullRow<double>::With({1,2}), b=FullRow<double>::With({3,4});
    auto target=FullMatrix<double>::With({a,b}), source=FullMatrix<double>::With({b,a});
    EXPECT_THROW(target->atijplusFullMatrix(0,0,source),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(a->at(0),1); EXPECT_DOUBLE_EQ(b->at(0),3);
    auto repeated=FullMatrix<double>::With({a,a});
    EXPECT_THROW(repeated->identity(),SimulationStoppingError);
    EXPECT_THROW(repeated->symLowerWithUpper(),SimulationStoppingError);
    EXPECT_THROW(repeated->atijputFullColumn(0,0,FullColumn<double>::With(2,9)),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(a->at(0),1); EXPECT_DOUBLE_EQ(a->at(1),2);
    auto outside=FullMatrix<double>::With({a,b,a});
    EXPECT_THROW(outside->atijplusFullMatrix(0,0,FullMatrix<double>::With({{5,6}})),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(a->at(0),1);
    auto shortTarget=FullMatrix<double>::With({{1,2},{3}});
    EXPECT_THROW(shortTarget->atijplusFullMatrix(0,0,FullMatrix<double>::With({{5,6},{7,8}})),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(shortTarget->atij(0,0),1);
    target->atijplusFullMatrix(0,0,target);
    EXPECT_TRUE(target->equaltol(FullMatrix<double>::With({{2,4},{6,8}}),1e-12));
}

TEST(ArrayCompletionContract, SparseBlockWritesRejectAliasesAndSupportValidAssembly)
{
    auto dense=FullMatrix<double>::With({{1,2},{3,4}});
    auto diagonal=DiagonalMatrix<double>::With({1,2});
    SparseMatrix<double> target(2,2);
    auto row=target.at(0); row->atiput(0,5); target.at(1)=row;
    auto column=FullColumn<double>::With(2,1);
    EXPECT_THROW(target.atijplusFullMatrix(0,0,dense),SimulationStoppingError);
    EXPECT_THROW(target.atijminusFullMatrix(0,0,dense),SimulationStoppingError);
    EXPECT_THROW(target.atijplusTransposeFullMatrix(0,0,dense),SimulationStoppingError);
    EXPECT_THROW(target.atijminusTransposeFullMatrix(0,0,dense),SimulationStoppingError);
    EXPECT_THROW(target.atijplusFullMatrixtimes(0,0,dense,2),SimulationStoppingError);
    EXPECT_THROW(target.atijplusFullColumn(0,0,column),SimulationStoppingError);
    EXPECT_THROW(target.atijminusFullColumn(0,0,column),SimulationStoppingError);
    EXPECT_THROW(target.atijplusDiagonalMatrix(0,0,diagonal),SimulationStoppingError);
    EXPECT_THROW(target.atijminusDiagonalMatrix(0,0,diagonal),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(row->at(0),5);
    auto sparse=std::make_shared<SparseMatrix<double>>(2,2);
    sparse->atijput(0,0,1); sparse->atijput(1,1,2);
    auto reversed=std::make_shared<SparseMatrix<double>>(2);
    reversed->at(0)=sparse->at(1); reversed->at(1)=sparse->at(0);
    EXPECT_THROW(sparse->atijplusSparseMatrix(0,0,reversed),SimulationStoppingError);
    sparse->atijplusSparseMatrix(0,0,sparse);
    EXPECT_DOUBLE_EQ(sparse->at(0)->at(0),2); EXPECT_DOUBLE_EQ(sparse->at(1)->at(1),4);
    auto rectangle=FullMatrix<double>::With({{1,2,3},{4,5,6}});
    SparseMatrix<double> transposed(3,2);
    transposed.atijplusTransposeFullMatrix(0,0,rectangle);
    EXPECT_DOUBLE_EQ(transposed.at(2)->at(1),6);
    EXPECT_DOUBLE_EQ(transposed.at(0)->at(1),4);
    transposed.atijminusTransposeFullMatrix(0,0,rectangle);
    EXPECT_TRUE(transposed.isZero());
}

namespace {
    template<class Matrix>
    void checkWritableRows()
    {
        // Exercise every small block size and the first size using the hash set.
        for (size_t count = 1; count <= 5; ++count) {
            SCOPED_TRACE(count);
            Matrix target(count + 2, 1);
            auto source = std::make_shared<FullMatrix<double>>(count, 1);
            for (size_t i = 0; i < count; ++i) {
                (*target.at(i + 1))[0] = 10.0;
                source->atijput(i, 0, i + 1.0);
            }
            auto expectUnchanged = [&] {
                for (size_t i = 1; i <= count; ++i)
                    EXPECT_EQ(target.at(i)->at(0), 10.0);
            };

            // An alias on either side of the block would change an untouched row.
            for (size_t outside : {size_t{0}, count + 1}) {
                for (size_t inside = 1; inside <= count; ++inside) {
                    SCOPED_TRACE(outside);
                    SCOPED_TRACE(inside);
                    target.at(outside) = target.at(inside);
                    EXPECT_THROW(target.atijplusFullMatrix(1, 0, source), SimulationStoppingError);
                    target.at(outside).reset();
                    expectUnchanged();
                }
            }
            const auto last = target.at(count);
            if (count > 1) {
                target.at(count) = target.at(1);
                EXPECT_THROW(target.atijplusFullMatrix(1, 0, source), SimulationStoppingError);
                target.at(count) = last;
                expectUnchanged();
            }
            target.at(count).reset();
            EXPECT_THROW(target.atijplusFullMatrix(1, 0, source), SimulationStoppingError);
            target.at(count) = last;
            expectUnchanged();

            // Null rows outside a valid block must not match unused pointer slots.
            ASSERT_NO_THROW(target.atijplusFullMatrix(1, 0, source));
            for (size_t i = 1; i <= count; ++i)
                EXPECT_EQ(target.at(i)->at(0), 10.0 + i);
        }
    }
}

TEST(ArrayCompletionContract, DenseWritableRowsValidateBeforeMutation)
{
    checkWritableRows<FullMatrix<double>>();
}

TEST(ArrayCompletionContract, SparseWritableRowsValidateBeforeMutation)
{
    checkWritableRows<SparseMatrix<double>>();
}

TEST(ArrayCompletionContract, InvalidFourthSparseRowRejectsWholeColumnWrite)
{
    SparseMatrix<double> target(4, 2);
    (*target.at(3))[2] = 7.0; // Invalid stored index, beyond the logical width.
    auto column = FullColumn<double>::With(4, 1.0);
    EXPECT_THROW(target.atijplusFullColumn(0, 0, column), SimulationStoppingError);
    for (size_t i = 0; i < 3; ++i) EXPECT_TRUE(target.at(i)->empty());
    EXPECT_EQ(target.at(3)->size(), 1u);
    EXPECT_EQ(target.at(3)->at(2), 7.0);
}

TEST(ArrayCompletionContract, EmptyColumnWritesStillCheckRowBounds)
{
    FullMatrix<double> target(4, 1);
    auto empty = FullColumn<double>::With(0, 0.0);
    EXPECT_NO_THROW(target.atijputFullColumn(4, 0, empty));
    EXPECT_THROW(target.atijputFullColumn(5, 0, empty), SimulationStoppingError);
    EXPECT_THROW(target.atijputFullColumn(std::numeric_limits<size_t>::max(), 0, empty),
                 SimulationStoppingError);
}

TEST(ArrayCompletionContract, GenericPrintingHandlesShortDerivedNames)
{
    struct X : Array<double> {};
    X value;
    std::ostringstream output;
    EXPECT_NO_THROW(output << value);
    EXPECT_EQ(output.str(),std::string(typeid(value).name())+"\n");
}
