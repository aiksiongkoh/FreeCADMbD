#include "pch.h"
#include "SymbolicParser.h"
#include "Power.h"
#include "Reciprocal.h"
#include "Ln.h"
#include "Abs.h"
#include "Constant.h"
#include "SymTime.h"
#include "PhysicalTime.h"
#include "ASMTAssembly.h"
#include "ASMTTime.h"
#include "System.h"
#include "Arguments.h"
#include "Sine.h"
#include "Cosine.h"
#include "Polynomial.h"
#include "Product.h"
#include "PiecewiseFunction.h"
#include "StepFunction.h"
#include "RampStepFunction.h"
#include "Exponential.h"
#include "Log10.h"
#include "ArcSine.h"
#include "ArcTan.h"
#include "GeneralSpline.h"
#include "DifferentiatedGeneralSpline.h"
#include "FunctionParser.h"
#include "ASMTrIJ.h"
#include "ASMTrIJKi.h"
#include "ASMTvIJ.h"
#include "ASMTvIJKi.h"
#include "ASMTOmegaIJ.h"
#include "ASMTvrIJ.h"
#include "ASMTAngleIJz.h"
#include "ASMTOmegaIJKi.h"
#include "ASMTMarker.h"
#include "ASMTForceTorqueInLine.h"
#include "EndFrameq.h"
#include "MbDSymbolicFunction.h"
#include "ExpressionX.h"
#include "Integral.h"
#include "Negative.h"
#include "ArcTan2.h"
#include "Sum.h"
#include "SimulationStoppingError.h"
#include <cmath>
#include <limits>
#include <tuple>
#include <array>

using namespace MbD;

namespace {
// Fixed SI values isolate symbolic binding from the geometry calculation.
class FixedSIQuantity : public KinematicScalarIeJe {
public:
    double value() override { return 3.0; }
};
template<class Quantity> class FixedASMTScalar : public Quantity {
public:
    std::shared_ptr<KinematicScalarIeJe> mbdKineIeJeWith(EndFrmsptr, EndFrmsptr) override {
        return std::make_shared<FixedSIQuantity>();
    }
};
template<class Quantity> class FixedComponent : public Quantity {
public:
    EndFrmsptr selectedFrame;
    std::shared_ptr<KinematicScalarIeJe> kinematicWith(EndFrmsptr, EndFrmsptr, EndFrmsptr reference, size_t) override {
        selectedFrame = reference;
        return std::make_shared<FixedSIQuantity>();
    }
};
using FixedASMTComponent = FixedComponent<ASMTOmegaIJKi>;
std::shared_ptr<ASMTItemIJ> bindingPair() {
    auto pair = ASMTItemIJ::With();
    pair->markerI = ASMTMarker::With(); pair->markerJ = ASMTMarker::With();
    pair->markerI->mbdObject = EndFrameq::With(); pair->markerJ->mbdObject = EndFrameq::With();
    return pair;
}
}

TEST(SymbolicQuantityScaling, ScalarAndComponentBindingsRecoverSIAndScaleDerivatives) {
    auto assembly = ASMTAssembly::With();
    auto units = std::make_shared<Units>(0.25, 2.0, 0.5, 1.0);
    auto verify = [&](std::shared_ptr<ASMTSymbolicFunctionIJ> quantity, double scale) {
        SCOPED_TRACE(typeid(*quantity).name());
        quantity->owner = assembly.get();
        quantity->geoIJ = bindingPair();
        quantity->createMbD();
        auto native = quantity->xx;
        auto repeated = Symbolic::sum(quantity, quantity);
        auto formula = repeated->simplified(repeated);
        EXPECT_DOUBLE_EQ(6.0, formula->getValue());
        quantity->nondimensionalize(units);
        EXPECT_EQ(native, quantity->xx);
        EXPECT_DOUBLE_EQ(3.0, native->getValue());
        EXPECT_DOUBLE_EQ(3.0 * scale, quantity->getValue());
        EXPECT_DOUBLE_EQ(6.0 * scale, formula->getValue());
        EXPECT_DOUBLE_EQ(2.0 * scale, formula->differentiateWRT(native)->getValue());
        if (scale == 1.0) EXPECT_EQ(native, quantity->expression);
        auto finalized = quantity->expression;
        EXPECT_THROW(quantity->nondimensionalize(units), SimulationStoppingError);
        EXPECT_THROW(quantity->createMbD(), SimulationStoppingError);
        EXPECT_EQ(finalized, quantity->expression);
    };
    verify(std::make_shared<FixedASMTScalar<ASMTrIJ>>(), 0.5);
    verify(std::make_shared<FixedASMTScalar<ASMTvIJ>>(), 2.0);
    verify(std::make_shared<FixedASMTScalar<ASMTvrIJ>>(), 2.0);
    verify(std::make_shared<FixedASMTScalar<ASMTOmegaIJ>>(), 4.0);
    verify(std::make_shared<FixedASMTScalar<ASMTAngleIJz>>(), 1.0);
    auto component = [&](std::shared_ptr<ASMTSymbolicFunctionIJKi> quantity, double scale) {
        quantity->markerKSign = "I";
        quantity->axisK = 0;
        verify(quantity, scale);
    };
    component(std::make_shared<FixedComponent<ASMTrIJKi>>(), 0.5);
    component(std::make_shared<FixedComponent<ASMTvIJKi>>(), 2.0);
    component(std::make_shared<FixedASMTComponent>(), 4.0);
}

TEST(SymbolicQuantityScaling, BatchDeduplicatesSkipsExpiredAndRetriesWithoutPartialChanges) {
    auto assembly = ASMTAssembly::With();
    auto units = std::make_shared<Units>(0.25, 2.0, 0.5, 1.0);
    auto distance = std::make_shared<FixedASMTScalar<ASMTrIJ>>();
    auto speed = std::make_shared<FixedASMTScalar<ASMTvrIJ>>();
    distance->owner = speed->owner = assembly.get();
    distance->geoIJ = speed->geoIJ = bindingPair();
    distance->createMbD();
    std::vector<std::weak_ptr<ASMTSymbolicFunctionIJ>> inputs{distance, {}, distance, speed};
    EXPECT_THROW(ASMTSymbolicFunctionIJ::nondimensionalizeAll(inputs, units), SimulationStoppingError);
    EXPECT_EQ(distance->xx, distance->expression);
    speed->createMbD();
    ASMTSymbolicFunctionIJ::nondimensionalizeAll(inputs, units);
    EXPECT_DOUBLE_EQ(1.5, distance->getValue());
    EXPECT_DOUBLE_EQ(6.0, speed->getValue());
}

TEST(SymbolicQuantityScaling, InvalidInputsPreserveBindingForRetryAndIdentityFinalizesOnce) {
    auto assembly = ASMTAssembly::With();
    auto quantity = std::make_shared<FixedASMTScalar<ASMTvrIJ>>();
    auto units = Units::With();
    EXPECT_THROW(quantity->nondimensionalize(units), SimulationStoppingError);
    quantity->owner = assembly.get();
    quantity->geoIJ = bindingPair();
    quantity->createMbD();
    auto native = quantity->xx;
    EXPECT_THROW(quantity->nondimensionalize(nullptr), SimulationStoppingError);
    for (double value : {0.0, -1.0, 2.0, std::numeric_limits<double>::quiet_NaN()}) {
        units->velocity = value;
        EXPECT_THROW(quantity->nondimensionalize(units), SimulationStoppingError);
        EXPECT_EQ(native, quantity->expression);
    }
    units->calc();
    quantity->nondimensionalize(units);
    EXPECT_EQ(native, quantity->expression);
    EXPECT_THROW(quantity->nondimensionalize(units), SimulationStoppingError);
}

TEST(HierarchyParserContract, ScalarAndComponentArgumentsAreTypedValidatedAndRecoverable) {
    auto parser = FunctionParser::With();
    parser->geoIJs = std::make_shared<std::map<std::string, std::shared_ptr<ASMTSymbolicFunctionIJ>>>();
    auto placeholder = ASMTSymbolicFunctionIJ::With(); placeholder->geoIJ = bindingPair();
    parser->geoIJs->insert({"self", placeholder});
    for (const std::string input : {
        "vrIJ(self,I,1)", "vIJ(self,I,1)", "omeIJ(self,I,1)",
        "omeIJKi(self)", "omeIJKi(self,I,1", "omeIJKi(self,I 1)",
        "omeIJKi(self,I,0)", "omeIJKi(self,I,4)", "omeIJKi(self,I,1.5)",
        "omeIJKi(self,I,1e300)", "omeIJKi(self,I,-1)", "omeIJKi(self,O,1)",
        "omeIJKi(self,K,1)", "omeIJKi(self,I,1,2)"}) {
        SCOPED_TRACE(input);
        EXPECT_THROW(parser->parseString(input), SimulationStoppingError);
        EXPECT_TRUE(parser->stack->empty());
        ASSERT_NO_THROW(parser->parseString("vrIJ(self)"));
        EXPECT_EQ(std::dynamic_pointer_cast<ASMTSymbolicFunctionIJ>(parser->stack->top())->geoIJ, placeholder->geoIJ);
    }
    for (const std::string frame : {"I", "J"}) for (int axis : {1, 2, 3}) {
        parser->parseString("omeIJKi(self," + frame + "," + std::to_string(axis) + ")");
        auto component = std::dynamic_pointer_cast<ASMTSymbolicFunctionIJKi>(parser->stack->top());
        ASSERT_TRUE(component); EXPECT_EQ(component->markerKSign, frame); EXPECT_EQ(component->axisK, axis - 1u);
        EXPECT_EQ(component->geoIJ, placeholder->geoIJ);
    }
    auto unconfigured = FunctionParser::With();
    EXPECT_THROW(unconfigured->parseString("vrIJ(self)"), SimulationStoppingError);
}

TEST(HierarchyBindingContract, ScalarAndComponentQuantitiesPreserveSIValues) {
    auto assembly = ASMTAssembly::With(); assembly->mbdSystem = System::With();
    auto pair = bindingPair();
    std::vector<std::shared_ptr<ASMTSymbolicFunctionIJ>> quantities{
        std::make_shared<FixedASMTScalar<ASMTrIJ>>(), std::make_shared<FixedASMTScalar<ASMTvrIJ>>(),
        std::make_shared<FixedASMTScalar<ASMTAngleIJz>>()};
    for (const auto& quantity : quantities) {
        quantity->owner = assembly.get();
        quantity->geoIJ = pair;
        ASSERT_NO_THROW(quantity->createMbD());
        EXPECT_DOUBLE_EQ(3.0, quantity->getValue());
        auto native = std::dynamic_pointer_cast<MbDSymbolicFunction>(quantity->xx);
        ASSERT_TRUE(native);
        EXPECT_EQ(native, quantity->expression);
        EXPECT_DOUBLE_EQ(1.0, quantity->differentiateWRT(native)->getValue());
        quantity->owner = nullptr;
        EXPECT_THROW(quantity->createMbD(), SimulationStoppingError);
        EXPECT_EQ(native, quantity->expression);
        quantity->owner = assembly.get();
    }
    auto component = std::make_shared<FixedASMTComponent>();
    component->owner = assembly.get(); component->geoIJ = pair; component->axisK = 1;
    for (const std::string frame : {"I", "J"}) {
        component->markerKSign = frame; ASSERT_NO_THROW(component->createMbD());
        EXPECT_DOUBLE_EQ(3.0, component->getValue());
        EXPECT_EQ(component->xx, component->expression);
        EXPECT_DOUBLE_EQ(1.0, component->differentiateWRT(component->xx)->getValue());
        EXPECT_EQ(component->selectedFrame, frame == "I" ? pair->markerI->mbdObject : pair->markerJ->mbdObject);
    }
    auto oldExpression = component->expression;
    component->axisK = 3; EXPECT_THROW(component->createMbD(), SimulationStoppingError);
    component->axisK = 1; component->markerKSign = "O"; EXPECT_THROW(component->createMbD(), SimulationStoppingError);
    EXPECT_EQ(component->expression, oldExpression);
}

TEST(HierarchyIdentityContract, EveryAffectedWrapperHonorsProtectedTransformationsAndRepeatedPartials) {
    auto time = std::make_shared<SymTime>();
    auto polynomial = Polynomial::With(time, std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}));
    auto piecewise = PiecewiseFunction::With(time,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Sine::With(time), Cosine::With(time)}),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1)}));
    auto wrapper = ExpressionX::With(); wrapper->xexpression(time, Sine::With(time));
    std::vector<Symsptr> nodes{polynomial, Negative::With(time), Sine::With(time)->integrateWRT(time), piecewise, wrapper};
    for (const auto& node : nodes) {
        auto stop = std::make_shared<std::unordered_set<Symsptr>>(); stop->insert(node);
        EXPECT_EQ(node->expandUntil(node, stop), node); EXPECT_EQ(node->simplifyUntil(node, stop), node);
        EXPECT_EQ(node->expandUntil(stop), node);
        auto first = Sine::With(node)->differentiateWRT(node), second = first->differentiateWRT(node);
        for (double t : {0.3, 0.7}) {
            time->setValue(t); const double value = node->getValue();
            EXPECT_NEAR(first->getValue(), std::cos(value), 1e-12);
            EXPECT_NEAR(second->getValue(), -std::sin(value), 1e-12);
        }
    }
}

TEST(HierarchyOwnershipContract, SumAndProductClonesOwnTermContainersAndShareOperandIdentity) {
    auto time = std::make_shared<SymTime>(); time->setValue(2);
    std::vector<Symsptr> originals{std::make_shared<Product>(time, Constant::With(2)), std::make_shared<Sum>(time, Constant::With(2))};
    for (auto original : originals) {
        auto clone = original->clonesptr();
        EXPECT_NE(original, clone); EXPECT_NE(original->getTerms(), clone->getTerms());
        EXPECT_EQ(clone->getTerms()->at(0), time);
        clone->addTerm(Constant::With(3));
        EXPECT_EQ(original->getTerms()->size(), 2u); EXPECT_EQ(clone->getTerms()->size(), 3u);
        EXPECT_DOUBLE_EQ(original->getValue(), 4);
        EXPECT_DOUBLE_EQ(clone->getValue(), original->isProduct() ? 12 : 7);
        time->setValue(4);
        EXPECT_DOUBLE_EQ(original->getValue(), original->isProduct() ? 8 : 6);
        EXPECT_DOUBLE_EQ(clone->getValue(), original->isProduct() ? 24 : 9);
        time->setValue(2);
    }
}

TEST(HierarchyLeafContract, NoArgumentSimplificationPreservesLiveOpaqueLeavesAndStackValues) {
    auto time = std::make_shared<SymTime>();
    EXPECT_EQ(time->simplified(), time);
    auto cad = CADSymbolicFunction::With(); cad->xexpression(time, Symbolic::times(Constant::With(2), time));
    EXPECT_EQ(cad->simplified(), cad);
    auto native = MbDSymbolicFunction::With(std::make_shared<FixedSIQuantity>());
    EXPECT_EQ(native->simplified(), native); EXPECT_DOUBLE_EQ(native->simplified()->getValue(), 3);
    EXPECT_DOUBLE_EQ(native->simplified()->differentiateWRT(native)->getValue(), 1);
    for (double t : {0.3, 1.7}) { time->setValue(t); EXPECT_DOUBLE_EQ(cad->simplified()->getValue(), 2 * t); }
    Constant stackValue(4); EXPECT_DOUBLE_EQ(stackValue.simplified()->getValue(), 4);
}

TEST(HierarchyExpressionContract, WrappersBindAndTransformTheirStoredExpression) {
    auto assembly = ASMTAssembly::With(); assembly->mbdSystem = System::With();
    auto wrapper = ExpressionX::With(); wrapper->xexpression(Constant::With(0), assembly->mbdSystem->physicalTime());
    ASSERT_NO_THROW(wrapper->createMbD()); EXPECT_FALSE(wrapper->isConstant());
    auto simple = wrapper->simplified();
    auto sine = Sine::With(wrapper)->simplified();
    auto derivative = sine->differentiateWRT(assembly->mbdSystem->time);
    for (double t : {0.0, 0.4, 1.2}) {
        assembly->mbdSystem->mbdTimeValue(t);
        EXPECT_NEAR(simple->getValue(), t, 1.0e-12);
        EXPECT_NEAR(sine->getValue(), std::sin(t), 1.0e-12);
        EXPECT_NEAR(derivative->getValue(), std::cos(t), 1.0e-12);
    }
    auto constant = ExpressionX::With(); constant->xexpression(assembly->mbdSystem->physicalTime(), Constant::With(4));
    EXPECT_TRUE(constant->isConstant());
    EXPECT_DOUBLE_EQ(Symbolic::times(constant, Constant::With(2))->simplified()->getValue(), 8);
}

TEST(HierarchyNumericalContract, HornerEvaluationAvoidsOverflowFromUnusedPowers) {
    auto time = std::make_shared<SymTime>();
    auto constant = Polynomial::With(time, std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 0, 0}));
    auto scaled = Polynomial::With(time, std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 1e-300, 0, 0, 0}));
    for (double t : {-1e300, -1e200, 1e200, 1e300}) {
        time->setValue(t); EXPECT_DOUBLE_EQ(constant->getValue(), 1);
        EXPECT_NEAR(scaled->getValue(), 1 + 1e-300 * t, 1e-12);
        EXPECT_TRUE(std::isfinite(scaled->getValue()));
    }
}

TEST(HierarchyPrintingContract, ValidEmptyIdentitiesAndSingleLevelStepsHavePrintableRepresentations) {
    EXPECT_EQ(std::make_shared<Product>()->str(), "1");
    EXPECT_EQ(std::make_shared<Sum>()->str(), "0");
    auto time = std::make_shared<SymTime>();
    auto step = std::make_shared<StepFunction>(time, std::make_shared<std::vector<double>>(1, 7), std::make_shared<std::vector<double>>());
    EXPECT_DOUBLE_EQ(step->getValue(), 7);
    std::string representation;
    ASSERT_NO_THROW(representation = step->str()); EXPECT_NE(representation.find("7"), std::string::npos);
    EXPECT_NE(representation.find("transitions{"), std::string::npos);
}

TEST(HierarchyCapabilityContract, UnsupportedArcTan2PartialsThrowInsteadOfReturningNull) {
    auto angle = ArcTan2::With(); angle->x = Constant::With(1); angle->y = Constant::With(1);
    EXPECT_NEAR(angle->getValue(), std::atan2(1.0, 1.0), 1e-12);
    EXPECT_THROW(angle->differentiateWRTx(), SimulationStoppingError);
    EXPECT_THROW(angle->differentiateWRTy(), SimulationStoppingError);
}

TEST(UnaryCompletionContract, ExponentialAndBase10LogarithmMatchAnalyticalValuesAndDerivatives) {
    auto time = std::make_shared<SymTime>();
    auto exponential = Exponential::With(Symbolic::sum(Symbolic::times(Constant::With(0.5), time), Constant::With(1)));
    auto logarithm = Log10::With(Symbolic::sum(Symbolic::times(Constant::With(2), time), Constant::With(3)));
    auto expFirst = exponential->differentiateWRT(time), expSecond = expFirst->differentiateWRT(time);
    auto logFirst = logarithm->differentiateWRT(time), logSecond = logFirst->differentiateWRT(time);
    auto simpleExp = exponential->simplified(), simpleLog = logarithm->simplified();
    for (double t : {-0.5, 0.0, 0.7}) {
        time->setValue(t);
        const double e = std::exp(0.5 * t + 1), x = 2 * t + 3;
        EXPECT_NEAR(simpleExp->getValue(), e, 1e-12);
        EXPECT_NEAR(expFirst->getValue(), 0.5 * e, 1e-12);
        EXPECT_NEAR(expSecond->getValue(), 0.25 * e, 1e-12);
        EXPECT_NEAR(simpleLog->getValue(), std::log10(x), 1e-12);
        EXPECT_NEAR(logFirst->getValue(), 2 / (std::log(10.0) * x), 1e-12);
        EXPECT_NEAR(logSecond->getValue(), -4 / (std::log(10.0) * x * x), 1e-12);
    }
    EXPECT_NEAR(Exponential::With(Constant::With(1))->simplified()->getValue(), std::exp(1.0), 1e-12);
    EXPECT_DOUBLE_EQ(Log10::With(Constant::With(100))->simplified()->getValue(), 2);
}

TEST(UnaryCompletionContract, ParsedInverseTrigonometricFunctionsSimplifyAndDifferentiateTwice) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const std::string name : {"asin", "arcsin", "arctan"}) {
        SCOPED_TRACE(name);
        const bool sine = name != "arctan";
        const double slope = sine ? 0.5 : 2;
        parser->parseString(name + "(" + std::to_string(slope) + "*time)");
        auto expression = parser->stack->top();
        auto simple = expression->simplified(), first = expression->differentiateWRT(time);
        auto second = first->differentiateWRT(time);
        for (double t : {-0.5, 0.0, 0.7}) {
            time->setValue(t); const double x = slope * t;
            const double denominator = sine ? 1 - x * x : 1 + x * x;
            EXPECT_NEAR(simple->getValue(), sine ? std::asin(x) : std::atan(x), 1e-12);
            EXPECT_NEAR(first->getValue(), sine ? slope / std::sqrt(denominator) : slope / denominator, 1e-12);
            EXPECT_NEAR(second->getValue(), sine ? slope * slope * x / std::pow(denominator, 1.5) :
                -2 * slope * slope * x / (denominator * denominator), 1e-12);
            const double h = 1e-6;
            time->setValue(t + h); const double plus = simple->getValue();
            time->setValue(t - h); const double minus = simple->getValue();
            time->setValue(t);
            EXPECT_NEAR((plus - minus) / (2 * h), first->getValue(), 1e-9);
        }
        parser->parseString(name + "(0.5)");
        EXPECT_NEAR(parser->stack->top()->simplified()->getValue(), sine ? std::asin(0.5) : std::atan(0.5), 1e-12);
    }
}

TEST(UnaryCompletionContract, InvalidDomainsAndNullOperandsThrow) {
    EXPECT_THROW(Exponential::With(nullptr), SimulationStoppingError);
    EXPECT_THROW(Log10::With(nullptr), SimulationStoppingError);
    EXPECT_THROW(ArcSine::With(nullptr), SimulationStoppingError);
    EXPECT_THROW(ArcTan::With(nullptr), SimulationStoppingError);
    for (double value : {-2.0, 2.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()})
        EXPECT_THROW(ArcSine::With(Constant::With(value))->getValue(), SimulationStoppingError);
    for (double value : {-1.0, 0.0, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()})
        EXPECT_THROW(Log10::With(Constant::With(value))->getValue(), SimulationStoppingError);
    EXPECT_THROW(Exponential::With(Constant::With(1000))->getValue(), SimulationStoppingError);
    EXPECT_THROW(ArcTan::With(Constant::With(std::numeric_limits<double>::infinity()))->getValue(), SimulationStoppingError);
    EXPECT_NEAR(ArcSine::With(Constant::With(1))->getValue(), std::asin(1.0), 1e-12);
    EXPECT_DOUBLE_EQ(ArcSine::With(Constant::With(1))->differentiateWRT(std::make_shared<SymTime>())->getValue(), 0);
    auto time = std::make_shared<SymTime>(); auto derivative = ArcSine::With(time)->differentiateWRT(time);
    time->setValue(1); EXPECT_THROW(derivative->getValue(), SimulationStoppingError);
}

TEST(ASMTTimeContract, IndependentSecondsRejectNonfiniteAssignments) {
    auto assembly = ASMTAssembly::With();
    const auto time = assembly->geoTime();
    EXPECT_EQ("time", time->getName());
    EXPECT_DOUBLE_EQ(0.0, time->getValue());
    for (double value : {-3.0, 0.0, 1.0e20, 2.5}) {
        time->setValue(value);
        EXPECT_DOUBLE_EQ(value, time->getValue());
    }
    EXPECT_THROW(time->setValue(std::numeric_limits<double>::infinity()), SimulationStoppingError);
    EXPECT_THROW(time->setValue(std::numeric_limits<double>::quiet_NaN()), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(2.5, time->getValue());
}

TEST(SymbolicArgumentContract, MalformedIntegralPiecewiseAndSplineInputsThrowAndParserRecovers) {
    auto time = std::make_shared<SymTime>(); time->setValue(0.5);
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const std::string input : {
        "integral(time)", "integral(time,sin(time),99)",
        "piecewise(time,functions(1),transitions(1,2))", "piecewise(time,functions(1,2),transitions(1),99)",
        "piecewise(time,1,transitions(1))", "piecewise(time,functions(1,2,3),transitions(2,1))",
        "piecewise(time,functions(1,2,3),transitions(1,1))",
        "spline(time,1.5,0,0,1,1)", "spline(time,-1,0,0,1,1)", "spline(time,0,0,0,1,1)",
        "spline(time,1e300,0,0,1,1)", "spline(time,1,0,0,1,1,42)", "spline(time,1,0,0)",
        "spline(time,1,0,0,0,1)"}) {
        SCOPED_TRACE(input);
        EXPECT_THROW(parser->parseString(input), SimulationStoppingError);
        EXPECT_TRUE(parser->stack->empty());
        ASSERT_NO_THROW(parser->parseString("sin(time)"));
        EXPECT_NEAR(parser->stack->top()->getValue(), std::sin(0.5), 1e-12);
    }
    parser->parseString("spline(time,1,0,0,1,1)");
    EXPECT_NEAR(parser->stack->top()->getValue(), 0.5, 1e-12);
    parser->parseString("integral(time,sin(time))");
    EXPECT_NEAR(parser->stack->top()->getValue(), -std::cos(0.5), 1e-12);
}

TEST(SplineInitializationContract, RejectedInitializationPreservesGeometryDerivativesAndEvaluationCache) {
    auto time = std::make_shared<SymTime>(); time->setValue(0.5);
    auto spline = GeneralSpline::With(time);
    auto xs = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1});
    auto ys = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1});
    spline->initxdegreexsys(time, 1, xs, ys, false);
    EXPECT_NEAR(spline->getValue(), 0.5, 1e-12);
    auto ownedXs = spline->xs, ownedYs = spline->ys;
    auto derivatives = spline->derivs;
    for (const auto& knots : std::vector<std::vector<double>>{{0, 0}, {1, 0}, {0, std::numeric_limits<double>::infinity()}}) {
        EXPECT_THROW(spline->initxdegreexsys(time, 1, std::make_shared<std::vector<double>>(knots),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{10, 20})), SimulationStoppingError);
        EXPECT_EQ(spline->xs, ownedXs); EXPECT_EQ(spline->ys, ownedYs); EXPECT_EQ(spline->derivs, derivatives);
        EXPECT_EQ(spline->degree, 1u);
        EXPECT_NEAR(spline->getValue(), 0.5, 1e-12);
        EXPECT_NEAR(spline->differentiateWRT(time)->getValue(), 1, 1e-12);
    }
    EXPECT_THROW(spline->initxdegreexsys(time, 2, xs, ys, true), SimulationStoppingError);
    EXPECT_EQ(spline->derivs, derivatives); EXPECT_FALSE(spline->isCyclic());
    auto newYs = std::make_shared<std::vector<double>>(std::initializer_list<double>{2, 4});
    spline->initxdegreexsys(time, 1, xs, newYs, false);
    EXPECT_NEAR(spline->getValue(), 3, 1e-12);
    EXPECT_NEAR(spline->differentiateWRT(time)->getValue(), 2, 1e-12);
    // Geometry consumers evaluate y(x) directly without a symbolic argument.
    auto geometry = GeneralSpline::With();
    ASSERT_NO_THROW(geometry->initxdegreexsys(nullptr, 1, xs, newYs, false));
    EXPECT_NEAR(geometry->y(0.5), 3, 1e-12);
}

TEST(CompositeDerivativeContract, SumsAndProductsPreserveIdentityAsDifferentiationVariables) {
    auto time = std::make_shared<SymTime>();
    for (bool product : {false, true}) {
        Symsptr argument = product ? Symbolic::times(Constant::With(2), time) : Symbolic::sum(time, Constant::With(1));
        auto sine = Sine::With(argument);
        auto partial = sine->differentiateWRT(argument), secondPartial = partial->differentiateWRT(argument);
        auto total = sine->differentiateWRT(time);
        auto square = Power::With(argument, Constant::With(2));
        auto squarePartial = square->differentiateWRT(argument);
        auto squareSecond = squarePartial->differentiateWRT(argument);
        EXPECT_DOUBLE_EQ(argument->differentiateWRT(argument)->getValue(), 1);
        for (double t : {-0.5, 0.0, 0.7}) {
            time->setValue(t); const double value = product ? 2 * t : t + 1;
            EXPECT_NEAR(partial->getValue(), std::cos(value), 1e-12);
            EXPECT_NEAR(secondPartial->getValue(), -std::sin(value), 1e-12);
            EXPECT_NEAR(total->getValue(), (product ? 2 : 1) * std::cos(value), 1e-12);
            EXPECT_NEAR(squarePartial->getValue(), 2 * value, 1e-12);
            EXPECT_NEAR(squareSecond->getValue(), 2, 1e-12);
        }
        EXPECT_EQ(argument->getTerms()->size(), 2u);
    }
}

TEST(SplineCopyContract, RebindingPreservesDataDerivativesModeAndSnapshotAfterReinitialization) {
    auto time = std::make_shared<SymTime>(), parameter = std::make_shared<SymTime>();
    auto spline = GeneralSpline::With(time);
    auto xs = std::make_shared<std::vector<double>>(std::initializer_list<double>{-1, 0, 1, 2});
    spline->initxdegreexsys(time, 7, xs,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1, 0, 1, 8}), false);
    time->setValue(1.5); spline->getValue(); // Populate the source's interval cache.
    auto copy = std::dynamic_pointer_cast<GeneralSpline>(spline->copyWith(parameter));
    ASSERT_TRUE(copy); ASSERT_TRUE(copy->xs); ASSERT_TRUE(copy->ys); ASSERT_TRUE(copy->derivs);
    EXPECT_EQ(copy->xx, parameter); EXPECT_EQ(copy->degree, 7u); EXPECT_FALSE(copy->isCyclic());
    auto first = copy->differentiateWRT(parameter), second = first->differentiateWRT(parameter);
    for (double p : {-0.5, 0.5, 1.5}) {
        parameter->setValue(p);
        EXPECT_NEAR(copy->getValue(), p * p * p, 1e-10);
        EXPECT_NEAR(first->getValue(), 3 * p * p, 1e-10);
        EXPECT_NEAR(second->getValue(), 6 * p, 1e-10);
    }
    spline->initxdegreexsys(time, 1, xs,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{2, 4, 6, 8}), false);
    parameter->setValue(0.5); EXPECT_NEAR(copy->getValue(), 0.125, 1e-10);
    auto geometry = std::dynamic_pointer_cast<GeneralSpline>(copy->copyWith(nullptr));
    EXPECT_NEAR(geometry->y(0.5), 0.125, 1e-10);
    auto cyclic = GeneralSpline::With(time);
    cyclic->initxdegreexsys(time, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0}), true);
    auto cyclicCopy = std::dynamic_pointer_cast<GeneralSpline>(cyclic->copyWith(parameter));
    EXPECT_TRUE(cyclicCopy->isCyclic());
    parameter->setValue(3.5); EXPECT_NEAR(cyclicCopy->getValue(), 0.5, 1e-12);
}

TEST(SplineOwnershipContract, MutatingOrClearingSuppliedArraysCannotInvalidateTheFittedSpline) {
    auto time = std::make_shared<SymTime>();
    auto xs = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1});
    auto ys = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1});
    auto spline = GeneralSpline::With(time); spline->initxdegreexsys(time, 1, xs, ys, false);
    EXPECT_NE(spline->xs, xs); EXPECT_NE(spline->ys, ys);
    time->setValue(0.5); EXPECT_NEAR(spline->getValue(), 0.5, 1e-12);
    xs->at(1) = 2; ys->at(1) = 99;
    auto derivative = spline->differentiateWRT(time);
    for (double t : {0.5, 1 - 1e-8, 1.0, 1.5}) {
        time->setValue(t);
        EXPECT_NEAR(spline->getValue(), t < 1 ? t : 1, 1e-12);
        EXPECT_NEAR(derivative->getValue(), t < 1 ? 1 : 0, 1e-12);
    }
    xs->clear(); ys->clear(); time->setValue(0.5);
    EXPECT_NEAR(spline->getValue(), 0.5, 1e-12);
}

TEST(SplineReboundDerivativeContract, HigherDerivativesKeepTheirOwnArgumentAndChainRule) {
    auto time = std::make_shared<SymTime>(), parameter = std::make_shared<SymTime>();
    auto spline = GeneralSpline::With(time);
    spline->initxdegreexsys(time, 7,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1, 0, 1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1, 0, 1, 8}), false);
    auto first = DifferentiatedGeneralSpline::With(parameter, spline, 1);
    auto second = first->differentiateWRT(parameter), third = second->differentiateWRT(parameter);
    auto argument = Symbolic::sum(Symbolic::times(Constant::With(2), parameter), Constant::With(1));
    auto composite = DifferentiatedGeneralSpline::With(argument, spline, 1);
    auto compositeFirst = composite->differentiateWRT(parameter), compositeSecond = compositeFirst->differentiateWRT(parameter);
    time->setValue(1.5);
    for (double p : {-0.5, 0.0, 0.25}) {
        parameter->setValue(p); const double x = 2 * p + 1;
        EXPECT_NEAR(first->getValue(), 3 * p * p, 1e-10);
        EXPECT_NEAR(second->getValue(), 6 * p, 1e-10);
        EXPECT_NEAR(third->getValue(), 6, 1e-10);
        EXPECT_NEAR(composite->getValue(), 3 * x * x, 1e-10);
        EXPECT_NEAR(compositeFirst->getValue(), 12 * x, 1e-10);
        EXPECT_NEAR(compositeSecond->getValue(), 24, 1e-10);
    }
}

TEST(AbsNumericalContract, DerivativesRemainFiniteForSubnormalAndLargeNonzeroArguments) {
    auto time = std::make_shared<SymTime>();
    auto absolute = Abs::With(time);
    auto first = absolute->differentiateWRT(time), second = first->differentiateWRT(time);
    auto simple = first->simplified(), clone = first->clonesptr();
    for (double magnitude : {std::numeric_limits<double>::denorm_min(), 1e-310, 1e-200, 1.0, 1e200, std::numeric_limits<double>::max()}) {
        for (double sign : {-1.0, 1.0}) {
            time->setValue(sign * magnitude);
            EXPECT_DOUBLE_EQ(first->getValue(), sign); EXPECT_DOUBLE_EQ(second->getValue(), 0);
            EXPECT_DOUBLE_EQ(simple->getValue(), sign); EXPECT_DOUBLE_EQ(clone->getValue(), sign);
        }
    }
    time->setValue(0); EXPECT_DOUBLE_EQ(absolute->getValue(), 0);
    EXPECT_THROW(first->getValue(), SimulationStoppingError);
    time->setValue(1); EXPECT_DOUBLE_EQ(first->getValue(), 1);
    auto argument = Symbolic::sum(Symbolic::times(Constant::With(2), time), Constant::With(1));
    auto composite = Abs::With(argument)->differentiateWRT(time);
    for (double t : {-1.0, 0.0, 1.0}) {
        time->setValue(t); EXPECT_DOUBLE_EQ(composite->getValue(), t < -0.5 ? -2 : 2);
    }
}

TEST(SymbolicParserContract, UnaryFunctionsRejectWrongArityAndPreserveBinding) {
    auto parser = SymbolicParser::With();
    for (const std::string input : {"sin(0,1)", "cos(0,2)", "abs(1,2)", "asin(0,1)", "arctan(0,1)", "sin()"}) {
        SCOPED_TRACE(input);
        EXPECT_THROW(parser->parseString(input), SimulationStoppingError);
        EXPECT_TRUE(parser->stack->empty());
        ASSERT_NO_THROW(parser->parseString("sin(pi/2)"));
        EXPECT_NEAR(parser->stack->top()->getValue(), 1.0, 1e-12);
    }
    auto original = Constant::With(0.3);
    auto sine = Sine::With(original);
    auto args = Arguments::With();
    EXPECT_THROW(sine->arguments(args), SimulationStoppingError);
    args->terms->push_back(nullptr);
    EXPECT_THROW(sine->arguments(args), SimulationStoppingError);
    args->terms.reset();
    EXPECT_THROW(sine->arguments(args), SimulationStoppingError);
    EXPECT_THROW(sine->arguments(Constant::With(0)), SimulationStoppingError);
    EXPECT_THROW(sine->arguments(nullptr), SimulationStoppingError);
    EXPECT_EQ(sine->xx, original);
    args = Arguments::With(); args->terms->push_back(Constant::With(0.5));
    ASSERT_NO_THROW(sine->arguments(args));
    EXPECT_NEAR(sine->getValue(), std::sin(0.5), 1e-12);
}

TEST(SymbolicParserContract, RejectsMalformedAndOutOfRangeNumericLiterals) {
    auto parser = SymbolicParser::With();
    for (const std::string input : {"1e", "1e+", "1e-", "1efoo", "1d+", "1d-", "1e309", "1d309", "1e-4000", "2+1e+"}) {
        SCOPED_TRACE(input);
        try {
            parser->parseString(input);
            FAIL() << "Malformed or out-of-range number was accepted";
        } catch (const SimulationStoppingError& error) {
            const std::string diagnostic = error.what();
            EXPECT_NE(diagnostic.find(input), std::string::npos);
            EXPECT_NE(diagnostic.find("position"), std::string::npos);
        }
        EXPECT_TRUE(parser->stack->empty());
        ASSERT_NO_THROW(parser->parseString("1e-3"));
        EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), 0.001);
    }
}

TEST(SymbolicParserContract, PreservesDecimalScientificAndLegacyDoubleNotation) {
    auto parser = SymbolicParser::With();
    const std::pair<std::string, double> cases[] = {
        {"0", 0}, {"1.", 1}, {"0.5", 0.5}, {"1e-3", 0.001}, {"1E+3", 1000},
        {"1d-3", 0.001}, {"1D+3", 1000}, {"2d", 2}, {"2D", 2}, {"0.557d", 0.557},
        {"1.25d+2", 125}, {"1e308", 1e308}, {"1e-300", 1e-300},
        {"4.9406564584124654e-324", std::numeric_limits<double>::denorm_min()},
        {"-1d-3", -0.001}, {"+1e-3", 0.001}, {"1d + 2", 3}, {"1.5e-2*2", 0.03}
    };
    for (const auto& [input, expected] : cases) {
        SCOPED_TRACE(input);
        ASSERT_NO_THROW(parser->parseString(input));
        EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), expected);
        if (expected == std::numeric_limits<double>::denorm_min())
            EXPECT_GT(parser->stack->top()->getValue(), 0.0);
    }
}

TEST(SymbolicParserContract, QuotedCommentsSeparateTokensWithoutChangingTheExpression) {
    auto parser = SymbolicParser::With();
    auto time = std::make_shared<SymTime>();
    parser->variables->insert({"time", time});
    parser->parseString(R"(-1*("T1, H1: unbound template"<n>time"first""second"+2) "trailing \"quote\"")");
    auto function = parser->stack->top();
    time->setValue(3);
    EXPECT_DOUBLE_EQ(function->getValue(), -5);
    time->setValue(-1);
    EXPECT_DOUBLE_EQ(function->getValue(), -1);
    EXPECT_DOUBLE_EQ(function->differentiateWRT(time)->getValue(), -1);

    parser->parseString(R"("only a comment"<n>)");
    EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), 0); // Same as an empty expression.
    EXPECT_THROW(parser->parseString(R"(1"gap"2)"), SimulationStoppingError);
    EXPECT_THROW(parser->parseString(R"(2+"missing operand")"), SimulationStoppingError);
}

TEST(SymbolicParserContract, UnterminatedCommentsReportOpeningQuoteAndAllowRecovery) {
    auto parser = SymbolicParser::With();
    for (const std::string input : {"\"missing", "1 + \"missing", "2 \"escaped\\\"", "3 \"escape\\"}) {
        SCOPED_TRACE(input);
        try {
            parser->parseString(input);
            FAIL() << "Accepted an unterminated comment";
        } catch (const SimulationStoppingError& error) {
            const std::string expected = "Unterminated quoted comment at position " + std::to_string(input.find('"'));
            EXPECT_NE(std::string(error.what()).find(expected), std::string::npos);
        }
        EXPECT_TRUE(parser->stack->empty());
        parser->parseString("1+2");
        EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), 3);
    }
}

TEST(SymbolicParserContract, RejectsMalformedInputClearsResultsAndRecovers) {
    auto parser = SymbolicParser::With();
    auto time = std::make_shared<SymTime>(); time->setValue(3);
    parser->variables->insert({"time", time});
    for (const std::string input : {"2time", "1+2)", "1 2", "(time+1", "sin(time", "time+", "unknown", "2*", "2^"}) {
        SCOPED_TRACE(input);
        try {
            parser->parseString(input);
            FAIL() << "Malformed expression was accepted";
        } catch (const SimulationStoppingError& error) {
            const std::string diagnostic = error.what();
            EXPECT_NE(diagnostic.find(input), std::string::npos);
            EXPECT_NE(diagnostic.find("position"), std::string::npos);
            if (input == "2time") EXPECT_NE(diagnostic.find("position 1 "), std::string::npos);
            if (input == "time+") EXPECT_NE(diagnostic.find("position 5 "), std::string::npos);
        }
        EXPECT_TRUE(parser->stack->empty());
        ASSERT_NO_THROW(parser->parseString("2*time"));
        EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), 6.0);
    }
    ASSERT_NO_THROW(parser->parseString("   "));
    EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), 0.0);
    ASSERT_NO_THROW(parser->parseString("sin(pi/2)"));
    EXPECT_NEAR(parser->stack->top()->getValue(), 1.0, 1e-12);
}

TEST(PowerContract, ParsedPowersAndFirstTwoDerivativesMatchAnalyticalResults) {
    auto parser = SymbolicParser::With();
    auto time = std::make_shared<SymTime>();
    parser->variables->insert({"time", time});
    for (int exponent : {0, 1, 2, 3}) {
        SCOPED_TRACE(exponent);
        ASSERT_NO_THROW(parser->parseString("time^" + std::to_string(exponent)));
        auto expression = parser->stack->top();
        auto first = expression->differentiateWRT(time);
        auto second = first->differentiateWRT(time);
        auto simple = expression->simplified(expression);
        for (double t : {-2.0, 0.0, 0.7, 2.0}) {
            SCOPED_TRACE(t); time->setValue(t);
            EXPECT_NEAR(expression->getValue(), std::pow(t, exponent), 1e-12);
            EXPECT_NEAR(simple->getValue(), std::pow(t, exponent), 1e-12);
            EXPECT_NEAR(first->getValue(), exponent == 0 ? 0.0 : exponent * std::pow(t, exponent - 1), 1e-12);
            EXPECT_NEAR(second->getValue(), exponent < 2 ? 0.0 : exponent * (exponent - 1) * std::pow(t, exponent - 2), 1e-12);
        }
    }
    ASSERT_NO_THROW(parser->parseString("2^3^2"));
    EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), 512.0);
    ASSERT_NO_THROW(parser->parseString("(-2)^3"));
    EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), -8.0);
    parser->parseString("1/time");
    auto reciprocal = parser->stack->top();
    auto first = reciprocal->differentiateWRT(time);
    auto second = first->differentiateWRT(time);
    for (double t : {-2.0, 0.5, 3.0}) {
        time->setValue(t);
        EXPECT_NEAR(first->getValue(), -1 / (t * t), 1e-12);
        EXPECT_NEAR(second->getValue(), 2 / (t * t * t), 1e-12);
    }
}

TEST(PowerContract, VariableExponentChainRuleAndCopiesPreserveVariableIdentity) {
    auto x = std::make_shared<SymTime>(), y = std::make_shared<SymTime>();
    auto bound = Power::With();
    auto arguments = Arguments::With(); arguments->terms = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{x, y});
    ASSERT_NO_THROW(bound->arguments(arguments));
    EXPECT_EQ(bound->x, x); EXPECT_EQ(bound->y, y);
    EXPECT_THROW(bound->arguments(Constant::With(2)), SimulationStoppingError);
    EXPECT_EQ(bound->x, x); EXPECT_EQ(bound->y, y);
    auto power = Power::With(x, y);
    auto clone = std::dynamic_pointer_cast<Power>(power->clonesptr());
    ASSERT_TRUE(clone); EXPECT_EQ(clone->x, x); EXPECT_EQ(clone->y, y);
    auto dx = power->differentiateWRT(x), dy = power->differentiateWRT(y);
    auto dxx = dx->differentiateWRT(x), dxy = dx->differentiateWRT(y), dyy = dy->differentiateWRT(y);
    x->setValue(2); y->setValue(3);
    const double log2 = std::log(2.0);
    EXPECT_NEAR(power->getValue(), 8, 1e-12);
    EXPECT_NEAR(dx->getValue(), 12, 1e-12);
    EXPECT_NEAR(dy->getValue(), 8 * log2, 1e-12);
    EXPECT_NEAR(dxx->getValue(), 12, 1e-12);
    EXPECT_NEAR(dxy->getValue(), 4 * (1 + 3 * log2), 1e-12);
    EXPECT_NEAR(dyy->getValue(), 8 * log2 * log2, 1e-12);
    auto selfPower = Power::With(x, x);
    auto first = selfPower->differentiateWRT(x), second = first->differentiateWRT(x);
    EXPECT_NEAR(first->getValue(), 4 * (log2 + 1), 1e-12);
    EXPECT_NEAR(second->getValue(), 4 * ((log2 + 1) * (log2 + 1) + 0.5), 1e-12);
    x->setValue(3); y->setValue(2);
    EXPECT_DOUBLE_EQ(clone->getValue(), 9);
    auto protectedSet = std::make_shared<std::unordered_set<Symsptr>>(); protectedSet->insert(power);
    EXPECT_EQ(power->expandUntil(power, protectedSet), power);
    EXPECT_EQ(power->simplifyUntil(power, protectedSet), power);
}

TEST(PowerContract, RealDomainAndNonfiniteFailuresAreExplicit) {
    auto value = [](double base, double exponent) { return Power::With(Constant::With(base), Constant::With(exponent))->getValue(); };
    EXPECT_DOUBLE_EQ(value(0, 0), 1);
    EXPECT_DOUBLE_EQ(value(-2, -3), -0.125);
    EXPECT_THROW(value(0, -1), SimulationStoppingError);
    EXPECT_THROW(value(-2, 0.5), SimulationStoppingError);
    EXPECT_THROW(value(10, 400), SimulationStoppingError);
    EXPECT_THROW(value(std::numeric_limits<double>::infinity(), 2), SimulationStoppingError);
    EXPECT_THROW(value(2, std::numeric_limits<double>::quiet_NaN()), SimulationStoppingError);
    auto exponent = std::make_shared<SymTime>(); exponent->setValue(3);
    EXPECT_THROW(Power::With(Constant::With(-2), exponent)->getValue(), SimulationStoppingError);
    EXPECT_THROW(Ln::With(Constant::With(0))->getValue(), SimulationStoppingError);
    EXPECT_THROW(Ln::With(Constant::With(-1))->getValue(), SimulationStoppingError);
}

TEST(PowerContract, BothOperandsForwardModelTimeBinding) {
    auto assembly = ASMTAssembly::With();
    assembly->mbdSystem = System::With();
    for (const std::string input : {"time^2", "2^time"}) {
        auto parser = SymbolicParser::With(); parser->variables->insert({"time", assembly->mbdSystem->physicalTime()});
        ASSERT_NO_THROW(parser->parseString(input));
        auto expression = parser->stack->top();
        ASSERT_NO_THROW(expression->createMbD());
        EXPECT_TRUE(assembly->mbdSystem->physicalTime()->isClock(*assembly->mbdSystem->time));
        auto first = expression->differentiateWRT(assembly->mbdSystem->time);
        auto second = first->differentiateWRT(assembly->mbdSystem->time);
        for (double time : {0.0, 0.7, 2.0}) {
            assembly->mbdSystem->mbdTimeValue(time);
            if (input == "time^2") {
                EXPECT_NEAR(expression->getValue(), time * time, 1.0e-12);
                EXPECT_NEAR(first->getValue(), 2.0 * time, 1.0e-12);
                EXPECT_NEAR(second->getValue(), 2.0, 1.0e-12);
            } else {
                const double expected = std::pow(2.0, time);
                EXPECT_NEAR(expression->getValue(), expected, 1e-12);
                EXPECT_NEAR(first->getValue(), expected * std::log(2.0), 1.0e-12);
                EXPECT_NEAR(second->getValue(), expected * std::pow(std::log(2.0), 2), 1.0e-12);
            }
        }
    }
}

TEST(TrigIntegralContract, ParsedAntiderivativesMatchValuesAndIndependentTimeDifferences) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (bool sine : {false, true}) for (double slope : {1.0, 2.0, -1.5}) {
        SCOPED_TRACE(::testing::Message() << "sine=" << sine << ", slope=" << slope);
        const double phase = 0.3;
        std::string argument = std::to_string(slope) + "*time+0.3";
        ASSERT_NO_THROW(parser->parseString("integral(time," + std::string(sine ? "sin(" : "cos(") + argument + "))"));
        auto integral = parser->stack->top();
        auto first = integral->differentiateWRT(time);
        auto second = first->differentiateWRT(time);
        integral->setIntegrationConstant(7.0);
        for (double t : {-0.4, 0.0, 0.7}) {
            SCOPED_TRACE(t); time->setValue(t);
            const double angle = slope * t + phase;
            const double expectedIntegral = (sine ? -std::cos(angle) : std::sin(angle)) / slope + 7.0;
            const double expectedFirst = sine ? std::sin(angle) : std::cos(angle);
            const double expectedSecond = slope * (sine ? std::cos(angle) : -std::sin(angle));
            EXPECT_NEAR(integral->getValue(), expectedIntegral, 1e-12);
            EXPECT_NEAR(first->getValue(), expectedFirst, 1e-12);
            EXPECT_NEAR(second->getValue(), expectedSecond, 1e-12);
            const double h = 1e-6;
            time->setValue(t + h); const double plus = integral->getValue();
            time->setValue(t - h); const double minus = integral->getValue();
            time->setValue(t);
            EXPECT_NEAR((plus - minus) / (2 * h), expectedFirst, 1e-9);
        }
    }
}

TEST(UnaryIntegralContract, ConstantIntegrandsRemainFiniteAndPreserveIndependentParameters) {
    auto time = std::make_shared<SymTime>(), parameter = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", time}); parser->variables->insert({"parameter", parameter});
    for (const std::string input : {"sin(1)", "cos(0)", "sin(0*time+1)", "sin(parameter)"}) {
        SCOPED_TRACE(input);
        ASSERT_NO_THROW(parser->parseString("integral(time," + input + ")"));
        auto integral = parser->stack->top();
        auto derivative = integral->differentiateWRT(time);
        integral->setIntegrationConstant(2.0);
        for (double p : {0.3, 1.2}) for (double t : {-1.0, 0.0, 2.0}) {
            parameter->setValue(p); time->setValue(t);
            const double value = input == "cos(0)" ? 1.0 : std::sin(input == "sin(parameter)" ? p : 1.0);
            EXPECT_NEAR(integral->getValue(), value * t + 2.0, 1e-12);
            EXPECT_TRUE(std::isfinite(integral->getValue()));
            EXPECT_NEAR(derivative->getValue(), value, 1e-12);
        }
    }
}

TEST(UnaryIntegralContract, NonlinearSubstitutionsThrowAndParserRecovers) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const std::string input : {"integral(time,sin(time*time))", "integral(time,cos(time^2))"}) {
        SCOPED_TRACE(input);
        EXPECT_THROW(parser->parseString(input), SimulationStoppingError);
        EXPECT_TRUE(parser->stack->empty());
        ASSERT_NO_THROW(parser->parseString("integral(time,sin(2*time+0.3))"));
        time->setValue(0.7);
        EXPECT_NEAR(parser->stack->top()->getValue(), -std::cos(1.7) / 2, 1e-12);
    }
}

TEST(ProductIntegralContract, UnsupportedProductsThrowAndParserRecovers) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const std::string input : {"sin(time)*cos(time)", "2*sin(time)*cos(time)", "time*time"}) {
        SCOPED_TRACE(input);
        EXPECT_THROW(parser->parseString("integral(time," + input + ")"), SimulationStoppingError);
        EXPECT_TRUE(parser->stack->empty());
        ASSERT_NO_THROW(parser->parseString("integral(time,2*sin(time))"));
        time->setValue(1.0);
        EXPECT_NEAR(parser->stack->top()->differentiateWRT(time)->getValue(), 2 * std::sin(1.0), 1e-12);
    }
}

TEST(ProductIntegralContract, SimplifiedAndScaledProductsHaveAnalyticalPrimitives) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const auto& [input, slope, cosineScale] : std::vector<std::tuple<std::string, double, double>>{
        {"2*3", 6, 0}, {"0*sin(time)*cos(time)", 0, 0},
        {"1*sin(time)", 0, -1}, {"2*sin(time)", 0, -2},
        {"2*3*sin(time)", 0, -6}, {"2*(0.5*sin(time))", 0, -1}}) {
        SCOPED_TRACE(input);
        ASSERT_NO_THROW(parser->parseString("integral(time," + input + ")"));
        auto primitive = parser->stack->top(); primitive->setIntegrationConstant(3.0);
        auto derivative = primitive->differentiateWRT(time);
        for (double t : {-0.4, 0.0, 1.0}) {
            time->setValue(t);
            EXPECT_NEAR(primitive->getValue(), slope * t + cosineScale * std::cos(t) + 3, 1e-12);
            EXPECT_NEAR(derivative->getValue(), slope - cosineScale * std::sin(t), 1e-12);
        }
    }
    // Empty products have the multiplicative identity as their value.
    auto empty = std::make_shared<Product>();
    auto primitive = empty->integrateWRT(time);
    time->setValue(2.0);
    EXPECT_NEAR(primitive->getValue(), 2.0, 1e-12);
}

TEST(NegativeIntegralContract, AffineArgumentsHaveQuadraticPrimitives) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const auto& [input, slope, offset] : std::vector<std::tuple<std::string, double, double>>{
        {"-time", 1, 0}, {"-(2*time+3)", 2, 3}, {"-(-2*time+3)", -2, 3}}) {
        SCOPED_TRACE(input);
        ASSERT_NO_THROW(parser->parseString("integral(time," + input + ")"));
        auto primitive = parser->stack->top(); primitive->setIntegrationConstant(4.0);
        auto first = primitive->differentiateWRT(time), second = first->differentiateWRT(time);
        for (double t : {-3.0, 0.0, 1.0, 3.0}) {
            time->setValue(t);
            const double argument = slope * t + offset;
            EXPECT_NEAR(primitive->getValue(), -argument * argument / (2 * slope) + 4, 1e-12);
            EXPECT_NEAR(first->getValue(), -argument, 1e-12);
            EXPECT_NEAR(second->getValue(), -slope, 1e-12);
            const double h = 1e-6;
            time->setValue(t + h); const double plus = primitive->getValue();
            time->setValue(t - h); const double minus = primitive->getValue();
            EXPECT_NEAR((plus - minus) / (2 * h), -argument, 1e-8);
        }
    }
}

TEST(AbsContract, CloningAndDerivativesPreserveTheLiveArgumentAwayFromZero) {
    auto time = std::make_shared<SymTime>();
    auto absolute = Abs::With(time);
    auto clone = std::dynamic_pointer_cast<Abs>(absolute->clonesptr());
    ASSERT_TRUE(clone); EXPECT_NE(clone.get(), absolute.get()); EXPECT_EQ(clone->xx, time);
    auto first = absolute->differentiateWRT(time), second = first->differentiateWRT(time);
    for (double t : {-3.0, -0.5, 0.5, 3.0}) {
        time->setValue(t);
        EXPECT_DOUBLE_EQ(clone->getValue(), std::abs(t));
        EXPECT_NEAR(first->getValue(), t < 0 ? -1.0 : 1.0, 1e-12);
        EXPECT_NEAR(second->getValue(), 0.0, 1e-12);
    }
}

TEST(ReciprocalIntegralContract, NonzeroAffineArgumentsPreserveValuesAndDerivatives) {
    auto time = std::make_shared<SymTime>();
    auto reciprocal = Reciprocal::With(time);
    auto clone = std::dynamic_pointer_cast<Reciprocal>(reciprocal->clonesptr());
    ASSERT_TRUE(clone);
    EXPECT_NE(clone.get(), reciprocal.get());
    EXPECT_EQ(clone->xx, time);
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const auto& [input, slope, offset, scale] : std::vector<std::tuple<std::string, double, double, double>>{
        {"1/time", 1, 0, 1}, {"1/(2*time+3)", 2, 3, 1}, {"3/(2*time+3)", 2, 3, 3},
        {"1/(3-2*time)", -2, 3, 1}}) {
        SCOPED_TRACE(input);
        ASSERT_NO_THROW(parser->parseString("integral(time," + input + ")"));
        auto primitive = parser->stack->top(); primitive->setIntegrationConstant(4.0);
        auto first = primitive->differentiateWRT(time), second = first->differentiateWRT(time);
        for (double t : {-4.0, -2.0, -0.5, 0.5, 1.0, 2.0}) {
            time->setValue(t);
            const double argument = slope * t + offset;
            EXPECT_NEAR(primitive->getValue(), scale * std::log(std::abs(argument)) / slope + 4, 1e-12);
            EXPECT_NEAR(first->getValue(), scale / argument, 1e-12);
            EXPECT_NEAR(second->getValue(), -scale * slope / (argument * argument), 1e-12);
            const double h = 1e-6;
            time->setValue(t + h); const double plus = primitive->getValue();
            time->setValue(t - h); const double minus = primitive->getValue();
            EXPECT_NEAR((plus - minus) / (2 * h), scale / argument, 1e-9);
        }
        time->setValue(-offset / slope);
        EXPECT_THROW(primitive->getValue(), SimulationStoppingError);
    }
    auto primitive = reciprocal->integrateWRT(time);
    for (double t : {-1e200, -1e-200, 1e-200, 1e200}) {
        time->setValue(t);
        EXPECT_NEAR(primitive->getValue(), std::log(std::abs(t)), 1e-12);
    }
    // Ordinary logarithms retain their positive-domain contract.
    time->setValue(-2.0);
    EXPECT_THROW(Ln::With(time)->getValue(), SimulationStoppingError);
}

TEST(PiecewiseContract, BranchParameterAndMixedDerivativesRemainLive) {
    auto time = std::make_shared<SymTime>(), p = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", time}); parser->variables->insert({"p", p});
    parser->parseString("piecewise(time,functions(sin(p)*sin(time),p*cos(time)),transitions(1))");
    auto expression = parser->stack->top();
    auto dp = expression->differentiateWRT(p), dt = expression->differentiateWRT(time);
    auto mixed = dp->differentiateWRT(time);
    auto reverseMixed = dt->differentiateWRT(p);
    for (double parameter : {0.3, 1.2}) for (double t : {-0.5, 0.5, 1.5}) {
        p->setValue(parameter); time->setValue(t);
        const bool left = t < 1;
        EXPECT_NEAR(dp->getValue(), left ? std::cos(parameter) * std::sin(t) : std::cos(t), 1e-12);
        EXPECT_NEAR(dt->getValue(), left ? std::sin(parameter) * std::cos(t) : -parameter * std::sin(t), 1e-12);
        const double expectedMixed = left ? std::cos(parameter) * std::cos(t) : -std::sin(t);
        EXPECT_NEAR(mixed->getValue(), expectedMixed, 1e-12);
        EXPECT_NEAR(reverseMixed->getValue(), expectedMixed, 1e-12);
    }
    // Branches may depend on time directly even when the selector is composite.
    auto selector = Symbolic::times(Constant::With(2), time);
    auto branches = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Sine::With(time), Cosine::With(time)});
    auto transitions = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1)});
    auto composite = PiecewiseFunction::With(selector, branches, transitions);
    auto derivative = composite->differentiateWRT(time);
    time->setValue(0.2); EXPECT_NEAR(derivative->getValue(), std::cos(0.2), 1e-12);
    time->setValue(0.8); EXPECT_NEAR(derivative->getValue(), -std::sin(0.8), 1e-12);
}

TEST(PiecewiseIntegralContract, ContinuityCorrectionsAndTheirParameterDerivativesRemainLive) {
    auto time = std::make_shared<SymTime>(), p = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", time}); parser->variables->insert({"p", p});
    for (bool movingTransitions : {false, true}) {
        p->setValue(0.3); time->setValue(0.4);
        parser->parseString(std::string("integral(time,piecewise(time,functions(sin(p),2*sin(p),3*sin(p)),transitions(") +
            (movingTransitions ? "p,2*p" : "1,2") + ")))" );
        EXPECT_DOUBLE_EQ(time->getValue(), 0.4);
        auto primitive = parser->stack->top(); primitive->setIntegrationConstant(5.0);
        auto dp = primitive->differentiateWRT(p), dt = primitive->differentiateWRT(time);
        auto mixed = dp->differentiateWRT(time);
        for (double parameter : {0.3, 1.2}) {
            p->setValue(parameter);
            const double boundary = movingTransitions ? parameter : 1;
            for (int branch = 0; branch < 3; ++branch) {
                const double t = (branch == 0 ? 0.5 : branch == 1 ? 1.5 : 3.0) * boundary;
                const double scale = branch + 1.0, offset = branch == 0 ? 0 : branch == 1 ? 1 : 3;
                time->setValue(t);
                EXPECT_NEAR(primitive->getValue(), std::sin(parameter) * (scale * t - offset * boundary) + 5, 1e-12);
                EXPECT_NEAR(dt->getValue(), scale * std::sin(parameter), 1e-12);
                const double expectedDp = std::cos(parameter) * (scale * t - offset * boundary) -
                    (movingTransitions ? offset * std::sin(parameter) : 0);
                EXPECT_NEAR(dp->getValue(), expectedDp, 1e-12);
                EXPECT_NEAR(mixed->getValue(), scale * std::cos(parameter), 1e-12);
                const double h = 1e-6;
                p->setValue(parameter + h); const double plus = primitive->getValue();
                p->setValue(parameter - h); const double minus = primitive->getValue();
                p->setValue(parameter);
                EXPECT_NEAR((plus - minus) / (2 * h), expectedDp, 2e-9);
            }
            for (double transition : {boundary, 2 * boundary}) {
                time->setValue(transition - 1e-8); const double left = primitive->getValue();
                time->setValue(transition + 1e-8); const double right = primitive->getValue();
                EXPECT_NEAR(left, right, 6e-8);
            }
        }
    }
}

TEST(PiecewiseIntegralContract, BoundaryPrimitivesUseSymbolicArgumentsAndNeverSetTheVariable) {
    auto time = std::make_shared<SymTime>(), p = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", time}); parser->variables->insert({"p", p});
    p->setValue(0.3); time->setValue(0.4);
    parser->parseString("integral(time,piecewise(time,functions(sin(time+p),cos(time+p)),transitions(1)))");
    auto primitive = parser->stack->top();
    auto derivative = primitive->differentiateWRT(time);
    for (double parameter : {0.3, 1.2}) for (double t : {0.5, 1.5}) {
        p->setValue(parameter); time->setValue(t);
        const double correction = -std::cos(1 + parameter) - std::sin(1 + parameter);
        EXPECT_NEAR(primitive->getValue(), t < 1 ? -std::cos(t + parameter) : std::sin(t + parameter) + correction, 1e-12);
        EXPECT_NEAR(derivative->getValue(), t < 1 ? std::sin(t + parameter) : std::cos(t + parameter), 1e-12);
    }
    // Building a primitive at a singular boundary must leave the variable alone.
    time->setValue(2.0);
    EXPECT_THROW(parser->parseString("integral(time,piecewise(time,functions(1/time,1/time),transitions(0)))"), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(time->getValue(), 2.0);
    EXPECT_TRUE(parser->stack->empty());
    parser->parseString("piecewise(time,functions(sin(time),cos(time)),transitions(1))");
    EXPECT_THROW(parser->stack->top()->integrateWRT(p), SimulationStoppingError);
    parser->parseString("piecewise(time,functions(sin(time),cos(time)),transitions(time))");
    EXPECT_THROW(parser->stack->top()->integrateWRT(time), SimulationStoppingError);
}

TEST(StepFunctionContract, NumericConstructionCopiesLevelsAndTransitionsAndIntegratesContinuously) {
    auto time = std::make_shared<SymTime>();
    auto values = std::make_shared<std::vector<double>>(std::initializer_list<double>{2, 5, -1});
    auto transitions = std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 3});
    std::shared_ptr<StepFunction> step;
    ASSERT_NO_THROW(step = std::make_shared<StepFunction>(time, values, transitions));
    ASSERT_EQ(step->functions->size(), 3u); ASSERT_EQ(step->transitions->size(), 2u);
    values->at(0) = 99; transitions->at(0) = 99;
    auto derivative = step->differentiateWRT(time), primitive = step->integrateWRT(time);
    for (double t : {-2.0, 0.0, 1.0, 2.0, 3.0, 4.0}) {
        time->setValue(t);
        EXPECT_DOUBLE_EQ(step->getValue(), t < 1 ? 2 : t < 3 ? 5 : -1);
        EXPECT_DOUBLE_EQ(derivative->getValue(), 0);
        EXPECT_NEAR(primitive->getValue(), t < 1 ? 2 * t : t < 3 ? 5 * t - 3 : -t + 15, 1e-12);
    }
    auto single = std::make_shared<StepFunction>(time,
        std::make_shared<std::vector<double>>(1, 7), std::make_shared<std::vector<double>>());
    time->setValue(-3); EXPECT_DOUBLE_EQ(single->getValue(), 7);
    time->setValue(3); EXPECT_DOUBLE_EQ(single->getValue(), 7);
}

TEST(StepFunctionContract, InvalidConstructionThrowsBeforeWritingStorage) {
    auto time = std::make_shared<SymTime>();
    auto values = std::make_shared<std::vector<double>>(std::initializer_list<double>{2, 5, -1});
    auto transitions = std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 3});
    EXPECT_THROW((void)std::make_shared<StepFunction>(nullptr, values, transitions), SimulationStoppingError);
    EXPECT_THROW((void)std::make_shared<StepFunction>(time, nullptr, transitions), SimulationStoppingError);
    EXPECT_THROW((void)std::make_shared<StepFunction>(time, values, nullptr), SimulationStoppingError);
    EXPECT_THROW((void)std::make_shared<StepFunction>(time, std::make_shared<std::vector<double>>(), transitions), SimulationStoppingError);
    values->pop_back(); EXPECT_THROW((void)std::make_shared<StepFunction>(time, values, transitions), SimulationStoppingError);
    values->push_back(-1);
    for (const auto& knots : std::vector<std::vector<double>>{{3, 1}, {1, 1}, {1, std::numeric_limits<double>::infinity()}}) {
        *transitions = knots;
        EXPECT_THROW((void)std::make_shared<StepFunction>(time, values, transitions), SimulationStoppingError);
    }
    *transitions = {1, 3}; values->at(0) = std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW((void)std::make_shared<StepFunction>(time, values, transitions), SimulationStoppingError);
}

TEST(RampStepContract, AllSymbolicEndpointsRemainLiveWithAnalyticalParameterAndMixedDerivatives) {
    auto time = std::make_shared<SymTime>();
    std::array<std::shared_ptr<SymTime>, 4> parameters;
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (size_t i = 0; i < parameters.size(); ++i) parameters[i] = std::make_shared<SymTime>();
    parser->variables->insert({"a", parameters[0]}); parser->variables->insert({"c", parameters[1]});
    parser->variables->insert({"b", parameters[2]}); parser->variables->insert({"d", parameters[3]});
    // Parameters are intentionally uninitialized as a ramp interval during parsing.
    ASSERT_NO_THROW(parser->parseString("rampstep(time,a,c,b,d)"));
    auto ramp = parser->stack->top();
    auto dt = ramp->differentiateWRT(time);
    std::array<Symsptr, 4> dp, mixed;
    for (size_t i = 0; i < 4; ++i) {
        dp[i] = ramp->differentiateWRT(parameters[i]); mixed[i] = dp[i]->differentiateWRT(time);
    }
    for (const auto& state : std::vector<std::array<double, 4>>{{0, 0, 1, 1}, {0, 0, 1, 3}, {-1, 2, 2, 5}}) {
        for (size_t i = 0; i < 4; ++i) parameters[i]->setValue(state[i]);
        const auto [a, c, b, d] = state;
        const double width = b - a, rise = d - c;
        for (int branch : {0, 1, 2}) {
            const double t = branch == 0 ? a - 0.5 : branch == 1 ? (a + b) / 2 : b + 0.5;
            time->setValue(t); const double u = (t - a) / width;
            EXPECT_NEAR(ramp->getValue(), branch == 0 ? c : branch == 1 ? c + u * rise : d, 1e-12);
            EXPECT_NEAR(dt->getValue(), branch == 1 ? rise / width : 0, 1e-12);
            std::array<double, 4> expected = branch == 0 ? std::array<double, 4>{0, 1, 0, 0} :
                branch == 2 ? std::array<double, 4>{0, 0, 0, 1} :
                std::array<double, 4>{rise * (t - b) / (width * width), 1 - u, -rise * (t - a) / (width * width), u};
            std::array<double, 4> expectedMixed = branch == 1 ?
                std::array<double, 4>{rise / (width * width), -1 / width, -rise / (width * width), 1 / width} :
                std::array<double, 4>{0, 0, 0, 0};
            for (size_t i = 0; i < 4; ++i) {
                EXPECT_NEAR(dp[i]->getValue(), expected[i], 1e-12);
                EXPECT_NEAR(mixed[i]->getValue(), expectedMixed[i], 1e-12);
                const double h = 1e-6;
                parameters[i]->setValue(state[i] + h); const double plus = ramp->getValue();
                parameters[i]->setValue(state[i] - h); const double minus = ramp->getValue();
                parameters[i]->setValue(state[i]);
                EXPECT_NEAR((plus - minus) / (2 * h), expected[i], 2e-9);
            }
        }
        time->setValue(a); EXPECT_NEAR(ramp->getValue(), c, 1e-12);
        time->setValue(b); EXPECT_NEAR(ramp->getValue(), d, 1e-12);
        for (double endpoint : {a, b}) {
            time->setValue(endpoint - 1e-8); const double left = ramp->getValue();
            time->setValue(endpoint + 1e-8); EXPECT_NEAR(left, ramp->getValue(), 1e-7);
        }
    }
}

TEST(RampStepContract, NumericConstructionReinitializationAndRejectedInputsPreserveTheRamp) {
    auto time = std::make_shared<SymTime>();
    auto ramp = std::make_shared<RampStepFunction>(time,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{2, 6}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 3}));
    time->setValue(2); EXPECT_DOUBLE_EQ(ramp->getValue(), 4);
    ramp->initFunctionsTransitions(time, 0, 0, 2, 8);
    EXPECT_EQ(ramp->functions->size(), 3u); EXPECT_EQ(ramp->transitions->size(), 2u);
    time->setValue(1); EXPECT_DOUBLE_EQ(ramp->getValue(), 4);
    EXPECT_THROW(ramp->initFunctionsTransitions(time, 1, 0, 1, 8), SimulationStoppingError);
    EXPECT_THROW(ramp->initFunctionsTransitions(time, 2, 0, 1, 8), SimulationStoppingError);
    EXPECT_THROW(ramp->initFunctionsTransitions(time, 0, 0, 1, std::numeric_limits<double>::infinity()), SimulationStoppingError);
    EXPECT_THROW(ramp->initFunctionsTransitions(nullptr, 0, 0, 1, 8), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(ramp->getValue(), 4);
    EXPECT_THROW((void)std::make_shared<RampStepFunction>(time, nullptr, nullptr), SimulationStoppingError);
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    for (const std::string input : {"rampstep(time,0,0,1)", "rampstep(time,0,0,1,2,3)", "rampstep(time,1,0,1,2)"}) {
        EXPECT_THROW(parser->parseString(input), SimulationStoppingError); EXPECT_TRUE(parser->stack->empty());
    }
}

TEST(RampStepContract, SymbolicLevelsBindModelTimeWithoutSamplingUnboundExpressions) {
    auto assembly = ASMTAssembly::With(); assembly->mbdSystem = System::With();
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", assembly->mbdSystem->physicalTime()}); parser->variables->insert({"level", assembly->mbdSystem->physicalTime()});
    ASSERT_NO_THROW(parser->parseString("rampstep(time,0,0,1,level)"));
    auto ramp = parser->stack->top();
    ASSERT_NO_THROW(ramp->createMbD());
    auto derivative = ramp->differentiateWRT(assembly->mbdSystem->time);
    for (double t : {0.3, 0.7}) {
        assembly->mbdSystem->mbdTimeValue(t);
        EXPECT_NEAR(ramp->getValue(), t * t, 1.0e-12);
        EXPECT_NEAR(derivative->getValue(), 2.0 * t, 1.0e-12);
    }
}

TEST(PolynomialContract, NumericCoefficientConstructionMatchesAnalyticalPolynomial) {
    auto time = std::make_shared<SymTime>();
    auto coefficients = std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2, 3});
    std::shared_ptr<Polynomial> polynomial;
    ASSERT_NO_THROW(polynomial = Polynomial::With(time, coefficients));
    ASSERT_EQ(polynomial->coeffs->size(), 3u);
    coefficients->at(0) = 99; // Numeric input is copied into owned symbolic constants.
    auto derivative = polynomial->differentiateWRT(time);
    auto second = derivative->differentiateWRT(time);
    auto integral = polynomial->integrateWRT(time); integral->setIntegrationConstant(5.0);
    for (double t : {-2.0, 0.0, 0.3, 2.0}) {
        time->setValue(t);
        EXPECT_NEAR(polynomial->getValue(), 1 + 2 * t + 3 * t * t, 1e-12);
        EXPECT_NEAR(derivative->getValue(), 2 + 6 * t, 1e-12);
        EXPECT_NEAR(second->getValue(), 6, 1e-12);
        EXPECT_NEAR(integral->getValue(), t + t * t + t * t * t + 5, 1e-12);
    }
    auto symbolic = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1), Constant::With(2)});
    auto linear = Polynomial::With(time, symbolic);
    EXPECT_EQ(linear->coeffs->at(1), symbolic->at(1));
    time->setValue(3); EXPECT_DOUBLE_EQ(linear->getValue(), 7);
}

TEST(PolynomialContract, InvalidConstructionFailsInBothBuildConfigurations) {
    auto time = std::make_shared<SymTime>();
    auto numeric = std::make_shared<std::vector<double>>();
    EXPECT_THROW(Polynomial::With(time, numeric), SimulationStoppingError);
    EXPECT_THROW(Polynomial::With(time, std::shared_ptr<std::vector<double>>{}), SimulationStoppingError);
    numeric->push_back(1);
    EXPECT_THROW(Polynomial::With(nullptr, numeric), SimulationStoppingError);
    auto symbolic = std::make_shared<std::vector<Symsptr>>();
    EXPECT_THROW(Polynomial::With(time, symbolic), SimulationStoppingError);
    EXPECT_THROW(Polynomial::With(time, std::shared_ptr<std::vector<Symsptr>>{}), SimulationStoppingError);
    symbolic->push_back(nullptr);
    EXPECT_THROW(Polynomial::With(time, symbolic), SimulationStoppingError);
    symbolic->at(0) = Constant::With(1);
    EXPECT_THROW(Polynomial::With(nullptr, symbolic), SimulationStoppingError);
}

TEST(PolynomialContract, SymbolicCoefficientCalculusRemainsLiveForIndependentParameters) {
    auto x = std::make_shared<SymTime>(), p = std::make_shared<SymTime>();
    x->setValue(1); p->setValue(2);
    auto coefficients = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(0), p});
    auto polynomial = Polynomial::With(x, coefficients);
    auto dx = polynomial->differentiateWRT(x), dp = polynomial->differentiateWRT(p);
    auto mixed = dx->differentiateWRT(p), dxx = dx->differentiateWRT(x);
    auto integral = polynomial->integrateWRT(x); integral->setIntegrationConstant(3);
    auto integralX = integral->differentiateWRT(x), integralP = integral->differentiateWRT(p);
    auto constantPolynomial = Polynomial::With(Constant::With(1),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{p}));
    EXPECT_FALSE(constantPolynomial->isConstant());
    auto scaled = Symbolic::times(constantPolynomial, Constant::With(2));
    scaled = scaled->simplified(scaled);
    for (double parameter : {0.3, 3.0}) for (double value : {-1.0, 0.0, 2.0}) {
        p->setValue(parameter); x->setValue(value);
        EXPECT_NEAR(polynomial->getValue(), parameter * value, 1e-12);
        EXPECT_NEAR(dx->getValue(), parameter, 1e-12);
        EXPECT_NEAR(dp->getValue(), value, 1e-12);
        EXPECT_NEAR(mixed->getValue(), 1, 1e-12);
        EXPECT_NEAR(dxx->getValue(), 0, 1e-12);
        EXPECT_NEAR(integral->getValue(), parameter * value * value / 2 + 3, 1e-12);
        EXPECT_NEAR(integralX->getValue(), parameter * value, 1e-12);
        EXPECT_NEAR(integralP->getValue(), value * value / 2, 1e-12);
        EXPECT_NEAR(scaled->getValue(), 2 * parameter, 1e-12);
    }
    EXPECT_THROW(polynomial->integrateWRT(p), SimulationStoppingError);
}

TEST(PolynomialContract, DerivativesIncludeDependentCoefficientsAndCompositeArguments) {
    auto x = std::make_shared<SymTime>(), p = std::make_shared<SymTime>();
    auto dependent = Polynomial::With(x,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Sine::With(x), x}));
    auto first = dependent->differentiateWRT(x), second = first->differentiateWRT(x);
    auto direct = dependent->differentiateWRTx();
    EXPECT_THROW(dependent->integrateWRT(x), SimulationStoppingError);
    auto argument = Symbolic::sum(Symbolic::times(Constant::With(2), x), Constant::With(1));
    auto composite = Polynomial::With(argument,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{p, Symbolic::times(p, p)}));
    auto compositeX = composite->differentiateWRT(x), compositeP = composite->differentiateWRT(p);
    auto compositeMixed = compositeX->differentiateWRT(p), argumentPartial = composite->differentiateWRTx();
    auto single = Polynomial::With(x, std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{p}));
    auto singleP = single->differentiateWRT(p), singleX = single->differentiateWRT(x);
    for (double value : {-0.4, 0.0, 1.3}) for (double parameter : {0.5, 2.0}) {
        x->setValue(value); p->setValue(parameter);
        EXPECT_NEAR(first->getValue(), std::cos(value) + 2 * value, 1e-12);
        EXPECT_NEAR(direct->getValue(), std::cos(value) + 2 * value, 1e-12);
        EXPECT_NEAR(second->getValue(), -std::sin(value) + 2, 1e-12);
        EXPECT_NEAR(compositeX->getValue(), 2 * parameter * parameter, 1e-12);
        EXPECT_NEAR(compositeP->getValue(), 1 + 2 * parameter * (2 * value + 1), 1e-12);
        EXPECT_NEAR(compositeMixed->getValue(), 4 * parameter, 1e-12);
        EXPECT_NEAR(argumentPartial->getValue(), parameter * parameter, 1e-12);
        EXPECT_DOUBLE_EQ(singleP->getValue(), 1);
        EXPECT_DOUBLE_EQ(singleX->getValue(), 0);
    }
}

TEST(PolynomialContract, SymbolicCoefficientsForwardModelTimeBinding) {
    auto assembly = ASMTAssembly::With(); assembly->mbdSystem = System::With();
    auto polynomial = Polynomial::With(Constant::With(2),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(0), assembly->mbdSystem->physicalTime()}));
    ASSERT_NO_THROW(polynomial->createMbD());
    auto derivative = polynomial->differentiateWRT(assembly->mbdSystem->time);
    for (double time : {0.0, 0.7, 3.0}) {
        assembly->mbdSystem->mbdTimeValue(time);
        EXPECT_DOUBLE_EQ(polynomial->getValue(), 2.0 * time);
        EXPECT_DOUBLE_EQ(derivative->getValue(), 2.0);
    }
}

TEST(PiecewiseContract, BranchAndTransitionTimeBindingAndConstantClassificationRemainLive) {
    auto assembly = ASMTAssembly::With(); assembly->mbdSystem = System::With();
    auto branches = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{assembly->mbdSystem->physicalTime(), Constant::With(7)});
    auto transitions = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1)});
    auto piecewise = PiecewiseFunction::With(Constant::With(0), branches, transitions);
    ASSERT_NO_THROW(piecewise->createMbD());
    EXPECT_FALSE(piecewise->isConstant());
    auto scaled = Symbolic::times(piecewise, Constant::With(2)); scaled = scaled->simplified(scaled);
    auto derivative = scaled->differentiateWRT(assembly->mbdSystem->time);
    for (double t : {0.0, 0.7, 3.0}) {
        assembly->mbdSystem->mbdTimeValue(t);
        EXPECT_NEAR(scaled->getValue(), 2.0 * t, 1.0e-12);
        EXPECT_NEAR(derivative->getValue(), 2.0, 1.0e-12);
    }
    // A transition can be the only occurrence of a model-time dependency.
    auto other = ASMTAssembly::With(); other->mbdSystem = System::With();
    auto constants = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(3), Constant::With(7)});
    auto moving = PiecewiseFunction::With(Constant::With(1), constants,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{other->mbdSystem->physicalTime()}));
    ASSERT_NO_THROW(moving->createMbD()); EXPECT_FALSE(moving->isConstant());
    other->mbdSystem->mbdTimeValue(0.5); EXPECT_DOUBLE_EQ(moving->getValue(), 7.0);
    other->mbdSystem->mbdTimeValue(2.0); EXPECT_DOUBLE_EQ(moving->getValue(), 3.0);
}

TEST(SymbolicExpressionContract, ProtectedProductsPreserveIdentityTypeAndArithmetic) {
    auto x = std::make_shared<SymTime>(), p = std::make_shared<SymTime>();
    auto product = Symbolic::times(x, p);
    auto stop = std::make_shared<std::unordered_set<Symsptr>>(); stop->insert(product);
    auto empty = std::make_shared<std::unordered_set<Symsptr>>();
    auto expanded = product->expandUntil(product, stop), simplified = product->simplifyUntil(product, stop);
    EXPECT_EQ(expanded, product); EXPECT_EQ(simplified, product);
    EXPECT_TRUE(expanded->isProduct()); EXPECT_TRUE(simplified->isProduct());
    auto parent = std::make_shared<Sum>(product, Constant::With(1));
    auto parentExpanded = parent->expandUntil(parent, stop), parentSimplified = parent->simplifyUntil(parent, stop);
    auto ordinary = std::make_shared<Product>(Symbolic::sum(x, Constant::With(1)), Symbolic::sum(p, Constant::With(2)));
    auto ordinaryExpanded = ordinary->expandUntil(ordinary, empty);
    for (const auto& values : {std::pair{2.0, 3.0}, std::pair{4.0, 5.0}}) {
        x->setValue(values.first); p->setValue(values.second);
        const double expected = values.first * values.second;
        EXPECT_DOUBLE_EQ(expanded->getValue(), expected);
        EXPECT_DOUBLE_EQ(simplified->getValue(), expected);
        EXPECT_DOUBLE_EQ(parentExpanded->getValue(), expected + 1);
        EXPECT_DOUBLE_EQ(parentSimplified->getValue(), expected + 1);
        EXPECT_DOUBLE_EQ(ordinaryExpanded->getValue(), (values.first + 1) * (values.second + 2));
        EXPECT_DOUBLE_EQ(expanded->differentiateWRT(x)->getValue(), values.second);
    }
    EXPECT_EQ(product->getTerms()->size(), 2u);
    EXPECT_EQ(product->getTerms()->at(0), x); EXPECT_EQ(product->getTerms()->at(1), p);
}

TEST(HierarchyFixContract, FactoriesAndMixedPartialsRetainCompositeOperands) {
    auto t = std::make_shared<SymTime>();
    auto u = Symbolic::sum(t, Constant::With(1));
    auto v = Symbolic::times(t, t);
    auto sum = Symbolic::sum(u, Constant::With(2));
    auto product = Symbolic::times(v, Constant::With(3));
    EXPECT_EQ(sum->getTerms()->at(0), u);
    EXPECT_EQ(product->getTerms()->at(0), v);
    EXPECT_DOUBLE_EQ(sum->differentiateWRT(u)->getValue(), 1);
    EXPECT_DOUBLE_EQ(product->differentiateWRT(v)->getValue(), 3);
    auto mixed = Symbolic::times(u, v)->differentiateWRT(u)->differentiateWRT(v);
    EXPECT_DOUBLE_EQ(mixed->getValue(), 1);
    t->setValue(2);
    EXPECT_DOUBLE_EQ(product->differentiateWRT(t)->getValue(), 12);
}

TEST(HierarchyFixContract, VariableExponentSecondDerivativeRetainsCoordinate) {
    auto t = std::make_shared<SymTime>();
    auto u = Symbolic::sum(t, Constant::With(1));
    auto f = Power::With(Sine::With(u), u);
    auto first = f->differentiateWRT(u);
    auto second = first->differentiateWRT(u);
    auto totalSecond = f->differentiateWRT(t)->differentiateWRT(t);
    for (double x : {0.7, 1.2, 1.5}) {
        t->setValue(x - 1);
        double s = std::sin(x), cot = std::cos(x) / s;
        double value = std::pow(s, x), slope = std::log(s) + x * cot;
        double expected = value * (slope * slope + 2 * cot - x / (s * s));
        EXPECT_NEAR(first->getValue(), value * slope, 1e-12);
        EXPECT_NEAR(second->getValue(), expected, 1e-12);
        EXPECT_NEAR(totalSecond->getValue(), expected, 1e-12);
        const double h = 1e-4;
        t->setValue(x - 1 + h); double plus = f->getValue();
        t->setValue(x - 1 - h); double minus = f->getValue();
        EXPECT_NEAR((plus - 2 * value + minus) / (h * h), expected, 1e-6);
    }
}

TEST(HierarchyFixContract, WrapperTransformsRetainDeclaredCompositeCoordinate) {
    auto t = std::make_shared<SymTime>();
    auto u = Symbolic::sum(t, Constant::With(1));
    auto wrapper = ExpressionX::With(); wrapper->xexpression(u, Sine::With(u));
    auto branches = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Sine::With(u), Cosine::With(u)});
    auto transitions = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(2)});
    auto piecewise = PiecewiseFunction::With(u, branches, transitions);
    auto primitive = Sine::With(u)->integrateWRT(u);
    auto polynomial = Polynomial::With(u,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Sine::With(u)}));
    auto empty = std::make_shared<std::unordered_set<Symsptr>>();
    for (const Symsptr& expression : std::vector<Symsptr>{wrapper, piecewise, primitive, polynomial}) {
        auto expanded = expression->expandUntil(expression, empty);
        auto simple = expression->simplified();
        EXPECT_TRUE(empty->empty());
        auto unary = std::dynamic_pointer_cast<FunctionX>(simple);
        ASSERT_TRUE(unary); EXPECT_EQ(unary->xx, u);
        for (double x : {0.7, 1.5, 2.5}) {
            t->setValue(x - 1);
            double expected = expression == primitive ? std::sin(x) :
                (expression == piecewise && x >= 2 ? -std::sin(x) : std::cos(x));
            EXPECT_NEAR(unary->differentiateWRTx()->getValue(), expected, 1e-12);
            EXPECT_NEAR(std::dynamic_pointer_cast<FunctionX>(expanded)->differentiateWRTx()->getValue(), expected, 1e-12);
        }
    }
}

TEST(HierarchyFixContract, ConstantExpressionIntegrationTerminates) {
    auto t = std::make_shared<SymTime>();
    for (double value : {0.0, 4.0, -2.0}) {
        auto wrapper = ExpressionX::With(); wrapper->xexpression(t, Constant::With(value));
        auto nested = ExpressionX::With(); nested->xexpression(t, wrapper);
        for (const Symsptr& expression : std::vector<Symsptr>{wrapper, nested}) {
            auto primitive = expression->integrateWRT(t);
            auto derivative = primitive->differentiateWRT(t);
            for (double x : {-1.0, 0.0, 2.0}) {
                t->setValue(x);
                EXPECT_DOUBLE_EQ(primitive->getValue(), value * x);
                EXPECT_DOUBLE_EQ(derivative->getValue(), value);
            }
        }
    }
}

TEST(HierarchyFixContract, SplineUnscalingPreservesZeroHigherDerivatives) {
    auto t = std::make_shared<SymTime>();
    auto spline = GeneralSpline::With();
    for (double scale : {1e-200, 1e-50, 1.0, 1e50, 1e200}) {
        spline->initxdegreexsys(t, 3,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, scale}),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}), false);
        for (double fraction : {0.25, 0.5, 0.75}) {
            EXPECT_NEAR(spline->y(fraction * scale), fraction, 1e-12);
            EXPECT_NEAR(spline->derivativeAt(1, fraction * scale) * scale, 1, 1e-12);
            EXPECT_DOUBLE_EQ(spline->derivativeAt(2, fraction * scale), 0);
        }
    }
    EXPECT_THROW(spline->initxdegreexsys(t, 3,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e-200, 2e-200}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0}), false), SimulationStoppingError);
    EXPECT_NEAR(spline->y(0.5e200), 0.5, 1e-12);
    EXPECT_THROW(spline->initxdegreexsys(t, 3,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e308, 1e308}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}), false), SimulationStoppingError);
    EXPECT_NEAR(spline->y(0.5e200), 0.5, 1e-12);
}

TEST(HierarchyFixContract, ElementaryDerivativesAvoidIntermediateOverflow) {
    auto t = std::make_shared<SymTime>();
    auto atan1 = ArcTan::With(t)->differentiateWRT(t);
    auto atan2 = atan1->differentiateWRT(t);
    auto atan3 = atan2->differentiateWRT(t);
    for (double x : {-1e155, 1e155}) {
        t->setValue(x);
        EXPECT_NEAR(atan1->getValue() / ((1 / x) / x), 1, 1e-12);
    }
    for (double x : {-1e105, 1e105}) {
        t->setValue(x);
        EXPECT_NEAR(atan2->getValue() / (((-2 / x) / x) / x), 1, 1e-8);
    }
    auto log1 = Log10::With(t)->differentiateWRT(t);
    auto log2 = log1->differentiateWRT(t);
    auto log3 = log2->differentiateWRT(t);
    for (double x : {5e-309, 1e308}) {
        t->setValue(x);
        EXPECT_NEAR(log1->getValue() / ((1 / std::log(10.0)) / x), 1, 1e-12);
    }
    t->setValue(1e155);
    EXPECT_NEAR(log2->getValue() / (-((1 / std::log(10.0)) / 1e155) / 1e155), 1, 1e-12);
    for (double x : {0.2, 1.0, 3.0}) {
        t->setValue(x);
        double d = 1 + x * x;
        EXPECT_NEAR(atan1->getValue(), 1 / d, 1e-12);
        EXPECT_NEAR(atan2->getValue(), -2 * x / (d * d), 1e-12);
        EXPECT_NEAR(atan3->getValue(), (6 * x * x - 2) / (d * d * d), 1e-12);
        EXPECT_NEAR(log3->getValue(), 2 / (std::log(10.0) * x * x * x), 1e-12);
    }
    t->setValue(0); EXPECT_THROW(log1->getValue(), SimulationStoppingError);
    t->setValue(1e-310); EXPECT_THROW(log1->getValue(), SimulationStoppingError);
}

TEST(HierarchyFixContract, StableDerivativeObjectsSupportCloningAndRebinding) {
    auto t = std::make_shared<SymTime>(), other = std::make_shared<SymTime>();
    auto atanFirst = std::dynamic_pointer_cast<FunctionX>(ArcTan::With(t)->differentiateWRTx());
    auto logThird = std::dynamic_pointer_cast<FunctionX>(Log10::With(t)->differentiateWRTx()
        ->differentiateWRT(t)->differentiateWRT(t));
    ASSERT_TRUE(atanFirst); ASSERT_TRUE(logThird);
    t->setValue(2); other->setValue(3);
    for (auto derivative : {atanFirst, logThird}) {
        auto clone = derivative->clonesptr();
        EXPECT_DOUBLE_EQ(clone->getValue(), derivative->getValue());
        auto rebound = derivative->copyWith(other);
        t->setValue(3); EXPECT_DOUBLE_EQ(rebound->getValue(), derivative->getValue());
        t->setValue(2);
        EXPECT_DOUBLE_EQ(rebound->differentiateWRT(t)->getValue(), 0);
    }
    t->setValue(std::numeric_limits<double>::infinity());
    EXPECT_THROW(atanFirst->getValue(), SimulationStoppingError);
    EXPECT_THROW(logThird->getValue(), SimulationStoppingError);
}

TEST(HierarchyFollowupContract, ParentDerivativesRetainNestedCoordinateIdentity) {
    auto t = std::make_shared<SymTime>();
    auto u = Symbolic::sum(t, Constant::With(1));
    auto f = Sine::With(Cosine::With(u));
    auto coefficients = std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2, 3});
    std::vector<Symsptr> expressions{f, Symbolic::sum(f, Constant::With(2)),
        Symbolic::times(Constant::With(3), f), Power::With(f, Constant::With(2)), Polynomial::With(f, coefficients)};
    for (size_t i = 0; i < expressions.size(); ++i) {
        auto dtdu = expressions[i]->differentiateWRT(t)->differentiateWRT(u);
        auto dudt = expressions[i]->differentiateWRT(u)->differentiateWRT(t);
        for (double x : {0.4, 1.2, 1.5}) {
            t->setValue(x - 1);
            double value = std::sin(std::cos(x));
            double first = -std::sin(x) * std::cos(std::cos(x));
            double second = -std::cos(x) * std::cos(std::cos(x)) -
                std::sin(x) * std::sin(x) * std::sin(std::cos(x));
            double expected = i < 2 ? second : i == 2 ? 3 * second :
                i == 3 ? 2 * (first * first + value * second) :
                6 * first * first + (2 + 6 * value) * second;
            EXPECT_NEAR(dtdu->getValue(), expected, 2e-12) << i;
            EXPECT_NEAR(dudt->getValue(), expected, 2e-12) << i;
        }
    }
}

TEST(HierarchyFollowupContract, IntegrationPreservesCompositeCoordinateThroughoutNormalization) {
    auto t = std::make_shared<SymTime>();
    auto u = Symbolic::sum(Symbolic::times(Constant::With(2), t), Constant::With(1));
    std::vector<Symsptr> functions{Symbolic::sum(Sine::With(u), Cosine::With(u)),
        Symbolic::times(Constant::With(2), Sine::With(u)),
        Symbolic::times(Constant::With(3), Symbolic::times(Constant::With(2), Sine::With(u)))};
    for (size_t i = 0; i < functions.size(); ++i) {
        auto primitive = functions[i]->integrateWRT(u);
        primitive->setIntegrationConstant(3);
        auto formal = primitive->differentiateWRT(u);
        auto total = primitive->differentiateWRT(t);
        for (double x : {-0.7, 0.3, 1.5}) {
            t->setValue((x - 1) / 2);
            double integrand = i == 0 ? std::sin(x) + std::cos(x) : (i == 1 ? 2 : 6) * std::sin(x);
            EXPECT_NEAR(formal->getValue(), integrand, 1e-12);
            EXPECT_NEAR(total->getValue(), 2 * integrand, 1e-12);
        }
    }
}

TEST(HierarchyFollowupContract, ZeroPowersDiscardTheirBaseBeforeExpansion) {
    auto t = std::make_shared<SymTime>();
    for (Symsptr exponent : std::vector<Symsptr>{Constant::With(0), Symbolic::sum(Constant::With(2), Constant::With(-2))}) {
        auto power = Power::With(Ln::With(Constant::With(-1)), exponent);
        auto empty = std::make_shared<std::unordered_set<Symsptr>>();
        EXPECT_DOUBLE_EQ(power->expandUntil(power, empty)->getValue(), 1);
        EXPECT_DOUBLE_EQ(power->simplified()->getValue(), 1);
        auto stop = std::make_shared<std::unordered_set<Symsptr>>(); stop->insert(power);
        EXPECT_EQ(power->expandUntil(power, stop), power);
        EXPECT_TRUE(empty->empty());
    }
    auto parser = SymbolicParser::With(); parser->parseString("asin(2)^0");
    EXPECT_DOUBLE_EQ(parser->stack->top()->simplified()->getValue(), 1);
}

TEST(HierarchyFollowupContract, RampLocalCoordinateAvoidsCancellationAndStillIntegrates) {
    auto t = std::make_shared<SymTime>();
    auto ramp = std::make_shared<RampStepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1e16, 1e16 + 6}));
    auto derivative = ramp->differentiateWRT(t);
    auto simple = ramp->simplified();
    for (double offset : {2.0, 4.0}) {
        t->setValue(1e16 + offset);
        EXPECT_NEAR(ramp->getValue(), offset / 6, 1e-15);
        EXPECT_NEAR(simple->getValue(), offset / 6, 1e-15);
        EXPECT_NEAR(derivative->getValue(), 1.0 / 6, 1e-15);
    }
    // Ordinary coordinates also check primitive continuity across both joins.
    ramp->initFunctionsTransitions(t, 1, 2, 3, 6);
    auto primitive = ramp->integrateWRT(t);
    auto recovered = primitive->differentiateWRT(t);
    t->setValue(0); double origin = primitive->getValue();
    for (double x : {0.5, 1.0, 2.0, 3.0, 4.0}) {
        t->setValue(x);
        double expected = x <= 1 ? 2 * x : x <= 3 ? 2 * x + (x - 1) * (x - 1) : 6 * x - 8;
        EXPECT_NEAR(primitive->getValue() - origin, expected, 1e-12);
        EXPECT_NEAR(recovered->getValue(), ramp->getValue(), 1e-12);
    }
    auto affine = Symbolic::sum(Symbolic::times(Constant::With(2), t), Constant::With(1));
    auto polynomial = Polynomial::With(affine, std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2, 3}));
    auto integral = polynomial->integrateWRT(t);
    auto integralDerivative = integral->differentiateWRT(t);
    for (double x : {-0.5, 0.2, 1.0}) {
        t->setValue(x);
        EXPECT_NEAR(integralDerivative->getValue(), 1 + 2 * (2 * x + 1) + 3 * std::pow(2 * x + 1, 2), 1e-12);
    }
}

TEST(HierarchyFollowupContract, CyclicSplineChecksPeriodAndWrapsOverflowingDifferences) {
    auto t = std::make_shared<SymTime>(); auto spline = GeneralSpline::With();
    double first = std::ldexp(1.0, 1023), period = first / 4;
    spline->initxdegreexsys(t, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{first, first + period / 2, first + period}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0}), true);
    EXPECT_NEAR(spline->y(-first), 0, 1e-12);
    EXPECT_NEAR(spline->y(-first + period / 4), 0.5, 1e-12);
    EXPECT_NEAR(spline->y(first + period), 0, 1e-12);
    EXPECT_THROW(spline->initxdegreexsys(t, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e308, 0, 1e308}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0}), true), SimulationStoppingError);
    EXPECT_NEAR(spline->y(-first + period / 4), 0.5, 1e-12);
    EXPECT_THROW(spline->y(std::numeric_limits<double>::infinity()), SimulationStoppingError);
    EXPECT_THROW(spline->y(std::numeric_limits<double>::quiet_NaN()), SimulationStoppingError);
}

TEST(ASMTTimeContract, ModelExpressionsWorkBeforeDuringAndAfterSimulation) {
    auto assembly = ASMTAssembly::With();
    const auto time = assembly->geoTime();
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", time});
    parser->parseString("integral(time,time)");
    const auto primitive = parser->stack->top()->simplified();
    const auto rate = primitive->differentiateWRT(time);
    time->setValue(3.0);
    EXPECT_DOUBLE_EQ(4.5, primitive->getValue());
    EXPECT_DOUBLE_EQ(3.0, rate->getValue());
    assembly->mbdSystem = System::With();
    assembly->mbdSystem->mbdTimeValue(5.0);
    EXPECT_DOUBLE_EQ(0.0, primitive->differentiateWRT(assembly->mbdSystem->time)->getValue());
    EXPECT_DOUBLE_EQ(3.0, time->getValue());
    assembly->mbdSystem.reset();
    time->setValue(-2.0);
    EXPECT_DOUBLE_EQ(2.0, primitive->getValue());
    EXPECT_DOUBLE_EQ(-2.0, rate->getValue());
}

TEST(HierarchyFinalContract, SignedNumbersRejectMalformedTokensAndParserRecovers) {
    auto parser = SymbolicParser::With();
    for (const std::string input : {"2*+.", "2*-.", "2/+.", "2^-.", "sin(+.)", ".", "2*+", "2*-"}) {
        EXPECT_THROW(parser->parseString(input), SimulationStoppingError) << input;
        EXPECT_TRUE(parser->stack->empty());
        parser->parseString("3"); EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), 3);
    }
    for (const auto& [input, expected] : std::vector<std::pair<std::string, double>>{
        {".5", .5}, {"-.5", -.5}, {"2*+.5", 1}, {"2*-.5", -1}, {".5e-2", .005}, {"2*-.5d+1", -10}}) {
        parser->parseString(input); EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), expected) << input;
    }
}

TEST(HierarchyFinalContract, PrefixSignsHaveConsistentPrecedenceAndPowerAssociativity) {
    auto parser = SymbolicParser::With(); auto t = std::make_shared<SymTime>();
    parser->variables->insert({"time", t});
    for (const auto& [input, expected] : std::vector<std::pair<std::string, double>>{
        {"-2^2", -4}, {"2*-2^2", -8}, {"1+-2^2", -3}, {"2^-2^2", .0625},
        {"2^3^2", 512}, {"(-2)^2", 4}, {"2^(-2)^2", 16}, {"2*- 2^2", -8},
        {"2*--2^2", 8}, {"2/-2^2", -.5}, {"2^-2", .25}}) {
        parser->parseString(input); EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(), expected) << input;
    }
    parser->parseString("2*-time^2"); auto expression = parser->stack->top();
    auto first = expression->differentiateWRT(t), second = first->differentiateWRT(t);
    for (double x : {-2.0, .5, 3.0}) {
        t->setValue(x); EXPECT_DOUBLE_EQ(expression->getValue(), -2*x*x);
        EXPECT_DOUBLE_EQ(first->getValue(), -4*x); EXPECT_DOUBLE_EQ(second->getValue(), -4);
    }
}

TEST(HierarchyFinalContract, ZeroBranchDerivativesAvoidSingularOuterDerivatives) {
    auto t = std::make_shared<SymTime>();
    auto step = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0}));
    auto zero = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0}));
    auto asinDerivative = ArcSine::With(step)->differentiateWRT(t);
    auto absDerivative = Abs::With(zero)->differentiateWRT(t);
    for (double x : {-2.0, -0.1, .1, 2.0}) {
        t->setValue(x); EXPECT_DOUBLE_EQ(asinDerivative->getValue(), 0);
        EXPECT_DOUBLE_EQ(absDerivative->getValue(), 0);
        EXPECT_DOUBLE_EQ(asinDerivative->differentiateWRT(t)->getValue(), 0);
    }
    // A genuinely varying argument retains the singular-domain contract.
    auto varying = ArcSine::With(t)->differentiateWRT(t);
    t->setValue(1); EXPECT_THROW(varying->getValue(), SimulationStoppingError);
}

TEST(HierarchyFinalContract, LiveTransitionsAreValidatedBeforeSelectingAnyBranchAndCanRecover) {
    auto t = std::make_shared<SymTime>(), a = std::make_shared<SymTime>(), b = std::make_shared<SymTime>();
    a->setValue(1); b->setValue(2);
    auto piecewise = PiecewiseFunction::With(t,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1), Constant::With(2), Constant::With(3)}),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{a,b}));
    for (const auto& state : std::vector<std::pair<double,double>>{{2,1}, {1,1},
        {1,std::numeric_limits<double>::quiet_NaN()}, {1,std::numeric_limits<double>::infinity()}}) {
        a->setValue(state.first); b->setValue(state.second);
        for (double x : {0.0, 1.5, 3.0}) {t->setValue(x); EXPECT_THROW(piecewise->getValue(), SimulationStoppingError);}
    }
    a->setValue(1); b->setValue(2);
    for (const auto& [x, expected] : std::vector<std::pair<double,double>>{{0,1}, {1.5,2}, {3,3}}) {
        t->setValue(x); EXPECT_DOUBLE_EQ(piecewise->getValue(), expected);
    }
    t->setValue(std::numeric_limits<double>::quiet_NaN());
    EXPECT_THROW(piecewise->getValue(), SimulationStoppingError);
}

TEST(HierarchyFinalContract, RampDivisionPreservesFiniteSlopesForTinyWidths) {
    auto t = std::make_shared<SymTime>();
    for (double scale : {1e-309, 1e-100, 1.0, 1e100}) {
        auto ramp = std::make_shared<RampStepFunction>(t,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0,scale}),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0,scale}));
        auto derivative = ramp->differentiateWRT(t);
        auto simple = ramp->simplified();
        t->setValue(scale/2);
        EXPECT_NEAR(ramp->getValue()/scale, .5, 1e-13);
        EXPECT_NEAR(simple->getValue()/scale, .5, 1e-13);
        EXPECT_DOUBLE_EQ(derivative->getValue(), 1);
    }
    // The ratio must stay symbolic when a parameter controls both scales.
    auto p = std::make_shared<SymTime>(); auto ramp = RampStepFunction::With();
    ramp->initFunctionsTransitions(t,0,0,0,0,Constant::With(0),Constant::With(0),p,p);
    auto dt = ramp->differentiateWRT(t), dp = ramp->differentiateWRT(p);
    for (double scale : {1e-309, 1.0, 2.0}) {
        p->setValue(scale); t->setValue(scale/2);
        EXPECT_NEAR(ramp->getValue()/scale, .5, 1e-13);
        EXPECT_DOUBLE_EQ(dt->getValue(), 1);
        EXPECT_DOUBLE_EQ(dp->getValue(), 0);
    }
}

TEST(HierarchyFinalContract, PowerDerivativesCombineCoefficientAndPowerBeforeRangeChecks) {
    auto t = std::make_shared<SymTime>(); auto root = Power::With(t, Constant::With(.5));
    auto first = root->differentiateWRT(t), second = first->differentiateWRT(t);
    for (double x : {2e-206, 1e-100, .25, 4.0, 1e100}) {
        t->setValue(x);
        EXPECT_NEAR(first->getValue() / (.5/std::sqrt(x)), 1, 2e-12);
        EXPECT_NEAR(second->getValue() / ((-.25/x)/std::sqrt(x)), 1, 2e-12);
    }
    auto fourth = Power::With(t, Constant::With(3))->differentiateWRT(t)->differentiateWRT(t)->differentiateWRT(t)->differentiateWRT(t);
    t->setValue(0); EXPECT_DOUBLE_EQ(fourth->getValue(), 0);
    t->setValue(-2); EXPECT_DOUBLE_EQ(Power::With(t,Constant::With(3))->differentiateWRT(t)->getValue(),12);
    t->setValue(0); EXPECT_THROW(first->getValue(),SimulationStoppingError);
    t->setValue(-1); EXPECT_THROW(second->getValue(),SimulationStoppingError);
    t->setValue(1e-210); EXPECT_THROW(second->getValue(),SimulationStoppingError);
    auto raw = std::dynamic_pointer_cast<FunctionX>(root->differentiateWRTx());
    auto other = std::make_shared<SymTime>(); other->setValue(4);
    EXPECT_DOUBLE_EQ(raw->copyWith(other)->getValue(),.25);
    other->setValue(.25); EXPECT_DOUBLE_EQ(raw->copyWith(other)->differentiateWRT(other)->getValue(),-2);
}

TEST(WholeHierarchyFix, F01PiecewisePrimitiveRetainsCompositeParameters) {
    auto t=std::make_shared<SymTime>(), s=std::make_shared<SymTime>();
    auto u=Symbolic::sum(t,Constant::With(1)), p=Symbolic::sum(s,Constant::With(1));
    auto left=Polynomial::With(u,std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{p}));
    auto right=Polynomial::With(u,std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Symbolic::times(Constant::With(2),p)}));
    auto f=PiecewiseFunction::With(u,std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{left,right}),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1)}));
    auto primitive=f->integrateWRT(u), dp=primitive->differentiateWRT(p), dt=primitive->differentiateWRT(t);
    for(double parameter:{.2,2.0}) for(double x:{.5,1.0,1.5,2.0}) {
        s->setValue(parameter-1); t->setValue(x-1);
        EXPECT_NEAR(dp->getValue(),x<1?x:2*x-1,1e-12);
        EXPECT_NEAR(dt->getValue(),x<1?parameter:2*parameter,1e-12);
        EXPECT_NEAR(primitive->getValue(),parameter*(x<1?x:2*x-1),1e-12);
    }
}

TEST(WholeHierarchyFix, F02SelfAliasIsIndependentOfConnectorOrder) {
    for(bool reversed:{false,true}) {
        auto assembly=ASMTAssembly::With();
        auto other=ASMTForceTorqueInLine::With(), current=ASMTForceTorqueInLine::With();
        other->owner=assembly.get(); current->owner=assembly.get(); other->name="self"; current->name="Current";
        assembly->forcesTorques->push_back(reversed?current:other);
        assembly->forcesTorques->push_back(reversed?other:current);
        auto parser=FunctionParser::With(); parser->owner=current.get(); parser->initgeoIJs();
        parser->parseString("rIJ(self)");
        EXPECT_EQ(std::dynamic_pointer_cast<ASMTSymbolicFunctionIJ>(parser->stack->top())->geoIJ,current);
    }
}

TEST(WholeHierarchyFix, F03CyclicEndpointValidationPreservesPreviousFit) {
    auto t=std::make_shared<SymTime>(); auto spline=GeneralSpline::With();
    auto xs=std::make_shared<std::vector<double>>(std::initializer_list<double>{0,1,2});
    auto ys=std::make_shared<std::vector<double>>(std::initializer_list<double>{0,1,0});
    spline->initxdegreexsys(t,3,xs,ys,true);
    double old=spline->y(.5);
    ys->back()=2;
    EXPECT_THROW(spline->initxdegreexsys(t,3,xs,ys,true),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(spline->y(.5),old);
    EXPECT_NEAR(spline->y(2),spline->y(0),1e-12);
}

TEST(WholeHierarchyFix, F04ConstantFoldingPreservesScaledResults) {
    auto t=std::make_shared<SymTime>();
    auto sum=std::make_shared<Sum>(Constant::With(1e308),t,Constant::With(1e308));
    t->setValue(-1e308); EXPECT_DOUBLE_EQ(sum->getValue(),1e308);
    EXPECT_DOUBLE_EQ(sum->simplified()->getValue(),1e308);
    for(double scale:{1e-200,1e200}) {
        auto product=std::make_shared<Product>(Constant::With(scale),t,Constant::With(scale));
        t->setValue(1/scale);
        EXPECT_NEAR(product->getValue()/scale,1,1e-14);
        EXPECT_NEAR(product->simplified()->getValue()/scale,1,1e-14);
    }
}

TEST(WholeHierarchyFix, F05RampValuesDoNotRequireRepresentableSlopes) {
    auto t=std::make_shared<SymTime>();
    for(const auto& [width,rise]:std::vector<std::pair<double,double>>{{1e200,1e-200},{1e-309,1},{1,2}}) {
        auto ramp=std::make_shared<RampStepFunction>(t,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0,rise}),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0,width}));
        auto simple=ramp->simplified();
        for(double fraction:{.25,.5,.75}) {
            t->setValue(width*fraction);
            EXPECT_NEAR(ramp->getValue()/rise,fraction,1e-13);
            EXPECT_NEAR(simple->getValue()/rise,fraction,1e-13);
        }
    }
}

TEST(WholeHierarchyFix, F06ChainRuleCombinesReciprocalWithInnerScale) {
    auto t=std::make_shared<SymTime>();
    auto f=Ln::With(Symbolic::times(Constant::With(1e-309),t));
    auto first=f->differentiateWRT(t), second=first->differentiateWRT(t);
    for(double x:{.5,1.0,2.0}) {
        t->setValue(x);
        EXPECT_NEAR(first->getValue(),1/x,1e-13);
        EXPECT_NEAR(second->getValue(),-1/(x*x),1e-12);
    }
}

TEST(WholeHierarchyFix, F07VariableExponentDerivativesRetainFiniteScaling) {
    auto unbound=Power::With();
    EXPECT_THROW(Symbolic::times(Constant::With(1),unbound)->getValue(),SimulationStoppingError);
    auto x=std::make_shared<SymTime>(), p=std::make_shared<SymTime>();
    auto f=Power::With(x,p);
    auto dx=f->differentiateWRT(x), mixed=dx->differentiateWRT(p);
    x->setValue(1e-309); p->setValue(1e-309);
    EXPECT_NEAR(dx->getValue(),1,1e-12);
    for(const auto& values:std::vector<std::pair<double,double>>{{.4,.7},{2,3}}) {
        x->setValue(values.first);p->setValue(values.second);
        double value=std::pow(values.first,values.second);
        EXPECT_NEAR(dx->getValue(),value*values.second/values.first,1e-12);
        EXPECT_NEAR(mixed->getValue(),value*(1+values.second*std::log(values.first))/values.first,1e-12);
    }
}

TEST(WholeHierarchyFix, F08AffinePrimitiveUsesDirectDivision) {
    auto t=std::make_shared<SymTime>();
    for(double scale:{1e-309,1e-100,2.0}) {
        auto coordinate=Symbolic::times(Constant::With(scale),t);
        auto f=Polynomial::With(coordinate,std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
        auto primitive=f->integrateWRT(t), derivative=primitive->differentiateWRT(t);
        for(double x:{.5,1.0,2.0}) {t->setValue(x); EXPECT_NEAR(primitive->getValue(),x,1e-13); EXPECT_NEAR(derivative->getValue(),1,1e-13);}
        auto linear=Polynomial::With(coordinate,std::make_shared<std::vector<double>>(std::initializer_list<double>{0,1}));
        auto linearPrimitive=linear->integrateWRT(t);
        for(double x:{.5,1.0,2.0}) {
            t->setValue(x);
            EXPECT_NEAR(linearPrimitive->getValue()/scale,.5*x*x,1e-12);
            EXPECT_NEAR(linearPrimitive->differentiateWRT(t)->getValue()/scale,x,1e-12);
        }
    }
}

TEST(WholeHierarchyFix, F09PowerCoefficientsDoNotAmplifySubnormalRounding) {
    auto t=std::make_shared<SymTime>(); Symsptr derivative=Power::With(t,Constant::With(100));
    for(int order=0;order<4;++order) derivative=derivative->differentiateWRT(t);
    for(double x:{.00044,.00045,.001}) {
        t->setValue(x);
        double half=std::pow(x,48);
        double expected=(100.*99*98*97*half)*half;
        EXPECT_NEAR(derivative->getValue()/expected,1,2e-12);
    }
}

TEST(WholeHierarchyFix, F10SplineFittingRetainsLinearDataAtExtremeScales) {
    auto t=std::make_shared<SymTime>(); auto spline=GeneralSpline::With();
    spline->initxdegreexsys(t,3,std::make_shared<std::vector<double>>(std::initializer_list<double>{-1,1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e308,1e308}),false);
    EXPECT_NEAR(spline->y(0)/1e308,0,1e-14);
    EXPECT_NEAR(spline->derivativeAt(1,0)/1e308,1,1e-14);
    auto coordinates=std::make_shared<std::vector<double>>(std::initializer_list<double>{0,1e-309,1e308});
    spline->initxdegreexsys(t,1,coordinates,coordinates,false);
    EXPECT_NEAR(spline->y(5e-310)/1e-309,.5,1e-13);
    EXPECT_NEAR(spline->y(5e307)/1e308,.5,1e-13);
    EXPECT_DOUBLE_EQ(spline->derivativeAt(1,5e-310),1);
}

TEST(WholeHierarchyFix, F11ConstantSplineExtrapolatesWithoutOverflowingDisplacement) {
    auto t=std::make_shared<SymTime>();auto spline=GeneralSpline::With();
    spline->initxdegreexsys(t,3,std::make_shared<std::vector<double>>(std::initializer_list<double>{-1.5e308,-1e308}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1,1}),false);
    EXPECT_DOUBLE_EQ(spline->y(1e308),1);
    EXPECT_DOUBLE_EQ(spline->derivativeAt(1,1e308),0);
    EXPECT_DOUBLE_EQ(spline->derivativeAt(2,1e308),0);
}

TEST(WholeHierarchyFix, F12ZeroSplineDerivativesCannotWrapTheirOrder) {
    auto t=std::make_shared<SymTime>();auto spline=GeneralSpline::With();
    spline->initxdegreexsys(t,1,std::make_shared<std::vector<double>>(std::initializer_list<double>{0,1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1,2}),false);
    auto d=DifferentiatedGeneralSpline::With(t,spline,std::numeric_limits<size_t>::max());
    t->setValue(.5); EXPECT_DOUBLE_EQ(d->getValue(),0);
    EXPECT_DOUBLE_EQ(d->differentiateWRT(t)->getValue(),0);
    EXPECT_DOUBLE_EQ(d->differentiateWRTx()->differentiateWRT(t)->getValue(),0);
}

TEST(WholeHierarchyFix, F13LegacyParserRejectsInsteadOfReturningZero) {
    for(std::string input:{"+2","+unknown","2","-2"}) EXPECT_THROW(Sum::parseExpression(input),SimulationStoppingError);
}

TEST(WholeHierarchyFix, F14ScannerDistinguishesBytesFromEofAndRecovers) {
    auto parser=SymbolicParser::With();
    for(unsigned byte:{128u,200u,255u}) {
        std::string input=std::string("1")+static_cast<char>(byte)+"+2";
        EXPECT_THROW(parser->parseString(input),SimulationStoppingError);
        EXPECT_TRUE(parser->stack->empty());
        parser->parseString("1+2");EXPECT_DOUBLE_EQ(parser->stack->top()->getValue(),3);
    }
    parser->parseString("sin(.5)<n>+cos(0)");EXPECT_NEAR(parser->stack->top()->getValue(),std::sin(.5)+1,1e-13);
}

TEST(WholeHierarchyFix, F15LogarithmDiagnosticIncludesItsOperand) {
    auto t=std::make_shared<SymTime>();
    EXPECT_EQ(Ln::With(t)->str(),"ln(t)");
    EXPECT_EQ(Ln::With(Constant::With(2))->str(),"ln(2)");
}

namespace {
void expectRelativeRange(double actual, double expected, double tolerance = 2e-12) {
    ASSERT_TRUE(std::isfinite(actual));
    ASSERT_NE(expected, 0.0);
    EXPECT_NEAR(actual / expected, 1.0, tolerance);
}
}

TEST(SymbolicRangeFix, F01PolynomialAndRampRetainFiniteCancellation) {
    auto t = std::make_shared<SymTime>(); t->setValue(.9);
    auto p = Polynomial::With(t, std::make_shared<std::vector<double>>(
        std::initializer_list<double>{0, 1e308, 1e308}));
    expectRelativeRange(p->getValue(), 1.71e308, 3e-15);
    expectRelativeRange(Symbolic::times(Constant::With(1), p)->getValue(), 1.71e308, 3e-15);
    auto r = std::make_shared<RampStepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e308, 1e308}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}));
    t->setValue(.5); EXPECT_DOUBLE_EQ(r->getValue(), 0);
    t->setValue(.75); expectRelativeRange(r->getValue(), 5e307, 3e-15);
}

TEST(SymbolicRangeFix, F02NegativeFoldingPreservesExtendedValues) {
    auto e = Symbolic::times(Constant::With(1e200), Negative::With(
        Symbolic::times(Constant::With(1e-200), Constant::With(1e-200))));
    expectRelativeRange(e->getValue(), -1e-200);
    expectRelativeRange(e->simplified()->getValue(), -1e-200);
}

TEST(SymbolicRangeFix, F03UnaryFoldingPreservesExtendedValues) {
    auto e = Symbolic::times(Constant::With(1e200), Reciprocal::With(
        Symbolic::times(Constant::With(1e200), Constant::With(1e200))));
    expectRelativeRange(e->getValue(), 1e-200);
    auto stop = std::make_shared<std::unordered_set<Symsptr>>();
    expectRelativeRange(e->expandUntil(e, stop)->getValue(), 1e-200);
    expectRelativeRange(e->simplified()->getValue(), 1e-200);
}

TEST(SymbolicRangeFix, F04PowerFoldingDefersUnderflowAndOverflow) {
    for (double scale : {1e-200, 1e200}) {
        auto e = Symbolic::times(Constant::With(1 / scale),
            Power::With(Constant::With(scale), Constant::With(2)));
        expectRelativeRange(e->getValue(), scale);
        expectRelativeRange(e->simplified()->getValue(), scale);
    }
}

TEST(SymbolicRangeFix, F05PowerChainFactorsRestoreDerivativeRange) {
    auto t = std::make_shared<SymTime>(); t->setValue(1);
    auto f = Power::With(Symbolic::times(Constant::With(1e-300), t), Constant::With(.5));
    auto d = f->differentiateWRT(t), dd = d->differentiateWRT(t);
    expectRelativeRange(d->getValue(), 5e-151);
    expectRelativeRange(dd->getValue(), -2.5e-151);
    expectRelativeRange(dd->simplified()->getValue(), -2.5e-151);
}

TEST(SymbolicRangeFix, F06Log10ChainFactorsRestoreDerivativeRange) {
    auto t = std::make_shared<SymTime>(); t->setValue(1);
    auto f = Log10::With(Symbolic::times(Constant::With(1e-310), t));
    auto d = f->differentiateWRT(t), dd = d->differentiateWRT(t);
    expectRelativeRange(d->getValue(), 1 / std::log(10.0));
    expectRelativeRange(dd->getValue(), -1 / std::log(10.0));
    expectRelativeRange(dd->differentiateWRT(t)->getValue(), 2 / std::log(10.0));
}

TEST(SymbolicRangeFix, F07AtanChainFactorsRestoreDerivativeRange) {
    auto t = std::make_shared<SymTime>(); t->setValue(1);
    auto f = ArcTan::With(Symbolic::times(Constant::With(1e200), t));
    auto d = f->differentiateWRT(t), dd = d->differentiateWRT(t);
    expectRelativeRange(d->getValue(), 1e-200);
    expectRelativeRange(dd->getValue(), -2e-200);
    expectRelativeRange(dd->simplified()->getValue(), -2e-200);
}

TEST(SymbolicRangeFix, F08WrappersPreserveRangeAndLazyBranchSelection) {
    auto t = std::make_shared<SymTime>(); t->setValue(1);
    auto body = Symbolic::times(Constant::With(1e-200), Constant::With(1e-200));
    auto wrapper = ExpressionX::With(); wrapper->xexpression(t, body);
    auto integral = Integral::With(); integral->xx = t; integral->expression = body;
    auto branches = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{
        Ln::With(Constant::With(-1)), body});
    auto transitions = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(0)});
    auto piecewise = PiecewiseFunction::With(t, branches, transitions);
    for (const Symsptr& e : std::vector<Symsptr>{wrapper, integral, piecewise})
        expectRelativeRange(Symbolic::times(Constant::With(1e200), e)->getValue(), 1e-200);
    // The integral's extra state must not disappear when delegating its body.
    integral->expression = Symbolic::times(Constant::With(1e308), Constant::With(2));
    integral->setIntegrationConstant(-1e308);
    expectRelativeRange(integral->getValue(), 1e308);
    expectRelativeRange(Symbolic::times(Constant::With(.5), integral)->getValue(), 5e307);
    // Even an unselected transition must still be validated.
    piecewise->transitions->push_back(Constant::With(-1));
    EXPECT_THROW(Symbolic::times(Constant::With(1), piecewise)->getValue(), SimulationStoppingError);
}

TEST(SymbolicRangeFix, F09ExponentialCompositionRetainsNormalAndSubnormalResults) {
    auto t = std::make_shared<SymTime>(); t->setValue(1);
    auto f = Symbolic::times(Constant::With(1e300),
        Exponential::With(Symbolic::times(Constant::With(-1000), t)));
    // exp(-1000)=exp(-500)^2; each factor is representable independently.
    const double expected = (1e300 * std::exp(-500.0)) * std::exp(-500.0);
    expectRelativeRange(f->getValue(), expected);
    auto d = f->differentiateWRT(t);
    expectRelativeRange(d->getValue(), -1000 * expected);
    expectRelativeRange(d->differentiateWRT(t)->getValue(), 1e6 * expected);
    auto subnormal = Exponential::With(Symbolic::times(Constant::With(-750), t))->differentiateWRT(t);
    EXPECT_DOUBLE_EQ(subnormal->getValue(), -3 * std::numeric_limits<double>::denorm_min());
}

TEST(SymbolicRangeFix, F10SplineFiniteDeltaRetainsCancellation) {
    auto t = std::make_shared<SymTime>(); auto s = GeneralSpline::With();
    s->initxdegreexsys(t, 3,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1, 1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e308, 1e308}), false);
    expectRelativeRange(s->y(.9), 9e307);
    expectRelativeRange(s->derivativeAt(1, .9), 1e308);
    EXPECT_DOUBLE_EQ(s->derivativeAt(2, .9), 0);
}

TEST(SymbolicRangeFix, F11CubicFitRetainsExtremePositiveIntervals) {
    auto t = std::make_shared<SymTime>(); auto s = GeneralSpline::With();
    for (double small : {1e-309, 1e-100}) {
        auto xs = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, small, 1e308});
        s->initxdegreexsys(t, 3, xs, std::make_shared<std::vector<double>>(*xs), false);
        EXPECT_NEAR(s->y(small / 2), small / 2, 2 * std::numeric_limits<double>::denorm_min());
        expectRelativeRange(s->y(1e307), 1e307);
        EXPECT_NEAR(s->derivativeAt(1, small / 2), 1, 1e-12);
        EXPECT_DOUBLE_EQ(s->derivativeAt(2, small / 2), 0);
    }
}

TEST(SymbolicRangeFix, F12CyclicReductionRetainsShiftedOrigin) {
    auto t = std::make_shared<SymTime>(); auto s = GeneralSpline::With();
    s->initxdegreexsys(t, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2, 3, 4}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, -1, 0}), true);
    EXPECT_DOUBLE_EQ(s->y(1e17), 0);
    EXPECT_DOUBLE_EQ(s->y(-1e17), 1);
    EXPECT_DOUBLE_EQ(s->y(1.5), .5);
    EXPECT_DOUBLE_EQ(s->y(4.5), .5);
}

TEST(SymbolicRangeFix, ScaledEvaluationHonorsDerivedValueOverrides) {
    class DerivedPolynomial : public Polynomial { public: double getValue() override { return 7; } };
    class DerivedExpression : public ExpressionX { public: double getValue() override { return 8; } };
    class DerivedPiecewise : public PiecewiseFunction { public: double getValue() override { return 9; } };
    EXPECT_DOUBLE_EQ(Symbolic::times(Constant::With(2), std::make_shared<DerivedPolynomial>())->getValue(), 14);
    EXPECT_DOUBLE_EQ(Symbolic::times(Constant::With(2), std::make_shared<DerivedExpression>())->getValue(), 16);
    EXPECT_DOUBLE_EQ(Symbolic::times(Constant::With(2), std::make_shared<DerivedPiecewise>())->getValue(), 18);
}

TEST(SymbolicRangeFix, ScaledSplineSolveRetainsNonlinearBoundaryConditions) {
    auto t = std::make_shared<SymTime>(); auto s = GeneralSpline::With();
    for (double h : {1e-100, 1e-309}) {
        s->initxdegreexsys(t, 3,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, h, 1}),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, h, 0}), false);
        // With D3(0)=0 and D2(1)=0, the large-interval polynomial tends to
        // x - 3*x*x/2 + x*x*x/2. Corrections of order h are below this tolerance.
        EXPECT_NEAR(s->y(.5), .1875, 2e-12);
        EXPECT_NEAR(s->derivativeAt(1, .5), -.125, 2e-12);
        EXPECT_NEAR(s->derivativeAt(2, .5), -1.5, 2e-12);
        EXPECT_NEAR(s->derivativeAt(2, 1), 0, 2e-12);
    }
}

TEST(SymbolicRangeFix, ScaledSplineSolveRetainsCyclicBoundaryConditions) {
    auto t = std::make_shared<SymTime>(); auto s = GeneralSpline::With();
    const double h = 1e-100;
    s->initxdegreexsys(t, 3,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, h, 1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, h, 0}), true);
    // The periodic large-interval polynomial tends to x-3*x*x+2*x*x*x.
    EXPECT_NEAR(s->y(.25), .09375, 2e-12);
    EXPECT_NEAR(s->y(1.25), .09375, 2e-12);
    EXPECT_NEAR(s->derivativeAt(1, .25), -.125, 2e-12);
    EXPECT_NEAR(s->derivativeAt(2, .25), -3, 2e-12);
}

TEST(SymbolicThoroughFix, ConstantProductPrimitivesRetainSubnormalAndExtendedValues) {
    auto t = std::make_shared<SymTime>(); t->setValue(1e200);
    for (const auto [a, b, expected] : std::vector<std::tuple<double, double, double>>{
        {1e-200, 1e-110, 1e-110}, {1e-200, 1e-200, 1e-200}}) {
        auto f = Symbolic::times(Constant::With(a), Constant::With(b));
        auto primitive = f->integrateWRT(t);
        expectRelativeRange(primitive->getValue(), expected);
        expectRelativeRange(primitive->simplified()->getValue(), expected);
        auto derivative = primitive->differentiateWRT(t);
        expectRelativeRange(Symbolic::times(Constant::With(1e200), derivative)->getValue(), expected);
    }
}

TEST(SymbolicThoroughFix, UnaryPrimitivesRetainUnroundedConstantExpressions) {
    auto t = std::make_shared<SymTime>(); t->setValue(1e300);
    auto f = Exponential::With(Constant::With(-745));
    const double expected = (1e300 * std::exp(-372.5)) * std::exp(-372.5);
    auto primitive = f->integrateWRT(t);
    expectRelativeRange(primitive->getValue(), expected);
    expectRelativeRange(primitive->simplified()->getValue(), expected);
    expectRelativeRange(Symbolic::times(Constant::With(1e300), primitive->differentiateWRT(t))->getValue(), expected);
    auto wrapper = ExpressionX::With();
    wrapper->xexpression(t, Symbolic::times(Constant::With(1e-200), Constant::With(1e-200)));
    t->setValue(1e200);
    expectRelativeRange(wrapper->integrateWRT(t)->getValue(), 1e-200);
}

TEST(SymbolicThoroughFix, ConstantCompositeCoordinatesRetainRepeatedAndMixedPartials) {
    auto t = std::make_shared<SymTime>(); t->setValue(2);
    std::vector<Symsptr> coordinates{
        Symbolic::sum(Constant::With(1), Constant::With(2)),
        Symbolic::times(Constant::With(1.5), Constant::With(2))};
    for (const auto& u : coordinates) {
        EXPECT_DOUBLE_EQ(u->differentiateWRT(u)->getValue(), 1);
        for (const auto& expression : std::vector<Symsptr>{Sine::With(u), Sine::With(Symbolic::sum(u, Constant::With(1)))}) {
            double value = expression->getValue();
            auto first = expression->differentiateWRT(u), second = first->differentiateWRT(u);
            EXPECT_NEAR(second->getValue(), -value, 1e-14);
            EXPECT_NEAR(second->differentiateWRT(u)->getValue(), -first->getValue(), 1e-14);
        }
        auto product = Symbolic::times(u, t);
        auto sum = Symbolic::sum(u, t);
        EXPECT_DOUBLE_EQ(product->differentiateWRT(t)->differentiateWRT(u)->getValue(), 1);
        EXPECT_DOUBLE_EQ(product->differentiateWRT(u)->differentiateWRT(t)->getValue(), 1);
        EXPECT_DOUBLE_EQ(sum->differentiateWRT(u)->getValue(), 1);
        auto stop = std::make_shared<std::unordered_set<Symsptr>>(); stop->insert(u);
        auto sine = Sine::With(Symbolic::sum(u, Constant::With(1)));
        auto transformed = sine->expandUntil(sine, stop);
        transformed = transformed->simplifyUntil(transformed, stop);
        EXPECT_NEAR(transformed->differentiateWRT(u)->differentiateWRT(u)->getValue(), -std::sin(4.0), 1e-14);
    }
}

TEST(SymbolicThoroughFix, ConstantCompositeExponentsRetainZeroOneAndMixedPartials) {
    auto x = std::make_shared<SymTime>(); x->setValue(2);
    for (double exponent : {0., 1., 2., 3.}) {
        auto u = Symbolic::sum(Constant::With(exponent - 1), Constant::With(1));
        auto f = Power::With(x, u);
        auto dx = f->differentiateWRT(x), du = f->differentiateWRT(u);
        const double expectedMixed = std::pow(2., exponent - 1) * (1 + exponent * std::log(2.));
        expectRelativeRange(du->getValue(), std::pow(2., exponent) * std::log(2.));
        expectRelativeRange(dx->differentiateWRT(u)->getValue(), expectedMixed);
        expectRelativeRange(du->differentiateWRT(x)->getValue(), expectedMixed);
        EXPECT_NEAR(du->differentiateWRT(u)->getValue(), std::pow(2., exponent) * std::log(2.) * std::log(2.), 1e-13);
    }
}

TEST(SymbolicThoroughFix, AbsCompositionRetainsValueAndDerivativeRange) {
    auto t = std::make_shared<SymTime>();
    for (double scale : {1e-200, 1e200}) {
        auto argument = Symbolic::times(Constant::With(scale), Symbolic::times(Constant::With(scale), t));
        auto f = Symbolic::times(Constant::With(1 / scale), Abs::With(argument));
        auto derivative = f->differentiateWRT(t);
        for (double value : {-1., 1.}) {
            t->setValue(value);
            expectRelativeRange(f->getValue(), scale);
            expectRelativeRange(f->simplified()->getValue(), scale);
            expectRelativeRange(derivative->getValue(), value * scale);
        }
    }
}

TEST(SymbolicThoroughFix, ExtremeAcceptedUnderflowsRemainZeroThroughDifferentiation) {
    auto t = std::make_shared<SymTime>(); t->setValue(1);
    for (double scale : {1e12, 1e15, 1e19, 1e100, 1e308}) {
        auto f = Exponential::With(Symbolic::times(Constant::With(-scale), t));
        EXPECT_DOUBLE_EQ(f->getValue(), 0);
        auto derivative = f->differentiateWRT(t);
        EXPECT_DOUBLE_EQ(derivative->getValue(), 0);
        EXPECT_DOUBLE_EQ(derivative->differentiateWRT(t)->getValue(), 0);
    }
    auto tiny = Exponential::With(Constant::With(-1e12));
    auto huge = Exponential::With(Constant::With(5e11));
    expectRelativeRange(Symbolic::times(tiny, Symbolic::times(huge, huge))->getValue(), 1);
    auto power = Power::With(Constant::With(2), Symbolic::times(Constant::With(-1e12), t));
    EXPECT_DOUBLE_EQ(power->getValue(), 0);
    EXPECT_DOUBLE_EQ(power->differentiateWRT(t)->getValue(), 0);
}

TEST(SymbolicThoroughFix, CyclicSplinesRetainEveryInteriorKnotAndNearbyValues) {
    auto t = std::make_shared<SymTime>(); auto s = GeneralSpline::With();
    double period = std::ldexp(1., 60);
    auto xs = std::make_shared<std::vector<double>>(std::initializer_list<double>{-period/4, -1, 0, 3*period/4});
    auto ys = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0, 0});
    s->initxdegreexsys(t, 1, xs, ys, true);
    for (size_t i = 0; i < xs->size(); ++i) EXPECT_DOUBLE_EQ(s->y(xs->at(i)), ys->at(i));
    EXPECT_DOUBLE_EQ(s->y(-.5), .5);
    EXPECT_DOUBLE_EQ(s->y(-.25), .25);
    EXPECT_DOUBLE_EQ(s->derivativeAt(1, -.5), -1);
    // The final knot closes the period exactly, even if computing its width
    // rounds away a low bit that separate remainder calculations could retain.
    s->initxdegreexsys(t, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-.1, .1, 3.1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0}), true);
    EXPECT_DOUBLE_EQ(s->y(-.1), 0);
    EXPECT_DOUBLE_EQ(s->y(.1), 1);
    EXPECT_DOUBLE_EQ(s->y(3.1), 0);
}

TEST(SymbolicThoroughFix, SplineIdentitySurvivesLargeOriginsAndTinyQueries) {
    auto t = std::make_shared<SymTime>(); auto s = GeneralSpline::With();
    for (size_t degree : {1u, 3u, 5u}) {
        // The fifth-degree endpoint equations need more than two knots.
        auto xs = std::make_shared<std::vector<double>>(degree == 5 ?
            std::initializer_list<double>{-1e16, -5e15, 5e15, 1e16} :
            std::initializer_list<double>{-1e16, 1e16});
        s->initxdegreexsys(t, degree,
            xs, std::make_shared<std::vector<double>>(*xs), false);
        for (double value : {-1., -.25, 0., .25, 1., std::numeric_limits<double>::denorm_min()}) {
            EXPECT_DOUBLE_EQ(s->y(value), value);
            EXPECT_DOUBLE_EQ(s->derivativeAt(1, value), 1);
        }
    }
}


TEST(SymbolicThoroughFix, IndependentConstantFunctionExponentsNeedNoIncompletePartials) {
    auto x = std::make_shared<SymTime>(); x->setValue(2);
    auto arguments = Arguments::With(); arguments->terms->push_back(Constant::With(1)); arguments->terms->push_back(Constant::With(1));
    auto exponent = ArcTan2::With(); exponent->arguments(arguments);
    auto f = Power::With(x, exponent);
    const double a = std::atan2(1., 1.);
    expectRelativeRange(f->differentiateWRT(x)->getValue(), a * std::pow(2., a - 1));
}

TEST(SymbolicThoroughFix, CompositeIntegerPowersKeepHigherDerivativesRegularAtZero) {
    auto x = std::make_shared<SymTime>(); x->setValue(0);
    for (int exponent = 0; exponent <= 3; ++exponent) {
        auto u = Symbolic::sum(Constant::With(exponent - 1), Constant::With(1));
        Symsptr derivative = Power::With(x, u);
        for (int order = 1; order <= 4; ++order) {
            derivative = derivative->differentiateWRT(x);
            double expected = 0;
            if (order == exponent) expected = exponent == 3 ? 6 : exponent == 2 ? 2 : 1;
            EXPECT_DOUBLE_EQ(derivative->getValue(), expected);
        }
    }
    auto u = Symbolic::sum(Constant::With(1), Constant::With(2));
    auto formalX = Power::With(Constant::With(2), u)->differentiateWRTx();
    expectRelativeRange(formalX->differentiateWRT(u)->getValue(), 4 * (1 + 3 * std::log(2.)));
}

TEST(LatestP2Fix, ProductPrimitivesUseIndependenceFromTheSelectedCoordinate) {
    auto t = std::make_shared<SymTime>(); t->setValue(2);
    for (const auto& u : std::vector<Symsptr>{Symbolic::sum(Constant::With(1), Constant::With(2)),
        Symbolic::times(Constant::With(1.5), Constant::With(2)), Symbolic::sum(t, Constant::With(1))}) {
        auto linear = Symbolic::times(Constant::With(2), u);
        auto linearPrimitive = linear->integrateWRT(u);
        EXPECT_NEAR(linearPrimitive->getValue(), 9, 1e-13);
        EXPECT_NEAR(linearPrimitive->differentiateWRT(u)->getValue(), 6, 1e-13);
        EXPECT_NEAR(linearPrimitive->differentiateWRT(u)->differentiateWRT(u)->getValue(), 2, 1e-13);
        auto sine = Symbolic::times(Constant::With(2), Sine::With(u));
        auto sinePrimitive = sine->integrateWRT(u);
        EXPECT_NEAR(sinePrimitive->getValue(), -2 * std::cos(3.), 1e-13);
        EXPECT_NEAR(sinePrimitive->differentiateWRT(u)->getValue(), 2 * std::sin(3.), 1e-13);
        EXPECT_NEAR(sinePrimitive->simplified()->differentiateWRT(u)->getValue(), 2 * std::sin(3.), 1e-13);
        auto ownPrimitive = u->integrateWRT(u);
        EXPECT_NEAR(ownPrimitive->getValue(), 4.5, 1e-13);
        EXPECT_NEAR(ownPrimitive->differentiateWRT(u)->differentiateWRT(u)->getValue(), 1, 1e-13);
    }
}

TEST(LatestP2Fix, ProductPrimitivesRetainIndependentLiveAndCompositeParameters) {
    auto u = Symbolic::sum(Constant::With(1), Constant::With(2));
    auto p = std::make_shared<SymTime>(); p->setValue(2);
    auto f = Symbolic::times(p, Sine::With(u));
    auto primitive = f->integrateWRT(u);
    for (double value : {2., 5., -1.}) {
        p->setValue(value);
        EXPECT_NEAR(primitive->getValue(), -value * std::cos(3.), 1e-13);
        EXPECT_NEAR(primitive->differentiateWRT(u)->getValue(), f->getValue(), 1e-13);
    }
    auto a = Symbolic::sum(Constant::With(1), Constant::With(2));
    auto composite = Symbolic::times(a, Sine::With(u))->integrateWRT(u);
    EXPECT_NEAR(composite->differentiateWRT(a)->getValue(), -std::cos(3.), 1e-13);
    EXPECT_NEAR(composite->differentiateWRT(a)->differentiateWRT(u)->getValue(), std::sin(3.), 1e-13);
    EXPECT_NEAR(composite->differentiateWRT(u)->differentiateWRT(a)->getValue(), std::sin(3.), 1e-13);
}

TEST(LatestP2Fix, UnaryIntegrationRejectsNonlinearFormalCoordinates) {
    for (double value : {0., 1., 3.}) {
        auto u = Symbolic::sum(Constant::With(value - 1), Constant::With(1));
        auto square = Power::With(u, Constant::With(2));
        EXPECT_THROW(Sine::With(square)->integrateWRT(u), SimulationStoppingError);
        EXPECT_THROW(Negative::With(square)->integrateWRT(u), SimulationStoppingError);
    }
}

TEST(LatestP2Fix, PolynomialIntegrationRejectsNonlinearFormalCoordinates) {
    for (double value : {0., 1., 3.}) {
        auto u = Symbolic::sum(Constant::With(value - 1), Constant::With(1));
        auto f = Polynomial::With(Power::With(u, Constant::With(2)),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}));
        EXPECT_THROW(f->integrateWRT(u), SimulationStoppingError);
    }
}

TEST(LatestP2Fix, AffinePrimitivesRetainRatesIndependentOfTheSelectedCoordinate) {
    auto u = Symbolic::sum(Constant::With(1), Constant::With(2));
    auto p = std::make_shared<SymTime>(); p->setValue(2);
    auto argument = Symbolic::sum(Symbolic::times(p, u), Constant::With(1));
    auto sine = Sine::With(argument);
    auto polynomial = Polynomial::With(argument,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{2, 3}));
    auto sinePrimitive = sine->integrateWRT(u);
    auto polynomialPrimitive = polynomial->integrateWRT(u);
    for (double rate : {2., 5., -.5}) {
        p->setValue(rate);
        EXPECT_NEAR(sinePrimitive->differentiateWRT(u)->getValue(), std::sin(rate * 3 + 1), 1e-12);
        EXPECT_NEAR(polynomialPrimitive->differentiateWRT(u)->getValue(), 2 + 3 * (rate * 3 + 1), 1e-12);
        EXPECT_NEAR(sinePrimitive->getValue(), -std::cos(rate * 3 + 1) / rate, 1e-12);
    }
}

TEST(LatestP2Fix, PiecewisePrimitivesSubstituteFormalCoordinatesAtBoundaries) {
    for (double value : {.5, 1., 3.}) {
        auto u = Symbolic::sum(Constant::With(value - 1), Constant::With(1));
        auto f = PiecewiseFunction::With(u,
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{
                Polynomial::With(u, std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, 1})),
                Constant::With(1)}),
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1)}));
        auto primitive = f->integrateWRT(u);
        const double expected = value < 1 ? value * value * value / 3 : value - 2./3;
        EXPECT_NEAR(primitive->getValue(), expected, 1e-13);
        EXPECT_NEAR(primitive->differentiateWRT(u)->getValue(), f->getValue(), 1e-13);
        EXPECT_NEAR(primitive->simplified()->differentiateWRT(u)->getValue(), f->getValue(), 1e-13);
    }
}

TEST(LatestP2Fix, PiecewiseBoundaryCorrectionsKeepLiveParameters) {
    auto u = Symbolic::sum(Constant::With(1), Constant::With(2));
    auto p = std::make_shared<SymTime>(); p->setValue(2);
    auto f = PiecewiseFunction::With(u,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{
            Polynomial::With(u, std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(0), Constant::With(0), p})),
            Polynomial::With(u, std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{p}))}),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1)}));
    auto primitive = f->integrateWRT(u);
    for (double value : {2., 5.}) {
        p->setValue(value);
        EXPECT_NEAR(primitive->getValue(), value * (3 - 2./3), 1e-12);
        EXPECT_NEAR(primitive->differentiateWRT(u)->getValue(), value, 1e-12);
        EXPECT_NEAR(primitive->differentiateWRT(p)->getValue(), 3 - 2./3, 1e-12);
    }
}

TEST(LatestP2Fix, PowerDerivativesUseActualWrappedExponentDependence) {
    auto t = std::make_shared<SymTime>();
    auto wrapper = ExpressionX::With(); wrapper->xexpression(t, Constant::With(2));
    auto integral = Integral::With(); integral->xx = t; integral->expression = Constant::With(2);
    auto nested = ExpressionX::With(); nested->xexpression(t, wrapper);
    for (const Symsptr& exponent : std::vector<Symsptr>{wrapper, integral, nested}) {
        t->setValue(0); Symsptr derivative = Power::With(t, exponent);
        for (int order = 1; order <= 6; ++order) {
            derivative = derivative->differentiateWRT(t);
            EXPECT_DOUBLE_EQ(derivative->getValue(), order == 2 ? 2 : 0);
        }
    }
    auto u = Symbolic::sum(Constant::With(1), Constant::With(2));
    wrapper->xexpression(t, u); t->setValue(2);
    auto f = Power::With(t, wrapper);
    EXPECT_NEAR(f->differentiateWRT(t)->differentiateWRT(u)->getValue(), 4 * (1 + 3 * std::log(2.)), 1e-12);
    EXPECT_NEAR(f->differentiateWRT(u)->differentiateWRT(t)->getValue(), 4 * (1 + 3 * std::log(2.)), 1e-12);
}

TEST(LatestP2Fix, IdentityRampsPreserveLargeOriginCancellation) {
    auto t = std::make_shared<SymTime>();
    auto ramp = std::make_shared<RampStepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e16, 1e16}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e16, 1e16}));
    auto simple = ramp->simplified();
    auto wrapped = Symbolic::times(Constant::With(1), ramp);
    for (double value : {-1e16, -1., -.25, 0., std::numeric_limits<double>::denorm_min(), .25, 1., 1e16}) {
        t->setValue(value);
        EXPECT_DOUBLE_EQ(ramp->getValue(), value);
        EXPECT_DOUBLE_EQ(simple->getValue(), value);
        EXPECT_DOUBLE_EQ(wrapped->getValue(), value);
    }
    auto local = std::make_shared<RampStepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 4}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1e16, 1e16 + 4}));
    t->setValue(1e16 + 2); EXPECT_DOUBLE_EQ(local->getValue(), 2);
}

TEST(LatestP2Fix, ZeroCompositeAffineRateIsRejectedBeforeReturningAPrimitive) {
    auto t = std::make_shared<SymTime>(); t->setValue(1);
    auto zero = Symbolic::sum(Constant::With(1), Constant::With(-1));
    auto sine = Sine::With(Symbolic::times(zero, t));
    EXPECT_DOUBLE_EQ(sine->getValue(), 0);
    EXPECT_THROW(sine->integrateWRT(t), SimulationStoppingError);
    auto polynomial = Polynomial::With(Symbolic::times(zero, t),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}));
    EXPECT_THROW(polynomial->integrateWRT(t), SimulationStoppingError);
    EXPECT_DOUBLE_EQ(Sine::With(Symbolic::times(Constant::With(0), t))->integrateWRT(t)->getValue(), 0);
}

TEST(LatestP2Fix, CompensatedPolynomialEvaluationHonorsValueOverrides) {
    class ValuePolynomial : public Polynomial { public: double getValue() override { return 7; } };
    class ValueExpression : public ExpressionX { public: double getValue() override { return 8; } };
    class ValuePiecewise : public PiecewiseFunction { public: double getValue() override { return 9; } };
    for (const Symsptr& value : std::vector<Symsptr>{std::make_shared<ValuePolynomial>(),
        std::make_shared<ValueExpression>(), std::make_shared<ValuePiecewise>()}) {
        auto p = Polynomial::With(Constant::With(0),
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{value}));
        EXPECT_DOUBLE_EQ(p->getValue(), value->getValue());
    }
}

TEST(ContinuityAndFoldingFix, StepProductPrimitivePreservesAreaAndContinuity) {
    auto t = std::make_shared<SymTime>();
    auto step = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
    auto primitive = Symbolic::times(Constant::With(2), step)->integrateWRT(t);
    t->setValue(0); const double origin = primitive->getValue();
    t->setValue(2); EXPECT_NEAR(primitive->getValue() - origin, 6, 1e-13);
    t->setValue(1 - 1e-8); const double left = primitive->getValue();
    t->setValue(1 + 1e-8); EXPECT_NEAR(primitive->getValue() - left, 6e-8, 1e-14);
    for (double value : {.5, 1.5}) {
        t->setValue(value);
        EXPECT_NEAR(primitive->differentiateWRT(t)->getValue(), 2 * step->getValue(), 1e-13);
    }
    auto p = std::make_shared<SymTime>(); p->setValue(3);
    auto live = Symbolic::times(p, step)->integrateWRT(t);
    for (double value : {3., 5.}) {
        p->setValue(value); t->setValue(0); double a = live->getValue();
        t->setValue(2); EXPECT_NEAR(live->getValue() - a, 3 * value, 1e-13);
    }
}

TEST(ContinuityAndFoldingFix, ShiftedSignPrimitiveIsContinuousAndHasZeroBalancedArea) {
    auto t = std::make_shared<SymTime>();
    auto sign = Abs::With(Symbolic::sum(t, Constant::With(-1)))->differentiateWRT(t);
    auto primitive = sign->integrateWRT(t);
    t->setValue(0); const double origin = primitive->getValue();
    t->setValue(2); EXPECT_DOUBLE_EQ(primitive->getValue() - origin, 0);
    t->setValue(1); EXPECT_DOUBLE_EQ(primitive->getValue(), 0);
    for (double value : {.5, 1.5}) {
        t->setValue(value);
        EXPECT_DOUBLE_EQ(primitive->differentiateWRT(t)->getValue(), sign->getValue());
    }
}

TEST(ContinuityAndFoldingFix, SelectedCoordinateDependentStepCoefficientsAreRejected) {
    auto t = std::make_shared<SymTime>();
    auto step = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
    auto polynomial = Polynomial::With(t,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{step}));
    EXPECT_THROW(polynomial->integrateWRT(t), SimulationStoppingError);
    auto sign = Abs::With(Symbolic::sum(t, Constant::With(-1)))->differentiateWRT(t);
    auto signedCoefficient = Polynomial::With(t,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{sign}));
    EXPECT_THROW(signedCoefficient->integrateWRT(t), SimulationStoppingError);
    auto p = std::make_shared<SymTime>(); p->setValue(.5);
    auto independentStep = std::make_shared<StepFunction>(p,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
    auto independent = Polynomial::With(t,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{independentStep}))->integrateWRT(t);
    for (double value : {.5, 2.}) {
        p->setValue(value); t->setValue(0); double a = independent->getValue();
        t->setValue(2); EXPECT_DOUBLE_EQ(independent->getValue() - a, value < 1 ? 2 : 4);
    }
}

TEST(ContinuityAndFoldingFix, PiecewiseRatesAndJumpingArgumentsAreNotGlobalAffineSubstitutions) {
    auto t = std::make_shared<SymTime>();
    for (bool changingRate : {false, true}) {
        auto argument = PiecewiseFunction::With(t,
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{
                Polynomial::With(t, std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1})),
                Polynomial::With(t, std::make_shared<std::vector<double>>(changingRate ?
                    std::initializer_list<double>{-1, 2} : std::initializer_list<double>{2, 1}))}),
            std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1)}));
        for (double point : {.5, 1.5}) {
            t->setValue(point);
            EXPECT_THROW(Sine::With(argument)->integrateWRT(t), SimulationStoppingError);
            EXPECT_THROW(Polynomial::With(argument,
                std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}))->integrateWRT(t), SimulationStoppingError);
        }
    }
    auto step = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
    EXPECT_THROW(Sine::With(step)->integrateWRT(t), SimulationStoppingError);
}

TEST(ContinuityAndFoldingFix, KnownConstantSelectionsAndDiscardedArgumentsStayIndependent) {
    auto t = std::make_shared<SymTime>();
    auto constant = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
    auto sine = Sine::With(constant)->integrateWRT(t);
    t->setValue(0); double origin = sine->getValue();
    t->setValue(2); EXPECT_NEAR(sine->getValue() - origin, 2 * std::sin(1.), 1e-14);
    auto changing = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
    for (const Symsptr& f : std::vector<Symsptr>{Power::With(changing, Constant::With(0)),
        Power::With(Constant::With(1), changing), Polynomial::With(changing,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{3}))}) {
        auto primitive = Symbolic::times(Constant::With(2), f)->integrateWRT(t);
        t->setValue(0); double a = primitive->getValue();
        t->setValue(2); EXPECT_NEAR(primitive->getValue() - a, 4 * f->getValue(), 1e-13);
    }
    auto boundaryStep = PiecewiseFunction::With(Constant::With(1),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1), Constant::With(2)}),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{t}));
    EXPECT_THROW(Symbolic::times(Constant::With(2), boundaryStep)->integrateWRT(t), SimulationStoppingError);
}

TEST(ContinuityAndFoldingFix, HighestSplineDerivativePrimitiveRetainsKnotCorrections) {
    auto t = std::make_shared<SymTime>(); auto spline = GeneralSpline::With();
    spline->initxdegreexsys(t, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 3}), false);
    auto derivative = spline->differentiateWRT(t);
    auto primitive = Symbolic::times(Constant::With(2), derivative)->integrateWRT(t);
    t->setValue(0); double origin = primitive->getValue();
    t->setValue(2); EXPECT_DOUBLE_EQ(primitive->getValue() - origin, 6);
    for (double value : {.5, 1.5}) {
        t->setValue(value);
        EXPECT_DOUBLE_EQ(primitive->differentiateWRT(t)->getValue(), 2 * derivative->getValue());
    }
    auto affine = std::dynamic_pointer_cast<GeneralSpline>(spline->copyWith(Symbolic::times(Constant::With(2), t)));
    auto rate = affine->differentiateWRTx();
    auto ratePrimitive = rate->integrateWRT(t);
    t->setValue(0); origin = ratePrimitive->getValue();
    t->setValue(1); EXPECT_DOUBLE_EQ(ratePrimitive->getValue() - origin, 1.5);
}

TEST(ContinuityAndFoldingFix, ConstantCoefficientFoldingPreservesPolynomialAndLogValues) {
    auto t = std::make_shared<SymTime>(); t->setValue(0);
    auto coefficient = Symbolic::sum(Constant::With(1e16),
        Symbolic::sum(Constant::With(1), Constant::With(-1e16)));
    EXPECT_DOUBLE_EQ(coefficient->getValue(), 1);
    EXPECT_DOUBLE_EQ(coefficient->simplified()->getValue(), 1);
    auto polynomial = Polynomial::With(t,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{coefficient, Constant::With(1)}));
    auto logarithm = Ln::With(polynomial);
    EXPECT_DOUBLE_EQ(polynomial->getValue(), 1);
    EXPECT_DOUBLE_EQ(polynomial->simplified()->getValue(), 1);
    EXPECT_DOUBLE_EQ(logarithm->getValue(), 0);
    EXPECT_DOUBLE_EQ(logarithm->simplified()->getValue(), 0);
    auto primitive = polynomial->integrateWRT(t);
    t->setValue(2);
    EXPECT_DOUBLE_EQ(primitive->getValue(), 4);
    EXPECT_DOUBLE_EQ(primitive->simplified()->getValue(), 4);
}

TEST(ContinuityAndFoldingFix, AsymmetricRampsKeepResiduesThroughRepeatedSimplification) {
    auto t = std::make_shared<SymTime>();
    auto ramp = std::make_shared<RampStepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1e16, 1}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}));
    auto simple = ramp->simplified(); auto again = simple->simplified();
    for (double value : {.25, .5, std::nextafter(1., 0.)}) {
        t->setValue(value);
        const double expected = std::fma(-1e16, 1 - value, value);
        const double tolerance = 2e-15 * std::max(1., std::abs(expected));
        EXPECT_NEAR(ramp->getValue(), expected, tolerance);
        EXPECT_DOUBLE_EQ(simple->getValue(), ramp->getValue());
        EXPECT_DOUBLE_EQ(again->getValue(), ramp->getValue());
    }
}

TEST(ContinuityAndFoldingFix, ProductAndReciprocalFoldingKeepTheirRoundingResidues) {
    const double rounded = .1 * 3.;
    const double expected = std::fma(.1, 3., -rounded);
    auto difference = Symbolic::sum(Symbolic::times(Constant::With(.1), Constant::With(3)), Constant::With(-rounded));
    EXPECT_DOUBLE_EQ(difference->getValue(), expected);
    EXPECT_DOUBLE_EQ(difference->simplified()->getValue(), expected);
    auto reciprocal = Symbolic::sum(Symbolic::times(Reciprocal::With(Constant::With(3)), Constant::With(3)), Constant::With(-1));
    EXPECT_NEAR(reciprocal->getValue(), 0, 1e-30);
    EXPECT_NEAR(reciprocal->simplified()->getValue(), 0, 1e-30);
    auto integral = Integral::With(); integral->xx = std::make_shared<SymTime>();
    integral->expression = Symbolic::sum(Constant::With(1e16), Constant::With(1));
    integral->setIntegrationConstant(-1e16);
    EXPECT_DOUBLE_EQ(integral->getValue(), 1);
    EXPECT_DOUBLE_EQ(integral->simplified()->getValue(), 1);
}

TEST(ContinuityAndFoldingFix, PiecewiseExponentOrdinaryDerivativesStayRegularWithinEachBranch) {
    for (double value : {0., 2.}) {
        auto u = Symbolic::sum(Constant::With(value - 1), Constant::With(1));
        auto exponent = std::make_shared<StepFunction>(u,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 2}),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{1}));
        Symsptr derivative = Power::With(u, exponent);
        for (int order = 1; order <= 4; ++order) {
            derivative = derivative->differentiateWRT(u);
            double expected = value == 0 ? (order == 1 ? 1 : 0) : (order == 1 ? 4 : order == 2 ? 2 : 0);
            EXPECT_DOUBLE_EQ(derivative->getValue(), expected);
        }
    }
}

TEST(SixthHierarchyFix, PiecewiseTransitionsRequireGlobalIndependence) {
    auto t = std::make_shared<SymTime>();
    auto boundary = std::make_shared<StepFunction>(t,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 3}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{2}));
    auto branches = std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1), Constant::With(2)});
    auto f = PiecewiseFunction::With(t, branches,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{boundary}));
    // This selection produces four intervals with values 1,2,1,2; the old
    // primitive gave area 5 instead of 6 because it missed the jump at t=2.
    EXPECT_THROW(f->integrateWRT(t), SimulationStoppingError);
    auto parameter = std::make_shared<SymTime>();
    auto independentBoundary = std::make_shared<StepFunction>(parameter,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 3}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{2}));
    auto valid = PiecewiseFunction::With(t, branches,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{independentBoundary}));
    auto primitive = valid->integrateWRT(t);
    for (double p : {0., 4.}) {
        parameter->setValue(p); t->setValue(0); double start = primitive->getValue(); t->setValue(4);
        EXPECT_DOUBLE_EQ(primitive->getValue() - start, p < 2 ? 7 : 5);
    }
}

TEST(SixthHierarchyFix, UnitPowersRetainCompensatedResidues) {
    for (double sign : {-1., 1.}) {
        auto base = Symbolic::sum(Constant::With(sign * 1e16), Constant::With(sign));
        for (auto exponent : {Symsptr(Constant::With(1)), Symbolic::sum(Constant::With(2), Constant::With(-1))}) {
            auto power = Power::With(base, exponent);
            auto difference = Symbolic::sum(power, Constant::With(-sign * 1e16));
            EXPECT_DOUBLE_EQ(power->getValue(), sign * 1e16);
            EXPECT_DOUBLE_EQ(difference->getValue(), sign);
            EXPECT_DOUBLE_EQ(difference->simplified()->getValue(), sign);
            EXPECT_DOUBLE_EQ(difference->simplified()->simplified()->getValue(), sign);
        }
    }
    auto live = std::make_shared<SymTime>(); live->setValue(1);
    EXPECT_THROW(Symbolic::times(Constant::With(1), Power::With(Constant::With(-2), live))->getValue(), SimulationStoppingError);
    EXPECT_THROW(Symbolic::times(Constant::With(1), Power::With(Constant::With(std::numeric_limits<double>::infinity()), Constant::With(1)))->getValue(), SimulationStoppingError);
}

TEST(SixthHierarchyFix, TinySplineSlopesRetainInterpolation) {
    auto t = std::make_shared<SymTime>();
    for (size_t degree : {1, 3}) for (double sign : {-1., 1.}) {
        auto spline = GeneralSpline::With(t);
        spline->initxdegreexsys(t, degree,
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e200}),
            std::make_shared<std::vector<double>>(std::initializer_list<double>{0, sign * 1e-200}), false);
        for (double fraction : {0., .25, .5, .75, 1.}) {
            EXPECT_NEAR(spline->y(fraction * 1e200), sign * fraction * 1e-200, 2e-214);
            EXPECT_NEAR(spline->derivativeAt(0, fraction * 1e200), sign * fraction * 1e-200, 2e-214);
        }
        // The scalar physical derivative rounds to zero; composition must
        // retain it until multiplication by the coordinate rate restores it.
        auto rebound = spline->copyWith(Symbolic::times(Constant::With(1e200), t));
        t->setValue(.5);
        EXPECT_NEAR(rebound->getValue(), sign * 5e-201, 2e-214);
        EXPECT_NEAR(rebound->differentiateWRT(t)->getValue(), sign * 1e-200, 2e-214);
        EXPECT_DOUBLE_EQ(rebound->differentiateWRT(t)->differentiateWRT(t)->getValue(), 0);
    }
}

TEST(SixthHierarchyFix, CubicCurvatureSurvivesPhysicalCoefficientUnderflow) {
    auto t = std::make_shared<SymTime>();
    auto argument = Symbolic::times(Constant::With(1e120), t);
    auto spline = GeneralSpline::With(argument);
    spline->initxdegreexsys(argument, 3,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e120, 2e120}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e-100, 0}), false);
    t->setValue(.5);
    // The existing endpoint equations set y'''(0)=y'''(2)=y''(2)=0.
    // Interpolation and C2 continuity give y=2.2*t-1.2*t^2 on [0,1],
    // and y=1-.2*w-1.2*w^2+.4*w^3 on [1,2], w=t-1, all times 1e-100.
    EXPECT_NEAR(spline->getValue(), .8e-100, 2e-113);
    auto first = spline->differentiateWRT(t), second = first->differentiateWRT(t), third = second->differentiateWRT(t);
    EXPECT_NEAR(first->getValue(), 1e-100, 2e-113);
    EXPECT_NEAR(second->getValue(), -2.4e-100, 2e-113);
    EXPECT_DOUBLE_EQ(third->getValue(), 0);
    EXPECT_NEAR(second->simplified()->getValue(), -2.4e-100, 2e-113);
    t->setValue(1.5);
    EXPECT_NEAR(spline->getValue(), .65e-100, 2e-113);
    EXPECT_NEAR(first->getValue(), -1.1e-100, 2e-113);
    EXPECT_NEAR(second->getValue(), -1.2e-100, 2e-113);
    EXPECT_NEAR(third->getValue(), 2.4e-100, 2e-113);
}

TEST(SixthHierarchyFix, TinyHighestSplineDerivativesAreNotMistakenForGlobalConstants) {
    auto t = std::make_shared<SymTime>(); auto spline = GeneralSpline::With(t);
    spline->initxdegreexsys(t, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e200, 2e200}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e-200, 3e-200}), false);
    auto integrand = Symbolic::times(Constant::With(2), spline->differentiateWRT(t));
    auto primitive = integrand->integrateWRT(t);
    t->setValue(0); double start = primitive->getValue(); t->setValue(2e200);
    EXPECT_NEAR(primitive->getValue() - start, 6e-200, 3e-213);
}

TEST(SixthHierarchyFix, SplineCoefficientCopiesAndFailedReinitializationKeepTheirFit) {
    auto t = std::make_shared<SymTime>(); auto spline = GeneralSpline::With(t);
    auto xs = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e200});
    auto ys = std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1e-200});
    spline->initxdegreexsys(t, 3, xs, ys, false);
    auto copy = std::dynamic_pointer_cast<GeneralSpline>(spline->clonesptr());
    auto reversed = std::make_shared<std::vector<double>>(std::initializer_list<double>{1, 0});
    EXPECT_THROW(spline->initxdegreexsys(t, 3, reversed, ys, false), SimulationStoppingError);
    EXPECT_NEAR(spline->y(5e199), 5e-201, 2e-214);
    spline->initxdegreexsys(t, 3, xs,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 2e-200}), false);
    EXPECT_NEAR(spline->y(5e199), 1e-200, 2e-214);
    EXPECT_NEAR(copy->y(5e199), 5e-201, 2e-214);
}

TEST(SixthHierarchyFix, DifferentiatedSplineCopiesRebindOnlyTheQuery) {
    auto t = std::make_shared<SymTime>(); auto parameter = std::make_shared<SymTime>();
    auto spline = GeneralSpline::With(t);
    spline->initxdegreexsys(t, 3,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0}), false);
    auto derivative = DifferentiatedGeneralSpline::With(t, spline, 2);
    auto copy = std::dynamic_pointer_cast<DifferentiatedGeneralSpline>(derivative->copyWith(parameter));
    ASSERT_TRUE(copy); EXPECT_EQ(copy->generalSpline, spline); EXPECT_EQ(copy->derivativeOrder, 2u);
    t->setValue(.25); parameter->setValue(1.5);
    EXPECT_NEAR(derivative->getValue(), -2.4, 1e-13);
    EXPECT_NEAR(copy->getValue(), -1.2, 1e-13);
    EXPECT_NEAR(copy->differentiateWRT(parameter)->getValue(), 2.4, 1e-13);
    EXPECT_DOUBLE_EQ(copy->differentiateWRT(t)->getValue(), 0);
}

TEST(SixthHierarchyFix, PiecewiseSplinePrimitivesRebindAtBoundaries) {
    auto t = std::make_shared<SymTime>(); auto spline = GeneralSpline::With(t);
    spline->initxdegreexsys(t, 3,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1, 0}), false);
    auto integrand = PiecewiseFunction::With(t,
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{DifferentiatedGeneralSpline::With(t, spline, 2), Constant::With(0)}),
        std::make_shared<std::vector<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(.5)}));
    auto primitive = integrand->integrateWRT(t);
    t->setValue(0); double start = primitive->getValue(); t->setValue(.75);
    EXPECT_NEAR(primitive->getValue() - start, -1.2, 1e-13);
    t->setValue(.25); EXPECT_NEAR(primitive->differentiateWRT(t)->getValue(), -2.4, 1e-13);
    t->setValue(.75); EXPECT_DOUBLE_EQ(primitive->differentiateWRT(t)->getValue(), 0);
}

TEST(SeventhHierarchyFix, PolynomialPrimitivesKeepInitiallyUnitLiveRates) {
    auto t = std::make_shared<SymTime>(), rate = std::make_shared<SymTime>();
    rate->setValue(1);
    auto polynomial = Polynomial::With(Symbolic::times(rate, t),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 1}));
    auto primitive = polynomial->integrateWRT(t);
    auto simple = primitive->simplified();
    auto derivative = primitive->differentiateWRT(t);
    for (double value : {1., 2., -1., .5}) {
        rate->setValue(value); t->setValue(1);
        EXPECT_NEAR(primitive->getValue(), value / 2, 1e-14);
        EXPECT_NEAR(simple->getValue(), value / 2, 1e-14);
        EXPECT_NEAR(derivative->getValue(), value, 1e-14);
        EXPECT_DOUBLE_EQ(polynomial->getValue(), value);
    }
}

TEST(SeventhHierarchyFix, PolynomialPrimitivesKeepMixedPartialsOfLiveRates) {
    auto t = std::make_shared<SymTime>(), rate = std::make_shared<SymTime>(); rate->setValue(1);
    auto polynomial = Polynomial::With(Symbolic::times(rate, t),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, 1}));
    auto primitive = polynomial->integrateWRT(t);
    auto partial = primitive->differentiateWRT(rate);
    auto mixed = partial->differentiateWRT(t);
    for (double value : {1., 2., -2.}) {
        rate->setValue(value); t->setValue(2);
        EXPECT_NEAR(primitive->getValue(), 8 * value * value / 3, 1e-13);
        EXPECT_NEAR(partial->getValue(), 16 * value / 3, 1e-13);
        EXPECT_NEAR(mixed->getValue(), 8 * value, 1e-13);
    }
}

namespace {
class SeventhCountedTime : public SymTime {
public:
    size_t reads = 0;
    double getValue() override { ++reads; return SymTime::getValue(); }
};
}

TEST(SeventhHierarchyFix, UnitPowerEvaluationVisitsEachOperandOnce) {
    for (int depth : {4, 8, 16, 32}) {
        auto leaf = std::make_shared<SeventhCountedTime>(); leaf->setValue(2);
        Symsptr expression = leaf;
        for (int i = 0; i < depth; ++i)
            expression = Power::With(Symbolic::sum(expression, Constant::With(1)), Constant::With(1));
        auto sum = Symbolic::sum(expression, Constant::With(0));
        EXPECT_DOUBLE_EQ(sum->getValue(), depth + 2); EXPECT_EQ(leaf->reads, 1u);
        leaf->reads = 0;
        EXPECT_DOUBLE_EQ(detail::evaluateScaled(expression).value(), depth + 2); EXPECT_EQ(leaf->reads, 1u);
        leaf->reads = 0;
        EXPECT_DOUBLE_EQ(expression->getValue(), depth + 2); EXPECT_EQ(leaf->reads, 1u);
    }
}

TEST(SeventhHierarchyFix, UnitPowersPreserveResiduesAndFiniteBaseChecks) {
    auto base = Symbolic::sum(Constant::With(1e16), Constant::With(1));
    auto difference = Symbolic::sum(Power::With(base, Constant::With(1)), Constant::With(-1e16));
    EXPECT_DOUBLE_EQ(difference->getValue(), 1);
    EXPECT_DOUBLE_EQ(difference->simplified()->getValue(), 1);
    for (double value : {std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()}) {
        auto power = Power::With(Constant::With(value), Constant::With(1));
        EXPECT_THROW(detail::evaluateCompensated(power), SimulationStoppingError);
        EXPECT_THROW(detail::evaluateScaled(power), SimulationStoppingError);
    }
    EXPECT_DOUBLE_EQ(detail::evaluateScaled(Power::With(Constant::With(-2), Constant::With(1))).value(), -2);
}

TEST(SeventhHierarchyFix, CyclicSplineWrappingUsesTheExactEndpointPeriod) {
    auto spline = GeneralSpline::With();
    spline->initxdegreexsys(nullptr, 1,
        std::make_shared<std::vector<double>>(std::initializer_list<double>{-1, 0, 1, 2, 1e16}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0, 0, 1, 0, 0}), true);
    // These int64 operations are exact; all queried doubles are exact integers.
    constexpr std::int64_t first = -1, last = 10000000000000000LL;
    for (double query : {1e16 + 2, 2e16 + 4, -1e16, -2e16, 1e18, -1e18}) {
        auto offset = (static_cast<std::int64_t>(query) - first) % (last - first);
        if (offset < 0) offset += last - first;
        const auto wrapped = first + offset;
        const double expected = wrapped == 1 ? 1 : 0;
        EXPECT_DOUBLE_EQ(spline->y(query), expected) << query << " wraps to " << wrapped;
    }
}

TEST(SeventhHierarchyFix, CyclicExactPeriodsWorkAcrossSignsAndBinaryScales) {
    constexpr double end = 0x1p54;
    for (int exponent : {-1070, -1000, -100, 0, 900}) for (double sign : {-1., 1.}) {
        const double scale = std::ldexp(1., exponent);
        const double amplitude = exponent == -1070 ? 0x1p-100 : 1.;
        auto spline = GeneralSpline::With();
        auto xs = std::make_shared<std::vector<double>>();
        auto ys = std::make_shared<std::vector<double>>();
        if (sign > 0) {
            *xs = {-scale, 2 * scale, 3 * scale, 4 * scale, end * scale};
        } else {
            *xs = {-end * scale, -4 * scale, -3 * scale, -2 * scale, scale};
        }
        *ys = {0, 0, amplitude, 0, 0};
        spline->initxdegreexsys(nullptr, 1, xs, ys, true);
        // (2^54+4) mod (2^54+1), in coordinates starting at -1, is 3.
        EXPECT_DOUBLE_EQ(spline->y(sign * (end + 4) * scale), amplitude) << exponent << ", " << sign;
        EXPECT_DOUBLE_EQ(spline->y(xs->back()), 0);
    }
}

TEST(DirectVariableIntegration, PrimitiveRetainsLiveVariableAndIntegrationConstant) {
    auto time = std::make_shared<SymTime>();
    auto primitive = std::dynamic_pointer_cast<Integral>(time->integrateWRT(time));
    ASSERT_TRUE(primitive);
    EXPECT_EQ(primitive->xx, time); EXPECT_EQ(primitive->integrand, time);
    auto first = primitive->differentiateWRT(time), second = first->differentiateWRT(time);
    for (double constant : {0., 3., -2.}) {
        primitive->setIntegrationConstant(constant);
        auto simple = primitive->simplified();
        for (double value : {-3., 0., .5, 4.}) {
            time->setValue(value);
            EXPECT_DOUBLE_EQ(primitive->getValue(), .5 * value * value + constant);
            EXPECT_DOUBLE_EQ(simple->getValue(), .5 * value * value + constant);
            EXPECT_DOUBLE_EQ(first->getValue(), value);
            EXPECT_DOUBLE_EQ(second->getValue(), 1);
        }
    }
}

TEST(DirectVariableIntegration, ParserAcceptsDirectTimeAndUsesTheOuterConstant) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    ASSERT_NO_THROW(parser->parseString("integral(time,time)"));
    auto primitive = std::dynamic_pointer_cast<Integral>(parser->stack->top()); ASSERT_TRUE(primitive);
    primitive->setIntegrationConstant(7);
    auto derivative = primitive->differentiateWRT(time);
    for (double value : {-2., 0., 3.}) {
        time->setValue(value);
        EXPECT_DOUBLE_EQ(primitive->getValue(), .5 * value * value + 7);
        EXPECT_DOUBLE_EQ(primitive->simplified()->getValue(), .5 * value * value + 7);
        EXPECT_DOUBLE_EQ(derivative->getValue(), value);
    }
}

TEST(DirectVariableIntegration, ParsedModelTimeAndSolverTimeUseSeconds) {
    auto assembly = ASMTAssembly::With();
    assembly->mbdSystem = System::With();
    auto time = assembly->mbdSystem->physicalTime();
    auto parser = SymbolicParser::With();
    parser->variables->insert({"time", time});
    ASSERT_NO_THROW(parser->parseString("integral(time,time)"));
    auto primitive = parser->stack->top();
    ASSERT_NO_THROW(primitive->createMbD());
    primitive->setIntegrationConstant(3.0);
    auto modelDerivative = primitive->differentiateWRT(time);
    auto nativeDerivative = primitive->differentiateWRT(assembly->mbdSystem->time);
    auto nativeSecond = nativeDerivative->differentiateWRT(assembly->mbdSystem->time);
    for (double seconds : {-2.0, 0.0, 0.25, 3.0}) {
        assembly->mbdSystem->mbdTimeValue(seconds);
        EXPECT_DOUBLE_EQ(primitive->getValue(), 0.5 * seconds * seconds + 3.0);
        EXPECT_DOUBLE_EQ(modelDerivative->getValue(), seconds);
        EXPECT_DOUBLE_EQ(nativeDerivative->getValue(), seconds);
        EXPECT_DOUBLE_EQ(nativeSecond->getValue(), 1.0);
    }
    assembly->mbdSystem->setPhysicalTime(4.0);
    EXPECT_DOUBLE_EQ(primitive->getValue(), 11.0);
}

TEST(DirectVariableIntegration, SumAndPiecewiseBranchesCanIntegrateBareTime) {
    auto time = std::make_shared<SymTime>();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", time});
    ASSERT_NO_THROW(parser->parseString("integral(time,time+2)"));
    auto sumPrimitive = parser->stack->top();
    ASSERT_NO_THROW(parser->parseString("integral(time,piecewise(time,functions(time,2*time),transitions(1)))"));
    auto piecewisePrimitive = parser->stack->top();
    time->setValue(0); const double start = piecewisePrimitive->getValue();
    time->setValue(2);
    EXPECT_DOUBLE_EQ(sumPrimitive->getValue(), 6);
    EXPECT_DOUBLE_EQ(sumPrimitive->differentiateWRT(time)->getValue(), 4);
    EXPECT_DOUBLE_EQ(piecewisePrimitive->getValue() - start, 3.5);
    EXPECT_DOUBLE_EQ(piecewisePrimitive->differentiateWRT(time)->getValue(), 4);
}

TEST(DirectVariableIntegration, PrimitiveKeepsScaledNumericalIntermediates) {
    auto time = std::make_shared<SymTime>(); auto primitive = time->integrateWRT(time);
    for (double value : {-1.5e154, 1.5e154}) {
        time->setValue(value);
        const double expected = (.5 * value) * value;
        EXPECT_NEAR(primitive->getValue() / expected, 1, 2e-15);
        EXPECT_DOUBLE_EQ(primitive->differentiateWRT(time)->getValue(), value);
    }
    time->setValue(1e-200);
    EXPECT_NEAR(Symbolic::times(Constant::With(1e200), primitive)->getValue() / 5e-201, 1, 2e-15);
    EXPECT_NEAR(Symbolic::times(Constant::With(1e200), primitive->simplified())->getValue() / 5e-201, 1, 2e-15);
}

TEST(ReachableAPICompletion, AbsoluteValuePrimitiveIsContinuousAndDifferentiatesAtZero) {
    auto t = std::make_shared<SymTime>(); auto parser = SymbolicParser::With(); parser->variables->insert({"time", t});
    ASSERT_NO_THROW(parser->parseString("integral(time,abs(time))"));
    auto primitive = parser->stack->top(); primitive->setIntegrationConstant(3);
    auto first = primitive->differentiateWRT(t); auto simple = primitive->simplified();
    for (double x : {-2., -1e-8, 0., 1e-8, 2.}) {
        t->setValue(x);
        EXPECT_DOUBLE_EQ(primitive->getValue(), .5 * x * std::abs(x) + 3);
        EXPECT_DOUBLE_EQ(simple->getValue(), .5 * x * std::abs(x) + 3);
        EXPECT_DOUBLE_EQ(first->getValue(), std::abs(x));
    }
}

TEST(ReachableAPICompletion, AbsoluteValueAffinePrimitivesRetainLiveRatesAndOffsets) {
    auto t = std::make_shared<SymTime>(), rate = std::make_shared<SymTime>(), offset = std::make_shared<SymTime>();
    rate->setValue(1); offset->setValue(0);
    auto argument = Symbolic::sum(Symbolic::times(rate, t), offset);
    auto primitive = Abs::With(argument)->integrateWRT(t);
    auto derivative = primitive->differentiateWRT(t);
    for (double a : {-2., 1., 3.}) for (double b : {-1., 0., 2.}) for (double x : {-2., 0., 1.}) {
        rate->setValue(a); offset->setValue(b); t->setValue(x);
        const double u = a * x + b;
        EXPECT_NEAR(primitive->getValue(), .5 * u * std::abs(u) / a, 2e-13);
        EXPECT_NEAR(derivative->getValue(), std::abs(u), 2e-13);
    }
}

TEST(ReachableAPICompletion, AbsoluteValueModelTimeUsesSeconds) {
    auto assembly = ASMTAssembly::With(); assembly->mbdSystem = System::With();
    auto parser = SymbolicParser::With(); parser->variables->insert({"time", assembly->mbdSystem->physicalTime()});
    ASSERT_NO_THROW(parser->parseString("integral(time,abs(time))"));
    auto primitive = parser->stack->top(); ASSERT_NO_THROW(primitive->createMbD());
    auto derivative = primitive->differentiateWRT(assembly->mbdSystem->time);
    for (double seconds : {-4.0, 0.0, 6.0}) {
        assembly->mbdSystem->mbdTimeValue(seconds);
        EXPECT_DOUBLE_EQ(primitive->getValue(), 0.5 * seconds * std::abs(seconds));
        EXPECT_DOUBLE_EQ(derivative->getValue(), std::abs(seconds));
    }
}

TEST(ReachableAPICompletion, AbsoluteValuePrimitiveRetainsExtendedRange) {
    auto t = std::make_shared<SymTime>(); auto primitive = Abs::With(t)->integrateWRT(t);
    for (double x : {-1.5e154, 1.5e154}) {
        t->setValue(x); const double expected = (.5 * x) * std::abs(x);
        EXPECT_NEAR(primitive->getValue() / expected, 1, 2e-15);
    }
    t->setValue(-1e-200);
    EXPECT_NEAR(Symbolic::times(Constant::With(1e200), primitive)->getValue() / -5e-201, 1, 2e-15);
}

namespace {
double arctangentAreaReference(double x) {
    // Independent composite Simpson quadrature of atan, for ordinary inputs.
    constexpr int intervals = 4000;
    const double step = x / intervals;
    double sum = std::atan(x);
    for (int i=1;i<intervals;++i) sum += (i%2 ? 4 : 2) * std::atan(i * step);
    return sum * step / 3;
}
}

TEST(ArcTanIntegration, ParserPrimitiveMatchesIndependentAreaAndDerivative) {
    auto t=std::make_shared<SymTime>(); auto parser=SymbolicParser::With(); parser->variables->insert({"time",t});
    ASSERT_NO_THROW(parser->parseString("integral(time,arctan(time))"));
    auto primitive=parser->stack->top(); primitive->setIntegrationConstant(3);
    auto first=primitive->differentiateWRT(t), second=first->differentiateWRT(t), simple=primitive->simplified();
    for(double x:{-10.,-2.,-.5,0.,.1,.5,1.,2.,10.}) {
        t->setValue(x);
        EXPECT_NEAR(primitive->getValue(),arctangentAreaReference(x)+3,2e-12);
        EXPECT_DOUBLE_EQ(simple->getValue(),primitive->getValue());
        EXPECT_DOUBLE_EQ(first->getValue(),std::atan(x));
        EXPECT_NEAR(second->getValue(),1/(1+x*x),2e-15);
    }
    primitive->setIntegrationConstant(-2); t->setValue(0); EXPECT_DOUBLE_EQ(primitive->getValue(),-2);
}

TEST(ArcTanIntegration, TinyArgumentsRetainTheQuadraticAreaThroughScaling) {
    auto t=std::make_shared<SymTime>(); auto primitive=ArcTan::With(t)->integrateWRT(t);
    auto scaled=Symbolic::times(Constant::With(1e200),primitive);
    auto simple=scaled->simplified();
    for(double x:{-1e-12,1e-12,-1e-160,1e-160,-1e-200,1e-200}) {
        t->setValue(x);
        // atan(t)=t+O(t^3); its omitted area is less than 1e-24 relative here.
        const double expected=(.5*x)*(x*1e200);
        EXPECT_NEAR(scaled->getValue()/expected,1,3e-15);
        EXPECT_NEAR(simple->getValue()/expected,1,3e-15);
        EXPECT_DOUBLE_EQ(primitive->differentiateWRT(t)->getValue(),std::atan(x));
    }
}

TEST(ArcTanIntegration, LargeArgumentsAvoidSquaringAndRestoreExtendedResults) {
    auto t=std::make_shared<SymTime>(); auto primitive=ArcTan::With(t)->integrateWRT(t);
    for(double x:{-1e200,1e200,-1e308,1e308}) {
        t->setValue(x);
        EXPECT_NEAR(primitive->getValue()/std::abs(x),std::acos(-1.)/2,3e-15);
        EXPECT_DOUBLE_EQ(primitive->differentiateWRT(t)->getValue(),std::atan(x));
    }
    t->setValue(std::numeric_limits<double>::max());
    const double expected=(t->getValue()*1e-308)*std::atan(t->getValue());
    auto scaled=Symbolic::times(Constant::With(1e-308),primitive);
    EXPECT_NEAR(scaled->getValue(),expected,3e-15);
    EXPECT_NEAR(scaled->simplified()->getValue(),expected,3e-15);
}

TEST(ArcTanIntegration, AffinePrimitivesKeepLiveRatesOffsetsAndMixedPartials) {
    auto t=std::make_shared<SymTime>(), a=std::make_shared<SymTime>(), b=std::make_shared<SymTime>();
    a->setValue(1); b->setValue(0);
    auto argument=Symbolic::sum(Symbolic::times(a,t),b);
    auto primitive=ArcTan::With(argument)->integrateWRT(t);
    auto first=primitive->differentiateWRT(t), mixed=first->differentiateWRT(a);
    for(double rate:{-2.,1.,3.})for(double offset:{-1.,0.,2.})for(double x:{-.5,0.,1.}) {
        a->setValue(rate); b->setValue(offset); t->setValue(x);const double u=rate*x+offset;
        EXPECT_NEAR(primitive->getValue(),arctangentAreaReference(u)/rate,2e-12);
        EXPECT_NEAR(first->getValue(),std::atan(u),2e-14);
        EXPECT_NEAR(mixed->getValue(),x/(1+u*u),2e-13);
    }
}

TEST(ArcTanIntegration, TimeInSecondsAndPiecewiseBoundaryCopiesArePreserved) {
    auto assembly=ASMTAssembly::With();assembly->mbdSystem=System::With();
    auto parser=SymbolicParser::With();parser->variables->insert({"time",assembly->mbdSystem->physicalTime()});
    ASSERT_NO_THROW(parser->parseString("integral(time,arctan(time))"));
    auto primitive=parser->stack->top();ASSERT_NO_THROW(primitive->createMbD());
    auto derivative=primitive->differentiateWRT(assembly->mbdSystem->time);
    for(double native:{-4.,0.,2.,6.}) {
        assembly->mbdSystem->mbdTimeValue(native);
        EXPECT_NEAR(primitive->getValue(),arctangentAreaReference(native),2.0e-12);
        EXPECT_DOUBLE_EQ(derivative->getValue(),std::atan(native));
    }
    auto t=std::make_shared<SymTime>();parser->variables->at("time")=t;
    ASSERT_NO_THROW(parser->parseString("integral(time,piecewise(time,functions(arctan(time),0),transitions(1)))"));
    auto piecewise=parser->stack->top();
    t->setValue(0); EXPECT_DOUBLE_EQ(piecewise->getValue(),0);
    t->setValue(2); EXPECT_NEAR(piecewise->getValue(),std::acos(-1.)/4-.5*std::log(2.),2e-15);
    EXPECT_DOUBLE_EQ(piecewise->differentiateWRT(t)->getValue(),0);
}

TEST(ArcTanIntegration, PrimitiveRejectsNonfiniteArgumentsAndRecovers) {
    auto t=std::make_shared<SymTime>();auto primitive=ArcTan::With(t)->integrateWRT(t);
    for(double x:{std::numeric_limits<double>::infinity(),-std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}) {
        t->setValue(x);EXPECT_THROW(primitive->getValue(),SimulationStoppingError);
    }
    t->setValue(0);EXPECT_DOUBLE_EQ(primitive->getValue(),0);
    auto nonlinear=ArcTan::With(Power::With(t,Constant::With(2)));
    EXPECT_THROW(nonlinear->integrateWRT(t),SimulationStoppingError);
}

TEST(ArcTanIntegration, LargeLeadingTermCancellationRetainsTheLogarithmicResidue) {
    auto t=std::make_shared<SymTime>();
    auto primitive=ArcTan::With(t)->integrateWRT(t);
    auto difference=Symbolic::sum(primitive,Negative::With(Symbolic::times(t,ArcTan::With(t))));
    auto simple=difference->simplified();
    for(int exponent:{200,600})for(double sign:{-1.,1.}) {
        const double value=sign*std::ldexp(1.,exponent);t->setValue(value);
        const double expected=-std::log(std::abs(value));
        EXPECT_NEAR(difference->getValue(),expected,2e-13);
        EXPECT_NEAR(simple->getValue(),expected,2e-13);
    }
}

namespace {
double arcsineAreaReference(double x) {
    constexpr int n=4000;
    const double h=x/n;
    double sum=std::asin(x);
    for(int i=1;i<n;++i) sum+=(i%2?4:2)*std::asin(i*h);
    return sum*h/3;
}
std::shared_ptr<GeneralSpline> integrationSpline(Symsptr t, size_t degree,
    std::initializer_list<double> xs, std::initializer_list<double> ys, bool cyclic=false) {
    auto spline=GeneralSpline::With(t);
    spline->initxdegreexsys(t,degree,std::make_shared<std::vector<double>>(xs),
        std::make_shared<std::vector<double>>(ys),cyclic);
    return spline;
}
double triangleArea(double x) {
    if(x<1) return .5*x*x;
    if(x<2) return 1-.5*(2-x)*(2-x);
    return 1;
}
}

TEST(ArcSineIntegration, ParserMatchesQuadratureAndAnalyticDerivatives) {
    auto t=std::make_shared<SymTime>();auto parser=SymbolicParser::With();parser->variables->insert({"time",t});
    ASSERT_NO_THROW(parser->parseString("integral(time,arcsin(time))"));
    auto primitive=parser->stack->top();primitive->setIntegrationConstant(3);
    auto first=primitive->differentiateWRT(t),second=first->differentiateWRT(t);
    for(double x:{-.8,-.5,0.,.1,.5,.8}) {
        t->setValue(x);
        EXPECT_NEAR(primitive->getValue(),4+arcsineAreaReference(x),2e-13);
        EXPECT_NEAR(primitive->simplified()->getValue(),primitive->getValue(),1e-15);
        EXPECT_DOUBLE_EQ(first->getValue(),std::asin(x));
        EXPECT_NEAR(second->getValue(),1/std::sqrt(1-x*x),2e-15);
    }
}

TEST(ArcSineIntegration, EndpointsAreFiniteAndInvalidArgumentsRecover) {
    auto t=std::make_shared<SymTime>();auto primitive=ArcSine::With(t)->integrateWRT(t);
    auto first=primitive->differentiateWRT(t);
    for(double sign:{-1.,1.})for(double magnitude:{1.,std::nextafter(1.,0.)}) {
        t->setValue(sign*magnitude);
        EXPECT_NEAR(primitive->getValue(),std::acos(-1.)/2-(1-magnitude)*std::acos(-1.)/2,8e-16);
        EXPECT_DOUBLE_EQ(first->getValue(),std::asin(sign*magnitude));
    }
    for(double x:{std::nextafter(1.,2.),std::nextafter(-1.,-2.),double(INFINITY),double(-INFINITY),double(NAN)}) {
        t->setValue(x);EXPECT_THROW(primitive->getValue(),SimulationStoppingError);
    }
    t->setValue(0);EXPECT_DOUBLE_EQ(primitive->getValue(),1);
    EXPECT_THROW(ArcSine::With(Power::With(t,Constant::With(2)))->integrateWRT(t),SimulationStoppingError);
}

TEST(ArcSineIntegration, CancellationRetainsTinyAreas) {
    auto t=std::make_shared<SymTime>();auto primitive=ArcSine::With(t)->integrateWRT(t);
    auto scaled=Symbolic::times(Constant::With(1e200),Symbolic::sum(primitive,Constant::With(-1)));
    for(double x:{-1e-12,1e-12,-1e-160,1e-160,-1e-200,1e-200}) {
        t->setValue(x);const double expected=(.5*x)*(x*1e200);
        EXPECT_NEAR(scaled->getValue()/expected,1,3e-15);
        EXPECT_NEAR(scaled->simplified()->getValue()/expected,1,3e-15);
    }
}

TEST(ArcSineIntegration, AffineRatesAndOffsetsStayLive) {
    auto t=std::make_shared<SymTime>(),a=std::make_shared<SymTime>(),b=std::make_shared<SymTime>();
    a->setValue(1);b->setValue(0);
    auto primitive=ArcSine::With(Symbolic::sum(Symbolic::times(a,t),b))->integrateWRT(t);
    auto first=primitive->differentiateWRT(t),mixed=first->differentiateWRT(a);
    for(double rate:{-.5,.25,1.})for(double offset:{-.25,0.,.25})for(double x:{-.5,0.,.5}) {
        a->setValue(rate);b->setValue(offset);t->setValue(x);const double u=rate*x+offset;
        EXPECT_NEAR(primitive->getValue(),(1+arcsineAreaReference(u))/rate,5e-13);
        EXPECT_NEAR(first->getValue(),std::asin(u),2e-15);
        EXPECT_NEAR(mixed->getValue(),x/std::sqrt(1-u*u),2e-14);
    }
}

TEST(SplineIntegration, ParserLinearSegmentsAndExtrapolation) {
    auto t=std::make_shared<SymTime>();auto parser=SymbolicParser::With();parser->variables->insert({"time",t});
    ASSERT_NO_THROW(parser->parseString("integral(time,spline(time,1,0,1,1,2))"));
    auto primitive=parser->stack->top();primitive->setIntegrationConstant(3);
    for(double x:{-1.,0.,.5,1.,2.}) {
        t->setValue(x);const double expected=x<1?x+.5*x*x:1.5+2*(x-1);
        EXPECT_NEAR(primitive->getValue(),expected+3,2e-15);
        EXPECT_NEAR(primitive->differentiateWRT(t)->getValue(),x<1?1+x:2,2e-15);
    }
}

TEST(SplineIntegration, CubicAreaUsesTheFittedBoundaryConditions) {
    auto t=std::make_shared<SymTime>();auto spline=integrationSpline(t,3,{0,1,2},{0,1,0});
    auto primitive=spline->integrateWRT(t);
    for(double x:{-.5,0.,.5,1.,1.5,2.,3.}) {
        t->setValue(x);const double w=x-1,z=x-2;
        const double area=x<1?1.1*x*x-.4*x*x*x:x<2?.7+w-.1*w*w-.4*w*w*w+.1*w*w*w*w:1.3-.7*z*z;
        const double value=x<1?2.2*x-1.2*x*x:x<2?1-.2*w-1.2*w*w+.4*w*w*w:-1.4*z;
        EXPECT_NEAR(primitive->getValue(),area,4e-15);
        EXPECT_NEAR(primitive->differentiateWRT(t)->getValue(),value,4e-15);
    }
    for(double knot:{1.,2.}) {
        t->setValue(knot-1e-8);const double left=primitive->getValue();
        t->setValue(knot+1e-8);EXPECT_NEAR(primitive->getValue(),left,3e-8);
    }
}

TEST(SplineIntegration, CyclicPrimitiveAccumulatesSignedArea) {
    auto t=std::make_shared<SymTime>();auto primitive=integrationSpline(t,1,{0,1,2},{0,1,0},true)->integrateWRT(t);
    for(double x:{-9.,-4.,-2.5,-2.,-.5,0.,.5,1.,2.,2.5,9.}) {
        t->setValue(x);const double cycles=std::floor(x/2),phase=x-2*cycles;
        EXPECT_NEAR(primitive->getValue(),cycles+triangleArea(phase),2e-15);
        EXPECT_NEAR(primitive->differentiateWRT(t)->getValue(),phase<1?phase:2-phase,2e-15);
    }
}

TEST(SplineIntegration, CyclicAreaUsesExactEndpointDistance) {
    auto t=std::make_shared<SymTime>();auto primitive=integrationSpline(t,1,{-1,0,1,2,1e16},{0,0,1,0,0},true)->integrateWRT(t);
    constexpr int64_t period=10000000000000001LL;
    for(double x:{1e16+2,-1e16,2e16+4,1e18,-1e18}) {
        int64_t distance=static_cast<int64_t>(x)+1,cycles=distance/period,remainder=distance%period;
        if(remainder<0){remainder+=period;--cycles;}
        const double phase=static_cast<double>(remainder-1);
        const double partial=phase<=0?0:triangleArea(phase);
        t->setValue(x);EXPECT_NEAR(primitive->getValue(),static_cast<double>(cycles)+partial,2e-14);
    }
}

TEST(SplineIntegration, ExtremeCycleCountsRetainFiniteArea) {
    auto t=std::make_shared<SymTime>();auto zero=integrationSpline(t,1,{0,1,2,3},{0,1,-1,0},true)->integrateWRT(t);
    for(double sign:{-1.,1.}) {t->setValue(sign*std::ldexp(1.,1000));EXPECT_NEAR(zero->getValue(),.5,1e-15);}
    auto tiny=integrationSpline(t,1,{0,1e-300,2e-300},{0,1e-300,0},true)->integrateWRT(t);
    for(double sign:{-1.,1.}) {t->setValue(sign*1e300);EXPECT_NEAR(tiny->getValue(),sign*.5,2e-14);}
}

TEST(SplineIntegration, ScaledCoefficientsAndAreasSurviveComposition) {
    auto t=std::make_shared<SymTime>();
    for(size_t degree:{1,3}) {
        auto primitive=integrationSpline(t,degree,{0,1e200},{0,1e-200})->integrateWRT(t);
        t->setValue(.5e200);EXPECT_NEAR(primitive->getValue(),.125,2e-15);
        t->setValue(1e200);EXPECT_NEAR(primitive->getValue(),.5,2e-15);
    }
    auto primitive=integrationSpline(t,1,{0,1e300},{0,1e300})->integrateWRT(t);
    t->setValue(1e-300);EXPECT_NEAR(Symbolic::times(Constant::With(1e300),primitive)->getValue()/5e-301,1,3e-15);
    t->setValue(1e300);EXPECT_NEAR(Symbolic::times(Constant::With(1e-300),primitive)->getValue()/5e299,1,3e-15);
}

TEST(SplineIntegration, AffinePrimitiveAndDerivativeRetainFitSnapshot) {
    auto t=std::make_shared<SymTime>(),a=std::make_shared<SymTime>(),b=std::make_shared<SymTime>();
    a->setValue(1);b->setValue(0);auto argument=Symbolic::sum(Symbolic::times(a,t),b);
    auto spline=integrationSpline(argument,1,{0,1,2},{0,1,0});auto primitive=spline->integrateWRT(t);
    auto first=primitive->differentiateWRT(t);
    spline->initxdegreexsys(argument,1,std::make_shared<std::vector<double>>(std::initializer_list<double>{0,1,2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0,2,0}),false);
    for(double rate:{-2.,1.,2.})for(double offset:{0.,.25})for(double x:{-.5,0.,.5,1.5}) {
        a->setValue(rate);b->setValue(offset);t->setValue(x);const double u=rate*x+offset;
        EXPECT_NEAR(primitive->getValue(),triangleArea(u)/rate,3e-15);
        EXPECT_NEAR(first->getValue(),u<1?u:u<2?2-u:0,3e-15);
    }
}

TEST(SplineIntegration, InvalidFitsAndCoordinatesFailClearly) {
    auto t=std::make_shared<SymTime>();EXPECT_THROW(GeneralSpline::With(t)->integrateWRT(t),SimulationStoppingError);
    auto primitive=integrationSpline(t,1,{0,1,2},{0,1,0})->integrateWRT(t);
    for(double x:{INFINITY,-INFINITY,NAN}){t->setValue(x);EXPECT_THROW(primitive->getValue(),SimulationStoppingError);}
    t->setValue(.5);EXPECT_DOUBLE_EQ(primitive->getValue(),.125);
    EXPECT_THROW(integrationSpline(Power::With(t,Constant::With(2)),1,{0,1,2},{0,1,0})->integrateWRT(t),SimulationStoppingError);
}

TEST(SplineIntegration, ZeroOrderWrapperIntegratesSignedCyclicAreas) {
    auto t=std::make_shared<SymTime>(),stored=std::make_shared<SymTime>();
    stored->setValue(100); // The wrapper's argument must replace the stored one.
    auto spline=integrationSpline(stored,1,{0,1,2},{0,1,0},true);
    auto wrapper=DifferentiatedGeneralSpline::With(t,spline,0);
    auto primitive=wrapper->integrateWRT(t);primitive->setIntegrationConstant(3);
    auto first=primitive->differentiateWRT(t);
    for(double x:{-4.,-2.5,-.5,0.,.5,1.,2.,2.5,9.}) {
        const double cycles=std::floor(x/2),phase=x-2*cycles;t->setValue(x);
        EXPECT_NEAR(primitive->getValue(),3+cycles+triangleArea(phase),2e-15);
        EXPECT_NEAR(first->getValue(),phase<1?phase:2-phase,2e-15);
    }
    EXPECT_DOUBLE_EQ(stored->getValue(),100);
}

TEST(HierarchyPrecisionFix, SplineRetainsEndpointWidthsAndRises) {
    auto t=std::make_shared<SymTime>();
    for(size_t degree:{1,3})for(double sign:{-1.,1.}) {
        auto spline=integrationSpline(t,degree,{-1,1e16},{sign*1e16,0});
        for(double gap:{2.,4.,8.,16.}) {
            t->setValue(1e16-gap);
            // Barycentric linear interpolation, evaluated from the near end.
            const double expected=sign*gap/(1+1e-16);
            EXPECT_NEAR(spline->getValue(),expected,8e-15*std::abs(expected));
            EXPECT_NEAR(spline->differentiateWRT(t)->getValue(),-sign/(1+1e-16),3e-16);
        }
        spline=integrationSpline(t,degree,{0,1},{sign*1e16,sign});
        for(double x:{std::nextafter(1.,0.),1-1e-8,.5,1.}) {
            t->setValue(x);const double expected=sign*(x+1e16*(1-x));
            EXPECT_NEAR(spline->getValue(),expected,5e-15*std::abs(expected));
        }
        auto primitive=spline->integrateWRT(t);
        t->setValue(.5);EXPECT_NEAR(primitive->getValue(),sign*(.375e16+.125),3);
        t->setValue(std::nextafter(1.,0.));
        EXPECT_NEAR(primitive->differentiateWRT(t)->getValue(),sign*(t->getValue()+1e16*(1-t->getValue())),2e-14);
    }
}

TEST(HierarchyPrecisionFix, ExponentialsRetainLargeArgumentRemainders) {
    for(double a:{1e3,1e8,1e12,1e16,1e18})for(double sign:{-1.,1.}) {
        const double b=-sign*a+(a<1e18?2:128);
        auto product=Symbolic::times(Exponential::With(Constant::With(sign*a)),Exponential::With(Constant::With(b)));
        const double expected=std::exp(sign*a+b);
        EXPECT_NEAR(product->getValue()/expected,1,3e-14);
        EXPECT_NEAR(product->simplified()->getValue()/expected,1,3e-14);
    }
    auto t=std::make_shared<SymTime>();
    auto product=Symbolic::times(Exponential::With(t),Exponential::With(Symbolic::sum(Negative::With(t),Constant::With(2))));
    t->setValue(1e16);EXPECT_NEAR(product->getValue(),std::exp(2.),2e-14);
    EXPECT_NEAR(product->differentiateWRT(t)->getValue(),0,2e-14);
}

TEST(HierarchyPrecisionFix, PowersRetainLargeExponentRemainders) {
    for(double base:{-3.,.75,1.5,2.,3.,10.})for(double exponent:{-1e16,-1e12,1e8,1e12,1e16}) {
        auto ratio=Symbolic::times(Power::With(Constant::With(base),Constant::With(exponent)),
            Reciprocal::With(Power::With(Constant::With(base),Constant::With(exponent-2))));
        EXPECT_NEAR(ratio->getValue()/(base*base),1,4e-14);
        EXPECT_NEAR(ratio->simplified()->getValue()/(base*base),1,4e-14);
    }
}

TEST(HierarchyPrecisionFix, SimplifyingPowerOneRetainsItsDomainAndResidue) {
    auto t=std::make_shared<SymTime>();t->setValue(2);
    auto power=Power::With(t,Constant::With(1));auto simple=power->simplified();
    for(double invalid:{double(INFINITY),double(-INFINITY),double(NAN)}) {
        t->setValue(invalid);EXPECT_THROW(power->getValue(),SimulationStoppingError);
        EXPECT_THROW(simple->getValue(),SimulationStoppingError);
    }
    t->setValue(3);EXPECT_DOUBLE_EQ(simple->getValue(),3);
    auto sum=Symbolic::sum(Constant::With(1e16),t);
    auto difference=Symbolic::sum(Power::With(sum,Constant::With(1)),Constant::With(-1e16));
    EXPECT_DOUBLE_EQ(difference->simplified()->getValue(),3);
}

TEST(SplineIntegration, ZeroOrderWrapperAppliesAffineRateOnceAndSnapshotsFit) {
    auto t=std::make_shared<SymTime>(),a=std::make_shared<SymTime>(),b=std::make_shared<SymTime>();
    a->setValue(2);b->setValue(.25);
    auto argument=Symbolic::sum(Symbolic::times(a,t),b);
    auto spline=integrationSpline(t,1,{0,1,2},{0,1,0});
    auto wrapper=DifferentiatedGeneralSpline::With(argument,spline,0);
    auto primitive=wrapper->integrateWRT(t),first=primitive->differentiateWRT(t);
    spline->initxdegreexsys(t,1,std::make_shared<std::vector<double>>(std::initializer_list<double>{0,1,2}),
        std::make_shared<std::vector<double>>(std::initializer_list<double>{0,2,0}),false);
    for(double rate:{-2.,.5,2.})for(double offset:{0.,.25})for(double x:{-.5,0.,.5,1.5}) {
        a->setValue(rate);b->setValue(offset);t->setValue(x);const double u=rate*x+offset;
        EXPECT_NEAR(primitive->getValue(),triangleArea(u)/rate,3e-15);
        EXPECT_NEAR(first->getValue(),u<1?u:u<2?2-u:0,3e-15);
    }
}

TEST(SplineIntegration, ModelTimeAndPiecewiseCopiesIntegrateBothFunctions) {
    for(const std::string expression:{"arcsin(time)","spline(time,1,0,0,1,1,2,0)"}) {
        const bool arcsine=expression.front()=='a';
        auto assembly=ASMTAssembly::With();assembly->mbdSystem=System::With();
        auto parser=SymbolicParser::With();parser->variables->insert({"time",assembly->mbdSystem->physicalTime()});
        ASSERT_NO_THROW(parser->parseString("integral(time,"+expression+")"));
        auto primitive=parser->stack->top();ASSERT_NO_THROW(primitive->createMbD());
        for (double x : {0.0, 0.25, 0.5, 0.75}) {
            assembly->mbdSystem->mbdTimeValue(x);
            EXPECT_NEAR(primitive->getValue(), arcsine ? 1.0 + arcsineAreaReference(x) : triangleArea(x), 2.0e-13);
            EXPECT_NEAR(primitive->differentiateWRT(assembly->mbdSystem->time)->getValue(), arcsine ? std::asin(x) : x, 2.0e-15);
        }
        auto t=std::make_shared<SymTime>();parser->variables->at("time")=t;
        ASSERT_NO_THROW(parser->parseString("integral(time,piecewise(time,functions("+expression+",0),transitions(0.5)))"));
        t->setValue(0);const double start=parser->stack->top()->getValue();t->setValue(2);
        EXPECT_NEAR(parser->stack->top()->getValue()-start,arcsine?arcsineAreaReference(.5):.125,2e-13);
    }
}

TEST(HierarchyDomainAndResidueFix, LargePowerOrdersRetainExponentSubtraction) {
    auto t=std::make_shared<SymTime>();
    for(double base:{-3.,.5,2.,3.})for(double exponent:{-1e16,1e12,1e16}) {
        t->setValue(base);auto power=Power::With(t,Constant::With(exponent));
        Symsptr derivative=power;double expected=1;
        for(size_t order=1;order<=4;++order) {
            derivative=derivative->differentiateWRT(t);
            expected*= (exponent-static_cast<double>(order-1))/base;
            auto ratio=Symbolic::times(derivative,Reciprocal::With(power));
            EXPECT_NEAR(ratio->getValue()/expected,1,3e-14);
            EXPECT_NEAR(ratio->simplified()->getValue()/expected,1,3e-14);
        }
    }
}

TEST(HierarchyDomainAndResidueFix, SplineValuesAndDerivativesRetainArithmeticResidues) {
    auto t=std::make_shared<SymTime>();
    for(size_t degree:{1,3})for(double sign:{-1.,1.}) {
        auto spline=integrationSpline(t,degree,{0,2},{sign*1e16,sign*(1e16+2)});
        t->setValue(1);
        for(Symsptr value:{std::static_pointer_cast<Symbolic>(spline),
            std::static_pointer_cast<Symbolic>(DifferentiatedGeneralSpline::With(t,spline,0))}) {
            auto residual=Symbolic::sum(value,Constant::With(-sign*1e16));
            EXPECT_DOUBLE_EQ(residual->getValue(),sign);
            EXPECT_DOUBLE_EQ(residual->simplified()->getValue(),sign);
        }
        spline=integrationSpline(t,degree,{0,3},{0,sign*1e16});
        // The slope is exactly y-rise / 3. Retain its fractional residue
        // until multiplication restores that original rise.
        auto residual=Symbolic::sum(Symbolic::times(Constant::With(3),spline->differentiateWRT(t)),Constant::With(-sign*1e16));
        EXPECT_NEAR(residual->getValue(),0,2e-15);
        EXPECT_NEAR(residual->simplified()->getValue(),0,2e-15);
    }
}

TEST(HierarchyDomainAndResidueFix, LogarithmDerivativesRetainRealDomainAndRecover) {
    auto t=std::make_shared<SymTime>();Symsptr derivative=Ln::With(t);
    for(size_t order=1;order<=4;++order) {
        derivative=derivative->differentiateWRT(t);
        auto simple=derivative->simplified();
        for(double invalid:{-1.,0.,double(INFINITY),double(-INFINITY),double(NAN)}) {
            t->setValue(invalid);EXPECT_THROW(derivative->getValue(),SimulationStoppingError);
            EXPECT_THROW(simple->getValue(),SimulationStoppingError);
            EXPECT_THROW(Symbolic::times(Constant::With(1),derivative)->getValue(),SimulationStoppingError);
        }
        double coefficient=1;
        for(size_t i=1;i<order;++i)coefficient*=-static_cast<double>(i);
        for(double x:{.5,1.,2.}) {
            t->setValue(x);EXPECT_NEAR(derivative->getValue(),coefficient/std::pow(x,static_cast<double>(order)),2e-13);
        }
    }
    EXPECT_DOUBLE_EQ(Ln::With(Constant::With(-1))->differentiateWRT(t)->getValue(),0);
}

TEST(HierarchyDomainAndResidueFix, LogarithmChainRestoresExtendedDerivativeRange) {
    auto t=std::make_shared<SymTime>();t->setValue(2);
    Symsptr function=Ln::With(Symbolic::times(Constant::With(1e-309),t));
    for(double expected:{.5,-.25,.25}) {
        function=function->differentiateWRT(t);
        EXPECT_NEAR(function->getValue(),expected,4e-15);
        EXPECT_NEAR(function->simplified()->getValue(),expected,4e-15);
    }
}

TEST(HierarchyDomainAndResidueFix, ReciprocalDirectWrappedAndSimplifiedDomainsAgree) {
    auto t=std::make_shared<SymTime>();t->setValue(1);
    auto reciprocal=Reciprocal::With(t);auto wrapped=Symbolic::times(Constant::With(1),reciprocal);
    auto simple=wrapped->simplified();
    for(double zero:{0.,-0.}) {
        t->setValue(zero);EXPECT_THROW(reciprocal->getValue(),SimulationStoppingError);
        EXPECT_THROW(wrapped->getValue(),SimulationStoppingError);
        EXPECT_THROW(simple->getValue(),SimulationStoppingError);
    }
    for(double x:{-2.,.5,2.}) {
        t->setValue(x);EXPECT_DOUBLE_EQ(reciprocal->getValue(),1/x);
        EXPECT_DOUBLE_EQ(wrapped->getValue(),1/x);EXPECT_DOUBLE_EQ(simple->getValue(),1/x);
    }
    t->setValue(1e-310);
    EXPECT_NEAR(Symbolic::times(Constant::With(1e-310),reciprocal)->getValue(),1,2e-15);
}
