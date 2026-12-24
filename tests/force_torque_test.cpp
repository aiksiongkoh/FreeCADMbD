#include "NumericalChecks.h"
#include "pch.h"
#include "System.h"
#include "Part.h"
#include "PartFrame.h"
#include "MarkerFrame.h"
#include "EndFrame.h"
#include "ForceTorqueGeneral.h"
#include "ForceTorqueInLine.h"
#include "MbDSymbolicFunction.h"
#include "VelRadIeJe.h"
#include "DistIeJe.h"
#include "SymTime.h"
#include "Constant.h"
#include "DiagonalMatrix.h"
#include "SparseMatrix.h"
#include "ASMTForceTorqueGeneral.h"
#include "ForceTorqueData.h"
#include "SymbolicParser.h"
#include "ExpressionX.h"
#include "Polynomial.h"
#include "KinematicMagnitudeRateIeJe.h"
#include "VelIeJeO.h"
#include "OmeIeJeO.h"
#include "FunctionParser.h"
#include "ASMTAssembly.h"
#include "ASMTForceTorqueInLine.h"
#include "ASMTMarker.h"
#include "ASMTvIJ.h"
#include "ASMTOmegaIJ.h"
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>

using namespace MbD;

namespace {
FColDsptr column(std::initializer_list<double> values) {
    return std::make_shared<FullColumn<double>>(values);
}

struct ForceFixture {
    std::shared_ptr<System> system = std::make_shared<System>();
    std::array<std::shared_ptr<Part>, 3> parts;
    std::array<EndFrmsptr, 3> ends;
    explicit ForceFixture(bool offsets = false, std::shared_ptr<Units> units = nullptr) {
        if (units) system->mbdUnits = units;
        system->initialize();
        for (size_t n = 0; n < 3; ++n) {
            auto p = parts[n] = Part::With();
            p->m = 1;
            p->aJ = DiagonalMatrix<double>::With({1, 1, 1});
            p->setqX(column({double(n), 0.4 * n, -0.3 * n}));
            p->setqE(n == 2 ? column({0, 0, std::sqrt(0.5), std::sqrt(0.5)})
                            : column({0, 0, 0, 1}));
            p->setqXdot(column({0.3 * n, -0.2 * n, 0.5 * n}));
            p->setomeOpO(column({0.2, -0.4, 0.7}));
            system->addPart(p);
            auto marker = p->partFrame->createMarkerFrame("forceMarker");
            p->partFrame->addMarkerFrame(marker);
            if (offsets) marker->rpmp = column({0.2 + 0.1 * n, -0.3, 0.4});
            ends[n] = marker->endFrames->at(0);
        }
    }
    void initialize() {
        system->initializeLocally();
        system->initializeGlobally();
        for (size_t n = 0; n < 3; ++n) {
            parts[n]->iqX(7 * n);
            parts[n]->iqE(7 * n + 3);
        }
        update(&Item::postInput);
    }
    void update(void (Item::*phase)() = &Item::postDynCorrectorIteration) {
        system->partsJointsMotionsLimitsForcesTorquesDo([&](auto item) { (item.get()->*phase)(); });
    }
};

double entry(SpMatDsptr matrix, size_t row, size_t col) {
    auto it = matrix->at(row)->find(col);
    return it == matrix->at(row)->end() ? 0.0 : it->second;
}

// Independent quaternion rotation and generalized torque, without normalization
// during perturbations. Coordinates are the vector quaternion followed by scalar.
FColDsptr rotate(FColDsptr q, FColDsptr x) {
    auto v = column({q->at(0), q->at(1), q->at(2)});
    double dot = 0, norm2 = 0;
    for (size_t n = 0; n < 3; ++n) { dot += v->at(n) * x->at(n); norm2 += v->at(n) * v->at(n); }
    return x->times(q->at(3) * q->at(3) - norm2)
        ->plusFullColumn(v->times(2 * dot))->plusFullColumn(v->cross(x)->times(2 * q->at(3)));
}
FColDsptr torqueCoordinates(FColDsptr q, FColDsptr torque) {
    auto v = column({q->at(0), q->at(1), q->at(2)});
    auto first = torque->times(q->at(3))->plusFullColumn(torque->cross(v))->times(2);
    double dot = 0;
    for (size_t n = 0; n < 3; ++n) dot += v->at(n) * torque->at(n);
    return column({first->at(0), first->at(1), first->at(2), -2 * dot});
}
}

TEST(ForceTorqueGeneralContract, WorldAndRotatedKLoadsHaveIndependentAssembledJacobians) {
    ForceFixture f;
    auto load = ForceTorqueGeneral::With(f.ends[0], f.ends[1], nullptr);
    load->setForceFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
    load->setTorqueFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
    const auto force = column({1, 2, 3}), torque = column({-0.4, 0.7, 1.1});
    for (size_t n = 0; n < 3; ++n) {
        load->forceFunctions->at(n)->setformula(Constant::With(force->at(n)));
        load->torqueFunctions->at(n)->setformula(Constant::With(torque->at(n)));
    }
    f.system->addForceTorque(load);
    f.initialize();
    // Also exercise changing back to world components after K caches exist.
    for (bool movingK : {false, true, false, true}) {
        SCOPED_TRACE(movingK);
        load->eFrmK = movingK ? f.ends[2] : nullptr;
        load->useEquationNumbers();
        f.update();
        EXPECT_EQ(load->iqEK, movingK ? 17u : SIZE_MAX);
        if (!movingK) {
            EXPECT_FALSE(load->pFIeOpEK); EXPECT_FALSE(load->pFJeOpEK);
            EXPECT_FALSE(load->pTIeOpEK); EXPECT_FALSE(load->pTJeOpEK);
            EXPECT_FALSE(load->pQXIpEK); EXPECT_FALSE(load->pQEIpEK);
            EXPECT_FALSE(load->pQXJpEK); EXPECT_FALSE(load->pQEJpEK);
        }
        auto reference = [&]() {
            auto F = movingK ? rotate(f.parts[2]->getqE(), force) : force;
            auto T = movingK ? rotate(f.parts[2]->getqE(), torque) : torque;
            auto r = f.parts[1]->getqX()->minusFullColumn(f.parts[0]->getqX());
            auto result = FullColumn<double>::With(21, 0.0);
            result->atiputFullColumn(0, F);
            result->atiputFullColumn(3, torqueCoordinates(f.parts[0]->getqE(), T));
            result->atiputFullColumn(7, F->negated());
            result->atiputFullColumn(10, torqueCoordinates(f.parts[1]->getqE(), r->cross(F)->minusFullColumn(T)));
            return result;
        };
        auto expected = reference();
        auto actual = FullColumn<double>::With(21, 0.0);
        load->fillDynError(actual);
        for (size_t row = 0; row < 21; ++row) EXPECT_NEAR(actual->at(row), expected->at(row), 1e-12);
        auto jacobian = std::make_shared<SparseMatrix<double>>(21, 21);
        load->fillpFpy(jacobian);
        for (size_t col = 0; col < 21; ++col) {
            auto p = f.parts[col / 7];
            size_t local = col % 7;
            auto coordinates = local < 3 ? p->getqX() : p->getqE();
            size_t index = local < 3 ? local : local - 3;
            double original = coordinates->at(index);
            const double h = 1e-6;
            coordinates->at(index) = original + h; auto plus = reference();
            coordinates->at(index) = original - h; auto minus = reference();
            coordinates->at(index) = original;
            for (size_t row = 0; row < 21; ++row)
                EXPECT_NEAR(entry(jacobian, row, col), (plus->at(row) - minus->at(row)) / (2 * h), 2e-8)
                    << "row=" << row << ", col=" << col;
        }
    }
}

TEST(ForceTorqueInLineContract, ZeroLoadClearsCoordinateAndRateJacobiansAndRecovers) {
    for (bool rateDependent : {false, true}) {
        SCOPED_TRACE(rateDependent);
        ForceFixture f(true);
        auto load = ForceTorqueInLine::With(f.ends[0], f.ends[1]);
        Symsptr tension = f.system->time;
        if (rateDependent) {
            auto radialRate = std::make_shared<MbDSymbolicFunction>(VelRadIeJe::With(f.ends[0], f.ends[1]));
            tension = Symbolic::times(f.system->time, radialRate);
        }
        ASSERT_NO_THROW(load->setTension(tension));
        load->setTwist(Constant::With(0));
        ASSERT_NO_THROW(f.system->addForceTorque(load));
        ASSERT_NO_THROW(f.system->initializeLocally());
        ASSERT_NO_THROW(f.system->initializeGlobally());
        for (size_t n = 0; n < f.parts.size(); ++n) {
            f.parts[n]->iqX(7 * n); f.parts[n]->iqE(7 * n + 3);
        }
        ASSERT_NO_THROW(f.update(&Item::postInput));
        load->useEquationNumbers();
        for (double time : {1.0, 0.0, 1.0}) {
            SCOPED_TRACE(time);
            f.system->mbdTimeValue(time);
            ASSERT_NO_THROW(f.update());
            if (rateDependent) {
                ASSERT_EQ(load->forceFunctions->front()->pFTpkinedotIJFuncs->size(), 1u);
                EXPECT_EQ(load->forceFunctions->front()->pFTpkinedotIJFuncs->front(), f.system->time);
                EXPECT_DOUBLE_EQ(load->forceFunctions->front()->pFTpkinedotIJs()->at(0), time);
                auto r = f.ends[1]->rOeO->minusFullColumn(f.ends[0]->rOeO);
                auto v = f.ends[1]->vOeO()->minusFullColumn(f.ends[0]->vOeO());
                EXPECT_NEAR(load->tension, time * r->dot(v) / r->length(), 1e-12);
            }
            const std::array<FMatDsptr, 8> iBlocks{load->pFIeOpXI, load->pFIeOpEI, load->pFIeOpXJ, load->pFIeOpEJ,
                load->pFIeOpXdotI, load->pFIeOpEdotI, load->pFIeOpXdotJ, load->pFIeOpEdotJ};
            const std::array<FMatDsptr, 8> jBlocks{load->pFJeOpXI, load->pFJeOpEI, load->pFJeOpXJ, load->pFJeOpEJ,
                load->pFJeOpXdotI, load->pFJeOpEdotI, load->pFJeOpXdotJ, load->pFJeOpEdotJ};
            for (size_t block = 0; block < 8; ++block) {
                if (time == 0 || (!rateDependent && block >= 4)) {
                    EXPECT_FALSE(iBlocks[block]) << block;
                    EXPECT_FALSE(jBlocks[block]) << block;
                } else {
                    ASSERT_TRUE(iBlocks[block]) << block;
                    ASSERT_TRUE(jBlocks[block]) << block;
                    EXPECT_PRED2(regression::finiteGreaterThan, iBlocks[block]->maxMagnitude(), 1e-8) << block;
                    EXPECT_NEAR(iBlocks[block]->plusFullMatrix(jBlocks[block])->maxMagnitude(), 0.0, 1e-12);
                }
            }
            auto jacobian = std::make_shared<SparseMatrix<double>>(21, 21);
            auto rateJacobian = std::make_shared<SparseMatrix<double>>(21, 21);
            load->fillpFpy(jacobian); load->fillpFpydot(rateJacobian);
            if (time == 0) {
                EXPECT_DOUBLE_EQ(load->aFIeO->length(), 0.0);
                EXPECT_DOUBLE_EQ(jacobian->maxMagnitude(), 0.0);
                EXPECT_DOUBLE_EQ(rateJacobian->maxMagnitude(), 0.0);
            } else {
                EXPECT_PRED2(regression::finiteGreaterThan, jacobian->maxMagnitude(), 1e-8);
                if (rateDependent) EXPECT_PRED2(regression::finiteGreaterThan, rateJacobian->maxMagnitude(), 1e-8);
            }
        }
    }
}

TEST(ForceTorqueFunctionContract, TimeScaledDistancePreservesLiveDerivativeIdentity) {
    ForceFixture f;
    auto load = ForceTorqueInLine::With(f.ends[0], f.ends[1]);
    auto distance = MbDSymbolicFunction::With(DistIeJe::With(f.ends[0], f.ends[1]));
    load->setTension(Symbolic::times(f.system->time, distance));
    load->setTwist(Constant::With(0));
    f.system->addForceTorque(load);
    ASSERT_NO_THROW(f.initialize());
    auto function = load->forceFunctions->front();
    ASSERT_EQ(function->pFTpkineIJFuncs->size(), 1u);
    EXPECT_EQ(function->pFTpkineIJFuncs->front(), f.system->time);
    for (double time : {0.0, 0.3, 2.0}) {
        f.system->mbdTimeValue(time);
        ASSERT_NO_THROW(f.update());
        EXPECT_DOUBLE_EQ(function->pFTpkineIJs()->at(0), time);
        auto r = f.ends[1]->rOeO->minusFullColumn(f.ends[0]->rOeO);
        EXPECT_NEAR(load->tension, time * r->length(), 1e-12);
        auto gradient = function->pvaluepX(f.parts[1]->partFrame.get());
        for (size_t axis = 0; axis < 3; ++axis)
            EXPECT_NEAR(gradient->at(axis), time * r->at(axis) / r->length(), 1e-12);
    }
}

TEST(SymbolicExpressionContract, ConstructionPreservesOperandsAndVariableIdentity) {
    for (bool product : {false, true}) {
        SCOPED_TRACE(product);
        auto time = std::make_shared<SymTime>();
        auto combine = [&](Symsptr a, Symsptr b) {
            return product ? Symbolic::times(a, b) : Symbolic::sum(a, b);
        };
        auto a = combine(time, time);
        auto b = combine(time, Constant::With(3));
        auto both = combine(a, b);
        auto rightConstant = combine(a, Constant::With(5));
        auto leftConstant = combine(Constant::With(5), a);
        auto self = combine(a, a);
        EXPECT_EQ(a->getTerms()->size(), 2u);
        EXPECT_EQ(b->getTerms()->size(), 2u);
        EXPECT_EQ(a->getTerms()->at(0), time);
        EXPECT_EQ(a->getTerms()->at(1), time);
        for (double t : {2.0, 3.0}) {
            time->setValue(t);
            EXPECT_DOUBLE_EQ(a->getValue(), product ? t * t : 2 * t);
            EXPECT_DOUBLE_EQ(b->getValue(), product ? 3 * t : t + 3);
            EXPECT_DOUBLE_EQ(both->getValue(), product ? 3 * t * t * t : 3 * t + 3);
            EXPECT_DOUBLE_EQ(rightConstant->getValue(), product ? 5 * t * t : 2 * t + 5);
            EXPECT_DOUBLE_EQ(leftConstant->getValue(), product ? 5 * t * t : 2 * t + 5);
            EXPECT_DOUBLE_EQ(self->getValue(), product ? t * t * t * t : 4 * t);
            EXPECT_DOUBLE_EQ(both->differentiateWRT(time)->getValue(), product ? 9 * t * t : 3);
            EXPECT_DOUBLE_EQ(self->differentiateWRT(time)->getValue(), product ? 4 * t * t * t : 4);
            // Differentiation must also leave the original expression intact.
            EXPECT_DOUBLE_EQ(a->getValue(), product ? t * t : 2 * t);
        }
    }
}

TEST(ForceTorqueFunctionContract, ReplacingFormulaDropsOldDependenciesAndReinitializes) {
    for (bool rateDependent : {false, true}) for (bool initialized : {false, true}) {
        SCOPED_TRACE(::testing::Message() << "rate=" << rateDependent << ", initialized=" << initialized);
        ForceFixture f;
        auto load = ForceTorqueGeneral::With(f.ends[0], f.ends[1], nullptr);
        load->setForceFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        load->setTorqueFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        auto function = load->forceFunctions->front();
        auto expression = [&]() -> Symsptr {
            if (rateDependent)
                return std::make_shared<MbDSymbolicFunction>(VelRadIeJe::With(f.ends[0], f.ends[1]));
            return MbDSymbolicFunction::With(DistIeJe::With(f.ends[0], f.ends[1]));
        };
        function->setformula(expression());
        f.system->addForceTorque(load);
        if (initialized) ASSERT_NO_THROW(f.initialize());

        function->setformula(Constant::With(1));
        EXPECT_TRUE(function->kineIJs->empty());
        EXPECT_TRUE(function->kinedotIJs->empty());
        EXPECT_TRUE(function->jointActions->empty());
        f.parts[1]->setqX(f.parts[0]->getqX()->copy());
        load->useUniqueDispIeJeO(); load->useUniqueDispIeJeKe();
        ASSERT_NO_THROW(f.initialize());
        EXPECT_TRUE(function->pFTpkineIJFuncs->empty());
        EXPECT_TRUE(function->pFTpkinedotIJFuncs->empty());
        EXPECT_TRUE(function->pFTpJtActFuncs->empty());
        EXPECT_DOUBLE_EQ(load->aFIeO->at(0), 1.0);
        EXPECT_DOUBLE_EQ(load->aFJeO->at(0), -1.0);
        EXPECT_DOUBLE_EQ(function->pvaluepX(f.parts[1]->partFrame.get())->maxMagnitude(), 0.0);

        // Install a new quantity through the existing registration/init lifecycle.
        f.parts[1]->setqX(column({2, 0, 0}));
        f.parts[1]->setqXdot(column({3, 0, 0}));
        auto next = Symbolic::times(Constant::With(3), expression());
        function->setformula(next);
        function->setformula(next);
        EXPECT_EQ(function->kineIJs->size(), rateDependent ? 0u : 1u);
        EXPECT_EQ(function->kinedotIJs->size(), rateDependent ? 1u : 0u);
        load->useUniqueDispIeJeO(); load->useUniqueDispIeJeKe();
        ASSERT_NO_THROW(f.initialize());
        EXPECT_DOUBLE_EQ(load->aFIeO->at(0), rateDependent ? 9.0 : 6.0);
        auto derivatives = rateDependent ? function->pFTpkinedotIJs() : function->pFTpkineIJs();
        ASSERT_EQ(derivatives->size(), 1u);
        EXPECT_DOUBLE_EQ(derivatives->at(0), 3.0);
        auto gradient = rateDependent ? function->pvaluepXdot(f.parts[1]->partFrame.get())
                                      : function->pvaluepX(f.parts[1]->partFrame.get());
        for (size_t axis = 0; axis < 3; ++axis)
            EXPECT_NEAR(gradient->at(axis), axis == 0 ? 3.0 : 0.0, 1e-12);
    }
}

TEST(GeneralForceExportContract, RepeatedExportsRebuildSamplesFromCurrentRecords) {
    auto force = ASMTForceTorqueGeneral::With();
    force->name = "load";
    auto sample = [](FColDsptr F, FColDsptr T) {
        auto data = ForceTorqueData::With(); data->aFIO = F; data->aTIO = T; return data;
    };
    force->dataSeries->push_back(sample(column({1, 2, 3}), column({4, 5, 6})));
    const auto file = std::filesystem::current_path() / "general-force-series-regression.asmt";
    auto exportText = [&]() {
        { std::ofstream os(file); EXPECT_TRUE(os.good()); force->storeOnTimeSeries(os); }
        std::ifstream input(file);
        return std::string(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
    };
    const std::string first = "GeneralForceTorqueSeries\t/load\nFXonI\t1\nFYonI\t2\nFZonI\t3\n"
                              "TXonI\t4\nTYonI\t5\nTZonI\t6\n";
    EXPECT_EQ(exportText(), first);
    EXPECT_EQ(exportText(), first);
    EXPECT_EQ(force->cFIO->size(), 1u); EXPECT_EQ(force->cTIO->size(), 1u);
    force->dataSeries->push_back(sample(column({7, 8, 9}), column({10, 11, 12})));
    EXPECT_EQ(exportText(), "GeneralForceTorqueSeries\t/load\nFXonI\t1\t7\nFYonI\t2\t8\nFZonI\t3\t9\n"
                            "TXonI\t4\t10\nTYonI\t5\t11\nTZonI\t6\t12\n");
    EXPECT_EQ(force->cFIO->size(), 2u); EXPECT_EQ(force->cTIO->size(), 2u);
    force->dataSeries->at(0) = sample(column({-1, -2, -3}), column({-4, -5, -6}));
    const auto changed = exportText();
    EXPECT_EQ(changed, "GeneralForceTorqueSeries\t/load\nFXonI\t-1\t7\nFYonI\t-2\t8\nFZonI\t-3\t9\n"
                       "TXonI\t-4\t10\nTYonI\t-5\t11\nTZonI\t-6\t12\n");
    EXPECT_EQ(exportText(), changed);
    EXPECT_EQ(force->dataSeries->size(), 2u);
    std::filesystem::remove(file);
}

TEST(ForceTorqueFunctionContract, ParsedPowerAndReciprocalLoadsUpdateAnalyticalDerivatives) {
    for (bool reciprocal : {false, true}) {
        SCOPED_TRACE(reciprocal);
        ForceFixture f;
        auto load = ForceTorqueGeneral::With(f.ends[0], f.ends[1], nullptr);
        auto distance = MbDSymbolicFunction::With(DistIeJe::With(f.ends[0], f.ends[1]));
        auto parser = SymbolicParser::With();
        parser->variables->insert({"distance", distance}); parser->variables->insert({"time", f.system->time});
        ASSERT_NO_THROW(parser->parseString(reciprocal ? "1/(distance+1)" : "time^2*distance^2"));
        load->setForceFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        load->setTorqueFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        auto function = load->forceFunctions->front(); function->setformula(parser->stack->top());
        f.system->addForceTorque(load);
        ASSERT_NO_THROW(f.initialize());
        for (double time : {0.0, 0.5, 2.0}) {
            f.system->mbdTimeValue(time); ASSERT_NO_THROW(f.update());
            auto r = f.ends[1]->rOeO->minusFullColumn(f.ends[0]->rOeO); const double d = r->length();
            EXPECT_NEAR(load->aFIeO->at(0), reciprocal ? 1 / (d + 1) : time * time * d * d, 1e-12);
            auto gradient = function->pvaluepX(f.parts[1]->partFrame.get());
            for (size_t axis = 0; axis < 3; ++axis)
                EXPECT_NEAR(gradient->at(axis), reciprocal ? -r->at(axis) / (d * (d + 1) * (d + 1))
                    : 2 * time * time * r->at(axis), 1e-12);
        }
    }
}

TEST(UnaryForceContract, WrappedCoordinateAndRateDependenciesUpdateThroughSystemLifecycle) {
    for (int variant : {0, 1, 2}) {
        SCOPED_TRACE(variant);
        const bool rate = variant == 1;
        ForceFixture f;
        auto load = ForceTorqueGeneral::With(f.ends[0], f.ends[1], nullptr);
        std::shared_ptr<KinematicScalarIeJe> scalar;
        if (rate) scalar = VelRadIeJe::With(f.ends[0], f.ends[1]);
        else scalar = DistIeJe::With(f.ends[0], f.ends[1]);
        auto quantity = MbDSymbolicFunction::With(scalar);
        auto parser = SymbolicParser::With(); parser->variables->insert({"quantity", quantity});
        ASSERT_NO_THROW(parser->parseString("sin(quantity)+cos(quantity)"));
        Symsptr expression = parser->stack->top();
        if (variant == 2) {
            auto wrapper = ExpressionX::With();
            wrapper->xexpression(f.system->time, expression);
            expression = wrapper;
        }
        load->setForceFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        load->setTorqueFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        auto function = load->forceFunctions->front(); function->setformula(expression);
        f.system->addForceTorque(load);
        EXPECT_EQ(function->kineIJs->size(), rate ? 0u : 1u);
        EXPECT_EQ(function->kinedotIJs->size(), rate ? 1u : 0u);
        ASSERT_NO_THROW(expression->useUniqueDispIeJeO());
        ASSERT_NO_THROW(expression->useUniqueDispIeJeKe());
        EXPECT_EQ(f.system->dispIeJeOs->size(), 1u);
        ASSERT_NO_THROW(f.initialize()); load->useEquationNumbers();
        size_t step = 0;
        for (auto phase : {&Item::postInput, &Item::postDynPredictor,
                           &Item::postDynCorrectorIteration, &Item::preDynOutput}) {
            f.parts[1]->setqX(column({1 + 0.2 * step, 0.4 - 0.1 * step, -0.3 + 0.15 * step}));
            f.parts[1]->setqXdot(column({0.3 + 0.2 * step, -0.2, 0.5}));
            ASSERT_NO_THROW(f.update(phase));
            auto r = f.parts[1]->getqX()->minusFullColumn(f.parts[0]->getqX());
            auto v = f.parts[1]->getqXdot()->minusFullColumn(f.parts[0]->getqXdot());
            const double d = r->length(); auto u = r->times(1 / d);
            const double vr = u->dot(v), value = rate ? vr : d;
            const double coefficient = std::cos(value) - std::sin(value);
            EXPECT_NEAR(load->aFIeO->at(0), std::sin(value) + std::cos(value), 1e-12);
            EXPECT_NEAR(load->aFJeO->at(0), -load->aFIeO->at(0), 1e-12);
            auto gradient = function->pvaluepX(f.parts[1]->partFrame.get());
            auto rateGradient = function->pvaluepXdot(f.parts[1]->partFrame.get());
            auto jacobian = std::make_shared<SparseMatrix<double>>(21, 21);
            auto rateJacobian = std::make_shared<SparseMatrix<double>>(21, 21);
            load->fillpFpy(jacobian); load->fillpFpydot(rateJacobian);
            for (size_t axis = 0; axis < 3; ++axis) {
                const double expected = coefficient * (rate ? (v->at(axis) - vr * u->at(axis)) / d : u->at(axis));
                const double expectedRate = rate ? coefficient * u->at(axis) : 0.0;
                EXPECT_NEAR(gradient->at(axis), expected, 1e-12);
                EXPECT_NEAR(rateGradient->at(axis), expectedRate, 1e-12);
                EXPECT_NEAR(entry(jacobian, 0, 7 + axis), expected, 1e-12);
                EXPECT_NEAR(entry(rateJacobian, 0, 7 + axis), expectedRate, 1e-12);
            }
            ++step;
        }
    }
}

TEST(PiecewiseForceContract, BranchDependenciesShareScheduledDisplacementAndAssembleDerivatives) {
    ForceFixture f;
    auto distance = MbDSymbolicFunction::With(DistIeJe::With(f.ends[0], f.ends[1]));
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", f.system->time}); parser->variables->insert({"distance", distance});
    parser->parseString("piecewise(time,functions(distance,2*distance),transitions(0.5))");
    auto expression = parser->stack->top();
    auto load = ForceTorqueGeneral::With(f.ends[0], f.ends[1], nullptr);
    load->setForceFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
    load->setTorqueFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
    auto function = load->forceFunctions->front(); function->setformula(expression);
    ASSERT_EQ(function->kineIJs->size(), 1u);
    f.system->addForceTorque(load);
    expression->useUniqueDispIeJeO(); expression->useUniqueDispIeJeKe();
    EXPECT_EQ(f.system->dispIeJeOs->size(), 1u);
    ASSERT_NO_THROW(f.initialize()); load->useEquationNumbers();
    for (double time : {0.0, 0.3, 1.2}) {
        f.system->mbdTimeValue(time); f.parts[1]->setqX(column({2, 0.3 + time, 0}));
        ASSERT_NO_THROW(f.update());
        auto r = f.parts[1]->getqX()->minusFullColumn(f.parts[0]->getqX()); const double d = r->length();
        const double scale = time < 0.5 ? 1 : 2;
        EXPECT_NEAR(load->aFIeO->at(0), scale * d, 1e-12);
        auto gradient = function->pvaluepX(f.parts[1]->partFrame.get());
        auto jacobian = std::make_shared<SparseMatrix<double>>(21, 21); load->fillpFpy(jacobian);
        for (size_t axis = 0; axis < 3; ++axis) {
            const double expected = scale * r->at(axis) / d;
            EXPECT_NEAR(gradient->at(axis), expected, 1e-12);
            EXPECT_NEAR(entry(jacobian, 0, 7 + axis), expected, 1e-12);
        }
    }
}

TEST(PolynomialForceContract, KinematicCoefficientsShareScheduledDisplacementAndAssembleDerivatives) {
    for (bool sharedArgument : {false, true}) {
        SCOPED_TRACE(sharedArgument);
        ForceFixture f;
        auto distance = MbDSymbolicFunction::With(DistIeJe::With(f.ends[0], f.ends[1]));
        Symsptr argument = f.system->time; if (sharedArgument) argument = distance;
        auto polynomial = Polynomial::With(argument,
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(0), distance}));
        auto load = ForceTorqueGeneral::With(f.ends[0], f.ends[1], nullptr);
        load->setForceFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        load->setTorqueFunctions(FullColumn<Symsptr>::With(3, Constant::With(0)));
        auto function = load->forceFunctions->front(); function->setformula(polynomial);
        ASSERT_EQ(function->kineIJs->size(), 1u);
        f.system->addForceTorque(load);
        ASSERT_NO_THROW(polynomial->useUniqueDispIeJeO());
        ASSERT_NO_THROW(polynomial->useUniqueDispIeJeKe());
        EXPECT_EQ(f.system->dispIeJeOs->size(), 1u);
        ASSERT_NO_THROW(f.initialize()); load->useEquationNumbers();
        for (double time : {0.0, 0.3, 1.2}) {
            f.system->mbdTimeValue(time); f.parts[1]->setqX(column({2, 0.3 + time, 0}));
            ASSERT_NO_THROW(f.update());
            auto r = f.parts[1]->getqX()->minusFullColumn(f.parts[0]->getqX()); const double d = r->length();
            EXPECT_NEAR(load->aFIeO->at(0), sharedArgument ? d * d : time * d, 1e-12);
            auto gradient = function->pvaluepX(f.parts[1]->partFrame.get());
            auto jacobian = std::make_shared<SparseMatrix<double>>(21, 21); load->fillpFpy(jacobian);
            for (size_t axis = 0; axis < 3; ++axis) {
                const double expected = (sharedArgument ? 2 * d : time) * r->at(axis) / d;
                EXPECT_NEAR(gradient->at(axis), expected, 1e-12);
                EXPECT_NEAR(entry(jacobian, 0, 7 + axis), expected, 1e-12);
            }
        }
    }
}

namespace {
class CountedMagnitudeVelocity : public VelIeJeO {
public:
    CountedMagnitudeVelocity(EndFrmsptr i, EndFrmsptr j) : VelIeJeO(i,j) {}
    size_t updates = 0;
    void simUpdateAll() override { ++updates; VelIeJeO::simUpdateAll(); }
};
class SuppliedMagnitudeVector : public KinematicVectorRateIeJe {
public:
    SuppliedMagnitudeVector(EndFrmsptr i, EndFrmsptr j) : KinematicVectorRateIeJe(i,j) {}
    FColDsptr supplied = column({0,0,0});
    void simUpdateAll() override {}
    FColDsptr getVector() override { return supplied; }
    FMatDsptr getpVectorpXdotI() override { return FullMatrix<double>::identitysptr(3); }
    FMatDsptr getpVectorpXdotJ() override { return nullptr; }
    FMatDsptr getpVectorpEdotI() override { return nullptr; }
    FMatDsptr getpVectorpEdotJ() override { return nullptr; }
};
}

TEST(ReachableMagnitudeAPI, ValuesZeroConventionAndFailedUpdatesAreExplicit) {
    ForceFixture f;
    auto vector = std::make_shared<SuppliedMagnitudeVector>(f.ends[0], f.ends[1]);
    auto magnitude = KinematicMagnitudeRateIeJe::With(vector);
    EXPECT_THROW(magnitude->value(), SimulationStoppingError);
    for (auto values : {column({3,4,12}), column({0,0,0})}) {
        vector->supplied = values; magnitude->simUpdateAll();
        EXPECT_DOUBLE_EQ(magnitude->value(), values->at(0) == 0 ? 0 : 13);
        auto gradient = magnitude->pvaluepXdotI();
        for (size_t i=0;i<3;++i) EXPECT_DOUBLE_EQ(gradient->at(i), values->at(i)/ (values->at(0)==0 ? 1 : 13));
    }
    const double tiny = std::numeric_limits<double>::denorm_min();
    vector->supplied = column({tiny,tiny,0}); magnitude->simUpdateAll();
    EXPECT_NEAR(magnitude->pvaluepXdotI()->at(0), 1/std::sqrt(2.), 1e-15);
    vector->supplied = column({std::numeric_limits<double>::infinity(),0,0});
    EXPECT_THROW(magnitude->simUpdateAll(), SimulationStoppingError);
    EXPECT_THROW(magnitude->value(), SimulationStoppingError);
    EXPECT_THROW(magnitude->pvaluepXdotI(), SimulationStoppingError);
    vector->supplied = column({0,0,2}); ASSERT_NO_THROW(magnitude->simUpdateAll());
    EXPECT_DOUBLE_EQ(magnitude->value(), 2);
    EXPECT_THROW(KinematicMagnitudeRateIeJe::With(nullptr), SimulationStoppingError);
}

TEST(ReachableMagnitudeAPI, RealVelocityAndAngularVelocityMatchAnalyticalValues) {
    ForceFixture f; f.parts[1]->setomeOpO(column({1.2,1.6,2.7})); f.initialize();
    auto speed = KinematicMagnitudeRateIeJe::With(VelIeJeO::With(f.ends[0],f.ends[1]));
    auto spin = KinematicMagnitudeRateIeJe::With(OmeIeJeO::With(f.ends[0],f.ends[1]));
    speed->simUpdateAll(); spin->simUpdateAll();
    EXPECT_NEAR(speed->value(), std::sqrt(.38), 1e-13);
    EXPECT_NEAR(spin->value(), 3, 1e-13);
    EXPECT_TRUE(speed->isKinedotIJ()); EXPECT_FALSE(speed->isKineIJ());
    ForceFixture other;
    EXPECT_THROW(VelIeJeO::With(f.ends[0],other.ends[1]), SimulationStoppingError);
}

TEST(ReachableMagnitudeAPI, CoordinateAndRateDerivativesMatchFiniteDifferences) {
    for (bool angular : {false,true}) {
        ForceFixture f(true); f.parts[1]->setomeOpO(column({1.2,1.6,2.7})); f.initialize();
        std::shared_ptr<KinematicVectorRateIeJe> vector = angular ?
            std::static_pointer_cast<KinematicVectorRateIeJe>(OmeIeJeO::With(f.ends[0],f.ends[1])) :
            std::static_pointer_cast<KinematicVectorRateIeJe>(VelIeJeO::With(f.ends[0],f.ends[1]));
        auto magnitude = KinematicMagnitudeRateIeJe::With(vector);
        auto evaluate = [&] { f.update(); magnitude->simUpdateAll(); return magnitude->value(); };
        evaluate();
        for (size_t body=0;body<2;++body) for (int kind=0;kind<4;++kind) {
            auto frame = f.parts[body]->partFrame;
            auto variables = kind==0 ? frame->qX() : kind==1 ? frame->qE() : kind==2 ? frame->qXdot() : frame->qEdot();
            auto gradient = kind==0 ? magnitude->pvaluepX(frame.get()) : kind==1 ? magnitude->pvaluepE(frame.get()) :
                kind==2 ? magnitude->pvaluepXdot(frame.get()) : magnitude->pvaluepEdot(frame.get());
            ASSERT_TRUE(gradient);
            for(size_t axis=0;axis<variables->size();++axis) {
                const double original=variables->at(axis), step=1e-6;
                variables->at(axis)=original+step; const double plus=evaluate();
                variables->at(axis)=original-step; const double minus=evaluate();
                variables->at(axis)=original; evaluate();
                EXPECT_NEAR(gradient->at(axis),(plus-minus)/(2*step),2e-8) << angular << ',' << body << ',' << kind << ',' << axis;
            }
        }
    }
}

namespace {
TEST(LoadOutputScaling, ParsedInlineLawRecoversSIAndDifferentiatesInSolverCoordinates) {
    auto units = std::make_shared<Units>(0.25, 2.0, 0.5, 1.0);
    ForceFixture f(false, units);
    // Solver coordinates represent 0.75 m separation, -1.0 m/s and 2.0 rad/s.
    f.parts[1]->setqX(column({1.5, 0.0, 0.0}));
    f.parts[1]->setqXdot(column({-0.5, 0.0, 0.0}));
    f.parts[1]->setomeOpO(column({0.7, -0.4, 0.7}));
    auto assembly = ASMTAssembly::With();
    assembly->mbdSystem = f.system;
    auto source = ASMTForceTorqueInLine::With();
    assembly->addForceTorque(source);
    source->markerI = ASMTMarker::With();
    source->markerJ = ASMTMarker::With();
    source->markerI->mbdObject = f.ends[0];
    source->markerJ->mbdObject = f.ends[1];
    source->tensionFunc = "32.0*(rIJ(self)-0.25)+4.0*vrIJ(self)+8.0*time";
    source->twistFunc = "2.0*omeIJ(self)";
    source->createMbD();
    auto load = std::dynamic_pointer_cast<ForceTorqueInLine>(source->mbdObject);
    ASSERT_TRUE(load);
    auto force = load->forceFunctions->front();
    auto torque = load->torqueFunctions->front();
    auto distance = force->kineIJs->at(0);
    source->nondimensionalizeInputs(units);
    load->nondimensionalize(units);
    EXPECT_EQ(distance, force->kineIJs->at(0));
    EXPECT_EQ(force.get(), distance->mbdObject->owner);
    f.initialize();
    f.system->mbdTimeValue(2.0);
    f.update();
    EXPECT_NEAR(1.0, load->aFIeO->at(0), 1.0e-12);
    EXPECT_NEAR(0.5, load->aTIeO->at(0), 1.0e-12);
    auto output = std::dynamic_pointer_cast<ForceTorqueData>(source->dataFromMbD());
    ASSERT_TRUE(output);
    EXPECT_NEAR(16.0, output->aFIO->at(0), 1.0e-12);
    EXPECT_NEAR(4.0, output->aTIO->at(0), 1.0e-12);
    auto frame = f.parts[1]->partFrame.get();
    EXPECT_NEAR(1.0, force->pvaluepX(frame)->at(0), 1.0e-12);
    EXPECT_NEAR(0.5, force->pvaluepXdot(frame)->at(0), 1.0e-12);
    EXPECT_NEAR(1.0, torque->pFTpkinedotIJFuncs->at(0)->getValue(), 1.0e-12);
    EXPECT_NEAR(0.125, force->getformula()->differentiateWRT(f.system->time)->getValue(), 1.0e-12);
    f.parts[1]->setqX(column({2.0, 0.0, 0.0}));
    f.update();
    EXPECT_NEAR(1.5, load->aFIeO->at(0), 1.0e-12);
}

TEST(LoadOutputScaling, AllGeneralComponentsCommitTogetherAndCanRetry) {
    ForceFixture f;
    auto load = ForceTorqueGeneral::With(f.ends[0], f.ends[1], nullptr);
    auto units = std::make_shared<Units>(0.25, 2.0, 0.5, 1.0);
    auto original = Constant::With(16.0);
    for (size_t i = 0; i < 3; ++i) {
        load->forceFunctions->at(i)->setformula(i == 0 ? original : Constant::With(16.0 * (i + 1)));
        if (i < 2) load->torqueFunctions->at(i)->setformula(Constant::With(-8.0 * (i + 1)));
    }
    EXPECT_THROW(load->nondimensionalize(units), SimulationStoppingError);
    EXPECT_EQ(original, load->forceFunctions->front()->getformula());
    load->torqueFunctions->back()->setformula(Constant::With(-24.0));
    EXPECT_THROW(load->nondimensionalize(nullptr), SimulationStoppingError);
    units->force = 1.0;
    EXPECT_THROW(load->nondimensionalize(units), SimulationStoppingError);
    units->calc();
    units->torque = 0.0;
    EXPECT_THROW(load->nondimensionalize(units), SimulationStoppingError);
    units->calc();
    load->nondimensionalize(units);
    EXPECT_THROW(load->nondimensionalize(units), SimulationStoppingError);
    f.system->addForceTorque(load);
    f.initialize();
    for (size_t i = 0; i < 3; ++i) {
        const double expected = static_cast<double>(i + 1);
        EXPECT_DOUBLE_EQ(expected, load->aFIeO->at(i));
        EXPECT_DOUBLE_EQ(-expected, load->aTIeO->at(i));
    }
}

TEST(LoadOutputScaling, IdentityPreservesFormulaAndLateConversionIsRejected) {
    ForceFixture f;
    auto load = ForceTorqueInLine::With(f.ends[0], f.ends[1]);
    auto formula = Constant::With(7.0);
    load->setTension(formula);
    load->setTwist(formula);
    load->nondimensionalize(f.system->mbdUnits);
    EXPECT_EQ(formula, load->forceFunctions->front()->getformula());
    EXPECT_EQ(formula, load->torqueFunctions->front()->getformula());
    EXPECT_THROW(load->nondimensionalize(f.system->mbdUnits), SimulationStoppingError);
    EXPECT_THROW(load->setTwist(Constant::With(0.0)), SimulationStoppingError);
    auto late = ForceTorqueInLine::With(f.ends[0], f.ends[1]);
    late->setTension(formula);
    late->setTwist(formula);
    f.system->addForceTorque(late);
    f.initialize();
    EXPECT_THROW(late->nondimensionalize(f.system->mbdUnits), SimulationStoppingError);
}

struct ParsedLoadInputs : testing::Test {
    ForceFixture fixture;
    std::shared_ptr<ASMTAssembly> assembly = ASMTAssembly::With();
    std::shared_ptr<Units> units = std::make_shared<Units>(0.25, 2.0, 0.5, 1.0);

    void attach(const std::shared_ptr<ASMTForceTorque>& source) {
        assembly->mbdSystem = fixture.system;
        assembly->addForceTorque(source);
        source->markerI = ASMTMarker::With();
        source->markerJ = ASMTMarker::With();
        source->markerI->mbdObject = fixture.ends[0];
        source->markerJ->mbdObject = fixture.ends[1];
    }
};

TEST_F(ParsedLoadInputs, InlineRegistersNestedInputsAndKeepsIndependentOccurrences) {
    auto source = ASMTForceTorqueInLine::With();
    attach(source);
    source->tensionFunc = "rIJ(self)+rIJ(self)+2.0*vrIJ(self)";
    source->twistFunc = "abs(omeIJ(self))";
    fixture.parts[1]->setomeOpO(column({1.2, 1.6, 2.7}));
    EXPECT_THROW(source->nondimensionalizeInputs(units), SimulationStoppingError);
    source->createMbD();
    auto load = std::dynamic_pointer_cast<ForceTorqueInLine>(source->mbdObject);
    ASSERT_TRUE(load);
    auto tension = load->forceFunctions->front();
    ASSERT_EQ(2u, tension->kineIJs->size());
    EXPECT_THROW(source->nondimensionalizeInputs(nullptr), SimulationStoppingError);
    source->nondimensionalizeInputs(units);
    EXPECT_THROW(source->nondimensionalizeInputs(units), SimulationStoppingError);
    fixture.initialize();
    for (auto& derivative : *tension->pFTpkineIJFuncs)
        EXPECT_DOUBLE_EQ(0.5, derivative->getValue());
    EXPECT_DOUBLE_EQ(4.0, tension->pFTpkinedotIJFuncs->at(0)->getValue());
    EXPECT_NEAR(12.0, load->torqueFunctions->front()->value(), 1.0e-12);
    EXPECT_EQ("abs(omeIJ(self))", source->twistFunc);
}

TEST_F(ParsedLoadInputs, GeneralRegistersAllComponentsAndPreservesTime) {
    auto source = ASMTForceTorqueGeneral::With();
    attach(source);
    for (size_t i = 0; i < 3; ++i) {
        source->aFIeKe->at(i) = "vIJ(self)";
        source->aTIeKe->at(i) = "omeIJKi(self,I," + std::to_string(i + 1) + ")+time";
    }
    source->createMbD();
    source->nondimensionalizeInputs(units);
    auto load = std::dynamic_pointer_cast<ForceTorqueGeneral>(source->mbdObject);
    ASSERT_TRUE(load);
    for (size_t i = 0; i < 3; ++i) {
        auto force = load->forceFunctions->at(i);
        auto torque = load->torqueFunctions->at(i);
        EXPECT_DOUBLE_EQ(2.0, force->getformula()->differentiateWRT(force->kinedotIJs->at(0))->getValue());
        EXPECT_DOUBLE_EQ(4.0, torque->getformula()->differentiateWRT(torque->kinedotIJs->at(0))->getValue());
        EXPECT_DOUBLE_EQ(1.0, torque->getformula()->differentiateWRT(fixture.system->time)->getValue());
    }
}

TEST_F(ParsedLoadInputs, RejectsLateConversionAfterDerivativesAreBuilt) {
    auto source = ASMTForceTorqueInLine::With();
    attach(source);
    source->tensionFunc = "rIJ(self)";
    source->twistFunc = "0.0";
    source->createMbD();
    fixture.initialize();
    EXPECT_THROW(source->nondimensionalizeInputs(units), SimulationStoppingError);
}

TEST_F(ParsedLoadInputs, RebuildReplacesRegistrationsOnlyAfterSuccessfulParsing) {
    auto source = ASMTForceTorqueInLine::With();
    attach(source);
    source->tensionFunc = "rIJ(self)";
    source->twistFunc = "0.0";
    source->createMbD();
    auto first = std::dynamic_pointer_cast<ForceTorqueInLine>(source->mbdObject);
    ASSERT_TRUE(first);
    auto previous = first->forceFunctions->front();
    source->twistFunc = "vrIJ(self,I,1)";
    EXPECT_THROW(source->createMbD(), SimulationStoppingError);
    EXPECT_EQ(first, source->mbdObject);
    source->nondimensionalizeInputs(units);
    source->twistFunc = "0.0";
    source->createMbD();
    source->nondimensionalizeInputs(Units::With());
    auto current = std::dynamic_pointer_cast<ForceTorqueInLine>(source->mbdObject)->forceFunctions->front();
    EXPECT_DOUBLE_EQ(0.5, previous->getformula()->differentiateWRT(previous->kineIJs->at(0))->getValue());
    EXPECT_DOUBLE_EQ(1.0, current->getformula()->differentiateWRT(current->kineIJs->at(0))->getValue());
    source->deleteMbD();
    EXPECT_THROW(source->nondimensionalizeInputs(units), SimulationStoppingError);
}
}

TEST(ReachableMagnitudeAPI, ParserBindsScalarQuantitiesInSI) {
    ForceFixture f; f.parts[1]->setomeOpO(column({1.2,1.6,2.7})); f.initialize();
    auto assembly = ASMTAssembly::With(); assembly->mbdSystem=f.system;
    auto connector = ASMTForceTorqueInLine::With(); connector->owner=assembly.get();
    connector->markerI=ASMTMarker::With(); connector->markerJ=ASMTMarker::With();
    connector->markerI->mbdObject=f.ends[0]; connector->markerJ->mbdObject=f.ends[1];
    auto placeholder=ASMTSymbolicFunctionIJ::With(); placeholder->geoIJ=connector;
    auto parser=FunctionParser::With(); parser->owner=connector.get();
    parser->geoIJs=std::make_shared<std::map<std::string,std::shared_ptr<ASMTSymbolicFunctionIJ>>>();
    parser->geoIJs->insert({"self",placeholder});
    for (const auto& name : {"vIJ","omeIJ"}) {
        ASSERT_NO_THROW(parser->parseString(std::string(name)+"(self)")); auto expression=parser->stack->top();
        ASSERT_NO_THROW(expression->createMbD());
        auto bound=std::dynamic_pointer_cast<ASMTSymbolicFunctionIJ>(expression);
        ASSERT_TRUE(bound);
        auto native=std::dynamic_pointer_cast<MbDSymbolicFunction>(bound->xx); ASSERT_TRUE(native);
        auto quantity=std::dynamic_pointer_cast<KinematicMagnitudeRateIeJe>(native->mbdObject); ASSERT_TRUE(quantity);
        quantity->simUpdateAll();
        const bool angular=std::string(name)=="omeIJ";
        EXPECT_NEAR(expression->getValue(), angular ? 3.0 : std::sqrt(0.38), 1.0e-12);
        EXPECT_DOUBLE_EQ(expression->differentiateWRT(native)->getValue(), 1.0);
    }
}

TEST(ReachableMagnitudeAPI, OwnedVectorUpdatesOnceAtForceConsumersAfterBothTraversals) {
    ForceFixture f;
    auto vector=std::make_shared<CountedMagnitudeVelocity>(f.ends[0],f.ends[1]);
    auto quantity=MbDSymbolicFunction::With(KinematicMagnitudeRateIeJe::With(vector));
    auto load=ForceTorqueGeneral::With(f.ends[0],f.ends[1],nullptr);
    load->setForceFunctions(FullColumn<Symsptr>::With(3,Constant::With(0)));
    load->setTorqueFunctions(FullColumn<Symsptr>::With(3,Constant::With(0)));
    load->forceFunctions->front()->setformula(quantity); f.system->addForceTorque(load); f.initialize();
    for(bool includeForces:{false,true}) for(auto phase:{&Item::postInput,&Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput}) {
        f.parts[1]->setqXdot(column({3,4,0})); vector->updates=0;
        if(includeForces) f.update(phase);
        else {
            // This traversal excludes forces. Dispatch the consumer afterward,
            // with frame dependencies refreshed by that traversal.
            f.system->partsJointsMotionsLimitsDo([&](auto item){(item.get()->*phase)();});
            (load.get()->*phase)();
        }
        EXPECT_EQ(vector->updates,1u);
        EXPECT_NEAR(load->aFIeO->at(0),5,1e-12);
        // The load registers one displacement; its magnitude dependency adds none.
        EXPECT_EQ(f.system->dispIeJeOs->size(),1u);
    }
}

TEST(ReachableMagnitudeAPI, SharedBodyQueriesSumBothEndpointRoles) {
    ForceFixture f(true);
    auto marker=f.parts[0]->partFrame->createMarkerFrame("secondMagnitudeMarker");
    marker->rpmp=column({-.5,.2,1}); f.parts[0]->partFrame->addMarkerFrame(marker);
    auto second=marker->endFrames->front(); f.initialize();
    auto speed=KinematicMagnitudeRateIeJe::With(VelIeJeO::With(f.ends[0],second));
    auto spin=KinematicMagnitudeRateIeJe::With(OmeIeJeO::With(f.ends[0],second));
    auto evaluate=[&]{f.update();speed->simUpdateAll();return speed->value();}; evaluate(); spin->simUpdateAll();
    auto frame=f.parts[0]->partFrame;
    auto translationRate=speed->pvaluepXdot(frame.get());
    for(double value:*translationRate) EXPECT_DOUBLE_EQ(value,0);
    EXPECT_DOUBLE_EQ(spin->value(),0);
    auto angularRate = spin->pvaluepEdot(frame.get());
    for(double value:*angularRate) EXPECT_DOUBLE_EQ(value,0);
    for(bool rate:{false,true}) {
        FColDsptr variables=rate ? std::static_pointer_cast<FullColumn<double>>(frame->qEdot()) : std::static_pointer_cast<FullColumn<double>>(frame->qE());
        auto gradient=rate ? speed->pvaluepEdot(frame.get()) : speed->pvaluepE(frame.get());
        for(size_t axis=0;axis<4;++axis) {
            const double original=variables->at(axis), step=1e-6;
            variables->at(axis)=original+step;const double plus=evaluate();
            variables->at(axis)=original-step;const double minus=evaluate();
            variables->at(axis)=original;evaluate();
            EXPECT_NEAR(gradient->at(axis),(plus-minus)/(2*step),2e-8)<<rate<<','<<axis;
        }
    }
}
