#include "pch.h"

#include <array>
#include <type_traits>

#include "BackwardDifference.h"
#include "Constant.h"
#include "EulerAngles.h"
#include "EulerAnglesDDot.h"
#include "EulerAngleszxz.h"
#include "EulerAngleszxzDot.h"
#include "EulerAngleszxzDDot.h"
#include "EulerParameters.h"
#include "EulerParametersDot.h"
#include "EulerParametersDDot.h"
#include "StableBackwardDifference.h"
#include "StableStartingBDF.h"

using namespace MbD;

namespace {
    template<typename A>
    concept HasDefaultFactory = requires { A::With(); };
    template<typename A>
    concept HasCountFactory = requires { A::With(size_t{3}); };
    template<typename A>
    concept HasCountValueFactory = requires { A::With(size_t{3}, 0.0); };

    static_assert(std::is_abstract_v<EulerArray<double>>);
    static_assert(std::is_abstract_v<EulerArray<Symsptr>>);
    static_assert(!std::is_constructible_v<EulerArray<double>, size_t>);
    static_assert(!HasDefaultFactory<EulerArray<double>>);
    static_assert(!HasCountFactory<EulerArray<double>>);
    static_assert(!HasCountValueFactory<EulerArray<double>>);
    static_assert(HasDefaultFactory<EulerAngles<double>>);
    static_assert(HasCountFactory<EulerParameters<double>>);
    static_assert(HasCountValueFactory<EulerAngles<double>>);
    static_assert(!std::is_abstract_v<EulerAngles<double>>);
    static_assert(!std::is_abstract_v<EulerAnglesDot<double>>);
    static_assert(!std::is_abstract_v<EulerAnglesDDot<double>>);
    static_assert(!std::is_abstract_v<EulerAngleszxz<double>>);
    static_assert(!std::is_abstract_v<EulerAngleszxzDot<double>>);
    static_assert(!std::is_abstract_v<EulerAngleszxzDDot<double>>);
    static_assert(!std::is_abstract_v<EulerParameters<double>>);
    static_assert(!std::is_abstract_v<EulerParametersDot<double>>);
    static_assert(!std::is_abstract_v<EulerParametersDDot<double>>);
    static_assert(!std::is_abstract_v<EulerAngles<Symsptr>>);

    // Implementing either protocol alone must leave a derived Euler type abstract.
    struct CalculationOnlyEuler : EulerArray<double> {
        void calc() override;
    };
    struct CloneOnlyEuler : EulerArray<double> {
        std::shared_ptr<FullVector<double>> clonesptr() override;
    };
    static_assert(std::is_abstract_v<CalculationOnlyEuler>);
    static_assert(std::is_abstract_v<CloneOnlyEuler>);

    FMatDsptr matrixCache(size_t columns = 3)
    {
        auto result = FullMatrix<double>::With(3, columns);
        for (size_t i = 0; i < 3; ++i)
            for (size_t j = 0; j < columns; ++j) result->atijput(i, j, 1.0 + i*columns + j);
        return result;
    }

    FColDsptr columnCache()
    {
        return std::make_shared<FullColumn<double>>(ListD{2, 4, 6});
    }

    FColFMatDsptr matrixColumnCache()
    {
        return std::make_shared<FullColumn<FMatDsptr>>(
            std::initializer_list<FMatDsptr>{matrixCache(), nullptr, matrixCache()});
    }

    void expectIndependentMatrix(FMatDsptr clone, FMatDsptr original)
    {
        ASSERT_TRUE(clone);
        ASSERT_TRUE(original);
        EXPECT_NE(clone, original);
        ASSERT_EQ(clone->nrow(), original->nrow());
        ASSERT_EQ(clone->ncol(), original->ncol());
        for (size_t i = 0; i < original->nrow(); ++i) {
            EXPECT_NE(clone->at(i), original->at(i));
            for (size_t j = 0; j < original->ncol(); ++j)
                EXPECT_DOUBLE_EQ(clone->at(i)->at(j), original->at(i)->at(j));
        }
        const double saved = original->at(0)->at(0);
        clone->atijput(0, 0, saved + 10);
        EXPECT_DOUBLE_EQ(original->at(0)->at(0), saved);
    }

    void expectIndependentColumn(FColDsptr clone, FColDsptr original)
    {
        ASSERT_TRUE(clone);
        EXPECT_NE(clone, original);
        ASSERT_EQ(clone->size(), original->size());
        for (size_t i = 0; i < original->size(); ++i)
            EXPECT_DOUBLE_EQ(clone->at(i), original->at(i));
        const double saved = original->at(0);
        clone->at(0) += 10;
        EXPECT_DOUBLE_EQ(original->at(0), saved);
    }

    void expectIndependentMatrixColumn(FColFMatDsptr clone, FColFMatDsptr original)
    {
        ASSERT_TRUE(clone);
        EXPECT_NE(clone, original);
        ASSERT_EQ(clone->size(), original->size());
        for (size_t i = 0; i < original->size(); ++i) {
            if (original->at(i)) expectIndependentMatrix(clone->at(i), original->at(i));
            else EXPECT_EQ(clone->at(i), nullptr);
        }
    }

    template<typename Concrete>
    std::shared_ptr<Concrete> cloneThroughBase(const std::shared_ptr<Concrete>& original)
    {
        using T = typename Concrete::value_type;
        FullVector<T>& vector = *original;
        auto clone = vector.clonesptr();
        EXPECT_NE(clone.get(), original.get());
        EXPECT_EQ(typeid(*clone), typeid(Concrete));
        EXPECT_EQ(typeid(*original->clonesptr()), typeid(Concrete));
        EXPECT_NE(clone->size(), 0u);
        for (size_t i = 0; i < original->size(); ++i) EXPECT_EQ(clone->at(i), original->at(i));
        return std::dynamic_pointer_cast<Concrete>(clone);
    }
}

TEST(VectorCloneContract, PlainVectorsCloneThroughBaseAndCopyComponentsExplicitly)
{
    auto vector = std::make_shared<FullVector<double>>(ListD{1, 2, 3});
    auto row = std::make_shared<FullRow<double>>(ListD{1, 2, 3});
    auto column = std::make_shared<FullColumn<double>>(ListD{1, 2, 3});
    auto vectorClone = cloneThroughBase(vector);
    auto rowClone = cloneThroughBase(row);
    auto columnClone = cloneThroughBase(column);
    ASSERT_TRUE(vectorClone);
    ASSERT_TRUE(rowClone);
    ASSERT_TRUE(columnClone);
    vectorClone->at(0) = rowClone->at(0) = columnClone->at(0) = -1;
    EXPECT_DOUBLE_EQ(vector->at(0), 1);
    EXPECT_DOUBLE_EQ(row->at(0), 1);
    EXPECT_DOUBLE_EQ(column->at(0), 1);
    EXPECT_EQ(typeid(*row->copyComponents()), typeid(FullRow<double>));
    EXPECT_EQ(typeid(*column->copyComponents()), typeid(FullColumn<double>));
    FullVector<double>& base = *column;
    EXPECT_EQ(typeid(*base.copyComponents()), typeid(FullVector<double>));
    auto empty = std::make_shared<FullColumn<double>>();
    EXPECT_TRUE(empty->clonesptr()->empty());
    EXPECT_TRUE(empty->copyComponents()->empty());
}

TEST(VectorCloneContract, EulerAnglesCloneKeepsOrderAndCopiesAllMutableCaches)
{
    auto angles = EulerAngles<double>::With(3, 0.25);
    angles->setRotOrder(3, 1, 3);
    angles->cA = matrixColumnCache();
    angles->aA = matrixCache();
    auto clone = cloneThroughBase(angles);
    ASSERT_TRUE(clone);
    EXPECT_NE(clone->axisOrder, angles->axisOrder);
    EXPECT_EQ(*clone->axisOrder, *angles->axisOrder);
    clone->axisOrder->at(0) = 2;
    EXPECT_EQ(angles->axisOrder->at(0), 3u);
    expectIndependentMatrix(clone->aA, angles->aA);
    expectIndependentMatrixColumn(clone->cA, angles->cA);
    auto values = angles->copyComponents();
    EXPECT_EQ(typeid(*values), typeid(FullColumn<double>));
    values->at(0) = -3;
    EXPECT_DOUBLE_EQ(angles->at(0), 0.25);
}

TEST(VectorCloneContract, AngleDerivativeClonesKeepObserversAndCopyCaches)
{
    auto angles = EulerAngles<double>::With(3, 0.25);
    auto dot = EulerAnglesDot<double>::With();
    dot->aEulerAngles = angles.get();
    dot->aAdot = matrixCache(); dot->cAdot = matrixColumnCache();
    dot->omeF = columnCache(); dot->omef = columnCache();
    auto dotClone = cloneThroughBase(dot);
    ASSERT_TRUE(dotClone);
    EXPECT_EQ(dotClone->aEulerAngles, angles.get());
    expectIndependentMatrix(dotClone->aAdot, dot->aAdot);
    expectIndependentMatrixColumn(dotClone->cAdot, dot->cAdot);
    expectIndependentColumn(dotClone->omeF, dot->omeF);
    expectIndependentColumn(dotClone->omef, dot->omef);

    auto ddot = EulerAnglesDDot<double>::With();
    ddot->aEulerAnglesDot = dot.get();
    ddot->aAddot = matrixCache(); ddot->cAddot = matrixColumnCache();
    ddot->alpF = columnCache(); ddot->alpf = columnCache();
    auto ddotClone = cloneThroughBase(ddot);
    ASSERT_TRUE(ddotClone);
    EXPECT_EQ(ddotClone->aEulerAnglesDot, dot.get());
    expectIndependentMatrix(ddotClone->aAddot, ddot->aAddot);
    expectIndependentMatrixColumn(ddotClone->cAddot, ddot->cAddot);
    expectIndependentColumn(ddotClone->alpF, ddot->alpF);
    expectIndependentColumn(ddotClone->alpf, ddot->alpf);
}

TEST(VectorCloneContract, ParameterClonesKeepDependenciesAndCopyAllCaches)
{
    auto parameters = EulerParameters<double>::With({0.1, 0.2, 0.3, 0.9});
    parameters->calc();
    auto clone = cloneThroughBase(parameters);
    ASSERT_TRUE(clone);
    expectIndependentMatrix(clone->aA, parameters->aA);
    expectIndependentMatrix(clone->aB, parameters->aB);
    expectIndependentMatrix(clone->aC, parameters->aC);
    expectIndependentMatrixColumn(clone->pApE, parameters->pApE);

    auto dot = EulerParametersDot<double>::With(4);
    dot->qE = parameters;
    dot->aAdot = matrixCache(); dot->aBdot = matrixCache(4); dot->aCdot = matrixCache(4);
    dot->pAdotpE = matrixColumnCache();
    auto dotClone = cloneThroughBase(dot);
    ASSERT_TRUE(dotClone);
    EXPECT_EQ(dotClone->qE, parameters);
    expectIndependentMatrix(dotClone->aAdot, dot->aAdot);
    expectIndependentMatrix(dotClone->aBdot, dot->aBdot);
    expectIndependentMatrix(dotClone->aCdot, dot->aCdot);
    expectIndependentMatrixColumn(dotClone->pAdotpE, dot->pAdotpE);

    auto ddot = EulerParametersDDot<double>::With();
    ddot->qEdot = dot;
    ddot->aAddot = matrixCache(); ddot->aBddot = matrixCache(4); ddot->aCddot = matrixCache(4);
    auto ddotClone = cloneThroughBase(ddot);
    ASSERT_TRUE(ddotClone);
    EXPECT_EQ(ddotClone->qEdot, dot);
    expectIndependentMatrix(ddotClone->aAddot, ddot->aAddot);
    expectIndependentMatrix(ddotClone->aBddot, ddot->aBddot);
    expectIndependentMatrix(ddotClone->aCddot, ddot->aCddot);
}

TEST(VectorCloneContract, ZxzClonesCopyCachesAndRetainUpstreamDependencies)
{
    auto angles = EulerAngleszxz<double>::With();
    angles->aA = matrixCache();
    auto clone = cloneThroughBase(angles);
    ASSERT_TRUE(clone);
    expectIndependentMatrix(clone->phiA, angles->phiA);
    expectIndependentMatrix(clone->theA, angles->theA);
    expectIndependentMatrix(clone->psiA, angles->psiA);
    expectIndependentMatrix(clone->aA, angles->aA);
    auto dot = EulerAngleszxzDot<double>::With();
    dot->phiThePsi = angles; dot->aAdot = matrixCache();
    auto dotClone = cloneThroughBase(dot);
    ASSERT_TRUE(dotClone);
    EXPECT_EQ(dotClone->phiThePsi, angles);
    expectIndependentMatrix(dotClone->phiAdot, dot->phiAdot);
    expectIndependentMatrix(dotClone->theAdot, dot->theAdot);
    expectIndependentMatrix(dotClone->psiAdot, dot->psiAdot);
    expectIndependentMatrix(dotClone->aAdot, dot->aAdot);
    auto ddot = EulerAngleszxzDDot<double>::With();
    ddot->phiThePsiDot = dot; ddot->aAddot = matrixCache();
    auto ddotClone = cloneThroughBase(ddot);
    ASSERT_TRUE(ddotClone);
    EXPECT_EQ(ddotClone->phiThePsiDot, dot);
    expectIndependentMatrix(ddotClone->phiAddot, ddot->phiAddot);
    expectIndependentMatrix(ddotClone->theAddot, ddot->theAddot);
    expectIndependentMatrix(ddotClone->psiAddot, ddot->psiAddot);
    expectIndependentMatrix(ddotClone->aAddot, ddot->aAddot);
}

TEST(VectorCloneContract, NullCachesAndSymbolicInputsArePreservedWithoutEvaluation)
{
    auto uninitialized = std::make_shared<EulerAngles<Symsptr>>();
    auto clone = cloneThroughBase(uninitialized);
    ASSERT_TRUE(clone);
    EXPECT_EQ(clone->axisOrder, nullptr);
    EXPECT_EQ(clone->cA, nullptr);
    EXPECT_EQ(clone->aA, nullptr);
    // Partially allocated caches are snapshots too; cloning does not complete them.
    uninitialized->aA = FullMatrix<double>::With(2);
    uninitialized->aA->at(0) = std::make_shared<FullRow<double>>(ListD{1, 2});
    clone = cloneThroughBase(uninitialized);
    ASSERT_TRUE(clone);
    EXPECT_NE(clone->aA, uninitialized->aA);
    EXPECT_NE(clone->aA->at(0), uninitialized->aA->at(0));
    EXPECT_EQ(clone->aA->at(1), nullptr);
    EXPECT_DOUBLE_EQ(clone->aA->at(0)->at(1), 2);
    auto angles = EulerAngles<Symsptr>::With();
    for (auto& component : *angles) component = Constant::With(0.25);
    auto symbolicClone = cloneThroughBase(angles);
    ASSERT_TRUE(symbolicClone);
    EXPECT_NE(symbolicClone->axisOrder, angles->axisOrder);
    // Symbolic components keep the same expression identities and live bindings.
    EXPECT_EQ(symbolicClone->at(0), angles->at(0));
    symbolicClone->at(0) = Constant::With(-1);
    EXPECT_DOUBLE_EQ(angles->at(0)->getValue(), 0.25);
}

TEST(EulerArrayContract, ConcreteCalculationsAndCloningDispatchThroughAbstractBase)
{
    auto angles = EulerAngles<double>::With(3, 0.0);
    auto parameters = EulerParameters<double>::With({0, 0, 0, 1});
    EulerArray<double>& angleBase = *angles;
    EulerArray<double>& parameterBase = *parameters;
    angleBase.calc();
    parameterBase.calc();
    for (size_t i = 0; i < 3; ++i) {
        for (size_t j = 0; j < 3; ++j) {
            const double expected = i == j ? 1.0 : 0.0;
            EXPECT_DOUBLE_EQ(angles->aA->at(i)->at(j), expected);
            EXPECT_DOUBLE_EQ(parameters->aA->at(i)->at(j), expected);
        }
    }
    auto angleClone = std::dynamic_pointer_cast<EulerAngles<double>>(angleBase.clonesptr());
    auto parameterClone = std::dynamic_pointer_cast<EulerParameters<double>>(parameterBase.clonesptr());
    ASSERT_TRUE(angleClone);
    ASSERT_TRUE(parameterClone);
    EXPECT_EQ(angleClone->size(), 3u);
    EXPECT_EQ(parameterClone->size(), 4u);
    expectIndependentMatrix(angleClone->aA, angles->aA);
    expectIndependentMatrix(parameterClone->aA, parameters->aA);
    EXPECT_EQ(typeid(*angleBase.copyComponents()), typeid(FullColumn<double>));
}

TEST(VectorCloneContract, RecalculatingClonesDoesNotChangeSourceCaches)
{
    auto angles = EulerAngles<double>::With(3, 0.25);
    angles->setRotOrder(3, 1, 3);
    angles->calc();
    const auto rotationBefore = angles->aA->copy();
    auto anglesClone = cloneThroughBase(angles);
    ASSERT_TRUE(anglesClone);
    anglesClone->at(0) = -0.5;
    anglesClone->calc();
    EXPECT_TRUE(angles->aA->equaltol(rotationBefore, 1e-14));
    EXPECT_FALSE(anglesClone->aA->equaltol(rotationBefore, 1e-8));

    auto parameters = EulerParameters<double>::With({0.1, 0.2, 0.3, 0.9});
    auto dot = EulerParametersDot<double>::FromqEOpAndOmegaOpO(parameters, columnCache());
    const auto bdotBefore = dot->aBdot->copy();
    const auto derivativeBefore = dot->pAdotpE->at(0)->copy();
    auto dotClone = cloneThroughBase(dot);
    ASSERT_TRUE(dotClone);
    dotClone->at(0) += 0.2;
    dotClone->calc();
    EXPECT_TRUE(dot->aBdot->equaltol(bdotBefore, 1e-14));
    EXPECT_TRUE(dot->pAdotpE->at(0)->equaltol(derivativeBefore, 1e-14));
    EXPECT_FALSE(dotClone->aBdot->equaltol(bdotBefore, 1e-8));

    auto ddot = EulerParametersDDot<double>::With();
    ddot->qEdot = dot;
    ddot->at(0) = 0.05;
    ddot->calc();
    const auto bddotBefore = ddot->aBddot->copy();
    auto ddotClone = cloneThroughBase(ddot);
    ASSERT_TRUE(ddotClone);
    ddotClone->at(1) = 0.2;
    ddotClone->calc();
    EXPECT_TRUE(ddot->aBddot->equaltol(bddotBefore, 1e-14));
    EXPECT_FALSE(ddotClone->aBddot->equaltol(bddotBefore, 1e-8));
}

TEST(VectorCloneContract, UnimplementedDerivedCloneThrowsInsteadOfSlicing)
{
    class CustomColumn : public FullColumn<double> {};
    class CustomAngles : public EulerAngles<double> {};
    CustomColumn column;
    CustomAngles angles;
    FullVector<double>& columnBase = column;
    FullVector<double>& anglesBase = angles;
    EXPECT_THROW(columnBase.clonesptr(), SimulationStoppingError);
    EXPECT_THROW(anglesBase.clonesptr(), SimulationStoppingError);
    EXPECT_TRUE(column.copyComponents()->empty());
    EXPECT_EQ(angles.copyComponents()->size(), 3u);
}

TEST(VectorCloneContract, ZeroOrderSolverMessagesCopyComponents)
{
    auto parameters = EulerParameters<double>::With({0.1, 0.2, 0.3, 0.9});
    auto series = std::make_shared<std::vector<FColDsptr>>(1, parameters);
    const std::array<FColDsptr, 3> copies{
        BackwardDifference::With()->derivativewith(0, series),
        StableBackwardDifference::With()->derivativepresentpast(0, parameters, series),
        StableStartingBDF::With()->derivativepresentpastpresentDerivativepastDerivative(0, parameters, series, nullptr, nullptr)
    };
    for (const auto& copy : copies) {
        EXPECT_EQ(typeid(*copy), typeid(FullColumn<double>));
        EXPECT_NE(copy.get(), parameters.get());
        for (size_t i = 0; i < parameters->size(); ++i) EXPECT_DOUBLE_EQ(copy->at(i), parameters->at(i));
        copy->at(0) = -5;
        EXPECT_DOUBLE_EQ(parameters->at(0), 0.1);
    }
}

TEST(VectorCloneContract, ZxzSecondDerivativeMatchesIndependentTimeDifferences)
{
    using Matrix = std::array<std::array<double, 3>, 3>;
    const std::array<double, 3> initial{0.3, -0.4, 0.5};
    const std::array<double, 3> rate{0.6, -0.2, 0.4};
    const std::array<double, 3> acceleration{-0.1, 0.3, 0.2};
    const auto multiply = [](const Matrix& a, const Matrix& b) {
        Matrix result{};
        for (size_t i = 0; i < 3; ++i)
            for (size_t j = 0; j < 3; ++j)
                for (size_t k = 0; k < 3; ++k) result[i][j] += a[i][k]*b[k][j];
        return result;
    };
    const auto reference = [&](double time) {
        std::array<Matrix, 3> rotations;
        for (size_t k = 0; k < 3; ++k) {
            const double angle = initial[k] + rate[k]*time + 0.5*acceleration[k]*time*time;
            const double c = std::cos(angle), s = std::sin(angle);
            if (k == 1) rotations[k] = Matrix{{{1, 0, 0}, {0, c, -s}, {0, s, c}}};
            else rotations[k] = Matrix{{{c, -s, 0}, {s, c, 0}, {0, 0, 1}}};
        }
        return multiply(multiply(rotations[0], rotations[1]), rotations[2]);
    };
    auto angles = EulerAngleszxz<double>::With();
    auto dot = EulerAngleszxzDot<double>::With();
    auto ddot = EulerAngleszxzDDot<double>::With();
    dot->phiThePsi = angles;
    ddot->phiThePsiDot = dot;
    for (size_t i = 0; i < 3; ++i) {
        angles->at(i) = initial[i]; dot->at(i) = rate[i]; ddot->at(i) = acceleration[i];
    }
    // These legacy classes consume current predecessor caches.
    angles->calc(); dot->calc(); ddot->calc();
    constexpr double h = 2e-4;
    const auto center = reference(0), plus = reference(h), minus = reference(-h);
    const auto halfPlus = reference(h/2), halfMinus = reference(-h/2);
    const auto velocityPlus = reference(1e-6), velocityMinus = reference(-1e-6);
    for (size_t i = 0; i < 3; ++i) {
        for (size_t j = 0; j < 3; ++j) {
            EXPECT_NEAR(angles->aA->at(i)->at(j), center[i][j], 1e-14);
            EXPECT_NEAR(dot->aAdot->at(i)->at(j), (velocityPlus[i][j]-velocityMinus[i][j])/2e-6, 1e-9);
            const double coarse = (plus[i][j]-2*center[i][j]+minus[i][j])/(h*h);
            const double fine = (halfPlus[i][j]-2*center[i][j]+halfMinus[i][j])/(h*h/4);
            // Richardson removes O(h^2) truncation; tolerance allows rounding in differences.
            EXPECT_NEAR(ddot->aAddot->at(i)->at(j), (4*fine-coarse)/3, 8e-8);
        }
    }
    const auto saved = ddot->aAddot->copy();
    auto clone = cloneThroughBase(ddot);
    ASSERT_TRUE(clone);
    clone->at(0) += 0.4;
    clone->calc();
    EXPECT_TRUE(ddot->aAddot->equaltol(saved, 1e-14));
    EXPECT_FALSE(clone->aAddot->equaltol(saved, 1e-8));
}
