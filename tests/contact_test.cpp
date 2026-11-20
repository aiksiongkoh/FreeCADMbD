#include "pch.h"
#include "ContactGeometry.h"
#include "GeneralSpline.h"
#include "EndFrames.h"
#include "EndFrameqs.h"
#include "CVCVContact.h"
#include "IntermittentCVCVContact.h"
#include "CurveCurveSeparation.h"
#include "CollisionIntegrator.h"
#include "RevoluteJoint.h"
#include "System.h"
#include "SystemSolver.h"
#include "PosICNewtonRaphson.h"
#include "AssemblyFrame.h"
#include "Part.h"
#include "PartFrame.h"
#include "PlanarJoint.h"
#include "Constraint.h"
#include "AtPointConstraintIeJe.h"
#include "AtPointConstraintIesJeqs.h"
#include "AtPointConstraintIeqsJes.h"
#include "AtPointConstraintIeqsJeqs.h"
#include "AtPointConstraintIetJeq.h"
#include "AtPointConstraintIeqtJeq.h"
#include "TranslationConstraintIesJeqs.h"
#include "TranslationConstraintIeqsJes.h"
#include "TranslationConstraintIeqsJeqs.h"
#include "TranslationConstraintIeqtJeq.h"
#include "TranslationConstraintIetJeq.h"
#include "DirectionCosineConstraintIeJe.h"
#include "DirectionCosineConstraintIesJeqs.h"
#include "DirectionCosineConstraintIeqsJes.h"
#include "DirectionCosineConstraintIeqsJeqs.h"
#include "DirectionCosineConstraintIeqtJeq.h"
#include "DirectionCosineConstraintIetJeq.h"
#include "JointIJ.h"
#include "DirectionCosineIesJeqs.h"
#include "DirectionCosineIeqsJes.h"
#include "DirectionCosineIeqsJeqs.h"
#include "DirectionCosineIeqtJeq.h"
#include "DirectionCosineIetJeq.h"
#include "ExternalSystem.h"
#include "CADSystem.h"
#include "DynIntegrator.h"
#include "BasicDAEIntegrator.h"
#include "ASMTAssembly.h"
#include "ASMTRefCurve.h"
#include "ASMTCVCVContact.h"
#include "ASMTIntermittentCurveCurveContact.h"
#include "ASMTCurveMarker.h"
#include "DispIeqsJeqsO.h"
#include "DispIeqsJeqsKeqs.h"
#include "DispIesJeqsO.h"
#include "DispIesJeqsKes.h"
#include "DispCompiIeJeKe.h"
#include "DispCompiIeJeIe.h"
#include "DispIeqJeKeq.h"
#include "DispIeqJeqKe.h"
#include "DispIeqtJeqKeqt.h"
#include "DispIetJeqKet.h"
#include "DispCompiIeJeO.h"
#include "DispIetJeqO.h"
#include "DispIeqtJeqO.h"
#include "EndFrameccq.h"
#include "EndFrameqccq.h"
#include "EndFrameqt.h"
#include "EndFramet.h"
#include "EndFrameqt2.h"
#include "ScrewJoint.h"
#include "ConstantVelocityJoint.h"
#include "RackPinJoint.h"
#include "SymTime.h"
#include "Constant.h"
#include "EulerAngles.h"
#include <type_traits>
#include "VelRadIeJe.h"
#include <numbers>
#include <sstream>
#include <filesystem>

using namespace MbD;

static_assert(std::is_abstract_v<CartesianFrame>);

namespace {
    FColDsptr col(std::initializer_list<double> v) { return std::make_shared<FullColumn<double>>(v); }
    MkrFrmsptr marker(std::shared_ptr<SpatialContainerFrame> support, const std::string& name) {
        auto result = support->createMarkerFrame(name);
        support->addMarkerFrame(result);
        return result;
    }
    struct Roller {
        std::shared_ptr<System> system = System::With();
        std::shared_ptr<Part> part = Part::With();
        std::shared_ptr<EndFrame> roller, track;
        std::shared_ptr<CVCVContact> contact;
        explicit Roller(double radius=1) {
            part->name = "roller";
            part->m = 2;
            part->aJ = DiagonalMatrix<double>::With({1,1,1});
            part->setqX(col({0,radius,0}));
            part->setqE(col({0,0,0,1}));
            part->setqXdot(col({2,0,0}));
            part->setomeOpO(col({0,0,0}));
            system->addPart(part);
            auto moving = marker(part->partFrame,"moving"), ground = marker(system->asmFrame,"ground");
            roller = EndFrames::With(moving,std::make_shared<CircleContactGeometry>(radius),{-std::numbers::pi/2});
            track = EndFrames::With(ground,std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{-1,0,0}),{0});
            contact = CVCVContact::With(roller,track);
            contact->name = "contact";
            system->addContact(contact);
            auto planar = PlanarJoint::With();
            planar->name = "planar";
            planar->connectsItoJ(moving->endFrames->at(0),ground->endFrames->at(0));
            system->addJoint(planar);
            auto gravity = ConstantGravity::With();
            gravity->gXYZ = col({0,-9.81,0});
            system->addGravity(gravity);
            system->systemSolver->initialize();
        }
        void initialize() {
            do { system->initializeLocally(); system->initializeGlobally(); } while(system->hasChanged);
            system->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
        }
    };
    double entry(SpMatDsptr mat,size_t i,size_t j) {
        const auto& row = mat->at(i);
        auto it = row->find(j);
        return it == row->end() ? 0 : it->second;
    }
    class OutputCapture {
    public:
        OutputCapture() : old_(std::cout.rdbuf(log_.rdbuf())) {}
        ~OutputCapture() { std::cout.rdbuf(old_); }
    private:
        std::ostringstream log_;
        std::streambuf* old_;
    };
    class SaddleGeometry : public ContactGeometry {
    public:
        size_t dimension() const override { return 2; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& s) const override {
            if (s.size()!=2) throw SimulationStoppingError("Expected two surface parameters.");
            ContactGeometryEvaluation e(2);
            e.position={s[0],s[1],s[0]*s[1]};
            e.first[0]={1,0,s[1]}; e.first[1]={0,1,s[0]};
            e.second[0][1]=e.second[1][0]={0,0,1};
            return e;
        }
    };
    struct DisplacementFixture {
        std::shared_ptr<System> system=System::With();
        std::array<std::shared_ptr<Part>,3> parts;
        std::array<std::shared_ptr<EndFrame>,3> frames;
        size_t stateSize=24;
        DisplacementFixture() {
            for (size_t i=0; i<3; ++i) {
                auto part=Part::With();
                part->m=1; part->aJ=DiagonalMatrix<double>::With({1,1,1});
                part->setqX(col({0.3+1.1*i,-0.7+0.6*i,0.2-0.3*i}));
                auto q=col({0.11+0.04*i,-0.07+0.03*i,0.19-0.05*i,0.97});
                q->normalizeSelf(); part->setqE(q);
                part->setqXdot(col({0.1,0.2,0.3})); part->setomeOpO(col({0.2,0.3,0.1}));
                system->addPart(part); parts[i]=part;
                auto support=marker(part->partFrame,"profile"+std::to_string(i));
                support->rpmp=col({0.2,-0.1+0.1*i,0.15});
                frames[i]=EndFrames::With(support,std::make_shared<EllipseContactGeometry>(1.3-0.2*i,0.7+0.1*i),{0.4-0.3*i});
                frames[i]->setParameterRates({0.2+0.1*i});
            }
            system->initializeLocally(); system->initializeGlobally();
            system->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
            for (size_t i=0; i<3; ++i) {
                parts[i]->iqX(7*i); parts[i]->iqE(7*i+3); frames[i]->parameterIndex(21+i);
            }
        }
        FColDsptr state() const {
            auto result=FullColumn<double>::With(stateSize,0);
            system->asmFrame->fillqsu(result);
            for (const auto& part : parts) part->fillqsu(result);
            return result;
        }
        void apply(FColDsptr state) {
            system->asmFrame->setqsu(state);
            system->asmFrame->postPosICIteration();
            for (const auto& part : parts) part->setqsu(state);
            for (const auto& part : parts) part->postPosICIteration();
        }
    };

    template<class Displacement>
    void checkDisplacementDerivatives(DisplacementFixture& fixture, std::shared_ptr<Displacement> displacement) {
        const auto state=fixture.state();
        displacement->useEquationNumbers();
        const auto columns=displacement->coordinateIndices();
        const auto exact=std::array{displacement->component(0),displacement->component(1),displacement->component(2)};
        const double h=1e-6;
        for (size_t coordinate=0; coordinate<columns.size(); ++coordinate) {
            SCOPED_TRACE(columns[coordinate]);
            auto plus=state->copy(), minus=state->copy();
            plus->at(columns[coordinate])+=h; minus->at(columns[coordinate])-=h;
            fixture.apply(plus); displacement->simUpdateAll();
            const auto plusValue=displacement->getVector()->copy();
            const auto plusGradient=std::array{displacement->component(0).gradient,displacement->component(1).gradient,displacement->component(2).gradient};
            fixture.apply(minus); displacement->simUpdateAll();
            for (size_t axis=0; axis<3; ++axis) {
                SCOPED_TRACE(axis);
                EXPECT_NEAR(exact[axis].gradient[coordinate],(plusValue->at(axis)-displacement->getVector()->at(axis))/(2*h),2e-8);
                for (size_t other=0; other<columns.size(); ++other) {
                    SCOPED_TRACE(columns[other]);
                    EXPECT_NEAR(exact[axis].hessian[other][coordinate],
                        (plusGradient[axis][other]-displacement->component(axis).gradient[other])/(2*h),2e-7);
                    EXPECT_NEAR(exact[axis].hessian[coordinate][other],exact[axis].hessian[other][coordinate],1e-12);
                }
            }
        }
        fixture.apply(state); displacement->simUpdateAll();
    }
}

TEST(SystemContacts, RegistrationTraversalAndClear) {
    Roller r;
    auto contact = CVCVContact::With(r.roller, r.track);
    const auto jointCount = r.system->joints->size();
    const auto contactCount = r.system->contacts->size();
    r.system->addContact(contact);
    EXPECT_EQ(contact->owner, r.system.get());
    ASSERT_EQ(r.system->contacts->size(), contactCount+1);
    EXPECT_EQ(r.system->contacts->back(), contact);
    EXPECT_EQ(r.system->joints->size(), jointCount);
    auto connectors = r.system->connectorList();
    EXPECT_NE(std::find(connectors->begin(), connectors->end(), contact), connectors->end());
    size_t visits = 0;
    r.system->jointsMotionsLimitsDo([&](auto item) { if (item == contact) ++visits; });
    r.system->partsJointsMotionsLimitsDo([&](auto item) { if (item == contact) ++visits; });
    r.system->partsJointsMotionsLimitsForcesTorquesDo([&](auto item) { if (item == contact) ++visits; });
    EXPECT_EQ(visits, 3);
    Roller other;
    const auto otherContactCount = other.system->contacts->size();
    EXPECT_THROW(other.system->addContact(contact), SimulationStoppingError);
    EXPECT_EQ(other.system->contacts->size(),otherContactCount);
    EXPECT_EQ(contact->owner, r.system.get());
    r.system->clear();
    EXPECT_TRUE(r.system->contacts->empty());
}

TEST(ContactParameterClassification, FactoriesCollectAllNineVariantsAsEssential) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"classification-ground"),
        std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
    auto contact = CVCVContact::With(f.frames[0], f.frames[1]);
    std::vector<std::shared_ptr<Constraint>> expected;
    for (auto frames : {std::array<EndFrmsptr,2>{f.frames[0],f.frames[1]},
                       std::array<EndFrmsptr,2>{ground,f.frames[0]},
                       std::array<EndFrmsptr,2>{f.frames[0],ground}}) {
        expected.push_back(TranslationConstraintIeJe::With(frames[0],frames[1],0));
        expected.push_back(AtPointConstraintIeJe::With(frames[0],frames[1],0));
        expected.push_back(DirectionCosineConstraintIeJe::With(frames[0],frames[1],2,0));
    }
    f.system->addContact(contact);
    for (auto constraint : expected) contact->addConstraint(constraint);
    auto essentialGroup = f.system->essentialConstraints();
    auto displacementGroup = f.system->displacementConstraints();
    auto perpendicularGroup = f.system->perpendicularConstraints();
    for (auto constraint : expected) {
        SCOPED_TRACE(constraint->constraintSpec());
        EXPECT_EQ(constraint->type(), essential);
        EXPECT_EQ(std::count(essentialGroup->begin(),essentialGroup->end(),constraint),1);
        EXPECT_EQ(std::count(displacementGroup->begin(),displacementGroup->end(),constraint),0);
        EXPECT_EQ(std::count(perpendicularGroup->begin(),perpendicularGroup->end(),constraint),0);
    }
}

TEST(CVCVContact, ContactEquationsAreNumberedInEssentialGroup) {
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear();
    auto contact = CVCVContact::With(r.roller,r.track);
    r.system->addContact(contact);
    r.initialize();
    auto solver = PosICNewtonRaphson::With();
    solver->system = r.system->systemSolver.get();
    solver->assignEquationNumbers();
    const auto essentialEnd = solver->pivotRowLimits->at(0);
    for (auto constraint : *contact->constraints) {
        EXPECT_GE(constraint->iG,solver->nqsu);
        EXPECT_LT(constraint->iG,essentialEnd);
    }
    EXPECT_EQ(essentialEnd,solver->pivotRowLimits->at(1));
    EXPECT_EQ(essentialEnd,solver->pivotRowLimits->at(2));
}

namespace {
    class ReparameterizedContactCurve : public ContactGeometry {
    public:
        ReparameterizedContactCurve(std::shared_ptr<const ContactGeometry> geometry, double rate)
            : geometry_(std::move(geometry)), rate_(rate) {}
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override {
            auto result = geometry_->evaluate({rate_*parameters.at(0)});
            for (size_t axis=0; axis<3; ++axis) {
                result.first[0][axis] *= rate_;
                result.second[0][0][axis] *= rate_*rate_;
                result.third[0][0][0][axis] *= rate_*rate_*rate_;
            }
            return result;
        }
    private:
        std::shared_ptr<const ContactGeometry> geometry_;
        double rate_;
    };

    class CubicContactCurve : public ContactGeometry {
    public:
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& parameters) const override {
            const auto s = parameters.at(0);
            ContactGeometryEvaluation result(1);
            result.position = {s,s*s*s,0};
            result.first[0] = {1,3*s*s,0};
            result.second[0][0] = {0,6*s,0};
            result.third[0][0][0] = {0,6,0};
            return result;
        }
    };

    struct CVCVUniquenessFixture {
        std::shared_ptr<System> system = System::With();
        std::shared_ptr<Part> part = Part::With();
        EndFrmsptr i, j;
        std::shared_ptr<CVCVContact> contact;
        CVCVUniquenessFixture(std::shared_ptr<const ContactGeometry> geometryI,
            std::shared_ptr<const ContactGeometry> geometryJ, double parameterI=0,
            bool intermittent=false, bool separated=false) {
            part->m=1; part->aJ=DiagonalMatrix<double>::With({1,1,1});
            part->setqX(col({0,0,0})); part->setqE(col({0,0,0,1}));
            part->setqXdot(col({0,0,0})); part->setomeOpO(col({0,0,0}));
            system->addPart(part);
            i=EndFrames::With(marker(part->partFrame,"uniqueness-I"),geometryI,{parameterI});
            j=EndFrames::With(marker(system->asmFrame,"uniqueness-J"),geometryJ,{0});
            if (intermittent) contact = separated ? IntermittentCVCVContact::WithSeparated(i,j)
                                                 : IntermittentCVCVContact::With(i,j);
            else contact = CVCVContact::With(i,j);
            system->addContact(contact);
            system->systemSolver->initialize();
            do { system->initializeLocally(); system->initializeGlobally(); } while(system->hasChanged);
            system->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
            auto solver=PosICNewtonRaphson::With();
            solver->system=system->systemSolver.get(); solver->assignEquationNumbers();
        }
    };
}

TEST(CVCVContact, RejectsParallelLinesWithoutChangingParameterState) {
    CVCVUniquenessFixture f(
        std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{1,0,0}),
        std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{-1,0,0}));
    const auto parametersI=f.i->parameters(), parametersJ=f.j->parameters();
    const auto indexI=f.i->parameterIndex(), indexJ=f.j->parameterIndex();
    try {
        f.contact->useEquationNumbers();
        FAIL() << "Coincident lines admit a continuous family of contact pairs.";
    } catch (const SimulationStoppingError& error) {
        EXPECT_NE(std::string(error.what()).find("nonunique or singular contact parameters"),std::string::npos);
    }
    EXPECT_EQ(f.i->parameters(),parametersI); EXPECT_EQ(f.j->parameters(),parametersJ);
    EXPECT_EQ(f.i->parameterIndex(),indexI); EXPECT_EQ(f.j->parameterIndex(),indexJ);
}

TEST(CVCVContact, RejectsCoincidentAndNearlyCoincidentCircleParameters) {
    for (double difference : {0.0,1e-14}) {
        SCOPED_TRACE(difference);
        // Equal circles have a common sliding parameter. A radius difference
        // near roundoff leaves the two Jacobian columns numerically dependent.
        CVCVUniquenessFixture f(std::make_shared<CircleContactGeometry>(1),
            std::make_shared<CircleContactGeometry>(1+difference));
        EXPECT_THROW(f.contact->useEquationNumbers(),SimulationStoppingError);
    }
}

TEST(CVCVContact, CircleLineUniquenessIsInvariantToLengthAndParameterScaling) {
    for (double length : {1e-6,1.0,1e6}) {
        for (double rate : {1e-6,1.0,1e6}) {
            SCOPED_TRACE(length);
            SCOPED_TRACE(rate);
            CVCVUniquenessFixture f(
                std::make_shared<ReparameterizedContactCurve>(std::make_shared<CircleContactGeometry>(length),rate),
                std::make_shared<ReparameterizedContactCurve>(std::make_shared<LineContactGeometry>(
                    ContactVector{length,0,0},ContactVector{0,-1,0}),1/rate));
            EXPECT_NO_THROW(f.contact->useEquationNumbers());
            EXPECT_NO_THROW(f.contact->postPosIC());
            EXPECT_NO_THROW(f.contact->postStatic());
            EXPECT_NO_THROW(f.contact->postDynStep());
        }
    }
}

TEST(CVCVContact, AcceptsUniqueExternalTangencyOfTwoCircles) {
    CVCVUniquenessFixture f(std::make_shared<CircleContactGeometry>(2),
        std::make_shared<CircleContactGeometry>(1));
    f.part->setqX(col({-3,0,0}));
    f.j->setParameters({std::numbers::pi});
    f.part->postPosICIteration(); f.j->simUpdateAll();
    f.contact->postPosICIteration();
    EXPECT_NEAR(f.i->rOeO->minusFullColumn(f.j->rOeO)->length(),0,1e-14);
    EXPECT_NEAR(f.i->keO()->dot(f.j->keO()),-1,1e-14);
    EXPECT_NO_THROW(f.contact->useEquationNumbers());
    EXPECT_NO_THROW(f.contact->postPosIC());
}

TEST(CVCVContact, DetectsLossOfParameterRankAtCompletedStates) {
    CVCVUniquenessFixture f(std::make_shared<CubicContactCurve>(),
        std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{-1,0,0}),0.4);
    ASSERT_NO_THROW(f.contact->useEquationNumbers());
    // At the cubic's inflection point its tangent and curvature match the
    // line. The contact pair is isolated, but the first-order rank is deficient.
    f.i->setParameters({0}); f.i->simUpdateAll();
    f.contact->postPosICIteration();
    EXPECT_THROW(f.contact->postPosIC(),SimulationStoppingError);
    EXPECT_THROW(f.contact->postStatic(),SimulationStoppingError);
    EXPECT_THROW(f.contact->postDynStep(),SimulationStoppingError);
}

TEST(IntermittentCVCVContact, ChecksParameterUniquenessOnlyWithActiveContactEquations) {
    for (bool separated : {false,true}) {
        SCOPED_TRACE(separated);
        CVCVUniquenessFixture f(
            std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{1,0,0}),
            std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{-1,0,0}),0,true,separated);
        if (separated) {
            EXPECT_EQ(f.i->parameterIndex(),SIZE_MAX);
            EXPECT_NO_THROW(f.contact->useEquationNumbers());
            EXPECT_NO_THROW(f.contact->postPosIC());
            EXPECT_NO_THROW(f.contact->postStatic());
            EXPECT_NO_THROW(f.contact->postDynStep());
        } else EXPECT_THROW(f.contact->useEquationNumbers(),SimulationStoppingError);
    }
}

TEST(CVCVContact, AnalyticCircleLineEquationsAndForces) {
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear();
    auto joint = CVCVContact::With(r.roller,r.track);
    r.system->addContact(joint);
    r.initialize();
    ASSERT_EQ(joint->constraints->size(),4);
    r.part->iqX(0); r.part->iqE(3);
    r.roller->parameterIndex(7); r.track->parameterIndex(8);
    for (size_t k=0; k<4; ++k) {
        auto c = joint->constraints->at(k);
        c->iG = 9+k; c->lam = 2+k;
        EXPECT_EQ(c->owner,joint.get());
    }
    joint->useEquationNumbers();
    const double theta=0.4, u=-0.3;
    r.roller->setParameters({theta}); r.track->setParameters({u});
    r.system->asmFrame->postPosICIteration();
    r.part->postPosICIteration();
    joint->postPosICIteration();
    auto residual = FullColumn<double>::With(13,0);
    joint->fillPosICError(residual);
    const double sn=std::sin(theta), cs=std::cos(theta);
    EXPECT_NEAR(residual->at(9),u*sn-cs,1e-12);
    EXPECT_NEAR(residual->at(10),-u*cs-sn-1,1e-12);
    EXPECT_NEAR(residual->at(11),-cs,1e-12);
    EXPECT_NEAR(residual->at(12),0,1e-12);
    EXPECT_NEAR(residual->at(7),2*(u*cs+sn)+3*(u*sn-cs)+4*sn,1e-12);
    EXPECT_NEAR(residual->at(8),2*sn-3*cs,1e-12);
    const auto force = joint->aFIeO();
    EXPECT_NEAR(force->at(0),2*sn-3*cs,1e-12);
    EXPECT_NEAR(force->at(1),-2*cs-3*sn,1e-12);
    EXPECT_NEAR(force->at(2),0,1e-12);
    EXPECT_NEAR(joint->contactForce(),3,1e-12);
    auto reaction = FullColumn<double>::With(3,0);
    for (auto c : *joint->constraints) c->addToJointForceJ(reaction);
    EXPECT_NEAR(force->plusFullColumn(reaction)->length(),0,1e-12);
    // Reinitialization must preserve the equations and shared kinematics.
    const auto first = joint->constraints->at(0);
    joint->initializeGlobally();
    EXPECT_EQ(joint->constraints->size(),4);
    EXPECT_EQ(joint->constraints->at(0),first);
    auto tangent = std::dynamic_pointer_cast<TranslationConstraintIeJe>(first);
    auto normal = std::dynamic_pointer_cast<TranslationConstraintIeJe>(joint->constraints->at(1));
    ASSERT_TRUE(tangent); ASSERT_TRUE(normal);
    EXPECT_EQ(tangent->dispIeJeO,normal->dispIeJeO);
    EXPECT_EQ(tangent->riIeJeIe->dispIeJeIe,normal->riIeJeIe->dispIeJeIe);
}

TEST(CVCVContact, AssembledDerivativesMatchIndependentGeometry) {
    DisplacementFixture f;
    auto joint = CVCVContact::With(f.frames[0],f.frames[1]);
    f.system->addContact(joint);
    joint->initializeGlobally(); joint->initializeLocally();
    joint->initializeGlobally(); joint->postInput();
    const size_t n=f.stateSize+4;
    for (size_t k=0; k<4; ++k) {
        joint->constraints->at(k)->iG=f.stateSize+k;
        joint->constraints->at(k)->lam=0.7+0.3*k;
    }
    joint->useEquationNumbers(); joint->postPosICIteration();
    const auto state=f.state();
    auto values = [&]() {
        auto i=f.frames[0], j=f.frames[1];
        const auto d=j->rOeO->minusFullColumn(i->rOeO);
        // Normalize world axes: Euler-coordinate perturbations leave the unit
        // quaternion manifold, while these quantities use unit contact axes.
        const auto x=i->ieO()->times(1/i->ieO()->length());
        const auto z=i->keO()->times(1/i->keO()->length());
        return std::array<double,4>{x->dot(d),z->dot(d),
            z->dot(j->ieO())/j->ieO()->length(),z->dot(j->jeO())/j->jeO()->length()};
    };
    auto residual = [&]() {
        auto r=FullColumn<double>::With(n,0);
        joint->fillPosICError(r); return r;
    };
    const auto base=residual();
    const auto expected=values();
    for (size_t k=0; k<4; ++k) EXPECT_NEAR(base->at(f.stateSize+k),expected[k],1e-12);
    auto matrix=std::make_shared<SparseMatrix<double>>(n,n);
    joint->fillPosICJacob(matrix);
    const double h=1e-6;
    for (size_t b=0; b<n; ++b) {
        SCOPED_TRACE(b);
        auto plus=state->copy(), minus=state->copy();
        if (b<f.stateSize) { plus->at(b)+=h; minus->at(b)-=h; f.apply(plus); }
        else joint->constraints->at(b-f.stateSize)->lam+=h;
        joint->postPosICIteration();
        auto rp=residual(); const auto vp=values();
        if (b<f.stateSize) f.apply(minus);
        else joint->constraints->at(b-f.stateSize)->lam-=2*h;
        joint->postPosICIteration();
        auto rm=residual(); const auto vm=values();
        if (b<f.stateSize) {
            double generalized=0;
            for (size_t k=0; k<4; ++k) generalized+=(0.7+0.3*k)*(vp[k]-vm[k])/(2*h);
            EXPECT_NEAR(base->at(b),generalized,1e-7);
        }
        for (size_t a=0; a<n; ++a)
            EXPECT_NEAR(entry(matrix,a,b),(rp->at(a)-rm->at(a))/(2*h),1e-6);
        if (b>=f.stateSize) joint->constraints->at(b-f.stateSize)->lam=0.7+0.3*(b-f.stateSize);
        f.apply(state); joint->postPosICIteration();
    }
}

TEST(CVCVContact, InitialConditionsBalanceGravityWithoutPlanarSupportJoint) {
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear();
    auto joint = CVCVContact::With(r.roller,r.track);
    r.system->addContact(joint); r.initialize();
    r.system->systemSolver->runAllIC();
    EXPECT_NEAR(r.part->getqX()->at(1),1,1e-10);
    EXPECT_NEAR(r.part->getqXdot()->at(0),2,1e-10);
    EXPECT_NEAR(r.part->getqXdot()->at(1),0,1e-10);
    EXPECT_NEAR(r.part->getqXddot()->at(0),0,1e-10);
    EXPECT_NEAR(r.part->getqXddot()->at(1),0,1e-10);
    EXPECT_NEAR(joint->aFIeO()->at(0),0,1e-10);
    EXPECT_NEAR(joint->aFIeO()->at(1),2*9.81,1e-8);
    EXPECT_NEAR(joint->contactForce(),2*9.81,1e-8);
    EXPECT_NEAR(joint->aTIeO()->length(),0,1e-10);
    EXPECT_NEAR(r.track->parameterRates()[0],-2,1e-10);
}

TEST(CVCVContact, RejectsInvalidConnectionsWithoutChangingEndpoints) {
    Roller r, other;
    auto joint=CVCVContact::With("curve contact");
    EXPECT_THROW(joint->initializeGlobally(),SimulationStoppingError);
    EXPECT_THROW(joint->connectsItoJ(nullptr,r.track),SimulationStoppingError);
    EXPECT_THROW(joint->connectsItoJ(r.roller,r.roller),SimulationStoppingError);
    EXPECT_THROW(joint->connectsItoJ(r.roller,other.track),SimulationStoppingError);
    joint->connectsItoJ(r.roller,r.track);
    auto sameBody=EndFrames::With(marker(r.part->partFrame,"same-body"),
        std::make_shared<CircleContactGeometry>(1),{0});
    EXPECT_THROW(joint->connectsItoJ(r.roller,sameBody),SimulationStoppingError);
    EXPECT_EQ(joint->geteFrmI(),r.roller); EXPECT_EQ(joint->geteFrmJ(),r.track);
    r.system->addContact(joint); r.initialize();
    EXPECT_NO_THROW(joint->connectsItoJ(r.roller,r.track));
    EXPECT_THROW(joint->connectsItoJ(sameBody,r.track),SimulationStoppingError);
    EXPECT_EQ(joint->geteFrmI(),r.roller); EXPECT_EQ(joint->geteFrmJ(),r.track);
}

TEST(IntermittentCVCVContact, TensileInitialReactionReleasesEquationsAndParameters) {
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear();
    auto joint=IntermittentCVCVContact::With(r.roller,r.track);
    r.system->addContact(joint);
    // Gravity points away from the track; maintained contact would pull down.
    r.system->fields->at(0)->gXYZ=col({0,2,0});
    r.initialize();
    const auto frameI=joint->geteFrmI(), frameJ=joint->geteFrmJ();
    auto constraint=joint->constraints->at(1);
    r.system->systemSolver->runAllIC();
    EXPECT_FALSE(joint->isInContact());
    EXPECT_EQ(joint->geteFrmI(),frameI); EXPECT_EQ(joint->geteFrmJ(),frameJ);
    EXPECT_TRUE(joint->constraints->empty());
    EXPECT_DOUBLE_EQ(joint->contactForce(),0);
    EXPECT_DOUBLE_EQ(constraint->lam,0);
    EXPECT_EQ(constraint->iG,SIZE_MAX);
    EXPECT_EQ(r.roller->parameterIndex(),SIZE_MAX);
    EXPECT_EQ(r.track->parameterIndex(),SIZE_MAX);
    EXPECT_TRUE(r.system->contactEndFrames().empty());
    EXPECT_NEAR(r.part->getqXddot()->at(1),2,1e-10);
    EXPECT_NEAR(r.part->getqXdot()->at(0),2,1e-10);
    EXPECT_DOUBLE_EQ(joint->liftOffTime(),0);
    // Global initialization must not recreate parked constraints.
    joint->initializeGlobally();
    EXPECT_TRUE(joint->constraints->empty());
    auto types=std::make_shared<std::vector<DiscontinuityType>>();
    joint->discontinuityAtICAddTo(types);
    EXPECT_TRUE(types->empty());
}

TEST(IntermittentCVCVContact, CompressiveInitialReactionKeepsContact) {
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear();
    auto joint=IntermittentCVCVContact::With(r.roller,r.track);
    r.system->addContact(joint); r.initialize();
    r.system->systemSolver->runAllIC();
    EXPECT_TRUE(joint->isInContact());
    EXPECT_EQ(joint->constraints->size(),4);
    EXPECT_NEAR(joint->contactForce(),19.62,1e-8);
    EXPECT_DOUBLE_EQ(joint->separation(),0);
}

TEST(IntermittentCVCVContact, ReleasesAtAnalyticTimeAndContinuesFreeMotion) {
    class RampedGravity : public ConstantGravity {
    public:
        void fillDynError(FColDsptr result) override {
            gXYZ=col({0,10*(root()->mbdTimeValue()-0.213),0});
            ConstantGravity::fillDynError(result);
        }
    };
    OutputCapture capture;
    for (double maximumStep : {0.025,0.0125}) {
        SCOPED_TRACE(maximumStep);
        Roller r;
        r.system->joints->clear(); r.system->contacts->clear(); r.system->fields->clear();
        auto gravity=std::make_shared<RampedGravity>(); gravity->initialize();
        r.system->addGravity(gravity);
        auto joint=IntermittentCVCVContact::With(r.roller,r.track);
        r.system->addContact(joint);
        CADSystem output; output.mbdSystem=r.system;
        r.system->externalSystem->cadSystem=&output;
        r.system->externalSystem->asmtAssembly=nullptr;
        auto solver=r.system->systemSolver;
        solver->tend=0.5; solver->hout=0.05;
        solver->hmax=maximumStep; solver->hmin=1e-9;
        solver->corAbsTol=solver->corRelTol=1e-9;
        solver->intAbsTol=solver->intRelTol=1e-8;
        solver->iterMaxDyn=10; solver->orderMax=5;
        solver->translationLimit=1e10; solver->rotationLimit=0.5;
        r.system->runDYNAMIC(r.system);
        ASSERT_FALSE(joint->isInContact());
        EXPECT_NEAR(joint->liftOffTime(),0.213,2e-6);
        EXPECT_EQ(r.system->contactEndFrames().size(),0);
        ASSERT_EQ(solver->tstartPasts->size(),1);
        auto dynamics=std::dynamic_pointer_cast<DynIntegrator>(solver->basicIntegrator);
        ASSERT_TRUE(dynamics);
        dynamics->interpolateAt(0.5);
        // A release between output times must preserve the original schedule.
        EXPECT_NEAR(dynamics->tout,0.55,1e-12);
        // a=10(t-.213), with zero normal velocity at release:
        // v=5(t-.213)^2 and y=1+(10/6)(t-.213)^3.
        const double elapsed=0.5-0.213;
        EXPECT_NEAR(r.part->getqX()->at(0),1,3e-6);
        EXPECT_NEAR(r.part->getqX()->at(1),1+10*elapsed*elapsed*elapsed/6,3e-6);
        EXPECT_NEAR(r.part->getqXdot()->at(1),5*elapsed*elapsed,3e-6);
        EXPECT_NEAR(r.part->getqXddot()->at(1),10*elapsed,3e-5);
        EXPECT_DOUBLE_EQ(joint->contactForce(),0);
        EXPECT_NEAR(joint->separation(),10*elapsed*elapsed*elapsed/6,3e-6);
        EXPECT_NEAR(r.track->parameters()[0],-1,3e-6);
    }
}

TEST(CurveCurveSeparation, CircleLineSignedGapAndLocalParameterUpdate) {
    Roller r; r.initialize();
    const auto indices=std::array<size_t,2>{r.roller->parameterIndex(),r.track->parameterIndex()};
    for (double gap : {0.0,0.3,-0.05}) {
        r.part->setqX(col({0.7,1+gap,0}));
        r.part->postPosICIteration();
        r.roller->setParameters({-1.4}); r.track->setParameters({-0.4});
        EXPECT_NEAR(CurveCurveSeparation(r.roller,r.track).calculate(),gap,1e-10);
        EXPECT_NEAR(r.roller->parameters()[0],-std::numbers::pi/2,1e-10);
        EXPECT_NEAR(r.track->parameters()[0],-0.7,1e-10);
        EXPECT_EQ(r.roller->parameterIndex(),indices[0]);
        EXPECT_EQ(r.track->parameterIndex(),indices[1]);
    }
}

TEST(IntermittentCVCVContact, SharedContactFramesAreRejected) {
    Roller r;
    auto joint=IntermittentCVCVContact::With(r.roller,r.track);
    r.system->addContact(joint);
    EXPECT_THROW(joint->initializeGlobally(),SimulationStoppingError);
}

TEST(CurveCurveSeparation, RejectsWrongBranchAndNonuniqueOrTiltedProfilesWithoutChangingSeeds) {
    Roller r; r.initialize();
    r.roller->setParameters({std::numbers::pi/2});
    const auto seed=r.roller->parameters();
    EXPECT_THROW(CurveCurveSeparation(r.roller,r.track).calculate(),SimulationStoppingError);
    EXPECT_EQ(r.roller->parameters(),seed);
    auto line=EndFrames::With(marker(r.part->partFrame,"flat-profile"),
        std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{1,0,0}),{0});
    r.initialize();
    EXPECT_THROW(CurveCurveSeparation(line,r.track).calculate(),SimulationStoppingError);
    r.part->setqE(col({std::sin(0.2),0,0,std::cos(0.2)}));
    r.part->postPosICIteration();
    EXPECT_THROW(CurveCurveSeparation(r.roller,r.track).calculate(),SimulationStoppingError);
    EXPECT_EQ(r.roller->parameters(),seed);
}

TEST(CVCVTouchdown, FallingSpinningCircleStopsAtAnalyticEncounterWithoutVelocityProjection) {
    OutputCapture capture;
    constexpr double height=0.3, gravity=9.81;
    const double expectedTime=std::sqrt(2*height/gravity);
    for (double maximumStep : {0.04,0.02}) {
        SCOPED_TRACE(maximumStep);
        Roller r;
        r.system->joints->clear(); r.system->contacts->clear();
        r.part->setqX(col({0,1+height,0}));
        r.part->setomeOpO(col({0,0,3}));
        auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
        r.system->addContact(joint);
        CADSystem output; output.mbdSystem=r.system;
        r.system->externalSystem->cadSystem=&output;
        r.system->externalSystem->asmtAssembly=nullptr;
        auto solver=r.system->systemSolver;
        solver->tend=0.5; solver->hout=0.05;
        solver->hmax=maximumStep; solver->hmin=1e-9;
        solver->corAbsTol=solver->corRelTol=1e-9;
        solver->intAbsTol=solver->intRelTol=1e-8;
        solver->iterMaxDyn=10; solver->orderMax=5;
        solver->translationLimit=1e10; solver->rotationLimit=0.5;
        std::string diagnostic;
        try { r.system->runDYNAMIC(r.system); }
        catch (const SimulationStoppingError& error) { diagnostic=error.what(); }
        ASSERT_NE(diagnostic.find("Impact response required"),std::string::npos) << diagnostic;
        ASSERT_TRUE(joint->touchdown().has_value());
        EXPECT_TRUE(joint->touchdown()->impactRequired);
        EXPECT_NEAR(joint->touchdown()->time,expectedTime,2e-6);
        EXPECT_NEAR(joint->touchdown()->normalVelocity,-gravity*expectedTime,2e-5);
        EXPECT_NEAR(r.system->mbdTimeValue(),expectedTime,2e-6);
        EXPECT_NEAR(r.part->getqX()->at(1),1,2e-8);
        EXPECT_NEAR(r.part->getqXdot()->at(1),-gravity*expectedTime,2e-5);
        EXPECT_NEAR(r.part->getqX()->at(0),2*expectedTime,5e-6);
        EXPECT_NEAR(r.part->getomeOpO()->at(2),3,2e-6);
        EXPECT_NEAR(joint->separation(),0,2e-8);
        EXPECT_FALSE(joint->isInContact());
        EXPECT_TRUE(joint->constraints->empty());
        EXPECT_EQ(r.roller->parameterIndex(),SIZE_MAX);
        EXPECT_EQ(r.track->parameterIndex(),SIZE_MAX);
        EXPECT_DOUBLE_EQ(joint->contactForce(),0);
    }
}

TEST(CVCVTouchdown, OpeningTrajectoryHasNoEventAndTrialQueriesRestoreAcceptedState) {
    OutputCapture capture;
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear();
    r.system->fields->at(0)->gXYZ=col({0,2,0});
    r.part->setqXdot(col({2,0.3,0}));
    auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
    r.system->addContact(joint);
    CADSystem output; output.mbdSystem=r.system;
    r.system->externalSystem->cadSystem=&output;
    r.system->externalSystem->asmtAssembly=nullptr;
    auto solver=r.system->systemSolver;
    solver->tend=0.3; solver->hout=0.05;
    solver->hmax=0.02; solver->hmin=1e-9;
    solver->corAbsTol=solver->corRelTol=1e-9;
    solver->intAbsTol=solver->intRelTol=1e-8;
    solver->iterMaxDyn=10; solver->orderMax=5;
    solver->translationLimit=1e10; solver->rotationLimit=0.5;
    ASSERT_NO_THROW(r.system->runDYNAMIC(r.system));
    EXPECT_FALSE(joint->touchdown().has_value());
    auto dynamics=std::dynamic_pointer_cast<DynIntegrator>(solver->basicIntegrator);
    ASSERT_TRUE(dynamics);
    const auto value=FullColumn<double>::With(dynamics->neqn,0);
    const auto rate=FullColumn<double>::With(dynamics->neqn,0);
    dynamics->fillY(value); dynamics->fillYdot(rate);
    const double time=r.system->mbdTimeValue();
    const auto seedI=r.roller->parameters(), seedJ=r.track->parameters();
    const auto acceleration=r.part->getqXddot()->copy();
    auto assertRestored = [&]() {
        auto nextValue=FullColumn<double>::With(dynamics->neqn,0);
        auto nextRate=FullColumn<double>::With(dynamics->neqn,0);
        dynamics->fillY(nextValue); dynamics->fillYdot(nextRate);
        EXPECT_DOUBLE_EQ(r.system->mbdTimeValue(),time);
        for (size_t k=0; k<dynamics->neqn; ++k) {
            EXPECT_DOUBLE_EQ(nextValue->at(k),value->at(k));
            EXPECT_DOUBLE_EQ(nextRate->at(k),rate->at(k));
        }
        EXPECT_EQ(r.roller->parameters(),seedI); EXPECT_EQ(r.track->parameters(),seedJ);
        EXPECT_NEAR(r.part->getqXddot()->minusFullColumn(acceleration)->length(),0,1e-15);
    };
    const double trial=(time+dynamics->integrator->tprevious())/2;
    dynamics->withInterpolatedState(trial,[&]() {
        auto gap=CurveCurveSeparation(r.roller,r.track).evaluate();
        EXPECT_NEAR(gap.gap,0.3*trial+trial*trial,2e-6);
        EXPECT_NEAR(gap.normalVelocity,0.3+2*trial,2e-6);
    });
    assertRestored();
    EXPECT_THROW(dynamics->withInterpolatedState(trial,[]() {
        throw std::runtime_error("test query failure");
    }),std::runtime_error);
    assertRestored();
}

TEST(CVCVTouchdown, ReleasedCircleReturnsAtAnalyticTime) {
    class ReversingGravity : public ConstantGravity {
    public:
        void fillDynError(FColDsptr result) override {
            const double time=root()->mbdTimeValue();
            gXYZ=col({0,1000*(time-0.2)*(0.4-time),0});
            ConstantGravity::fillDynError(result);
        }
    };
    OutputCapture capture;
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear(); r.system->fields->clear();
    auto gravity=std::make_shared<ReversingGravity>(); gravity->initialize();
    r.system->addGravity(gravity);
    auto joint=IntermittentCVCVContact::With(r.roller,r.track);
    r.system->addContact(joint);
    CADSystem output; output.mbdSystem=r.system;
    r.system->externalSystem->cadSystem=&output;
    r.system->externalSystem->asmtAssembly=nullptr;
    auto solver=r.system->systemSolver;
    solver->tend=0.8; solver->hout=0.05;
    solver->hmax=0.01; solver->hmin=1e-9;
    solver->corAbsTol=solver->corRelTol=1e-9;
    solver->intAbsTol=solver->intRelTol=1e-9;
    solver->iterMaxDyn=10; solver->orderMax=5;
    solver->translationLimit=1e10; solver->rotationLimit=0.5;
    EXPECT_THROW(r.system->runDYNAMIC(r.system),SimulationStoppingError);
    ASSERT_TRUE(joint->touchdown());
    // With x=t-.2: gap=1000*x^3*(.4-x)/12 after lift-off.
    EXPECT_NEAR(joint->liftOffTime(),0.2,2e-6);
    EXPECT_NEAR(joint->touchdown()->time,0.6,3e-6);
    EXPECT_NEAR(joint->touchdown()->normalVelocity,-16.0/3,5e-5);
    EXPECT_NEAR(r.part->getqXdot()->at(1),-16.0/3,5e-5);
    EXPECT_TRUE(joint->constraints->empty());
    EXPECT_DOUBLE_EQ(joint->contactForce(),0);
}

TEST(CVCVTouchdown, ZeroSpeedEncounterRequiresContactAssessmentAndPenetrationIsRejected) {
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear();
    auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
    r.system->addContact(joint); r.initialize();
    std::string diagnostic;
    try { r.system->systemSolver->runAllIC(); }
    catch (const SimulationStoppingError& error) { diagnostic=error.what(); }
    ASSERT_NE(diagnostic.find("Contact admissibility assessment required"),std::string::npos) << diagnostic;
    ASSERT_TRUE(joint->touchdown());
    EXPECT_FALSE(joint->touchdown()->impactRequired);
    EXPECT_NEAR(joint->touchdown()->normalVelocity,0,1e-12);
    EXPECT_TRUE(joint->constraints->empty());
    Roller penetrating;
    penetrating.system->joints->clear(); penetrating.system->contacts->clear();
    penetrating.part->setqX(col({0,0.9,0}));
    auto invalid=IntermittentCVCVContact::WithSeparated(penetrating.roller,penetrating.track);
    penetrating.system->addContact(invalid); penetrating.initialize();
    EXPECT_THROW(penetrating.system->systemSolver->runAllIC(),SimulationStoppingError);
    EXPECT_FALSE(invalid->touchdown());
}

TEST(CurveCurveSeparation, PureQueryReportsMaterialVelocityAtTheSearchedPoints) {
    Roller r; r.initialize();
    r.roller->getMarkerFrame()->rpmp=col({0.4,0,0});
    r.part->setqX(col({0,1.3,0})); r.part->setqXdot(col({2,-0.5,0}));
    r.part->setomeOpO(col({0,0,2})); r.part->postPosICIteration();
    r.roller->setParameters({-1.4}); r.track->setParameters({-0.2});
    r.roller->setParameterRates({100}); r.track->setParameterRates({-70});
    const auto si=r.roller->parameters(), sj=r.track->parameters();
    const auto result=CurveCurveSeparation(r.roller,r.track).evaluate();
    EXPECT_NEAR(result.gap,0.3,1e-10);
    // The offset center moves at vy=-0.5+2*0.4=0.3. Rotation about
    // the circle center is tangent at its bottom point and adds no normal speed.
    EXPECT_NEAR(result.normalVelocity,0.3,1e-10);
    EXPECT_EQ(r.roller->parameters(),si); EXPECT_EQ(r.track->parameters(),sj);
    EXPECT_DOUBLE_EQ(r.roller->parameterRates()[0],100);
    EXPECT_DOUBLE_EQ(r.track->parameterRates()[0],-70);
}

namespace {
    void collisionSettings(const std::shared_ptr<SystemSolver>& solver, double maximumImpulseStep=0.3) {
        solver->corAbsTol=solver->corRelTol=1e-9;
        solver->intAbsTol=solver->intRelTol=1e-9;
        solver->orderMax=5; solver->iterMaxDyn=10;
        solver->collisionMaxStep=maximumImpulseStep;
    }
}

TEST(Collision, CirclePlaneRestitutionImpulseAndSticking) {
    OutputCapture capture;
    for (double restitution : {0.0,0.5,1.0}) for (double maxImpulse : {0.3,0.15}) {
        SCOPED_TRACE(restitution);
        SCOPED_TRACE(maxImpulse);
        Roller r; r.system->joints->clear(); r.system->contacts->clear();
        r.part->setqXdot(col({0,-3,0}));
        auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
        joint->coefficientOfRestitution(restitution);
        r.system->addContact(joint); r.initialize();
        collisionSettings(r.system->systemSolver,maxImpulse);
        ASSERT_NO_THROW(r.system->systemSolver->runAllIC());
        ASSERT_TRUE(joint->collision());
        EXPECT_NEAR(joint->collision()->compressionImpulse,6,2e-7);
        EXPECT_NEAR(joint->collision()->normalImpulse,6*(1+restitution),3e-7);
        EXPECT_NEAR(joint->collision()->incomingNormalVelocity,-3,1e-10);
        EXPECT_NEAR(joint->collision()->outgoingNormalVelocity,3*restitution,2e-7);
        EXPECT_GT(joint->collision()->acceptedSteps,1);
        EXPECT_NEAR(r.part->getqXdot()->at(1),3*restitution,2e-7);
        EXPECT_DOUBLE_EQ(r.system->mbdTimeValue(),0);
        EXPECT_NEAR(r.part->getqX()->at(1),1,1e-12);
        if (restitution==0) {
            EXPECT_TRUE(joint->isInContact());
            EXPECT_NEAR(joint->contactForce(),19.62,1e-7);
        } else {
            EXPECT_FALSE(joint->isInContact());
            EXPECT_DOUBLE_EQ(joint->contactForce(),0);
        }
    }
}

TEST(Collision, OffCenterImpulseProducesAnalyticRotationAndEnergyLoss) {
    OutputCapture capture;
    Roller r; r.system->joints->clear(); r.system->contacts->clear();
    r.roller->getMarkerFrame()->rpmp=col({0.4,0,0});
    r.part->setqXdot(col({0,-3,0}));
    auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
    joint->coefficientOfRestitution(0.5);
    r.system->addContact(joint); r.initialize(); collisionSettings(r.system->systemSolver);
    ASSERT_NO_THROW(r.system->systemSolver->runAllIC());
    ASSERT_TRUE(joint->collision());
    const double mobility=1.0/2+0.4*0.4;
    const double impulse=1.5*3/mobility;
    EXPECT_NEAR(joint->collision()->normalImpulse,impulse,3e-7);
    EXPECT_NEAR(r.part->getqXdot()->at(1),-3+impulse/2,3e-7);
    EXPECT_NEAR(r.part->getomeOpO()->at(2),0.4*impulse,3e-7);
    EXPECT_NEAR(joint->materialNormalVelocity(),1.5,3e-7);
    const double vy=r.part->getqXdot()->at(1), omega=r.part->getomeOpO()->at(2);
    EXPECT_NEAR(vy*vy+0.5*omega*omega,9-(1-0.25)*9/(2*mobility),2e-6);
}

TEST(Collision, TwoMovingCirclesConserveMomentumAndElasticEnergy) {
    OutputCapture capture;
    Roller r; r.system->joints->clear(); r.system->contacts->clear();
    r.part->setqXdot(col({0,-3,0}));
    auto second=Part::With(); second->m=3;
    second->aJ=DiagonalMatrix<double>::With({1,1,1});
    second->setqX(col({0,-1,0})); second->setqE(col({0,0,0,1}));
    second->setqXdot(col({0,0,0})); second->setomeOpO(col({0,0,0}));
    r.system->addPart(second);
    auto frame=EndFrames::With(marker(second->partFrame,"second-circle"),
        std::make_shared<CircleContactGeometry>(1),{std::numbers::pi/2});
    auto joint=IntermittentCVCVContact::WithSeparated(r.roller,frame);
    joint->coefficientOfRestitution(1);
    r.system->addContact(joint); r.initialize(); collisionSettings(r.system->systemSolver);
    ASSERT_NO_THROW(r.system->systemSolver->runAllIC());
    ASSERT_TRUE(joint->collision());
    const double vi=r.part->getqXdot()->at(1), vj=second->getqXdot()->at(1);
    EXPECT_NEAR(joint->collision()->normalImpulse,7.2,3e-7);
    EXPECT_NEAR(vi,0.6,3e-7); EXPECT_NEAR(vj,-2.4,3e-7);
    EXPECT_NEAR(2*vi+3*vj,-6,5e-7);
    EXPECT_NEAR(vi*vi+1.5*vj*vj,9,2e-6);
}

TEST(Collision, RevoluteJointTransmitsImpulseAndPreservesPivotVelocity) {
    OutputCapture capture;
    Roller r; r.system->joints->clear(); r.system->contacts->clear();
    r.roller->getMarkerFrame()->rpmp=col({0.4,0,0});
    r.part->setqXdot(col({0,0,0})); r.part->setomeOpO(col({0,0,-3}));
    auto moving=marker(r.part->partFrame,"pivot");
    auto ground=marker(r.system->asmFrame,"fixed-pivot"); ground->rpmp=col({0,1,0});
    auto hinge=RevoluteJoint::With();
    hinge->connectsItoJ(moving->endFrames->at(0),ground->endFrames->at(0));
    r.system->addJoint(hinge);
    auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
    joint->coefficientOfRestitution(0.5);
    r.system->addContact(joint); r.initialize(); collisionSettings(r.system->systemSolver);
    ASSERT_NO_THROW(r.system->systemSolver->runAllIC());
    ASSERT_TRUE(joint->collision());
    EXPECT_NEAR(joint->collision()->compressionImpulse,7.5,3e-7);
    EXPECT_NEAR(joint->collision()->normalImpulse,11.25,3e-7);
    EXPECT_NEAR(r.part->getomeOpO()->at(2),1.5,3e-7);
    EXPECT_NEAR(r.part->getqXdot()->length(),0,1e-10);
    EXPECT_NEAR(joint->materialNormalVelocity(),0.6,3e-7);
}

TEST(Collision, BounceRestartsTimeIntegrationAtTheSamePhysicalEventTime) {
    OutputCapture capture;
    Roller r; r.system->joints->clear(); r.system->contacts->clear();
    r.part->setqX(col({0,1.3,0}));
    auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
    joint->coefficientOfRestitution(0.5); r.system->addContact(joint);
    CADSystem output; output.mbdSystem=r.system;
    r.system->externalSystem->cadSystem=&output;
    r.system->externalSystem->asmtAssembly=nullptr;
    auto solver=r.system->systemSolver; collisionSettings(solver);
    const double impactTime=std::sqrt(0.6/9.81);
    solver->tend=impactTime+0.1; solver->hout=0.025;
    solver->hmax=0.01; solver->hmin=1e-9;
    solver->translationLimit=1e10; solver->rotationLimit=0.5;
    ASSERT_NO_THROW(r.system->runDYNAMIC(r.system));
    ASSERT_TRUE(joint->collision());
    auto dynamics=std::dynamic_pointer_cast<DynIntegrator>(solver->basicIntegrator);
    ASSERT_TRUE(dynamics); dynamics->interpolateAt(solver->tend);
    EXPECT_NEAR(joint->touchdown()->time,impactTime,2e-6);
    EXPECT_NEAR(r.part->getqX()->at(1),1+0.5*9.81*impactTime*0.1-0.5*9.81*0.01,4e-6);
    EXPECT_NEAR(r.part->getqXdot()->at(1),0.5*9.81*impactTime-9.81*0.1,4e-6);
}

TEST(Collision, InvalidRestitutionIsRejected) {
    Roller r;
    auto joint=IntermittentCVCVContact::WithSeparated(r.roller,r.track);
    EXPECT_THROW(joint->coefficientOfRestitution(-0.1),SimulationStoppingError);
    EXPECT_THROW(joint->coefficientOfRestitution(1.1),SimulationStoppingError);
    EXPECT_THROW(joint->coefficientOfRestitution(std::numeric_limits<double>::quiet_NaN()),SimulationStoppingError);
}

TEST(SplineGeometry, OpenQuinticReproducesQuadraticAndAnalyticalDerivatives) {
    std::vector<double> knots{0,0.2,0.4,0.6,0.8,1};
    std::vector<ContactVector> points;
    for (double s : knots) points.push_back({s*(1-s),1+2*s+3*s*s,0});
    SplineContactGeometry geometry(5,knots,points);
    auto scalar=GeneralSpline::With();
    auto values=std::make_shared<std::vector<double>>();
    for (auto point : points) values->push_back(point[1]);
    scalar->initxdegreexsys(nullptr,5,std::make_shared<std::vector<double>>(knots),values);
    for (double s : {0.0,0.07,0.31,0.8,1.0}) {
        SCOPED_TRACE(s);
        const auto e=geometry.evaluate({s});
        EXPECT_NEAR(e.position[0],s*(1-s),2e-12);
        EXPECT_NEAR(e.position[1],1+2*s+3*s*s,2e-12);
        EXPECT_NEAR(e.first[0][0],1-2*s,2e-11);
        EXPECT_NEAR(e.first[0][1],2+6*s,2e-11);
        EXPECT_NEAR(e.second[0][0][0],-2,2e-10);
        EXPECT_NEAR(e.second[0][0][1],6,2e-10);
        EXPECT_NEAR(e.third[0][0][0][0],0,2e-9);
        EXPECT_NEAR(e.third[0][0][0][1],0,2e-9);
        EXPECT_NEAR(scalar->y(s),1+2*s+3*s*s,2e-12);
        EXPECT_NEAR(scalar->derivativeAt(0,s),scalar->y(s),1e-14);
        EXPECT_NEAR(scalar->derivativeAt(1,s),2+6*s,2e-11);
    }
    EXPECT_THROW(geometry.evaluate({-0.01}),SimulationStoppingError);
}

TEST(SplineGeometry, PeriodicInterpolationDerivativesAndNegativeWraps) {
    std::vector<double> knots;
    std::vector<ContactVector> points;
    for (size_t k=0; k<=16; ++k) {
        const double s=-1+double(k)/8, theta=std::numbers::pi*(s+1);
        knots.push_back(s); points.push_back({std::cos(theta),0.5*std::sin(theta),0});
    }
    points.back()=points.front();
    SplineContactGeometry geometry(5,knots,points);
    auto scalar=GeneralSpline::With();
    auto values=std::make_shared<std::vector<double>>();
    for (auto point : points) values->push_back(point[0]);
    scalar->initxdegreexsys(nullptr,5,std::make_shared<std::vector<double>>(knots),values);
    EXPECT_NEAR(scalar->y(-1.125),points[15][0],2e-12);
    EXPECT_NEAR(scalar->y(-3.125),points[15][0],2e-12);
    for (size_t k=0; k<knots.size(); ++k) {
        auto e=geometry.evaluate({knots[k]});
        for (size_t axis=0; axis<3; ++axis) EXPECT_NEAR(e.position[axis],points[k][axis],2e-12);
    }
    const double s=-0.6582992559175, h=1e-5;
    const auto e=geometry.evaluate({s}), plus=geometry.evaluate({s+h}), minus=geometry.evaluate({s-h});
    for (size_t axis=0; axis<3; ++axis) {
        EXPECT_NEAR(e.first[0][axis],(plus.position[axis]-minus.position[axis])/(2*h),2e-8);
        EXPECT_NEAR(e.second[0][0][axis],(plus.first[0][axis]-minus.first[0][axis])/(2*h),2e-8);
        EXPECT_NEAR(e.third[0][0][0][axis],(plus.second[0][0][axis]-minus.second[0][0][axis])/(2*h),2e-7);
    }
    for (double shift : {-8.0,-2.0,2.0,10.0}) {
        auto wrapped=geometry.evaluate({s+shift});
        for (size_t axis=0; axis<3; ++axis) {
            EXPECT_NEAR(wrapped.position[axis],e.position[axis],2e-12);
            EXPECT_NEAR(wrapped.first[0][axis],e.first[0][axis],2e-11);
            EXPECT_NEAR(wrapped.second[0][0][axis],e.second[0][0][axis],2e-10);
            EXPECT_NEAR(wrapped.third[0][0][0][axis],e.third[0][0][0][axis],2e-9);
        }
    }
}

TEST(SplineGeometry, RejectsInvalidGeometry) {
    const std::vector<double> knots{0,1,2,3};
    const std::vector<ContactVector> points{{0,0,0},{1,0,0},{1,1,0},{0,0,0}};
    EXPECT_THROW(SplineContactGeometry(0,knots,points),SimulationStoppingError);
    EXPECT_THROW(SplineContactGeometry(2,knots,points),SimulationStoppingError);
    EXPECT_THROW(SplineContactGeometry(3,{0,1,1,3},points),SimulationStoppingError);
    auto nonplanar=points; nonplanar[1][2]=1;
    EXPECT_THROW(SplineContactGeometry(3,knots,nonplanar),SimulationStoppingError);
    SplineContactGeometry geometry(3,knots,points);
    EXPECT_THROW(geometry.evaluate({std::numeric_limits<double>::quiet_NaN()}),SimulationStoppingError);
}

TEST(SplineGeometry, ASMTOriginalGeometryAndRestitutionRoundTrip) {
    auto assembly=ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/camfollower_spline.asmt");
    ASSERT_EQ(assembly->parts->size(),2);
    const auto cam=assembly->partNamed("/Assembly1/Part1")->refCurves->front();
    const auto beam=assembly->partNamed("/Assembly1/Part2")->refCurves->front();
    EXPECT_EQ(cam->profile,ASMTRefCurve::Profile::Spline);
    EXPECT_EQ(cam->splineDegree,5);
    EXPECT_EQ(cam->splinePoints.size(),17);
    EXPECT_EQ(beam->splinePoints.size(),35);
    ASSERT_EQ(assembly->constraintSets->size(),1);
    auto contact=std::dynamic_pointer_cast<ASMTIntermittentCurveCurveContact>(assembly->constraintSets->front());
    ASSERT_TRUE(contact);
    EXPECT_TRUE(contact->initiallyInContact());
    EXPECT_EQ(contact->coefficientOfRestitution(),std::optional<double>(0.5));
    auto geometry=cam->contactGeometry(1), scaled=cam->contactGeometry(0.01);
    const auto a=geometry->evaluate({-0.6582992559175}), b=scaled->evaluate({-0.6582992559175});
    for (size_t axis=0; axis<3; ++axis) {
        EXPECT_NEAR(b.position[axis],0.01*a.position[axis],1e-12);
        EXPECT_NEAR(b.third[0][0][0][axis],0.01*a.third[0][0][0][axis],1e-10);
    }
    const auto path=std::filesystem::temp_directory_path()/"freecadmbd_spline_roundtrip.asmt";
    assembly->outputFile(path.string());
    auto reloaded=ASMTAssembly::assemblyFromFile(path.string());
    EXPECT_EQ(assembly->reportComparisonWith(reloaded),"");
    std::filesystem::remove(path);
}

TEST(SplineGeometry, ContactReactionUsesTheSmalltalkContactPointConvention) {
    OutputCapture capture;
    auto assembly=ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/camfollower_spline.asmt");
    assembly->mbdSystem=System::With();
    assembly->createMbD();
    const auto system=assembly->mbdSystem;
    do { system->initializeLocally(); system->initializeGlobally(); } while(system->hasChanged);
    system->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
    system->systemSolver->runAllIC();
    auto contact=std::dynamic_pointer_cast<ASMTIntermittentCurveCurveContact>(assembly->constraintSets->front());
    auto solver=std::dynamic_pointer_cast<IntermittentCVCVContact>(contact->mbdObject);
    ASSERT_TRUE(solver);
    const auto force=solver->aFIeO(), couple=solver->aTIeO();
    EXPECT_GT(solver->geteFrmI()->rmeO()->cross(force)->length(),1);
    contact->updateFromMbD();
    for (size_t axis=0; axis<3; ++axis) {
        EXPECT_NEAR(contact->cFIO->back()->at(axis),force->at(axis),1e-10);
        EXPECT_NEAR(contact->cTIO->back()->at(axis),couple->at(axis),1e-10);
    }
    // Reference sample at t=0 from the original Smalltalk result file.
    EXPECT_NEAR(force->at(0),-20.26323885965,1e-7);
    EXPECT_NEAR(force->at(1),-74.65919179238,1e-7);
    EXPECT_NEAR(contact->cTIO->back()->at(2),0,1e-7);
}

TEST(ContactGeometry, AnalyticCircleAndLine) {
    CircleContactGeometry circle(2);
    auto e = circle.evaluate({0});
    EXPECT_DOUBLE_EQ(e.position[0],2);
    EXPECT_DOUBLE_EQ(e.first[0][1],2);
    EXPECT_DOUBLE_EQ(e.second[0][0][0],-2);
    EXPECT_DOUBLE_EQ(e.third[0][0][0][1],-2);
    auto periodic = circle.evaluate({8*std::numbers::pi});
    EXPECT_NEAR(periodic.position[0],2,1e-12);
    LineContactGeometry line({1,2,0},{3,4,0});
    auto l = line.evaluate({5});
    EXPECT_DOUBLE_EQ(l.position[0],4);
    EXPECT_DOUBLE_EQ(l.position[1],6);
    EXPECT_THROW(CircleContactGeometry(0),SimulationStoppingError);
    EXPECT_THROW(line.evaluate({}),SimulationStoppingError);
    EXPECT_THROW(LineContactGeometry({0,0,0},{0,0,0}),SimulationStoppingError);
}

TEST(ContactFrames, GroundParametersAreNumberedAndRemovedContactsAreUnnumbered) {
    Roller r;
    EXPECT_TRUE(std::dynamic_pointer_cast<EndFrameqs>(r.roller));
    EXPECT_FALSE(r.track->has_qX());
    EXPECT_TRUE(r.track->has_s());
    EXPECT_EQ(r.system->numberContactParameters(7),9);
    EXPECT_EQ(r.system->contactEndFrames().size(),2);
    EXPECT_EQ(r.track->parameterIndex(),8);
    r.system->contacts->clear();
    EXPECT_EQ(r.system->numberContactParameters(7),7);
    EXPECT_EQ(r.roller->parameterIndex(),SIZE_MAX);
    EXPECT_EQ(r.track->parameterIndex(),SIZE_MAX);
}

TEST(ContactFrames, MaterialVelocityDiffersFromContactLocationVelocity) {
    Roller r; r.initialize();
    r.roller->setParameterRates({3});
    EXPECT_NEAR(r.roller->vOeO()->at(0),2,1e-12);
    EXPECT_NEAR(r.roller->contactVelocity()->at(0),5,1e-12);
    r.track->setParameterRates({4});
    EXPECT_DOUBLE_EQ(r.track->vOeO()->length(),0);
    EXPECT_DOUBLE_EQ(r.track->contactVelocity()->at(0),-4);
    r.track->postPosIC();
    r.track->setParameters({7}); r.track->setParameterRates({8});
    r.track->restoreAcceptedState();
    EXPECT_DOUBLE_EQ(r.track->parameters()[0],0);
    EXPECT_DOUBLE_EQ(r.track->parameterRates()[0],4);
}

TEST(CVCVPlanarAssembly, InitialConditionsGiveNormalReactionAndFreeSliding) {
    Roller r; r.initialize();
    r.system->systemSolver->runAllIC();
    EXPECT_FALSE(r.system->allRedundantConstraints()->empty());
    ASSERT_EQ(r.contact->constraints->size(),4);
    for (auto constraint : *r.contact->constraints) EXPECT_FALSE(constraint->isRedundant());
    EXPECT_NEAR(r.part->getqX()->at(1),1,1e-10);
    EXPECT_NEAR(r.part->getqXdot()->at(0),2,1e-10);
    EXPECT_NEAR(r.part->getqXdot()->at(1),0,1e-10);
    EXPECT_NEAR(r.part->getqXddot()->at(0),0,1e-10);
    EXPECT_NEAR(r.part->getqXddot()->at(1),0,1e-10);
    EXPECT_NEAR(r.track->parameterRates()[0],-2,1e-10);
    const auto force = r.contact->aFIeO();
    EXPECT_NEAR(force->at(0),0,1e-10);
    EXPECT_NEAR(force->at(1),19.62,1e-8);
    EXPECT_NEAR(r.contact->aTIeO()->length(),0,1e-10);
    auto reaction=FullColumn<double>::With(3,0);
    auto couple=FullColumn<double>::With(3,0);
    for (auto constraint : *r.contact->constraints) {
        constraint->addToJointForceJ(reaction);
        constraint->addToJointTorqueJ(couple);
    }
    EXPECT_NEAR(force->plusFullColumn(reaction)->length(),0,1e-12);
    EXPECT_NEAR(r.roller->rOeO->cross(force)->plusFullColumn(r.track->rOeO->cross(reaction))
        ->plusFullColumn(couple)->plusFullColumn(r.contact->aTIeO())->length(),0,1e-10);
    EXPECT_NEAR(r.contact->aFIeIe()->length(),19.62,1e-8);
}

TEST(CVCVPlanarAssembly, ParameterJacobianAndMasslessRows) {
    Roller r; r.initialize();
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    size_t row=9;
    for (auto constraint : *r.contact->constraints) { constraint->iG=row++; constraint->useEquationNumbers(); }
    auto mat=std::make_shared<SparseMatrix<double>>(13,13);
    r.contact->fillVelICJacob(mat);
    // Circle bottom: dx/ds=1. Track direction is -X.
    EXPECT_NEAR(entry(mat,9,7),-1,1e-12);
    EXPECT_NEAR(entry(mat,9,8),-1,1e-12);
    EXPECT_NEAR(entry(mat,7,9),-1,1e-12);
    EXPECT_NEAR(entry(mat,8,9),-1,1e-12);
    EXPECT_DOUBLE_EQ(entry(mat,7,7),0);
    EXPECT_DOUBLE_EQ(entry(mat,8,8),0);
}

TEST(ContactFrames, TwoParameterGeometryAndMixedDerivatives) {
    auto system=System::With();
    auto support=marker(system->asmFrame,"surface");
    auto frame=EndFrames::With(support,std::make_shared<SaddleGeometry>(),{2,3});
    frame->parameterIndex(0);
    const auto e=frame->differential({0,1});
    EXPECT_DOUBLE_EQ(e.position[2].value,6);
    EXPECT_DOUBLE_EQ(e.position[2].gradient[0],3);
    EXPECT_DOUBLE_EQ(e.position[2].gradient[1],2);
    EXPECT_DOUBLE_EQ(e.position[2].hessian[0][1],1);
    EXPECT_DOUBLE_EQ(e.position[2].hessian[1][0],1);
    EXPECT_NEAR(dot(e.tangent,e.normal).value,0,1e-12);
    EXPECT_NEAR(dot(e.normal,e.normal).value,1,1e-12);
}

TEST(CVCVPlanarAssembly, ResidualJacobianMatchesIndependentFiniteDifferences) {
    Roller r; r.initialize();
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    size_t row=9;
    for (auto constraint : *r.contact->constraints) { constraint->iG=row++; constraint->useEquationNumbers(); }
    auto state=FullColumn<double>::With(13,0);
    r.system->partsJointsMotionsLimitsDo([&](auto item) { item->fillqsu(state); });
    state->at(9)=0.7; state->at(10)=-2; state->at(11)=0.3;
    auto apply=[&](FColDsptr value) {
        r.system->asmFrame->setqsu(value); r.part->setqsu(value); r.contact->setqsulam(value);
        r.system->asmFrame->postPosICIteration(); r.part->postPosICIteration(); r.contact->postPosICIteration();
    };
    apply(state);
    auto jacobian=std::make_shared<SparseMatrix<double>>(13,13);
    r.contact->fillPosICJacob(jacobian);
    const double h=1e-6;
    for (size_t coordinate : {size_t(0),size_t(1),size_t(5),size_t(6),size_t(7),size_t(8),size_t(9),size_t(10),size_t(11),size_t(12)}) {
        SCOPED_TRACE(coordinate);
        auto plus=state->copy(), minus=state->copy();
        plus->at(coordinate)+=h; minus->at(coordinate)-=h;
        apply(plus); auto fplus=FullColumn<double>::With(13,0); r.contact->fillPosICError(fplus);
        apply(minus); auto fminus=FullColumn<double>::With(13,0); r.contact->fillPosICError(fminus);
        for (size_t equation=0; equation<13; ++equation) {
            SCOPED_TRACE(equation);
            EXPECT_NEAR(entry(jacobian,equation,coordinate),(fplus->at(equation)-fminus->at(equation))/(2*h),2e-8);
        }
    }
    apply(state);
}

TEST(CVCVPlanarAssembly, AllowsTransverseOffsetButRejectsNonuniqueParameters) {
    Roller r; r.initialize();
    r.part->setqX(col({0,1,0.1}));
    EXPECT_NO_THROW(r.part->postPosICIteration(); r.contact->postInput());

    auto ground=marker(r.system->asmFrame,"second-line");
    auto moving=marker(r.part->partFrame,"first-line");
    auto a=EndFrames::With(moving,std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{1,0,0}),{0});
    auto b=EndFrames::With(ground,std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{-1,0,0}),{0});
    r.part->setqX(col({0,0,0}));
    r.part->initializeLocally(); r.part->postPosICIteration();
    auto flat=CVCVContact::With(a,b);
    r.system->addContact(flat);
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    EXPECT_THROW(flat->useEquationNumbers(),SimulationStoppingError);
}

TEST(CVCVPlanarAssembly, TwoMovingCirclesHaveAnalyticCentripetalReaction) {
    OutputCapture capture;
    Roller r;
    r.system->contacts->clear();
    r.system->fields->clear();
    r.part->setqX(col({3,0,0})); r.part->setqXdot(col({0,1,0}));
    r.roller->setParameters({std::numbers::pi});
    auto second=Part::With();
    second->name="second"; second->m=2;
    second->aJ=DiagonalMatrix<double>::With({1,1,1});
    second->setqX(col({0,0,0})); second->setqE(col({0,0,0,1}));
    second->setqXdot(col({0,0,0})); second->setomeOpO(col({0,0,0}));
    r.system->addPart(second);
    auto moving=marker(second->partFrame,"second-moving"), ground=marker(r.system->asmFrame,"second-ground");
    auto circle=EndFrames::With(moving,std::make_shared<CircleContactGeometry>(2),{0});
    auto planar=PlanarJoint::With();
    planar->name="second-planar";
    planar->connectsItoJ(moving->endFrames->at(0),ground->endFrames->at(0));
    r.system->addJoint(planar);
    r.contact=CVCVContact::With(r.roller,circle);
    r.system->addContact(r.contact);
    r.initialize(); r.system->systemSolver->runAllIC();
    // Relative speed 1, center separation 3, reduced mass 1:
    // maintained contact requires an attractive force of magnitude 1/3.
    EXPECT_NEAR(r.contact->aFIeO()->at(0),-1.0/3,1e-10);
    EXPECT_NEAR(r.contact->aFIeO()->at(1),0,1e-10);
    EXPECT_NEAR(r.part->getqXddot()->at(0),-1.0/6,1e-10);
    EXPECT_NEAR(second->getqXddot()->at(0),1.0/6,1e-10);
    EXPECT_NEAR(r.roller->parameterRates()[0],1.0/3,1e-10);
    EXPECT_NEAR(circle->parameterRates()[0],1.0/3,1e-10);
    EXPECT_NEAR(r.contact->aTIeO()->length(),0,1e-10);
}

TEST(CVCVPlanarAssembly, AllowsEitherNormalBranchButRejectsCrossSystemSupport) {
    Roller r; r.initialize();
    EXPECT_THROW(PlanarJoint::With()->connectsItoJ(r.roller,r.track),SimulationStoppingError);
    r.roller->setParameters({std::numbers::pi/2});
    r.roller->simUpdateAll();
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    EXPECT_NO_THROW(r.contact->useEquationNumbers());
    EXPECT_NO_THROW(r.contact->postPosIC());
    Roller another;
    EXPECT_THROW(CVCVContact::With(r.roller,another.track),SimulationStoppingError);
    EXPECT_THROW(another.system->addContact(r.contact),SimulationStoppingError);
}

TEST(CVCVPlanarAssembly, KinematicAndStaticSolversIncludeGroundParameters) {
    OutputCapture capture;
    Roller r;
    auto moving=r.roller->getMarkerFrame()->endFrames->at(0);
    auto ground=r.track->getMarkerFrame()->endFrames->at(0);
    auto guide=JointIJ::With();
    guide->name="guide";
    guide->connectsItoJ(moving,ground);
    r.system->addJoint(guide);
    guide->addConstraint(AtPointConstraintIeJe::With(moving,ground,0));
    guide->addConstraint(DirectionCosineConstraintIeJe::With(moving,ground,0,1));
    r.part->setqX(col({0,1.1,0})); // Assemble an initially separated follower.
    r.initialize();
    auto solver=r.system->systemSolver;
    ASSERT_NO_THROW(solver->runAllIC());
    EXPECT_NEAR(r.part->getqX()->at(1),1,1e-10);
    ASSERT_NO_THROW(solver->runPosKine());
    EXPECT_NEAR(r.roller->parameters()[0],-std::numbers::pi/2,1e-10);
    ASSERT_NO_THROW(solver->runVelKine());
    EXPECT_NEAR(r.roller->parameters()[0],-std::numbers::pi/2,1e-10);
    ASSERT_NO_THROW(solver->runAccKine());
    EXPECT_NEAR(r.part->getqXdot()->length(),0,1e-10);
    EXPECT_NEAR(r.track->parameterRates()[0],0,1e-10);
    EXPECT_NEAR(r.part->getqXddot()->length(),0,1e-10);
    solver->runStaticIC();
    EXPECT_NEAR(r.contact->aFIeO()->at(1),19.62,1e-8);
}

TEST(ContactFrames, ParameterToleranceUsesGeometryScale) {
    Roller r(4); r.initialize(); r.system->systemSolver->runAllIC();
    auto dynamics=DynIntegrator::With();
    dynamics->setSystem(r.system->systemSolver.get());
    dynamics->assignEquationNumbers();
    r.system->systemSolver->corAbsTol=2e-6;
    auto relative=dynamics->integrationRelativeTolerance();
    EXPECT_EQ(relative->at(r.track->parameterIndex()),std::numeric_limits<double>::min());
    EXPECT_EQ(dynamics->correctorRelativeTolerance()->at(r.roller->parameterIndex()),0);
    EXPECT_DOUBLE_EQ(r.roller->parameterScales()[0],4);
    EXPECT_DOUBLE_EQ(dynamics->correctorAbsoluteTolerance()->at(r.roller->parameterIndex()),0.5e-6);
    EXPECT_DOUBLE_EQ(dynamics->correctorAbsoluteTolerance()->at(r.track->parameterIndex()),2e-6);
}

TEST(CVCVPlanarAssembly, SlidingSpinningRollerIntegratesAcrossParameterSeam) {
    OutputCapture capture;
    for (double maximumStep : {0.02,0.01}) {
        SCOPED_TRACE(maximumStep);
        Roller r;
        CADSystem output;
        output.mbdSystem=r.system;
        r.system->externalSystem->cadSystem=&output;
        r.system->externalSystem->asmtAssembly=nullptr;
        auto solver=r.system->systemSolver;
        solver->tend=0.6; solver->hout=0.05;
        solver->hmax=maximumStep; solver->hmin=1e-9;
        solver->corAbsTol=solver->corRelTol=1e-9;
        solver->intAbsTol=solver->intRelTol=1e-8;
        solver->iterMaxDyn=10; solver->orderMax=5;
        solver->translationLimit=1e10; solver->rotationLimit=0.5;
        r.part->setomeOpO(col({0,0,3}));
        r.system->runDYNAMIC(r.system);
        // The integrator may step past tend. Sample the same dense output used
        // by checkForOutputThrough(), then refresh geometry at the sampled time.
        auto dynamics=std::dynamic_pointer_cast<DynIntegrator>(solver->basicIntegrator);
        auto value=dynamics->integrator->yDerivat(0,solver->tend);
        auto rate=dynamics->integrator->yDerivat(1,solver->tend);
        auto acceleration=dynamics->integrator->yDerivat(2,solver->tend);
        dynamics->y(value); dynamics->ydot(rate);
        r.system->partsJointsMotionsLimitsDo([&](auto item) { item->setpqsumuddot(acceleration); });
        r.system->mbdTimeValue(solver->tend);
        dynamics->preDAEOutput();
        EXPECT_NEAR(r.system->mbdTimeValue(),0.6,1e-10);
        EXPECT_NEAR(r.part->getqX()->at(0),1.2,2e-6);
        EXPECT_NEAR(r.part->getqX()->at(1),1,2e-6);
        EXPECT_NEAR(r.part->getqXdot()->at(0),2,2e-6);
        EXPECT_NEAR(r.part->getomeOpO()->at(2),3,2e-6);
        EXPECT_NEAR(r.roller->parameters()[0],-std::numbers::pi/2-1.8,2e-6);
        EXPECT_NEAR(r.track->parameters()[0],-1.2,2e-6);
        EXPECT_NEAR(r.contact->aFIeO()->at(1),19.62,2e-5);
    }
}

TEST(FrameHierarchy, InterpolatedOutputRestoresAccelerationsAtIntegratorTime) {
    // A prescribed polynomial makes the expected second derivatives independent
    // of the integration algorithm, while exercising the real output/restore path.
    class PolynomialIntegrator : public BasicDAEIntegrator {
    public:
        FColDsptr yDerivat(size_t order,double time) override {
            auto result=FullColumn<double>::With(17,0);
            const double cubic=order==0 ? time*time*time : order==1 ? 3*time*time : 6*time;
            result->at(7)=cubic; result->at(14)=cubic; result->at(15)=2*cubic;
            const double angle=time*time/2,s=std::sin(angle),c=std::cos(angle);
            result->at(12)=order==0 ? s : order==1 ? time*c : c-time*time*s;
            result->at(13)=order==0 ? c : order==1 ? -time*s : -s-time*time*c;
            return result;
        }
    };
    OutputCapture capture;
    for(double direction : {1.0,-1.0}) {
        SCOPED_TRACE(direction);
        auto system=System::With(); auto part=Part::With(); system->addPart(part);
        part->m=1; part->aJ=DiagonalMatrix<double>::With({1,1,1});
        part->ipX=0; part->ipE=3;
        part->pX=col({0,0,0}); part->pE=col({0,0,0,0});
        part->pXdot=col({0,0,0}); part->pEdot=col({0,0,0,0});
        auto body=part->partFrame;
        auto moving=marker(body,"outputMoving"),ground=marker(system->asmFrame,"outputGround");
        moving->rpmp=col({1,0,0});
        auto contact=EndFrames::With(moving,std::make_shared<CircleContactGeometry>(1),{0});
        auto fixed=EndFrames::With(ground,std::make_shared<CircleContactGeometry>(1),{0});
        part->initializeLocally(); part->initializeGlobally(); part->postInput();
        system->asmFrame->initializeLocally(); system->asmFrame->initializeGlobally(); system->asmFrame->postInput();
        body->iqXState=7; body->iqEState=10; body->aGeu->iG=16;
        contact->parameterIndex(14); fixed->parameterIndex(15);
        CADSystem output; output.mbdSystem=system;
        system->externalSystem->cadSystem=&output; system->externalSystem->asmtAssembly=nullptr;
        auto integrator=std::make_shared<PolynomialIntegrator>();
        integrator->t=direction;
        integrator->y=integrator->yDerivat(0,integrator->t);
        integrator->ydot=integrator->yDerivat(1,integrator->t);
        auto dynamics=DynIntegrator::With();
        dynamics->system=system->systemSolver.get(); dynamics->integrator=integrator;
        dynamics->direction=direction; dynamics->tend=2*direction;
        dynamics->tout=0.5*direction; dynamics->hout=1;
        dynamics->checkForOutputThrough(integrator->t);
        EXPECT_DOUBLE_EQ(system->mbdTimeValue(),direction);
        EXPECT_DOUBLE_EQ(dynamics->tout,1.5*direction); // One output strictly between steps.
        EXPECT_DOUBLE_EQ(body->qXState->at(0),direction);
        EXPECT_DOUBLE_EQ(body->qXdotState->at(0),3);
        EXPECT_DOUBLE_EQ(body->qXddotState->at(0),6*direction);
        EXPECT_NEAR(body->qEddotState->at(2),std::cos(0.5)-std::sin(0.5),1e-12);
        EXPECT_NEAR(body->qEddotState->at(3),-std::sin(0.5)-std::cos(0.5),1e-12);
        EXPECT_DOUBLE_EQ(contact->parameterAccelerations()[0],6*direction);
        EXPECT_DOUBLE_EQ(fixed->parameterAccelerations()[0],12*direction);
        // Marker offset [1,0,0], theta=t^2: r''=x''+R''*[1,0,0].
        const auto acceleration=moving->endFrames->at(0)->aOeO();
        EXPECT_NEAR(acceleration->at(0),6*direction-4*std::cos(1.0)-2*std::sin(1.0),1e-12);
        EXPECT_NEAR(acceleration->at(1),-4*std::sin(1.0)+2*std::cos(1.0),1e-12);
    }
}

TEST(ASMTContact, MaintainedBindingAndMigratedResultFile) {
    for (const auto& filename : {"camfollower_contact.asmt","camfollower_contact_results.asmt"}) {
        SCOPED_TRACE(filename);
        auto assembly=ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/"+filename);
        ASSERT_EQ(assembly->constraintSets->size(),1);
        auto contact=std::dynamic_pointer_cast<ASMTCVCVContact>(assembly->constraintSets->front());
        ASSERT_TRUE(contact);
        EXPECT_FALSE(contact->isJoint());
        EXPECT_EQ(contact->name,"CamContact");
        if (std::string(filename).find("results") != std::string::npos)
            EXPECT_EQ(contact->dataSeriesIn->size(),102);
        assembly->mbdSystem=System::With();
        assembly->createMbD();
        auto solver=std::dynamic_pointer_cast<CVCVContact>(contact->mbdObject);
        ASSERT_TRUE(solver);
        ASSERT_EQ(assembly->mbdSystem->contacts->size(),1);
        EXPECT_EQ(assembly->mbdSystem->contacts->front(),solver);
        EXPECT_EQ(assembly->mbdSystem->joints->size(),assembly->joints->size());
        do {
            assembly->mbdSystem->initializeLocally();
            assembly->mbdSystem->initializeGlobally();
        } while(assembly->mbdSystem->hasChanged);
        assembly->mbdSystem->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
        // INPUT output precedes parameter numbering. Zero multipliers must
        // produce zero reactions without dereferencing unnumbered derivatives.
        ASSERT_EQ(solver->geteFrmI()->parameterIndex(),SIZE_MAX);
        EXPECT_DOUBLE_EQ(solver->aFIeO()->length(),0);
        EXPECT_DOUBLE_EQ(solver->aTIeO()->length(),0);
        EXPECT_NO_THROW(contact->updateFromMbD());
        EXPECT_DOUBLE_EQ(contact->cFIO->back()->length(),0);
        EXPECT_DOUBLE_EQ(contact->cTIO->back()->length(),0);
    }
}

TEST(ASMTContact, EllipticalCamFollowerDynamicsAndResultRoundTrip) {
    OutputCapture capture;
    const auto filename=std::string(TEST_DATA_PATH)+"/ASMT/camfollower_contact.asmt";
    auto assembly=ASMTAssembly::assemblyFromFile(filename);
    ASSERT_EQ(assembly->parts->size(),2);
    auto cam=assembly->partNamed("/CamFollower/Cam");
    auto follower=assembly->partNamed("/CamFollower/Follower");
    ASSERT_EQ(cam->refCurves->size(),1);
    ASSERT_EQ(follower->refCurves->size(),1);
    EXPECT_EQ(cam->refCurves->at(0)->profile,ASMTRefCurve::Profile::Ellipse);
    std::shared_ptr<ASMTCVCVContact> contact;
    for (auto item : *assembly->constraintSets)
        if (auto candidate=std::dynamic_pointer_cast<ASMTCVCVContact>(item)) contact=candidate;
    ASSERT_TRUE(contact);
    ASSERT_TRUE(std::dynamic_pointer_cast<ASMTCurveMarker>(contact->markerI));
    assembly->runDYNAMIC();
    ASSERT_EQ(assembly->times->size(),102) << "The ASMT runner must reach the end of the simulation.";
    ASSERT_EQ(follower->ys->size(),assembly->times->size());
    ASSERT_EQ(contact->cFIO->size(),assembly->times->size());
    EXPECT_NEAR(assembly->times->back(),4,1e-12);
    const double omega=std::numbers::pi/2, difference=0.75;
    for (size_t i=1; i<assembly->times->size(); ++i) {
        const auto time=assembly->times->at(i);
        SCOPED_TRACE(time);
        const auto theta=omega*time, s=std::sin(theta), c=std::cos(theta);
        const auto height=std::sqrt(s*s+0.25*c*c);
        const auto velocity=difference*omega*s*c/height;
        const auto acceleration=difference*omega*omega*(c*c-s*s)/height
            -difference*difference*omega*omega*s*s*c*c/(height*height*height);
        EXPECT_NEAR(follower->ys->at(i),height,2e-6);
        EXPECT_NEAR(follower->vys->at(i),velocity,2e-5);
        EXPECT_NEAR(follower->ays->at(i),acceleration,2e-3);
        EXPECT_NEAR(follower->xs->at(i),0,1e-8);
        EXPECT_NEAR(cam->omezs->at(i),omega,2e-5);
        EXPECT_NEAR(contact->cFIO->at(i)->at(0),0,1e-6);
        EXPECT_NEAR(contact->cFIO->at(i)->at(1),-(9.81+acceleration),2e-3);
    }
    // Verify that geometry, curve markers, the contact and all result rows reload.
    const auto output=std::filesystem::temp_directory_path()/"freecadmbd_cam_contact_roundtrip.asmt";
    assembly->outputFile(output.string());
    auto reloaded=ASMTAssembly::assemblyFromFile(output.string());
    auto original=ASMTAssembly::assemblyFromFile(filename);
    EXPECT_EQ(original->reportComparisonWith(reloaded),"");
    EXPECT_EQ(reloaded->parts->at(0)->dataSeriesIn->size(),102);
    std::filesystem::remove(output);
}

TEST(ASMTIntermittentContact, SettingsValidationAndSolverBinding) {
    OutputCapture capture;
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/camfollower_contact.asmt");
    auto maintained = std::dynamic_pointer_cast<ASMTCVCVContact>(assembly->constraintSets->back());
    ASSERT_TRUE(maintained);
    auto contact = ASMTIntermittentCurveCurveContact::With();
    contact->name = "IntermittentContact"; contact->owner = assembly.get();
    contact->setMarkerI(maintained->markerI); contact->setMarkerJ(maintained->markerJ);
    assembly->constraintSets->pop_back();
    assembly->constraintSets->push_back(contact);
    EXPECT_FALSE(contact->isJoint());
    EXPECT_TRUE(contact->initiallyInContact());
    EXPECT_FALSE(contact->coefficientOfRestitution());
    auto parseSettings = [&](const std::string& initial, const std::string& restitution) {
        auto parsed = ASMTIntermittentCurveCurveContact::With();
        parsed->owner = assembly.get();
        std::vector<std::string> lines{"Name", "ParsedContact", "MarkerI", maintained->markerI->fullName(""),
            "MarkerJ", maintained->markerJ->fullName(""), "InitiallyInContact", initial, "coeffRestitution", restitution};
        parsed->parseASMT(lines);
        EXPECT_TRUE(lines.empty());
        return parsed;
    };
    EXPECT_TRUE(parseSettings("true", "Unset")->initiallyInContact());
    EXPECT_FALSE(parseSettings("false", "Unset")->coefficientOfRestitution());
    EXPECT_EQ(parseSettings("false", "0")->coefficientOfRestitution(), std::optional<double>(0));
    EXPECT_EQ(parseSettings("true", "1")->coefficientOfRestitution(), std::optional<double>(1));
    EXPECT_THROW(parseSettings("yes", "Unset"), SimulationStoppingError);
    for (const auto& invalid : {"-0.1", "1.1", "nan", "junk", "0.5 junk"})
        EXPECT_THROW(parseSettings("false", invalid), SimulationStoppingError);
    for (double value : {-0.1, 1.1, std::numeric_limits<double>::infinity(), std::numeric_limits<double>::quiet_NaN()})
        EXPECT_THROW(contact->coefficientOfRestitution(value), SimulationStoppingError);
    contact->coefficientOfRestitution(0.4);
    assembly->mbdSystem = System::With(); assembly->createMbD();
    auto solver = std::dynamic_pointer_cast<IntermittentCVCVContact>(contact->mbdObject);
    ASSERT_TRUE(solver);
    EXPECT_TRUE(solver->isInContact());
    EXPECT_DOUBLE_EQ(solver->coefficientOfRestitution(), 0.4);
    EXPECT_EQ(solver->geteFrmI(), contact->markerI->mbdObject);
    EXPECT_EQ(assembly->mbdSystem->joints->size(), assembly->joints->size());
    EXPECT_EQ(assembly->mbdSystem->contacts->size(), 1);
    EXPECT_EQ(assembly->connectorList()->size(), assembly->joints->size()+assembly->motions->size()+1);
    assembly->deleteMbD();
    EXPECT_FALSE(contact->mbdObject);
    contact->initiallyInContact(false);
    contact->coefficientOfRestitution(std::nullopt);
    assembly->createMbD();
    solver = std::dynamic_pointer_cast<IntermittentCVCVContact>(contact->mbdObject);
    ASSERT_TRUE(solver); EXPECT_FALSE(solver->isInContact());
}

TEST(ASMTIntermittentContact, SeparatedFreeFallAndResultRoundTrip) {
    OutputCapture capture;
    auto assembly = ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/camfollower_contact.asmt");
    auto maintained = std::dynamic_pointer_cast<ASMTCVCVContact>(assembly->constraintSets->back());
    ASSERT_TRUE(maintained);
    auto contact = ASMTIntermittentCurveCurveContact::With();
    contact->name = "IntermittentContact"; contact->owner = assembly.get();
    contact->setMarkerI(maintained->markerI); contact->setMarkerJ(maintained->markerJ);
    contact->initiallyInContact(false);
    contact->coefficientOfRestitution(0.5);
    assembly->constraintSets->pop_back(); assembly->constraintSets->push_back(contact);
    auto follower = assembly->partNamed("/CamFollower/Follower");
    follower->setPosition3D(0, 0.8, 0);
    assembly->simulationParameters->tend = 0.02;
    assembly->simulationParameters->hout = 0.01;
    const auto path = std::filesystem::temp_directory_path()/"freecadmbd_intermittent_binding.asmt";
    assembly->outputFile(path.string());
    auto input = ASMTAssembly::assemblyFromFile(path.string());
    EXPECT_EQ(assembly->reportComparisonWith(input), "");
    ASSERT_EQ(input->constraintSets->size(), 1);
    auto bound = std::dynamic_pointer_cast<ASMTIntermittentCurveCurveContact>(input->constraintSets->front());
    ASSERT_TRUE(bound);
    EXPECT_FALSE(bound->initiallyInContact());
    EXPECT_EQ(bound->coefficientOfRestitution(), std::optional<double>(0.5));
    input->runDYNAMIC();
    ASSERT_EQ(input->times->size(), 4); // Input row plus outputs at 0, .01 and .02.
    EXPECT_NEAR(input->times->back(), 0.02, 1e-12);
    auto falling = input->partNamed("/CamFollower/Follower");
    for (size_t i = 1; i < input->times->size(); ++i) {
        const auto time = input->times->at(i);
        EXPECT_NEAR(falling->ys->at(i), 0.8-0.5*9.81*time*time, 2e-7);
        EXPECT_NEAR(falling->vys->at(i), -9.81*time, 2e-7);
        EXPECT_NEAR(bound->cFIO->at(i)->length(), 0, 1e-12);
    }
    EXPECT_EQ(bound->cFIO->size(), input->times->size());
    input->outputFile(path.string());
    auto reloaded = ASMTAssembly::assemblyFromFile(path.string());
    EXPECT_EQ(assembly->reportComparisonWith(reloaded), "");
    EXPECT_EQ(reloaded->constraintSets->front()->dataSeriesIn->size(), input->times->size());
    std::filesystem::remove(path);
}

TEST(ParameterizedDisplacement, FactoriesAndAnalyticKEqualsIComponents) {
    Roller r;
    r.part->setqX(col({0,0,0})); r.roller->setParameters({0});
    auto reference=r.track->getMarkerFrame();
    reference->rpmp=col({4,2,0});
    r.initialize();
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    auto world=std::dynamic_pointer_cast<DispIeqsJeqsO>(DispIeJeO::With(r.roller,r.track));
    auto local=std::dynamic_pointer_cast<DispIeqsJeqsKeqs>(DispIeJeKe::With(r.roller,r.track,r.roller));
    ASSERT_TRUE(world); ASSERT_TRUE(local);
    world->useEquationNumbers(); local->useEquationNumbers();
    EXPECT_NEAR(world->getVector()->at(0),3,1e-12);
    EXPECT_NEAR(world->getVector()->at(1),2,1e-12);
    EXPECT_NEAR(local->getVector()->at(0),2,1e-12);
    EXPECT_NEAR(local->getVector()->at(1),0,1e-12);
    EXPECT_NEAR(local->getVector()->at(2),3,1e-12);
    EXPECT_NEAR(world->getpVectorpSI()->at(1)->at(0),-1,1e-12);
    EXPECT_NEAR(local->getpVectorpSI()->at(0)->at(0),-4,1e-12);
    EXPECT_NEAR(local->getpVectorpSI()->at(2)->at(0),2,1e-12);
    EXPECT_NEAR(local->getpVectorpEI()->at(0)->at(2),-8,1e-12);
    EXPECT_NEAR(local->getpVectorpEK()->at(0)->at(2),-8,1e-12);
    EXPECT_EQ(local->coordinateIndices().size(),9);
    EXPECT_EQ(local->getpVectorpXJ(),nullptr);
    auto hessian=local->secondDerivative(DisplacementCoordinate::SI,DisplacementCoordinate::SK);
    EXPECT_NEAR(hessian->at(0)->at(0)->at(0),-2,1e-12);
    EXPECT_NEAR(hessian->at(0)->at(0)->at(2),-4,1e-12);
}

TEST(ParameterizedDisplacement, WorldAndReferenceDerivativesWithIndependentAndAliasedK) {
    DisplacementFixture fixture;
    auto world=DispIeqsJeqsO::With(fixture.frames[0],fixture.frames[1]);
    checkDisplacementDerivatives(fixture,world);
    for (size_t reference : {size_t(0),size_t(1),size_t(2)}) {
        SCOPED_TRACE(reference);
        auto local=DispIeqsJeqsKeqs::With(fixture.frames[0],fixture.frames[1],fixture.frames[reference]);
        checkDisplacementDerivatives(fixture,local);
        EXPECT_EQ(local->coordinateIndices().size(),reference==2 ? 24 : 16);
    }
}

TEST(ParameterizedDisplacement, SharedObjectsAndExistingComponentWrapper) {
    Roller r; r.initialize();
    const auto worldCount=r.system->dispIeJeOs->size(), localCount=r.system->dispIeJeKes->size();
    auto translation=std::dynamic_pointer_cast<TranslationConstraintIeJe>(r.contact->constraints->front());
    auto local=std::dynamic_pointer_cast<DispIeqsJeqsKeqs>(translation->riIeJeIe->dispIeJeIe);
    ASSERT_TRUE(local);
    EXPECT_EQ(local->geteFrmK(),r.roller);
    auto component=DispCompiIeJeKe::With(r.roller,r.track,r.roller,0);
    component->owner=r.system.get();
    component->useUniqueDispIeJeO(); component->useUniqueDispIeJeKe();
    EXPECT_EQ(component->dispIeJeKe,local);
    EXPECT_EQ(r.system->dispIeJeOs->size(),worldCount);
    EXPECT_EQ(r.system->dispIeJeKes->size(),localCount);
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    local->useEquationNumbers();
    EXPECT_NEAR(component->value(),local->getVector()->at(0),1e-12);
    EXPECT_NEAR(component->pvaluepEI()->at(2),local->getpVectorpEI()->at(0)->at(2),1e-12);
    EXPECT_NEAR(component->ppvaluepEIpEI()->at(2)->at(2),local->getppCompipEIpEI(0)->at(2)->at(2),1e-12);
    EXPECT_DOUBLE_EQ(component->pvaluept(),0);
    EXPECT_DOUBLE_EQ(component->ppvalueptpt(),0);
    EXPECT_DOUBLE_EQ(component->ppvaluepEIpt()->maxMagnitude(),0);
}

TEST(ParameterizedDisplacement, DistinctKOnIBodySharesBodyCoordinatesButNotParameters) {
    DisplacementFixture fixture;
    auto support=marker(fixture.parts[0]->partFrame,"reference");
    support->rpmp=col({0.4,0.1,-0.2});
    auto k=EndFrames::With(support,std::make_shared<EllipseContactGeometry>(0.6,1.2),{0.7});
    fixture.parts[0]->initializeLocally(); fixture.parts[0]->postPosICIteration();
    k->parameterIndex(24); fixture.stateSize=25;
    auto local=DispIeqsJeqsKeqs::With(fixture.frames[0],fixture.frames[1],k);
    checkDisplacementDerivatives(fixture,local);
    EXPECT_EQ(local->coordinateIndices().size(),17);
    EXPECT_EQ(local->getpVectorpEI()->ncol(),4);
    EXPECT_EQ(local->getpVectorpSK()->ncol(),1);
}

TEST(ParameterizedDisplacement, TwoParameterFramesRejectSameBodyIAndJ) {
    DisplacementFixture fixture;
    auto support=marker(fixture.parts[0]->partFrame,"surface");
    auto surface=EndFrames::With(support,std::make_shared<SaddleGeometry>(),{0.2,0.3});
    fixture.parts[0]->initializeLocally(); fixture.parts[0]->postPosICIteration();
    surface->parameterIndex(24); fixture.stateSize=26;
    auto local=DispIeqsJeqsKeqs::With(surface,fixture.frames[1],surface);
    checkDisplacementDerivatives(fixture,local);
    EXPECT_EQ(local->getpVectorpSI()->ncol(),2);
    auto mixed=local->secondDerivative(DisplacementCoordinate::SI,DisplacementCoordinate::SK);
    EXPECT_EQ(mixed->nrow(),2); EXPECT_EQ(mixed->ncol(),2);
    // Both self-displacement and distinct markers on one body are rejected,
    // through direct factories and the polymorphic world/local factories.
    for (auto j : {surface,fixture.frames[0]}) {
        EXPECT_THROW(DispIeqsJeqsO::With(surface,j),SimulationStoppingError);
        EXPECT_THROW(DispIeJeO::With(surface,j),SimulationStoppingError);
        EXPECT_THROW(DispIeqsJeqsKeqs::With(surface,j,fixture.frames[1]),SimulationStoppingError);
        EXPECT_THROW(DispIeJeKe::With(surface,j,fixture.frames[1]),SimulationStoppingError);
    }
}

TEST(ParameterizedDisplacement, StationaryVariantsDispatchAndDifferentiateThroughParentInterfaces) {
    DisplacementFixture fixture;
    auto support=marker(fixture.system->asmFrame,"stationaryI");
    support->rpmp=col({0.3,-0.2,0.1});
    auto i=EndFrames::With(support,std::make_shared<EllipseContactGeometry>(1.1,0.6),{0.35});
    auto reference=marker(fixture.system->asmFrame,"stationaryK");
    reference->rpmp=col({-0.5,0.7,0.2});
    auto k=EndFrames::With(reference,std::make_shared<EllipseContactGeometry>(0.8,1.3),{-0.4});
    fixture.system->asmFrame->initializeLocally();
    fixture.system->asmFrame->postPosICIteration();
    i->parameterIndex(24); k->parameterIndex(25); fixture.stateSize=26;
    auto world=std::dynamic_pointer_cast<DispIesJeqsO>(DispIeJeO::With(i,fixture.frames[1]));
    ASSERT_TRUE(world);
    std::shared_ptr<DispIeJeqO> worldParent=world;
    checkDisplacementDerivatives(fixture,world);
    EXPECT_EQ(world->coordinateIndices().size(),9);
    EXPECT_EQ(worldParent->getpVectorpXI(),nullptr);
    EXPECT_EQ(worldParent->getpVectorpEI(),nullptr);
    worldParent->calcppVectorpEJpEJ();
    EXPECT_NEAR(worldParent->getppCompipEJpEJ(0)->at(0)->at(0),
                world->secondComponent(0,DisplacementCoordinate::EJ,DisplacementCoordinate::EJ)->at(0)->at(0),1e-12);
    for (auto referenceFrame : {i,k}) {
        auto local=std::dynamic_pointer_cast<DispIesJeqsKes>(DispIeJeKe::With(i,fixture.frames[1],referenceFrame));
        ASSERT_TRUE(local);
        std::shared_ptr<DispIeJeqKe> parent=local;
        checkDisplacementDerivatives(fixture,local);
        EXPECT_EQ(local->coordinateIndices().size(),referenceFrame==i ? 9 : 10);
        EXPECT_EQ(local->getpVectorpEK(),nullptr);
        EXPECT_EQ(local->getpVectorpEI(),nullptr);
        EXPECT_EQ(local->worldDisplacement()->geteFrmI(),i);
        parent->calcpVectorpEJ();
        parent->calcppVectorpEJpEJ();
        EXPECT_EQ(parent->getpVectorpEJ()->ncol(),4);
        EXPECT_NEAR(parent->getppCompipEJpEJ(2)->at(1)->at(1),
                    local->secondComponent(2,DisplacementCoordinate::EJ,DisplacementCoordinate::EJ)->at(1)->at(1),1e-12);
    }
    auto defaultK=std::dynamic_pointer_cast<DispIesJeqsKes>(DispIeJeKe::With(i,fixture.frames[1],nullptr));
    ASSERT_TRUE(defaultK);
    EXPECT_EQ(defaultK->geteFrmK(),i);
    EXPECT_THROW(DispIesJeqsO::With(fixture.frames[0],fixture.frames[1]),SimulationStoppingError);
    EXPECT_THROW(DispIesJeqsKes::With(i,fixture.frames[1],fixture.frames[0]),SimulationStoppingError);
}

TEST(ParameterizedDisplacement, StationaryIAnalyticComponentsAndExistingWrapper) {
    Roller r;
    r.part->setqX(col({0,0,0})); r.roller->setParameters({0});
    r.track->getMarkerFrame()->rpmp=col({4,2,0});
    r.initialize();
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    auto world=std::dynamic_pointer_cast<DispIesJeqsO>(DispIeJeO::With(r.track,r.roller));
    auto local=std::dynamic_pointer_cast<DispIesJeqsKes>(DispIeJeKe::With(r.track,r.roller,r.track));
    ASSERT_TRUE(world); ASSERT_TRUE(local);
    world->useEquationNumbers(); local->useEquationNumbers();
    EXPECT_NEAR(world->getVector()->at(0),-3,1e-12);
    EXPECT_NEAR(world->getVector()->at(1),-2,1e-12);
    EXPECT_NEAR(local->getVector()->at(0),3,1e-12);
    EXPECT_NEAR(local->getVector()->at(2),-2,1e-12);
    EXPECT_NEAR(local->getpVectorpSI()->at(0)->at(0),-1,1e-12);
    EXPECT_NEAR(local->getpVectorpSJ()->at(2)->at(0),1,1e-12);
    EXPECT_NEAR(local->getpVectorpEJ()->at(2)->at(2),2,1e-12);
    auto component=DispCompiIeJeKe::With(r.track,r.roller,r.track,2);
    component->dispIeJeKe->useEquationNumbers();
    ASSERT_TRUE(std::dynamic_pointer_cast<DispIesJeqsKes>(component->dispIeJeKe));
    EXPECT_NEAR(component->value(),-2,1e-12);
    EXPECT_NEAR(component->pvaluepEJ()->at(2),2,1e-12);
    EXPECT_EQ(component->dispIeJeKe->getpVectorpEI(),nullptr);
}

TEST(ParameterizedDisplacement, MovingVariantsHonorRequestedParentCalculationMessages) {
    DisplacementFixture fixture;
    std::shared_ptr<DispIeqJeqO> world=DispIeqsJeqsO::With(fixture.frames[0],fixture.frames[1]);
    std::shared_ptr<DispIeqJeqKeq> local=DispIeqsJeqsKeqs::With(fixture.frames[0],fixture.frames[1]);
    world->initializeGlobally(); local->initializeGlobally();
    world->useEquationNumbers(); local->useEquationNumbers();
    for (double parameter : {0.3,0.8}) {
        fixture.frames[0]->setParameters({parameter});
        fixture.parts[0]->postPosICIteration();
        world->calcpVectorpEI(); world->calcppVectorpEIpEI();
        world->calcpVectorpEJ(); world->calcppVectorpEJpEJ();
        local->calcpVectorpEI(); local->calcpVectorpEK(); local->calcppVectorpEIpEK();
        EXPECT_NEAR(world->prIeJeOpEI->at(0)->at(2),world->getpVectorpEI()->at(0)->at(2),1e-12);
        EXPECT_NEAR(world->getppCompipEIpEI(0)->at(0)->at(0),world->getppVectorpEIpEI()->at(0)->at(0)->at(0),1e-12);
        EXPECT_NEAR(local->getpVectorpEI()->at(0)->at(2),local->getpVectorpEK()->at(0)->at(2),1e-12);
    }
}

TEST(EndFrameContract, ContactFramesFollowBodyHierarchyAndRejectUnsupportedConversions) {
    Roller r; r.initialize();
    EXPECT_TRUE(std::dynamic_pointer_cast<EndFrameq>(r.roller));
    EXPECT_FALSE(std::dynamic_pointer_cast<EndFrames>(r.roller));
    EXPECT_TRUE(std::dynamic_pointer_cast<EndFrames>(r.track));
    EXPECT_FALSE(std::dynamic_pointer_cast<EndFrameq>(r.track));
    EXPECT_TRUE(r.roller->has_s()); EXPECT_TRUE(r.track->has_s());
    EXPECT_EQ(r.track->getpAOepE(),nullptr);
    EXPECT_THROW(r.roller->initEndFrameqt(),SimulationStoppingError);
    EXPECT_THROW(r.track->initEndFrameqt(),SimulationStoppingError);
    EXPECT_THROW(r.roller->newCopyEndFrameq(),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(r.track,r.roller),SimulationStoppingError);
    auto ordinary=r.roller->getMarkerFrame()->endFrames->at(0);
    EXPECT_FALSE(ordinary->has_s());
    EXPECT_THROW(ordinary->setParameters({0}),SimulationStoppingError);
    EXPECT_THROW(DispIeqsJeqsO::With(ordinary,r.track),SimulationStoppingError);
    const auto count=ordinary->getMarkerFrame()->endFrames->size();
    EXPECT_THROW(ordinary->followEndFrame(r.track),SimulationStoppingError);
    EXPECT_EQ(ordinary->getMarkerFrame()->endFrames->size(),count);
    EXPECT_TRUE(std::dynamic_pointer_cast<EndFrameq>(EndFrameccq::With()));
    EXPECT_THROW(EndFrameccq::With()->setTargetFrame(ordinary),SimulationStoppingError);
    EXPECT_THROW(EndFrameqccq::With()->setTargetFrame(ordinary),SimulationStoppingError);
}

TEST(EndFrameContract, OffsetMaterialVelocityAccelerationAndRadialVelocityAreAnalytic) {
    Roller r;
    r.roller->setParameters({0});
    auto ordinary=r.roller->getMarkerFrame()->endFrames->at(0);
    ordinary->rmem=col({1,0,0});
    r.part->setomeOpO(col({0,0,3}));
    r.initialize();
    auto body=r.part->partFrame;
    body->qEdotState->calcAdotBdotCdot();
    body->qEdotState->calcpAdotpE();
    body->qXddotState=col({0,0,0}); body->qEddotState=col({0,0,0,-2.25});
    for (auto frame : {ordinary,r.roller}) {
        EXPECT_NEAR(frame->vOeO()->at(0),2,1e-12);
        EXPECT_NEAR(frame->vOeO()->at(1),3,1e-12);
        EXPECT_NEAR(frame->aOeO()->at(0),-9,1e-12);
        EXPECT_NEAR(frame->aOeO()->at(1),0,1e-12);
    }
    auto ground=r.track->getMarkerFrame()->endFrames->at(0);
    auto radial=VelRadIeJe::With(ground,ordinary);
    radial->dispIeJeO->simUpdateAll(); radial->simUpdateAll();
    EXPECT_NEAR(radial->value(),5/std::sqrt(2.0),1e-12);
    auto copy=ordinary->newCopyEndFrameq();
    EXPECT_NEAR(copy->rmem->at(0),1,1e-12);
    EXPECT_NE(copy->rmem,ordinary->rmem);

    auto prescribed=EndFrameqt::With();
    prescribed->setMarkerFrame(r.roller->getMarkerFrame());
    prescribed->rmem=col({1,0,0}); prescribed->prmempt=col({0,2,0}); prescribed->pprmemptpt=col({1,0,0});
    prescribed->simUpdateAll();
    EXPECT_NEAR(prescribed->vOeO()->at(0),2,1e-12);
    EXPECT_NEAR(prescribed->vOeO()->at(1),5,1e-12);
    EXPECT_NEAR(prescribed->aOeO()->at(0),-20,1e-12);
    auto stationary=EndFramet::With("prescribed-ground");
    stationary->setMarkerFrame(r.track->getMarkerFrame());
    stationary->prmempt=col({0,2,0}); stationary->pprmemptpt=col({1,0,0});
    EXPECT_NEAR(stationary->vOeO()->at(1),2,1e-12);
    EXPECT_NEAR(stationary->aOeO()->at(0),1,1e-12);
}

TEST(EndFrameContract, CachedOrientationDerivativesDispatchAndRefreshWithContactParameters) {
    DisplacementFixture fixture;
    auto ordinary=std::dynamic_pointer_cast<EndFrameq>(fixture.frames[0]->getMarkerFrame()->endFrames->at(0));
    auto contact=std::dynamic_pointer_cast<EndFrameq>(fixture.frames[0]);
    ASSERT_TRUE(ordinary); ASSERT_TRUE(contact);
    for (double s : {0.2,0.9}) {
        fixture.frames[0]->setParameters({s}); fixture.parts[0]->postPosICIteration();
        const auto state=fixture.state();
        for (auto moving : {ordinary,contact}) {
            EndFrmsptr frame=moving;
            EXPECT_EQ(frame->getpAOepE(),moving->pAOepE);
            const auto first=moving->pAOepE;
            const auto second=moving->ppAOepEpE;
            const auto exactAxis=frame->pAjOepET(0);
            const auto vector=col({0.3,-0.4,0.7});
            const auto contraction=frame->pAOepEtimesFullColumn(vector);
            for (size_t i=0; i<4; ++i) {
                auto expected=first->at(i)->timesFullColumn(vector);
                for (size_t k=0; k<3; ++k) EXPECT_NEAR(contraction->at(k)->at(i),expected->at(k),1e-12);
            }
            const double h=1e-6;
            for (size_t j=0; j<4; ++j) {
                auto plus=state->copy(),minus=state->copy();
                plus->at(3+j)+=h; minus->at(3+j)-=h;
                fixture.apply(plus);
                const auto axisPlus=frame->aAjOe(0);
                std::array<FMatDsptr,4> gradientPlus;
                for (size_t i=0; i<4; ++i) gradientPlus[i]=frame->getpAOepE()->at(i)->copy();
                fixture.apply(minus);
                for (size_t k=0; k<3; ++k) {
                    EXPECT_NEAR(exactAxis->at(j)->at(k),(axisPlus->at(k)-frame->aAjOe(0)->at(k))/(2*h),2e-8);
                    for (size_t i=0; i<4; ++i)
                        EXPECT_NEAR(second->at(i)->at(j)->at(k)->at(0),
                            (gradientPlus[i]->at(k)->at(0)-frame->getpAOepE()->at(i)->at(k)->at(0))/(2*h),2e-8);
                }
            }
            fixture.apply(state);
        }
    }
}

TEST(EndFrameContract, ImmutableGeometryEvaluationIsReusedUntilParametersChange) {
    class CountingCircle : public ContactGeometry {
    public:
        mutable size_t evaluations=0;
        size_t dimension() const override { return 1; }
        ContactGeometryEvaluation evaluate(const std::vector<double>& s) const override {
            ++evaluations; return CircleContactGeometry(1).evaluate(s);
        }
    };
    DisplacementFixture fixture;
    auto geometry=std::make_shared<CountingCircle>();
    auto support=marker(fixture.parts[0]->partFrame,"cached");
    auto frame=EndFrames::With(support,geometry,{0.2});
    fixture.parts[0]->initializeLocally(); fixture.parts[0]->postPosICIteration();
    frame->parameterIndex(24);
    const auto count=geometry->evaluations;
    frame->simUpdateAll(); frame->parameterScales(); frame->contactVelocity();
    frame->differential(frame->coordinateIndices()); frame->setParameters({0.2});
    EXPECT_EQ(geometry->evaluations,count);
    frame->setParameters({0.3}); frame->simUpdateAll();
    EXPECT_EQ(geometry->evaluations,count+1);
    EXPECT_NEAR(frame->rmem->at(0),std::cos(0.3),1e-12);
    EXPECT_THROW(frame->setParameters({}),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(frame->parameters()[0],0.3);
}

TEST(EndFrameContract, OffsetVelocityDerivativeMatchesIndependentFiniteDifferences) {
    DisplacementFixture fixture;
    auto body=fixture.parts[0]->partFrame;
    auto marker=fixture.frames[0]->getMarkerFrame();
    auto ordinary=std::dynamic_pointer_cast<EndFrameq>(marker->endFrames->at(0));
    ordinary->rmem=col({0.4,-0.3,0.2});
    auto prescribed=EndFrameqt::With(); prescribed->setMarkerFrame(marker);
    prescribed->rmem=ordinary->rmem->copy(); prescribed->prmempt=col({0.1,0.2,-0.3});
    const auto state=fixture.state();
    auto refreshVelocity=[&]() {
        body->qEdotState->calcAdotBdotCdot(); body->qEdotState->calcpAdotpE();
        prescribed->simUpdateAll();
    };
    fixture.apply(state); refreshVelocity();
    for (auto frame : std::array<std::shared_ptr<EndFrameq>,2>{ordinary,prescribed}) {
        const auto exact=frame->pvOeOpE();
        const double h=1e-6;
        for (size_t j=0; j<4; ++j) {
            auto plus=state->copy(),minus=state->copy();
            plus->at(3+j)+=h; minus->at(3+j)-=h;
            fixture.apply(plus); refreshVelocity(); const auto velocityPlus=frame->vOeO();
            fixture.apply(minus); refreshVelocity(); const auto velocityMinus=frame->vOeO();
            for (size_t k=0; k<3; ++k)
                EXPECT_NEAR(exact->at(k)->at(j),(velocityPlus->at(k)-velocityMinus->at(k))/(2*h),2e-8);
        }
        fixture.apply(state); refreshVelocity();
    }
}

TEST(FrameHierarchy, NamedFactoriesAndStateAccessThroughBasePointers) {
    auto body=PartFrame::With("body");
    EXPECT_EQ(body->name,"body");
    EXPECT_NE(body->aGeu,nullptr);
    EXPECT_NE(body->markerFrames,nullptr);
    EXPECT_EQ(AssemblyFrame::With("ground")->name,"ground");
    body->iqXState=4; body->iqEState=7;
    body->setqX(col({1,2,3})); body->setqXdot(col({4,5,6}));
    body->setqXddot(col({7,8,9})); body->setqEddot(col({1,2,3,4}));
    CartesianFrame* frame=body.get();
    SpatialContainerFrame* support=body.get();
    EXPECT_EQ(frame->iqX(),4); EXPECT_EQ(frame->iqE(),7);
    EXPECT_EQ(support->qX(),body->getqX());
    EXPECT_EQ(support->qE(),body->qEState);
    EXPECT_EQ(support->qXdot(),body->getqXdot());
    EXPECT_EQ(support->qEdot(),body->qEdotState);
    EXPECT_EQ(support->qXddot(),body->getqXddot());
    EXPECT_EQ(support->qEddot(),body->getqEddot());
    auto attached=marker(body,"attached");
    EXPECT_EQ(attached->iqX(),4); EXPECT_EQ(attached->iqE(),7);
    EXPECT_EQ(attached->qX(),support->qX());
    EXPECT_EQ(attached->qXdot(),support->qXdot());
    EXPECT_EQ(attached->qEdot(),support->qEdot());
    EXPECT_EQ(attached->qXddot(),support->qXddot());
    EXPECT_EQ(attached->qEddot(),support->qEddot());
}

TEST(FrameHierarchy, PartOrientationAndRatesRemainLinkedAcrossInitializationAndReplacement) {
    auto part=Part::With();
    auto body=part->partFrame;
    ASSERT_EQ(body->qEdotState->qE,body->qEState);
    body->simUpdateAll();
    for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j) {
        EXPECT_DOUBLE_EQ(body->aAOp()->at(i)->at(j),i==j ? 1 : 0);
        EXPECT_DOUBLE_EQ(body->aAdotOp()->at(i)->at(j),0);
    }
    body->setomeOpO(col({0.3,-0.4,0.7}));
    const auto checkDerivative=[&]() {
        ASSERT_EQ(body->qEdotState->qE,body->qEState);
        body->simUpdateAll();
        const double h=1e-6;
        auto plus=body->qEState->copy(),minus=body->qEState->copy();
        for(size_t i=0;i<4;++i) {
            plus->at(i)+=h*body->qEdotState->at(i);
            minus->at(i)-=h*body->qEdotState->at(i);
        }
        auto ep=EulerParameters<double>::With(4),em=EulerParameters<double>::With(4);
        ep->copyFrom(plus); em->copyFrom(minus); ep->calcABC(); em->calcABC();
        for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j)
            EXPECT_NEAR(body->aAdotOp()->at(i)->at(j),
                (ep->aA->at(i)->at(j)-em->aA->at(i)->at(j))/(2*h),2e-9);
    };
    const auto orientation=EulerParameters<double>::With(col({1,0,0}),0.8);
    orientation->calcABC();
    body->setaAap(orientation->aA);
    checkDerivative();
    part->qE(EulerParameters<double>::With(col({0,1,0}),-0.6));
    checkDerivative();
}

TEST(EndFrameContract, GroundCopyRejectsBodyConversionWithoutRegisteringInvalidFrames) {
    auto system=System::With();
    auto support=marker(system->asmFrame,"copyGround");
    auto frame=support->endFrames->at(0);
    const auto count=support->endFrames->size();
    EXPECT_THROW(frame->newCopyEndFrameq(),SimulationStoppingError);
    EXPECT_EQ(support->endFrames->size(),count);
    EXPECT_THROW(EndFrame::With()->newCopyEndFrameq(),SimulationStoppingError);
}

TEST(EndFrameContract, PrescribedAngularVelocityIncludesSupportAndTransformedRelativeRotation) {
    Roller r;
    r.part->setomeOpO(col({3,0,0}));
    const auto markerOrientation=EulerParameters<double>::With(col({1,0,0}),std::numbers::pi/2);
    markerOrientation->calcABC();
    const auto markerRotation=markerOrientation->aA;
    r.initialize();
    auto movingSupport=marker(r.part->partFrame,"angularMoving");
    auto groundSupport=marker(r.system->asmFrame,"angularGround");
    for(auto support : {movingSupport,groundSupport}) {
        support->aApm=markerRotation;
        support->initializeLocally(); support->initializeGlobally(); support->postInput();
    }
    auto rotation=EulerAngles<Symsptr>::With();
    rotation->at(0)=Constant::With(0); rotation->at(1)=Constant::With(0);
    rotation->at(2)=Symbolic::times(r.system->time,r.system->time);
    auto ground=EndFramet::With("rotatingGround");
    ground->setMarkerFrame(groundSupport.get()); ground->the1x2y3zBlks=rotation;
    auto moving=EndFrameqt::With("rotatingBody");
    auto ordered=EndFrameqt2::With("rotatingOrdered");
    for(auto frame : {moving,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->setMarkerFrame(movingSupport.get()); frame->the1x2y3zBlks=rotation;
    }
    for(EndFrmsptr frame : {std::static_pointer_cast<EndFrame>(ground),
        std::static_pointer_cast<EndFrame>(moving),std::static_pointer_cast<EndFrame>(ordered)}) {
        frame->initializeLocally(); frame->initializeGlobally();
        for(double t : {0.0,0.3,0.8}) {
            r.system->mbdTimeValue(t); frame->simUpdateAll();
            const auto omega=frame->omeOeO();
            EXPECT_NEAR(omega->at(0),frame->has_qX() ? 3 : 0,1e-12);
            EXPECT_NEAR(omega->at(1),-2*t,1e-12);
            EXPECT_NEAR(omega->at(2),0,1e-12);
        }
    }
}

TEST(EndFrameContract, TranslationOnlyOrderedFrameSupportsNormalLifecycle) {
    Roller r; r.initialize();
    auto frame=EndFrameqt2::With("translationOnly");
    frame->setMarkerFrame(r.roller->getMarkerFrame());
    auto zero=Constant::With(0);
    frame->rmemBlks=std::make_shared<FullColumn<Symsptr>>(
        std::initializer_list<Symsptr>{r.system->time,zero,zero});
    frame->initializeLocally(); frame->initializeGlobally();
    r.system->mbdTimeValue(0.4);
    frame->postInput(); frame->prePosIC(); frame->preStatic();
    frame->preVelIC(); frame->preAccIC();
    frame->evalpAmept(); frame->evalppAmeptpt();
    EXPECT_NEAR(frame->rOeO->at(0),0.4,1e-12);
    EXPECT_NEAR(frame->getprOeOpt()->at(0),1,1e-12);
    for(size_t i=0;i<3;++i) {
        EXPECT_NEAR(frame->omeOeO()->at(i),0,1e-12);
        for(size_t j=0;j<3;++j) {
            EXPECT_NEAR(frame->aAOe->at(i)->at(j),i==j ? 1 : 0,1e-12);
            EXPECT_NEAR(frame->getpAOept()->at(i)->at(j),0,1e-12);
            EXPECT_NEAR(frame->getppAOeptpt()->at(i)->at(j),0,1e-12);
        }
    }
}

TEST(EndFrameContract, AngularVelocityDerivativesIncludePrescribedRotation) {
    auto system=System::With(); auto part=Part::With(); system->addPart(part);
    auto body=part->partFrame;
    part->qE(EulerParameters<double>::With(col({1,2,-1}),0.6));
    body->setomeOpO(col({0.3,-0.2,0.5}));
    auto support=marker(body,"angularDerivatives");
    auto orientation=EulerParameters<double>::With(col({1,0,0}),0.7);
    orientation->calcABC(); support->aApm=orientation->aA;
    body->initializeLocally(); body->initializeGlobally(); body->postInput();
    auto rotation=EulerAngles<Symsptr>::With();
    rotation->at(0)=Symbolic::times(Constant::With(0.2),system->time);
    rotation->at(1)=Symbolic::times(system->time,system->time);
    rotation->at(2)=Symbolic::times(Constant::With(-1),system->time);
    auto prescribed=EndFrameqt::With("angularQT");
    auto ordered=EndFrameqt2::With("angularQT2");
    for(auto frame : {prescribed,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->setMarkerFrame(support.get()); frame->the1x2y3zBlks=rotation;
        frame->initializeLocally(); frame->initializeGlobally();
    }
    const auto original=body->qEState->copy(),rates=body->qEdotState->copy();
    const double h=1e-6;
    for(auto frame : std::array<std::shared_ptr<EndFrameq>,3>{
        std::dynamic_pointer_cast<EndFrameq>(support->endFrames->at(0)),prescribed,
        ordered}) {
        for(double t : {0.0,0.4,1.1}) {
            SCOPED_TRACE(frame->name);
            SCOPED_TRACE(t);
            system->mbdTimeValue(t); frame->simUpdateAll();
            const auto dq=frame->pomeOeOpE(),dv=frame->pomeOeOpEdot();
            for(size_t j=0;j<4;++j) {
                auto plus=original->copy(),minus=original->copy();
                plus->at(j)+=h; minus->at(j)-=h;
                body->setqE(plus); body->postPosICIteration(); frame->simUpdateAll();
                const auto wp=frame->omeOeO();
                body->setqE(minus); body->postPosICIteration(); frame->simUpdateAll();
                const auto wm=frame->omeOeO();
                for(size_t i=0;i<3;++i)
                    EXPECT_NEAR(dq->at(i)->at(j),(wp->at(i)-wm->at(i))/(2*h),2e-8);
                body->setqE(original);
                body->qEdotState->at(j)=rates->at(j)+h;
                body->postPosICIteration(); frame->simUpdateAll(); const auto vp=frame->omeOeO();
                body->qEdotState->at(j)=rates->at(j)-h;
                body->postPosICIteration(); frame->simUpdateAll(); const auto vm=frame->omeOeO();
                for(size_t i=0;i<3;++i)
                    EXPECT_NEAR(dv->at(i)->at(j),(vp->at(i)-vm->at(i))/(2*h),2e-8);
                body->qEdotState->at(j)=rates->at(j);
                body->postPosICIteration(); frame->simUpdateAll();
            }
        }
    }
}

TEST(EndFrameContract, RejectedJointConnectionsPreserveEndpointsAndRegistration) {
    Roller r; r.initialize();
    auto moving=r.roller->getMarkerFrame(),ground=r.track->getMarkerFrame();
    auto ordinary=moving->endFrames->at(0),fixed=ground->endFrames->at(0);
    std::vector<std::shared_ptr<JointIJ>> joints{
        ScrewJoint::With(),ConstantVelocityJoint::With(),RackPinJoint::With()};
    const std::vector<std::pair<EndFrmsptr,EndFrmsptr>> invalid{
        {ordinary,fixed},{fixed,ordinary},{ordinary,r.roller},{r.roller,ordinary},
        {ordinary,nullptr},{nullptr,ordinary},{ordinary,EndFrame::With()}};
    for(auto joint : joints) {
        const auto checkRejected=[&]() {
            const auto originalI=joint->geteFrmI(),originalJ=joint->geteFrmJ();
            const auto movingCount=moving->endFrames->size(),groundCount=ground->endFrames->size();
            for(const auto& pair : invalid) {
                EXPECT_THROW(joint->connectsItoJ(pair.first,pair.second),SimulationStoppingError);
                EXPECT_EQ(joint->geteFrmI(),originalI); EXPECT_EQ(joint->geteFrmJ(),originalJ);
                EXPECT_EQ(moving->endFrames->size(),movingCount);
                EXPECT_EQ(ground->endFrames->size(),groundCount);
            }
        };
        checkRejected();
        joint->connectsItoJ(ordinary,ordinary);
        ASSERT_TRUE(joint->geteFrmI()); ASSERT_TRUE(joint->geteFrmJ());
        EXPECT_NE(joint->geteFrmI(),ordinary); EXPECT_NE(joint->geteFrmJ(),ordinary);
        checkRejected();
    }
}

TEST(FrameHierarchy, MarkerDerivativeMethodsThroughBasePointerMatchFiniteDifferences) {
    DisplacementFixture fixture;
    auto part=fixture.parts[0]; auto body=part->partFrame;
    MkrFrmsptr support=marker(body,"baseDerivativeAccess");
    support->rpmp=col({0.3,-0.4,0.7});
    auto orientation=EulerParameters<double>::With(col({0,1,0}),0.8);
    orientation->calcABC(); support->aApm=orientation->aA;
    support->initializeLocally(); support->initializeGlobally(); part->postPosICIteration();
    const auto dp=support->prOmOpE(); const auto da=support->pAOmpE();
    const auto original=body->qEState->copy(); const double h=1e-6;
    for(size_t j=0;j<4;++j) {
        auto plus=original->copy(),minus=original->copy(); plus->at(j)+=h; minus->at(j)-=h;
        body->setqE(plus); part->postPosICIteration();
        const auto rp=support->rOmO; const auto ap=support->aAOm;
        body->setqE(minus); part->postPosICIteration();
        for(size_t i=0;i<3;++i) {
            EXPECT_NEAR(dp->at(i)->at(j),(rp->at(i)-support->rOmO->at(i))/(2*h),2e-8);
            for(size_t k=0;k<3;++k)
                EXPECT_NEAR(da->at(j)->at(i)->at(k),(ap->at(i)->at(k)-support->aAOm->at(i)->at(k))/(2*h),2e-8);
        }
    }
    body->setqE(original); part->postPosICIteration();
}

TEST(FrameHierarchy, StationarySupportHasZeroLinearAndAngularMotion) {
    auto ground=AssemblyFrame::With("ground");
    auto attached=marker(ground,"offset"); attached->rpmp=col({1,2,3});
    auto endpoint=attached->endFrames->at(0); endpoint->rmem=col({4,5,6});
    SpatialContainerFrame* support=ground.get();
    for(auto value : {support->vOpO(),support->aOpO(),support->omeOpO(),support->alpOpO(),
                      attached->vOmO(),attached->aOmO(),attached->omeOmO(),
                      endpoint->vOeO(),endpoint->aOeO(),endpoint->omeOeO()})
        for(size_t i=0;i<3;++i) EXPECT_DOUBLE_EQ(value->at(i),0);
    for(auto value : {support->aAdotOp(),support->aAddotOp()})
        for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j) EXPECT_DOUBLE_EQ(value->at(i)->at(j),0);
}

TEST(FrameHierarchy, OutputRestorationRefreshesParentsBeforeAllEndpointSpecializations) {
    auto system=System::With(); auto part=Part::With(); system->addPart(part);
    auto body=part->partFrame;
    auto moving=marker(body,"restoredMoving"),ground=marker(system->asmFrame,"restoredGround");
    moving->rpmp=col({1,0,0});
    auto ordinary=moving->endFrames->at(0); ordinary->rmem=col({2,0,0});
    auto contact=EndFrames::With(moving,std::make_shared<CircleContactGeometry>(1),{0});
    auto groundContact=EndFrames::With(ground,std::make_shared<CircleContactGeometry>(1),{0});
    auto zero=Constant::With(0);
    auto squared=Symbolic::times(system->time,system->time);
    auto translation=std::make_shared<FullColumn<Symsptr>>(
        std::initializer_list<Symsptr>{squared,zero,zero});
    auto rotation=EulerAngles<Symsptr>::With();
    rotation->at(0)=zero; rotation->at(1)=zero; rotation->at(2)=squared;
    auto prescribed=EndFrameqt::With("restoredQT");
    auto ordered=EndFrameqt2::With("restoredQT2");
    for(auto frame : {prescribed,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->rmemBlks=translation; frame->the1x2y3zBlks=rotation;
        moving->addEndFrame(frame);
    }
    auto stationary=EndFramet::With("restoredT");
    stationary->rmemBlks=translation; stationary->the1x2y3zBlks=rotation;
    ground->addEndFrame(stationary);
    const std::array<std::shared_ptr<SpatialContainerFrame>,2> supports{system->asmFrame,body};
    for(auto support : supports) {
        support->initializeLocally(); support->initializeGlobally(); support->postInput();
    }
    body->iqXState=0; body->iqEState=3; body->aGeu->iG=9;
    contact->parameterIndex(7); groundContact->parameterIndex(8);
    auto output=FullColumn<double>::With(10,0),restored=FullColumn<double>::With(10,0);
    auto outputRate=FullColumn<double>::With(10,0),restoredRate=FullColumn<double>::With(10,0);
    output->at(0)=3; output->at(6)=1;
    const double halfAngle=std::numbers::pi/4;
    restored->at(0)=7; restored->at(1)=2;
    restored->at(5)=std::sin(halfAngle); restored->at(6)=std::cos(halfAngle);
    restored->at(8)=std::numbers::pi/2;
    restoredRate->at(0)=1; restoredRate->at(1)=2;
    restoredRate->at(5)=1.5*std::cos(halfAngle); restoredRate->at(6)=-1.5*std::sin(halfAngle);
    for(auto support : supports) { support->setpqsumu(output); support->setpqsumudot(outputRate); }
    system->mbdTimeValue(0.5);
    for(auto support : supports) support->preDynOutput();
    for(auto support : supports) { support->setpqsumu(restored); support->setpqsumudot(restoredRate); }
    system->mbdTimeValue(2);
    for(auto support : supports) support->postDynOutput();
    EXPECT_NEAR(body->aAOp()->at(1)->at(0),1,1e-12);
    EXPECT_NEAR(body->aAdotOp()->at(0)->at(0),-3,1e-12);
    EXPECT_NEAR(moving->rOmO->at(0),7,1e-12); EXPECT_NEAR(moving->rOmO->at(1),3,1e-12);
    EXPECT_NEAR(ordinary->rOeO->at(0),7,1e-12); EXPECT_NEAR(ordinary->rOeO->at(1),5,1e-12);
    EXPECT_NEAR(ordinary->vOeO()->at(0),-8,1e-12); EXPECT_NEAR(ordinary->vOeO()->at(1),2,1e-12);
    EXPECT_NEAR(contact->rOeO->at(0),7,1e-12); EXPECT_NEAR(contact->rOeO->at(1),4,1e-12);
    EXPECT_NEAR(groundContact->rOeO->at(0),0,1e-12); EXPECT_NEAR(groundContact->rOeO->at(1),1,1e-12);
    for(auto frame : {prescribed,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        EXPECT_NEAR(frame->rOeO->at(0),7,1e-12); EXPECT_NEAR(frame->rOeO->at(1),7,1e-12);
        EXPECT_NEAR(frame->getprOeOpt()->at(0),0,1e-12); EXPECT_NEAR(frame->getprOeOpt()->at(1),4,1e-12);
        EXPECT_NEAR(frame->aAOe->at(0)->at(0),-std::sin(4.0),1e-12);
        EXPECT_NEAR(frame->omeOeO()->at(2),7,1e-12);
    }
    EXPECT_NEAR(stationary->rOeO->at(0),4,1e-12);
    EXPECT_NEAR(stationary->getprOeOpt()->at(0),4,1e-12);
    EXPECT_NEAR(stationary->aAOe->at(0)->at(0),std::cos(4.0),1e-12);
    EXPECT_NEAR(stationary->omeOeO()->at(2),4,1e-12);
}

TEST(EndFrameContract, ContactICPreparationRefreshesGeometryAfterBookkeeping) {
    auto system=System::With(); auto part=Part::With(); system->addPart(part);
    auto body=part->partFrame; body->setqX(col({2,3,0}));
    auto moving=marker(body,"icMoving"),ground=marker(system->asmFrame,"icGround");
    auto contact=EndFrames::With(moving,std::make_shared<CircleContactGeometry>(1),{0});
    auto fixed=EndFrames::With(ground,std::make_shared<CircleContactGeometry>(1),{0});
    const std::array<std::shared_ptr<SpatialContainerFrame>,2> supports{body,system->asmFrame};
    for(auto support : supports) {
        support->initializeLocally(); support->initializeGlobally(); support->postInput();
    }
    const std::array<void(Item::*)(),4> hooks{&Item::prePosIC,&Item::prePosKine,&Item::preStatic,&Item::preAccIC};
    for(size_t hook=0;hook<hooks.size();++hook) {
        const double s=0.3+0.2*hook;
        for(auto frame : {contact,fixed}) {
            frame->setParameters({s}); frame->setParameterRates({5}); frame->setParameterAccelerations({9});
            frame->parameterIndex(7);
        }
        for(auto support : supports) (support.get()->*hooks[hook])();
        for(auto frame : {contact,fixed}) {
            EXPECT_NEAR(frame->rmem->at(0),std::cos(s),1e-12);
            EXPECT_NEAR(frame->rmem->at(1),std::sin(s),1e-12);
            EXPECT_NEAR(frame->rOeO->at(0),(frame->has_qX() ? 2 : 0)+std::cos(s),1e-12);
            EXPECT_NEAR(frame->rOeO->at(1),(frame->has_qX() ? 3 : 0)+std::sin(s),1e-12);
            EXPECT_NEAR(frame->ieO()->at(0),-std::sin(s),1e-12);
            EXPECT_NEAR(frame->ieO()->at(1),std::cos(s),1e-12);
            EXPECT_EQ(frame->parameterIndex(),hook==3 ? 7 : SIZE_MAX);
            EXPECT_DOUBLE_EQ(frame->parameterRates()[0],hook==2 ? 0 : 5);
            EXPECT_DOUBLE_EQ(frame->parameterAccelerations()[0],hook==3 ? 0 : 9);
        }
        const auto derivative=contact->getprOeOpE();
        EXPECT_NEAR(derivative->at(0)->at(3),2*std::cos(s),1e-12);
        EXPECT_NEAR(derivative->at(1)->at(3),2*std::sin(s),1e-12);
    }
}

TEST(DisplacementContract, OrdinaryZeroHessiansHaveCoordinateBlockDimensions) {
    DisplacementFixture fixture;
    auto i=fixture.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=fixture.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto groundMarker=marker(fixture.system->asmFrame,"fixedDisplacementEnd");
    auto fixed=groundMarker->endFrames->at(0);
    fixture.system->asmFrame->initializeLocally();
    fixture.system->asmFrame->initializeGlobally();
    fixture.system->asmFrame->postPosICIteration();
    struct Block {
        FMatFColDsptr (KinematicVectorIeJe::*get)();
        size_t rows, columns;
        bool usesI, usesJ;
    };
    const Block blocks[]={
        {&KinematicVectorIeJe::getppVectorpXIpXI,3,3,true,false},
        {&KinematicVectorIeJe::getppVectorpXIpEI,3,4,true,false},
        {&KinematicVectorIeJe::getppVectorpXIpXJ,3,3,true,true},
        {&KinematicVectorIeJe::getppVectorpXIpEJ,3,4,true,true},
        {&KinematicVectorIeJe::getppVectorpEIpXJ,4,3,true,true},
        {&KinematicVectorIeJe::getppVectorpEIpEJ,4,4,true,true},
        {&KinematicVectorIeJe::getppVectorpXJpXJ,3,3,false,true},
        {&KinematicVectorIeJe::getppVectorpXJpEJ,3,4,false,true}
    };
    for (const auto& pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        std::shared_ptr<KinematicVectorIeJe> displacement=DispIeJeO::With(pair.first,pair.second);
        displacement->initializeGlobally(); displacement->simUpdateAll();
        for (const auto& block : blocks) {
            const auto tensor=(displacement.get()->*block.get)();
            if ((block.usesI && !pair.first->has_qX()) || (block.usesJ && !pair.second->has_qX())) {
                EXPECT_EQ(tensor,nullptr);
                continue;
            }
            ASSERT_TRUE(tensor);
            EXPECT_EQ(tensor->nrow(),block.rows); EXPECT_EQ(tensor->ncol(),block.columns);
            for(size_t row=0;row<block.rows;++row) for(size_t column=0;column<block.columns;++column) {
                const auto value=tensor->at(row)->at(column);
                ASSERT_TRUE(value); ASSERT_EQ(value->size(),3);
                for(size_t axis=0;axis<3;++axis) EXPECT_DOUBLE_EQ(value->at(axis),0);
            }
        }
        // The absent rotational blocks follow the fixed-frame nullptr convention.
        if (!pair.first->has_qX()) EXPECT_EQ(displacement->getppVectorpEIpEI(),nullptr);
        if (!pair.second->has_qX()) EXPECT_EQ(displacement->getppVectorpEJpEJ(),nullptr);
    }
    // Every tensor entry owns its zero vector; callers cannot mutate other entries.
    auto displacement=DispIeJeO::With(i,j);
    auto tensor=displacement->getppVectorpEIpEJ();
    tensor->at(0)->at(0)->atiput(0,1);
    EXPECT_DOUBLE_EQ(tensor->at(0)->at(1)->at(0),0);
    EXPECT_DOUBLE_EQ(displacement->getppVectorpEIpEJ()->at(0)->at(0)->at(0),0);
}

TEST(DisplacementContract, OrdinaryTimeDerivativesAreZeroThroughComponentInterface) {
    DisplacementFixture fixture;
    auto movingI=fixture.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto movingJ=fixture.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto groundMarker=marker(fixture.system->asmFrame,"fixedTimeDerivativeEnd");
    auto fixed=groundMarker->endFrames->at(0);
    for(const auto& pair : {std::pair{movingI,movingJ},std::pair{fixed,movingJ},std::pair{movingI,fixed}}) {
        for(size_t axis=0;axis<3;++axis) {
            auto component=DispCompiIeJeO::With(pair.first,pair.second,axis);
            auto displacement=component->dispIeJeO;
            displacement->initializeGlobally(); displacement->simUpdateAll();
            EXPECT_DOUBLE_EQ(component->pvaluept(),0);
            EXPECT_DOUBLE_EQ(component->ppvalueptpt(),0);
            const auto checkZero=[](FMatDsptr matrix,size_t columns,bool present) {
                if(!present) { EXPECT_EQ(matrix,nullptr); return; }
                ASSERT_TRUE(matrix);
                ASSERT_EQ(matrix->nrow(),3); ASSERT_EQ(matrix->ncol(),columns);
                for(size_t i=0;i<3;++i) for(size_t j=0;j<columns;++j)
                    EXPECT_DOUBLE_EQ(matrix->at(i)->at(j),0);
            };
            const bool hasI=pair.first->has_qX(),hasJ=pair.second->has_qX();
            checkZero(displacement->getppVectorpXIpt(),3,hasI);
            checkZero(displacement->getppVectorpEIpt(),4,hasI);
            checkZero(displacement->getppVectorpXJpt(),3,hasJ);
            checkZero(displacement->getppVectorpEJpt(),4,hasJ);
            const auto checkRow=[](FRowDsptr row,size_t columns) {
                ASSERT_TRUE(row); ASSERT_EQ(row->size(),columns);
                for(size_t i=0;i<columns;++i) EXPECT_DOUBLE_EQ(row->at(i),0);
            };
            if(hasI) { checkRow(component->ppvaluepXIpt(),3); checkRow(component->ppvaluepEIpt(),4); }
            if(hasJ) { checkRow(component->ppvaluepXJpt(),3); checkRow(component->ppvaluepEJpt(),4); }
        }
    }
}

TEST(DisplacementContract, DirectFactoriesRejectIncompatibleFrameSpecializations) {
    DisplacementFixture fixture;
    auto q=fixture.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto groundMarker=marker(fixture.system->asmFrame,"factoryGround");
    auto fixed=groundMarker->endFrames->at(0);
    auto t=EndFramet::With("factoryT"); t->setMarkerFrame(groundMarker.get());
    auto qt=EndFrameqt::With("factoryQT"); qt->setMarkerFrame(q->getMarkerFrame());
    auto stationaryContact=EndFrames::With(groundMarker,std::make_shared<CircleContactGeometry>(1),{0});
    const std::vector<EndFrmsptr> frames={fixed,q,t,qt,fixture.frames[0],stationaryContact};
    auto checkFactory=[&](auto factory,EndFrmsptr expectedI,EndFrmsptr expectedJ) {
        for(auto i : frames) for(auto j : frames) {
            if(i==expectedI && j==expectedJ) EXPECT_NO_THROW(factory(i,j));
            else EXPECT_THROW(factory(i,j),SimulationStoppingError);
        }
        EXPECT_THROW(factory(nullptr,expectedJ),SimulationStoppingError);
        EXPECT_THROW(factory(expectedI,nullptr),SimulationStoppingError);
    };
    checkFactory(&DispIeJeqO::With,fixed,q);
    checkFactory(&DispIeqJeO::With,q,fixed);
    checkFactory(&DispIeqJeqO::With,q,q);
    checkFactory(&DispIetJeqO::With,t,q);
    checkFactory(&DispIeqtJeqO::With,qt,q);
    EXPECT_THROW(DispIeJeO::With(nullptr,q),SimulationStoppingError);
    EXPECT_THROW(DispIeJeO::With(q,nullptr),SimulationStoppingError);
}

TEST(DisplacementContract, PrescribedTimeDerivativesRefreshAtEveryUpdate) {
    Roller r; r.initialize();
    auto zero=Constant::With(0);
    auto time=r.system->time;
    auto cubed=Symbolic::times(Symbolic::times(time,time),time);
    auto translation=std::make_shared<FullColumn<Symsptr>>(
        std::initializer_list<Symsptr>{cubed,zero,zero});
    auto stationary=EndFramet::With("stationary");
    stationary->setMarkerFrame(r.track->getMarkerFrame());
    auto moving=EndFrameqt::With("moving");
    moving->setMarkerFrame(r.roller->getMarkerFrame());
    auto ordered=EndFrameqt2::With("ordered");
    ordered->setMarkerFrame(r.roller->getMarkerFrame());
    stationary->rmemBlks=translation;
    moving->rmemBlks=translation;
    ordered->rmemBlks=translation;
    auto j=r.roller->getMarkerFrame()->endFrames->at(0);
    for(EndFrmsptr frame : {std::static_pointer_cast<EndFrame>(stationary),
                           std::static_pointer_cast<EndFrame>(moving),
                           std::static_pointer_cast<EndFrame>(ordered)}) {
        frame->initializeLocally(); frame->initializeGlobally();
        auto displacement=DispIeJeO::With(frame,j);
        displacement->initializeGlobally();
        for(double t : {0.25,0.7,1.1}) {
            SCOPED_TRACE(t);
            SCOPED_TRACE(frame->name);
            r.system->mbdTimeValue(t);
            frame->simUpdateAll();
            if(t==0.25) {
                // Derivatives must be available even before the IC hooks.
                displacement->simUpdateAll();
            } else if(t==0.7) displacement->preDynOutput();
            else displacement->postDynCorrectorIteration();
            const auto velocity=displacement->getpVectorpt();
            const auto acceleration=displacement->getppVectorptpt();
            ASSERT_TRUE(velocity); ASSERT_TRUE(acceleration);
            for(size_t axis=0;axis<3;++axis) {
                EXPECT_NEAR(velocity->at(axis),axis==0 ? -3*t*t : 0,1e-12);
                EXPECT_NEAR(acceleration->at(axis),axis==0 ? -6*t : 0,1e-12);
            }
            if(frame->has_qX()) {
                // At the identity quaternion, d(A*[1,0,0])/dE has
                // nonzero entries (x,w)=2, (y,z)=2, (z,y)=-2.
                const auto mixed=displacement->getppVectorpEIpt();
                ASSERT_TRUE(mixed);
                for(size_t axis=0;axis<3;++axis) for(size_t e=0;e<4;++e) {
                    const double expected=(axis==0 && e==3) || (axis==1 && e==2)
                        ? -6*t*t : (axis==2 && e==1) ? 6*t*t : 0;
                    EXPECT_NEAR(mixed->at(axis)->at(e),expected,1e-12);
                }
            }
            if(t==0.25) {
                displacement->preVelIC();
                displacement->preAccIC();
            }
        }
    }
}

TEST(EndFrameContract, PrescribedFramesRefreshAnalyticTimeDerivativesAtEveryUpdate) {
    Roller r; r.initialize();
    auto zero=Constant::With(0);
    auto squared=Symbolic::times(r.system->time,r.system->time);
    auto cubed=Symbolic::times(Symbolic::times(r.system->time,r.system->time),r.system->time);
    auto translation=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{cubed,zero,zero});
    auto rotation=EulerAngles<Symsptr>::With();
    rotation->at(0)=zero; rotation->at(1)=zero; rotation->at(2)=squared;
    auto stationary=EndFramet::With("stationary");
    stationary->setMarkerFrame(r.track->getMarkerFrame());
    stationary->rmemBlks=translation; stationary->the1x2y3zBlks=rotation;
    auto moving=EndFrameqt::With("moving");
    auto ordered=EndFrameqt2::With("ordered");
    for(auto frame : {moving,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->setMarkerFrame(r.roller->getMarkerFrame());
        frame->rmemBlks=translation; frame->the1x2y3zBlks=rotation;
    }
    for(EndFrmsptr frame : {std::static_pointer_cast<EndFrame>(stationary),
                           std::static_pointer_cast<EndFrame>(moving),std::static_pointer_cast<EndFrame>(ordered)}) {
        frame->initializeLocally(); frame->initializeGlobally();
        for(double t : {0.25,0.7,1.1}) {
            SCOPED_TRACE(t);
            r.system->mbdTimeValue(t);
            if(t==0.25) frame->preAccIC();
            else if(t==0.7) frame->preDynOutput();
            else frame->postDynCorrectorIteration();
            const double angle=t*t, speed=2*t;
            EXPECT_NEAR(frame->rOeO->at(0),t*t*t,1e-12);
            EXPECT_NEAR(frame->getprOeOpt()->at(0),3*t*t,1e-12);
            EXPECT_NEAR(frame->getpprOeOptpt()->at(0),6*t,1e-12);
            EXPECT_NEAR(frame->aAOe->at(0)->at(0),std::cos(angle),1e-12);
            EXPECT_NEAR(frame->getpAOept()->at(0)->at(0),-std::sin(angle)*speed,1e-12);
            EXPECT_NEAR(frame->getppAOeptpt()->at(0)->at(0),
                        -std::cos(angle)*speed*speed-2*std::sin(angle),1e-12);
        }
    }
    // Check mixed body/time derivatives independently by perturbing quaternion coordinates.
    auto body=r.part->partFrame;
    const auto original=body->qE()->copy();
    const auto mixedTranslation=moving->getpprOeOpEpt()->copy();
    auto mixedRotation=std::make_shared<FullColumn<FMatDsptr>>(4);
    for(size_t j=0;j<4;++j) mixedRotation->at(j)=moving->getppAOepEpt()->at(j)->copy();
    const double h=1e-6;
    for(size_t j=0;j<4;++j) {
        auto plus=original->copy(),minus=original->copy(); plus->at(j)+=h; minus->at(j)-=h;
        body->setqE(plus); r.part->postPosICIteration(); moving->simUpdateAll();
        auto vp=moving->getprOeOpt(); auto ap=moving->getpAOept();
        body->setqE(minus); r.part->postPosICIteration(); moving->simUpdateAll();
        auto vm=moving->getprOeOpt(); auto am=moving->getpAOept();
        for(size_t i=0;i<3;++i) {
            EXPECT_NEAR(mixedTranslation->at(i)->at(j),(vp->at(i)-vm->at(i))/(2*h),2e-8);
            for(size_t k=0;k<3;++k)
                EXPECT_NEAR(mixedRotation->at(j)->at(i)->at(k),
                            (ap->at(i)->at(k)-am->at(i)->at(k))/(2*h),2e-8);
        }
    }
    body->setqE(original); r.part->postPosICIteration();
}

TEST(LocalDisplacementContract, FactoriesDefaultKAndRejectIncompatibleSpecializations) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto ground=marker(f.system->asmFrame,"localFactoryGround");
    auto fixed=ground->endFrames->at(0);
    auto t=EndFramet::With("t"); t->setMarkerFrame(ground.get());
    auto qt=EndFrameqt::With("qt"); qt->setMarkerFrame(i->getMarkerFrame());
    EXPECT_EQ(DispIeqJeqKeq::With(i,j)->geteFrmK(),i);
    EXPECT_EQ(DispIeqJeKeq::With(i,fixed)->geteFrmK(),i);
    EXPECT_EQ(DispIeJeqKe::With(fixed,j)->geteFrmK(),fixed);
    EXPECT_EQ(DispIetJeqKet::With(t,j)->geteFrmK(),t);
    EXPECT_EQ(DispIeqtJeqKeqt::With(qt,j)->geteFrmK(),qt);
    EXPECT_EQ(DispIeqJeqKe::With(i,j,fixed)->geteFrmK(),fixed);
    EXPECT_EQ(DispIeqJeKe::With(i,fixed,fixed)->geteFrmK(),fixed);
    EXPECT_EQ(DispIeJeKe::With(i,j,nullptr)->geteFrmK(),i);
    EXPECT_THROW(DispIeJeKe::With(nullptr,j,i),SimulationStoppingError);
    EXPECT_THROW(DispIeJeKe::With(i,nullptr,i),SimulationStoppingError);
    EXPECT_THROW(DispIeJeKe::With(fixed,j,i),SimulationStoppingError);
    EXPECT_THROW(DispIeJeKe::With(i,j,t),SimulationStoppingError);
    EXPECT_THROW(DispIeJeKe::With(qt,j,fixed),SimulationStoppingError);
    EXPECT_THROW(DispIeJeKe::With(t,j,fixed),SimulationStoppingError);
    EXPECT_THROW(DispIeqJeqKeq::With(fixed,j),SimulationStoppingError);
    EXPECT_THROW(DispIeqJeqKeq::With(i,j,fixed),SimulationStoppingError);
    EXPECT_THROW(DispIeJeqKe::With(i,j),SimulationStoppingError);
    EXPECT_THROW(DispIeqJeKe::With(i,fixed),SimulationStoppingError);
    EXPECT_THROW(DispIeqJeqKeq::With(f.frames[0],f.frames[1]),SimulationStoppingError);
}

TEST(LocalDisplacementContract, ComponentDerivativesMatchFiniteDifferencesForOrdinaryAndParameterizedFrames) {
    DisplacementFixture f;
    const auto state=f.state();
    const std::array<FRowDsptr (KinematicIeJe::*)(),4> first={
        &KinematicIeJe::pvaluepXI,&KinematicIeJe::pvaluepEI,
        &KinematicIeJe::pvaluepXJ,&KinematicIeJe::pvaluepEJ};
    struct Block { size_t a,b; FMatDsptr (KinematicIeJe::*get)(); };
    const Block second[]={
        {0,0,&KinematicIeJe::ppvaluepXIpXI},{0,1,&KinematicIeJe::ppvaluepXIpEI},
        {0,2,&KinematicIeJe::ppvaluepXIpXJ},{0,3,&KinematicIeJe::ppvaluepXIpEJ},
        {1,1,&KinematicIeJe::ppvaluepEIpEI},{1,2,&KinematicIeJe::ppvaluepEIpXJ},
        {1,3,&KinematicIeJe::ppvaluepEIpEJ},{2,2,&KinematicIeJe::ppvaluepXJpXJ},
        {2,3,&KinematicIeJe::ppvaluepXJpEJ},{3,3,&KinematicIeJe::ppvaluepEJpEJ}};
    const size_t starts[]={0,3,7,10}, sizes[]={3,4,3,4};
    const double h=1e-6; // Central differences of values and gradients, in double precision.
    for(bool parameterized : {false,true}) for(size_t axis=0;axis<3;++axis) {
        SCOPED_TRACE(parameterized);
        SCOPED_TRACE(axis);
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto c=DispCompiIeJeIe::With(i,j,axis);
        c->dispIeJeIe->initializeGlobally(); c->dispIeJeIe->simUpdateAll();
        if(parameterized) c->dispIeJeIe->useEquationNumbers();
        std::vector<double> gradient(14);
        std::vector<std::vector<double>> hessian(14,std::vector<double>(14));
        auto readGradient=[&]() {
            std::vector<double> result;
            for(auto get : first) {
                auto row=(c.get()->*get)();
                for(size_t n=0;n<row->size();++n) result.push_back(row->at(n));
            }
            return result;
        };
        gradient=readGradient();
        for(const auto& b : second) {
            auto matrix=(c.get()->*b.get)();
            ASSERT_TRUE(matrix);
            ASSERT_EQ(matrix->nrow(),sizes[b.a]); ASSERT_EQ(matrix->ncol(),sizes[b.b]);
            for(size_t r=0;r<sizes[b.a];++r) for(size_t s=0;s<sizes[b.b];++s) {
                hessian[starts[b.a]+r][starts[b.b]+s]=matrix->at(r)->at(s);
                hessian[starts[b.b]+s][starts[b.a]+r]=matrix->at(r)->at(s);
            }
        }
        for(size_t q=0;q<14;++q) {
            SCOPED_TRACE(q);
            auto plus=state->copy(),minus=state->copy(); plus->at(q)+=h; minus->at(q)-=h;
            f.apply(plus); c->dispIeJeIe->simUpdateAll();
            auto plusValue=c->value(); auto plusGradient=readGradient();
            f.apply(minus); c->dispIeJeIe->simUpdateAll();
            EXPECT_NEAR(gradient[q],(plusValue-c->value())/(2*h),2e-8);
            auto minusGradient=readGradient();
            for(size_t r=0;r<14;++r)
                EXPECT_NEAR(hessian[r][q],(plusGradient[r]-minusGradient[r])/(2*h),2e-7);
        }
        f.apply(state); c->dispIeJeIe->simUpdateAll();
        EXPECT_DOUBLE_EQ(c->pvaluept(),0); EXPECT_DOUBLE_EQ(c->ppvalueptpt(),0);
        EXPECT_DOUBLE_EQ(c->ppvaluepXIpt()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(c->ppvaluepEIpt()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(c->ppvaluepXJpt()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(c->ppvaluepEJpt()->maxMagnitude(),0);
    }
}

TEST(LocalDisplacementContract, PrescribedTranslationAndRotationRefreshAtEveryUpdate) {
    DisplacementFixture f;
    for(size_t n=0;n<2;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({2.0*n,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
        f.parts[n]->postPosICIteration();
    }
    auto ground=marker(f.system->asmFrame,"prescribedLocalGround");
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->postPosICIteration();
    auto fixed=EndFramet::With("fixedT"); fixed->setMarkerFrame(ground.get());
    auto moving=EndFrameqt::With("movingT"); moving->setMarkerFrame(f.frames[0]->getMarkerFrame());
    auto ordered=EndFrameqt2::With("orderedT"); ordered->setMarkerFrame(f.frames[0]->getMarkerFrame());
    auto zero=Constant::With(0); auto time=f.system->time;
    auto cube=Symbolic::times(Symbolic::times(time,time),time);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    for(EndFrmsptr i : {std::static_pointer_cast<EndFrame>(fixed),
                       std::static_pointer_cast<EndFrame>(moving),std::static_pointer_cast<EndFrame>(ordered)}) {
        auto translation=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{cube,zero,zero});
        auto angles=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,time});
        if(auto frame=std::dynamic_pointer_cast<EndFrameqt>(i)) {
            frame->rmemBlks=translation; frame->the1x2y3zBlks=angles;
            if(std::dynamic_pointer_cast<EndFrameqt2>(i))
                frame->the1x2y3zBlks=EulerAngles<Symsptr>::With(angles);
        } else { fixed->rmemBlks=translation; fixed->the1x2y3zBlks=angles; }
        i->initializeLocally(); i->initializeGlobally();
        auto d=DispIeJeKe::With(i,j,i); d->initializeGlobally();
        for(double t : {0.25,0.7,1.1}) {
            SCOPED_TRACE(i->name);
            SCOPED_TRACE(t);
            auto update=[&](double value) { f.system->mbdTimeValue(value); i->simUpdateAll(); d->simUpdateAll(); };
            f.system->mbdTimeValue(t); i->simUpdateAll();
            if(t==0.25) d->simUpdateAll(); // Before either IC hook.
            else if(t==0.7) d->preDynOutput();
            else d->postDynCorrectorIteration();
            const double distance=2-t*t*t,c=std::cos(t),s=std::sin(t);
            auto v=d->getVector(),vt=d->getpVectorpt(),vtt=d->getppVectorptpt();
            ASSERT_TRUE(vt); ASSERT_TRUE(vtt);
            EXPECT_NEAR(v->at(0),distance*c,1e-12); EXPECT_NEAR(v->at(1),-distance*s,1e-12);
            EXPECT_NEAR(vt->at(0),-3*t*t*c-distance*s,1e-12);
            EXPECT_NEAR(vt->at(1),3*t*t*s-distance*c,1e-12);
            EXPECT_NEAR(vtt->at(0),-6*t*c+6*t*t*s-distance*c,1e-12);
            EXPECT_NEAR(vtt->at(1),6*t*s+6*t*t*c+distance*s,1e-12);
            EXPECT_NEAR(vt->at(2),0,1e-12); EXPECT_NEAR(vtt->at(2),0,1e-12);
            struct Mixed { FMatDsptr (KinematicVectorIeJe::*first)(); FMatDsptr (KinematicVectorIeJe::*mixed)(); };
            std::vector<Mixed> blocks={
                {&KinematicVectorIeJe::getpVectorpXJ,&KinematicVectorIeJe::getppVectorpXJpt},
                {&KinematicVectorIeJe::getpVectorpEJ,&KinematicVectorIeJe::getppVectorpEJpt}};
            if(i->has_qX()) {
                blocks.push_back({&KinematicVectorIeJe::getpVectorpXI,&KinematicVectorIeJe::getppVectorpXIpt});
                blocks.push_back({&KinematicVectorIeJe::getpVectorpEI,&KinematicVectorIeJe::getppVectorpEIpt});
                blocks.push_back({&KinematicVectorIeJe::getpVectorpEK,&KinematicVectorIeJe::getppVectorpEKpt});
            }
            for(const auto& b : blocks) {
                update(t); auto exact=(d.get()->*b.mixed)()->copy();
                const double h=1e-6;
                update(t+h); auto plus=(d.get()->*b.first)()->copy();
                update(t-h); auto minus=(d.get()->*b.first)();
                for(size_t r=0;r<3;++r) for(size_t q=0;q<exact->ncol();++q)
                    EXPECT_NEAR(exact->at(r)->at(q),(plus->at(r)->at(q)-minus->at(r)->at(q))/(2*h),2e-8);
            }
            update(t);
            d->preVelIC(); d->preAccIC();
            EXPECT_NEAR(d->getpVectorpt()->at(0),-3*t*t*c-distance*s,1e-12);
        }
    }
}

TEST(LocalDisplacementContract, ComponentReportsDefaultAndExplicitReferenceFrames) {
    DisplacementFixture f;
    for(bool parameterized : {false,true}) {
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto k=parameterized ? f.frames[2] : f.frames[2]->getMarkerFrame()->endFrames->at(0);
        auto initialized=std::make_shared<DispCompiIeJeKe>();
        initialized->eFrmI=i; initialized->eFrmJ=j;
        initialized->initialize();
        EXPECT_EQ(initialized->geteFrmK(),i);
        EXPECT_EQ(initialized->dispIeJeKe->geteFrmK(),i);
        for(auto reference : {EndFrmsptr{},i,j,k}) {
            auto c=DispCompiIeJeKe::With(i,j,reference,0);
            const auto expected=reference ? reference : i;
            std::shared_ptr<Item> item=c;
            EXPECT_EQ(item->geteFrmK(),expected);
            EXPECT_EQ(c->eFrmK,expected);
            EXPECT_EQ(c->dispIeJeKe->geteFrmK(),expected);
        }
    }
}

TEST(LocalDisplacementContract, ScalarWrappersPreserveAbsentCoordinateBlocks) {
    DisplacementFixture f;
    auto support=marker(f.system->asmFrame,"scalarDerivativeGround");
    auto ordinaryFixed=support->endFrames->at(0);
    auto parameterizedFixed=EndFrames::With(support,std::make_shared<CircleContactGeometry>(1),{0.3});
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    f.system->asmFrame->postPosICIteration();
    parameterizedFixed->parameterIndex(24);
    const std::array<FRowDsptr (KinematicIeJe::*)(),5> first={
        &KinematicIeJe::pvaluepXI,&KinematicIeJe::pvaluepEI,&KinematicIeJe::pvaluepXJ,
        &KinematicIeJe::pvaluepEJ,&KinematicIeJe::pvaluepEK};
    const std::array<FRowDsptr (KinematicIeJe::*)(),5> time={
        &KinematicIeJe::ppvaluepXIpt,&KinematicIeJe::ppvaluepEIpt,&KinematicIeJe::ppvaluepXJpt,
        &KinematicIeJe::ppvaluepEJpt,&KinematicIeJe::ppvaluepEKpt};
    struct Block { size_t a,b; FMatDsptr (KinematicIeJe::*get)(); };
    const Block second[]={
        {0,0,&KinematicIeJe::ppvaluepXIpXI},{0,1,&KinematicIeJe::ppvaluepXIpEI},
        {0,2,&KinematicIeJe::ppvaluepXIpXJ},{0,3,&KinematicIeJe::ppvaluepXIpEJ},
        {1,1,&KinematicIeJe::ppvaluepEIpEI},{1,2,&KinematicIeJe::ppvaluepEIpXJ},
        {1,3,&KinematicIeJe::ppvaluepEIpEJ},{2,2,&KinematicIeJe::ppvaluepXJpXJ},
        {2,3,&KinematicIeJe::ppvaluepXJpEJ},{3,3,&KinematicIeJe::ppvaluepEJpEJ},
        {0,4,&KinematicIeJe::ppvaluepXIpEK},{1,4,&KinematicIeJe::ppvaluepEIpEK},
        {2,4,&KinematicIeJe::ppvaluepXJpEK},{3,4,&KinematicIeJe::ppvaluepEJpEK},
        {4,4,&KinematicIeJe::ppvaluepEKpEK}};
    const size_t widths[]={3,4,3,4,4};
    for(bool parameterized : {false,true}) for(bool fixedI : {false,true}) for(size_t axis=0;axis<3;++axis) {
        SCOPED_TRACE(parameterized);
        SCOPED_TRACE(fixedI);
        SCOPED_TRACE(axis);
        auto fixed=parameterized ? parameterizedFixed : ordinaryFixed;
        auto moving=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto i=fixedI ? fixed : moving,j=fixedI ? moving : fixed;
        auto world=DispCompiIeJeO::With(i,j,axis);
        auto local=DispCompiIeJeKe::With(i,j,i,axis);
        auto measuredInI=DispCompiIeJeIe::With(i,j,axis);
        const std::array<std::pair<std::shared_ptr<KinematicIeJe>,std::shared_ptr<KinematicVectorIeJe>>,3> wrappers={
            std::pair{world,world->dispIeJeO},std::pair{local,local->dispIeJeKe},std::pair{measuredInI,measuredInI->dispIeJeIe}};
        const bool present[]={!fixedI,!fixedI,fixedI,fixedI,!fixedI};
        for(size_t wrapper=0;wrapper<wrappers.size();++wrapper) {
            SCOPED_TRACE(wrapper);
            auto [component,vector]=wrappers[wrapper];
            vector->initializeGlobally(); vector->simUpdateAll(); vector->useEquationNumbers();
            for(size_t block=0;block<(wrapper==0 ? 4 : 5);++block) {
                auto row=(component.get()->*first[block])();
                auto mixed=(component.get()->*time[block])();
                if(!present[block]) { EXPECT_EQ(row,nullptr); EXPECT_EQ(mixed,nullptr); }
                else {
                    ASSERT_TRUE(row); EXPECT_EQ(row->size(),widths[block]);
                    ASSERT_TRUE(mixed); EXPECT_EQ(mixed->size(),widths[block]);
                    EXPECT_DOUBLE_EQ(mixed->maxMagnitude(),0);
                }
            }
            for(const auto& block : second) {
                if(wrapper==0 && block.b==4) continue; // A world displacement has no K role.
                auto matrix=(component.get()->*block.get)();
                if(!present[block.a] || !present[block.b]) EXPECT_EQ(matrix,nullptr);
                else {
                    ASSERT_TRUE(matrix);
                    EXPECT_EQ(matrix->nrow(),widths[block.a]); EXPECT_EQ(matrix->ncol(),widths[block.b]);
                }
            }
        }
    }
}

namespace {
    template<class Cosine>
    void checkDirectionCosineDerivatives(DisplacementFixture& fixture, const std::shared_ptr<Cosine>& cosine) {
        const auto state = fixture.state();
        cosine->useEquationNumbers();
        const auto columns = cosine->coordinateIndices();
        const auto exact = cosine->component();
        // Central differences of independently evaluated unit-vector dot products.
        const auto value = [&]() {
            const auto i = cosine->eFrmI->aAjOe(cosine->axisI);
            const auto j = cosine->eFrmJ->aAjOe(cosine->axisJ);
            return i->dot(j)/(i->length()*j->length());
        };
        EXPECT_NEAR(cosine->value(),value(),1e-12);
        const double h = 1e-6;
        for (size_t a = 0; a < columns.size(); ++a) {
            SCOPED_TRACE(columns[a]);
            auto plus = state->copy(), minus = state->copy();
            plus->at(columns[a]) += h; minus->at(columns[a]) -= h;
            fixture.apply(plus); cosine->simUpdateAll();
            const auto plusValue = value();
            const auto plusGradient = cosine->component().gradient;
            fixture.apply(minus); cosine->simUpdateAll();
            EXPECT_NEAR(exact.gradient[a],(plusValue-value())/(2*h),3e-8);
            for (size_t b = 0; b < columns.size(); ++b) {
                SCOPED_TRACE(columns[b]);
                EXPECT_NEAR(exact.hessian[b][a],
                    (plusGradient[b]-cosine->component().gradient[b])/(2*h),3e-7);
                EXPECT_NEAR(exact.hessian[a][b],exact.hessian[b][a],1e-12);
            }
        }
        fixture.apply(state); cosine->simUpdateAll();
        using C = DirectionCosineCoordinate;
        const std::array blocks{C::EI,C::SI,C::EJ,C::SJ};
        for (auto a : blocks) {
            const bool sideI = a == C::EI || a == C::SI;
            const bool parameter = a == C::SI || a == C::SJ;
            const auto frame = sideI ? cosine->eFrmI : cosine->eFrmJ;
            const auto first = cosine->firstDerivative(a);
            if (!parameter && !frame->has_qX()) { EXPECT_FALSE(first); continue; }
            const auto start = parameter ? frame->parameterIndex() : frame->iqE();
            const auto count = parameter ? frame->sSize() : 4;
            ASSERT_TRUE(first);
            for (size_t k = 0; k < count; ++k) {
                const auto index = size_t(std::find(columns.begin(),columns.end(),start+k)-columns.begin());
                EXPECT_DOUBLE_EQ(first->at(k),exact.gradient[index]);
                for (auto b : blocks) {
                    const bool bi = b == C::EI || b == C::SI;
                    const bool bp = b == C::SI || b == C::SJ;
                    const auto bf = bi ? cosine->eFrmI : cosine->eFrmJ;
                    const auto second = cosine->secondDerivative(a,b);
                    if (!bp && !bf->has_qX()) { EXPECT_FALSE(second); continue; }
                    ASSERT_TRUE(second);
                    const auto bs = bp ? bf->parameterIndex() : bf->iqE();
                    const auto bn = bp ? bf->sSize() : 4;
                    for (size_t l = 0; l < bn; ++l) {
                        const auto other = size_t(std::find(columns.begin(),columns.end(),bs+l)-columns.begin());
                        EXPECT_DOUBLE_EQ(second->at(k)->at(l),exact.hessian[index][other]);
                    }
                }
            }
        }
        // The legacy virtual orientation accessors must use the same cache.
        if (cosine->eFrmI->has_qX()) {
            EXPECT_DOUBLE_EQ(cosine->pvaluepEI()->at(0),cosine->firstDerivative(C::EI)->at(0));
            EXPECT_DOUBLE_EQ(cosine->ppvaluepEIpEI()->at(0)->at(0),cosine->secondDerivative(C::EI,C::EI)->at(0)->at(0));
        } else EXPECT_FALSE(cosine->pvaluepEI());
        if (cosine->eFrmJ->has_qX()) {
            EXPECT_DOUBLE_EQ(cosine->pvaluepEJ()->at(0),cosine->firstDerivative(C::EJ)->at(0));
            EXPECT_DOUBLE_EQ(cosine->ppvaluepEJpEJ()->at(0)->at(0),cosine->secondDerivative(C::EJ,C::EJ)->at(0)->at(0));
        } else EXPECT_FALSE(cosine->pvaluepEJ());
    }
}

TEST(ParameterizedDirectionCosine, FactoryAndAllAxisDerivatives) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"cosine-ground"),
        std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
    ground->parameterIndex(24);
    f.stateSize = 25;
    ground->simUpdateAll();
    for (size_t i = 0; i < 3; ++i) for (size_t j = 0; j < 3; ++j) {
        SCOPED_TRACE(std::to_string(i)+","+std::to_string(j));
        auto both = std::dynamic_pointer_cast<DirectionCosineIeqsJeqs>(
            DirectionCosineIeJe::With(f.frames[0],f.frames[1],i,j));
        auto fixedI = std::dynamic_pointer_cast<DirectionCosineIesJeqs>(
            DirectionCosineIeJe::With(ground,f.frames[0],i,j));
        auto fixedJ = std::dynamic_pointer_cast<DirectionCosineIeqsJes>(
            DirectionCosineIeJe::With(f.frames[0],ground,i,j));
        ASSERT_TRUE(both); ASSERT_TRUE(fixedI); ASSERT_TRUE(fixedJ);
        EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIeqsJeqs>(DirectionCosineIeqJeq::With(f.frames[0],f.frames[1],i,j)));
        EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIesJeqs>(DirectionCosineIeJeq::With(ground,f.frames[0],i,j)));
        EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIeqsJes>(DirectionCosineIeqJe::With(f.frames[0],ground,i,j)));
        both->initializeGlobally(); fixedI->initializeGlobally(); fixedJ->initializeGlobally();
        checkDirectionCosineDerivatives(f,both);
        checkDirectionCosineDerivatives(f,fixedI);
        checkDirectionCosineDerivatives(f,fixedJ);
    }
}

TEST(ParameterizedDirectionCosine, AnalyticCircleAgainstLineAndRenumbering) {
    Roller r; r.initialize();
    r.part->iqX(0); r.part->iqE(3);
    r.roller->parameterIndex(7); r.track->parameterIndex(8);
    const double theta = -0.4;
    r.roller->setParameters({theta});
    r.part->postPosICIteration();
    auto c = DirectionCosineIeqsJes::With(r.roller,r.track,0,0);
    c->useEquationNumbers();
    EXPECT_NEAR(c->value(),std::sin(theta),1e-12);
    EXPECT_NEAR(c->pvaluepSI()->at(0),std::cos(theta),1e-12);
    using C = DirectionCosineCoordinate;
    EXPECT_NEAR(c->secondDerivative(C::SI,C::SI)->at(0)->at(0),-std::sin(theta),1e-12);
    EXPECT_DOUBLE_EQ(c->pvaluepSJ()->at(0),0);
    EXPECT_DOUBLE_EQ(c->secondDerivative(C::SI,C::SJ)->at(0)->at(0),0);
    r.roller->parameterIndex(11);
    r.track->parameterIndex(12);
    c->useEquationNumbers();
    EXPECT_EQ(c->coordinateIndices().back(),12);
    EXPECT_NEAR(c->pvaluepSI()->at(0),std::cos(theta),1e-12);
    r.track->parameterIndex(SIZE_MAX);
    c->simUpdateAll();
    EXPECT_TRUE(c->coordinateIndices().empty());
    EXPECT_THROW(c->pvaluepSI(),SimulationStoppingError);
}

TEST(ParameterizedDirectionCosine, SurfaceAxesAndMixedParameterDerivatives) {
    DisplacementFixture f;
    auto surface = EndFrames::With(marker(f.parts[0]->partFrame,"cosine-surface"),
        std::make_shared<SaddleGeometry>(),{0.3,-0.4});
    f.parts[0]->initializeLocally();
    surface->parameterIndex(24);
    f.stateSize = 26;
    f.apply(f.state());
    for (size_t i = 0; i < 3; ++i) for (size_t j = 0; j < 3; ++j) {
        auto c = DirectionCosineIeqsJeqs::With(surface,f.frames[1],i,j);
        checkDirectionCosineDerivatives(f,c);
    }
}

TEST(ParameterizedDirectionCosine, RejectsIncompatibleFramesAndAxes) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"cosine-fixed"),
        std::make_shared<CircleContactGeometry>(1),{0.2});
    EXPECT_THROW(DirectionCosineIesJeqs::With(f.frames[0],f.frames[1],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineIeqsJes::With(f.frames[0],f.frames[1],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineIeqsJeqs::With(ground,f.frames[1],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineIeJe::With(f.frames[0],ground,3,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineIeJe::With(f.frames[0],f.frames[0],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineIeJe::With(f.frames[0],f.frames[1]->getMarkerFrame()->endFrames->at(0),0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineIeJe::With(ground,ground,0,0),SimulationStoppingError);
    EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineConstraintIeqsJes>(
        DirectionCosineConstraintIeJe::With(f.frames[0],ground,0,0)));
    Roller other;
    EXPECT_THROW(DirectionCosineIeJe::With(f.frames[0],other.track,0,0),SimulationStoppingError);
}

namespace {
    void checkDirectionCosineConstraint(DisplacementFixture& f,
        const std::shared_ptr<DirectionCosineConstraintIeJe>& c) {
        c->initializeLocally();
        c->initializeGlobally();
        c->postInput();
        c->iG = f.stateSize;
        c->useEquationNumbers();
        c->setConstant(0.17);
        c->lam = 2.3;
        c->postPosICIteration();
        const auto state = f.state();
        const size_t n = f.stateSize+1;
        auto residual = [&]() {
            auto result = FullColumn<double>::With(n,0);
            c->fillPosICError(result);
            return result;
        };
        const auto value = [&]() {
            const auto i = c->eFrmI->aAjOe(c->axisI), j = c->eFrmJ->aAjOe(c->axisJ);
            return i->dot(j)/(i->length()*j->length())-0.17;
        };
        const auto baseResidual = residual();
        EXPECT_NEAR(baseResidual->at(c->iG),value(),1e-12);
        auto jacobian = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosICJacob(jacobian);
        const double h = 1e-6;
        for (size_t b = 0; b < n; ++b) {
            SCOPED_TRACE(b);
            auto plus = state->copy(), minus = state->copy();
            if (b < f.stateSize) {
                plus->at(b) += h; minus->at(b) -= h;
                f.apply(plus);
            } else c->lam += h;
            c->postPosICIteration();
            const auto rp = residual();
            const auto vp = value();
            if (b < f.stateSize) f.apply(minus);
            else c->lam -= 2*h;
            c->postPosICIteration();
            const auto rm = residual();
            if (b < f.stateSize)
                EXPECT_NEAR(baseResidual->at(b),2.3*(vp-value())/(2*h),8e-8);
            for (size_t a = 0; a < n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jacobian,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam = 2.3;
            f.apply(state); c->postPosICIteration();
        }
        auto kine = std::make_shared<SparseMatrix<double>>(n,n);
        auto vel = std::make_shared<SparseMatrix<double>>(n,n);
        auto acc = std::make_shared<SparseMatrix<double>>(n,n);
        auto stat = std::make_shared<SparseMatrix<double>>(n,n);
        auto fpy = std::make_shared<SparseMatrix<double>>(n,n);
        auto fpydot = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosKineJacob(kine); c->fillVelICJacob(vel);
        c->fillAccICIterJacob(acc); c->fillStaticJacob(stat);
        c->fillpFpy(fpy); c->fillpFpydot(fpydot);
        for (size_t a = 0; a < n; ++a) for (size_t b = 0; b < n; ++b) {
            const double full = entry(jacobian,a,b);
            EXPECT_NEAR(entry(kine,a,b),a == c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(vel,a,b),(a == c->iG || b == c->iG) ? full : 0,1e-12);
            EXPECT_NEAR(entry(acc,a,b),entry(vel,a,b),1e-12);
            EXPECT_NEAR(entry(stat,a,b),full,1e-12);
            EXPECT_NEAR(entry(fpy,a,b),b != c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(fpydot,a,b),b == c->iG ? full : 0,1e-12);
        }
        auto sr = FullColumn<double>::With(n,0), dr = FullColumn<double>::With(n,0);
        c->fillStaticError(sr); c->fillDynError(dr);
        for (size_t a = 0; a < n; ++a) {
            EXPECT_NEAR(sr->at(a),baseResidual->at(a),1e-12);
            EXPECT_NEAR(dr->at(a),baseResidual->at(a),1e-12);
        }
        auto rates = FullColumn<double>::With(f.stateSize,0);
        auto acceleration = FullColumn<double>::With(f.stateSize,0);
        for (size_t a = 0; a < f.stateSize; ++a) {
            rates->at(a) = 0.07+0.013*a;
            acceleration->at(a) = -0.08+0.009*a;
        }
        f.system->asmFrame->setqsudot(rates);
        for (const auto& part : f.parts) {
            part->setqsudot(rates);
            auto pf = part->partFrame;
            pf->qXddotState = FullColumn<double>::With(3,0);
            pf->qEddotState = FullColumn<double>::With(4,0);
            for (size_t a = 0; a < 3; ++a) pf->qXddotState->at(a) = acceleration->at(pf->iqX()+a);
            for (size_t a = 0; a < 4; ++a) pf->qEddotState->at(a) = acceleration->at(pf->iqE()+a);
        }
        for (const auto& frame : {c->eFrmI,c->eFrmJ}) {
            std::vector<double> values(frame->sSize());
            for (size_t a = 0; a < values.size(); ++a) values[a] = acceleration->at(frame->parameterIndex()+a);
            frame->setParameterAccelerations(values);
        }
        c->preVelIC();
        auto velocityError = FullColumn<double>::With(n,0);
        c->fillVelICError(velocityError);
        EXPECT_DOUBLE_EQ(velocityError->maxMagnitude(),0);
        c->preAccIC(); c->lam = 2.3;
        auto accelerationError = FullColumn<double>::With(n,0);
        c->fillAccICIterError(accelerationError);
        const double dt = 1e-4, v0 = value();
        auto forward = state->copy(), backward = state->copy();
        for (size_t a = 0; a < f.stateSize; ++a) {
            forward->at(a) += dt*rates->at(a)+0.5*dt*dt*acceleration->at(a);
            backward->at(a) += -dt*rates->at(a)+0.5*dt*dt*acceleration->at(a);
        }
        f.apply(forward); const double vf = value();
        f.apply(backward); const double vb = value();
        EXPECT_NEAR(accelerationError->at(c->iG),(vf-2*v0+vb)/(dt*dt),2e-6);
        for (size_t a = 0; a < f.stateSize; ++a)
            EXPECT_NEAR(accelerationError->at(a),baseResidual->at(a),1e-12);
        f.apply(state); c->postPosICIteration();
        auto ti = FullColumn<double>::With(3,0), tj = FullColumn<double>::With(3,0);
        auto fi = FullColumn<double>::With(3,0), fj = FullColumn<double>::With(3,0);
        c->addToJointTorqueI(ti); c->addToJointTorqueJ(tj);
        c->addToJointForceI(fi); c->addToJointForceJ(fj);
        const auto i = c->eFrmI->aAjOe(c->axisI), j = c->eFrmJ->aAjOe(c->axisJ);
        const auto expectedTorque = i->cross(j)->times(c->lam/(i->length()*j->length()));
        for (size_t a = 0; a < 3; ++a) {
            EXPECT_NEAR(ti->at(a),expectedTorque->at(a),1e-12);
            EXPECT_NEAR(tj->at(a),-expectedTorque->at(a),1e-12);
        }
        EXPECT_DOUBLE_EQ(fi->length(),0); EXPECT_DOUBLE_EQ(fj->length(),0);
    }
}

TEST(ParameterizedDirectionCosineConstraint, FactoriesAndIndependentAssemblyChecks) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"constraint-ground"),
        std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
    ground->parameterIndex(24); f.stateSize = 25;
    ground->simUpdateAll();
    for (auto axes : {std::array<size_t,2>{0,0},{0,2},{2,1}}) {
        auto both = DirectionCosineConstraintIeJe::With(f.frames[0],f.frames[1],axes[0],axes[1]);
        auto fixedI = DirectionCosineConstraintIeJe::With(ground,f.frames[0],axes[0],axes[1]);
        auto fixedJ = DirectionCosineConstraintIeJe::With(f.frames[0],ground,axes[0],axes[1]);
        ASSERT_TRUE(std::dynamic_pointer_cast<DirectionCosineConstraintIeqsJeqs>(both));
        ASSERT_TRUE(std::dynamic_pointer_cast<DirectionCosineConstraintIesJeqs>(fixedI));
        ASSERT_TRUE(std::dynamic_pointer_cast<DirectionCosineConstraintIeqsJes>(fixedJ));
        EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineConstraintIeqsJeqs>(
            DirectionCosineConstraintIeqJeq::With(f.frames[0],f.frames[1],axes[0],axes[1])));
        EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineConstraintIesJeqs>(
            DirectionCosineConstraintIeJeq::With(ground,f.frames[0],axes[0],axes[1])));
        EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineConstraintIeqsJes>(
            DirectionCosineConstraintIeqJe::With(f.frames[0],ground,axes[0],axes[1])));
        for (auto c : {both,fixedI,fixedJ}) checkDirectionCosineConstraint(f,c);
    }
}

TEST(ParameterizedDirectionCosineConstraint, TwoParameterSurfaceAssembly) {
    DisplacementFixture f;
    auto surface = EndFrames::With(marker(f.parts[0]->partFrame,"constraint-surface"),
        std::make_shared<SaddleGeometry>(),{0.3,-0.4});
    f.parts[0]->initializeLocally();
    surface->parameterIndex(24); f.stateSize = 26;
    f.apply(f.state());
    checkDirectionCosineConstraint(f,DirectionCosineConstraintIeqsJeqs::With(surface,f.frames[1],0,2));
}

TEST(ParameterizedDirectionCosineConstraint, SharedParameterRowsAccumulateAnalyticallyInJoint) {
    Roller r; r.initialize();
    auto joint = JointIJ::With();
    joint->eFrmI = r.roller; joint->eFrmJ = r.track;
    r.system->addJoint(joint);
    auto a = DirectionCosineConstraintIeJe::With(r.roller,r.track,0,0);
    auto b = DirectionCosineConstraintIeJe::With(r.roller,r.track,0,2);
    joint->addConstraint(a); joint->addConstraint(b);
    joint->initializeLocally(); joint->initializeGlobally(); joint->postInput();
    r.part->iqX(0); r.part->iqE(3);
    EXPECT_EQ(r.system->numberContactParameters(7),9);
    a->iG = 9; b->iG = 10;
    joint->useEquationNumbers();
    const double theta = -0.4;
    r.roller->setParameters({theta});
    r.part->postPosICIteration(); joint->postPosICIteration();
    a->setConstant(std::sin(theta)); b->setConstant(std::cos(theta));
    a->lam = 2; b->lam = -3;
    joint->postPosICIteration();
    auto residual = FullColumn<double>::With(11,0);
    joint->fillPosICError(residual);
    const double first = 2*std::cos(theta)+3*std::sin(theta);
    const double second = -2*std::sin(theta)+3*std::cos(theta);
    EXPECT_NEAR(residual->at(r.roller->parameterIndex()),first,1e-12);
    EXPECT_NEAR(residual->at(r.track->parameterIndex()),0,1e-12);
    EXPECT_NEAR(residual->at(9),0,1e-12); EXPECT_NEAR(residual->at(10),0,1e-12);
    auto matrix = std::make_shared<SparseMatrix<double>>(11,11);
    joint->fillPosICJacob(matrix);
    const auto s = r.roller->parameterIndex();
    EXPECT_NEAR(entry(matrix,s,s),second,1e-12);
    EXPECT_NEAR(entry(matrix,5,s),2*second,1e-12);
    EXPECT_NEAR(entry(matrix,s,5),2*second,1e-12);
    EXPECT_NEAR(entry(matrix,s,9),std::cos(theta),1e-12);
    EXPECT_NEAR(entry(matrix,s,10),-std::sin(theta),1e-12);
}

TEST(ParameterizedDirectionCosineConstraint, ConstructionLifecycleRenumberingAndRejection) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"lifecycle-ground"),
        std::make_shared<CircleContactGeometry>(1),{0.2});
    f.frames[0]->parameterIndex(SIZE_MAX);
    auto c = DirectionCosineConstraintIeqsJes::With(f.frames[0],ground,0,2);
    ASSERT_TRUE(std::dynamic_pointer_cast<DirectionCosineIeqsJes>(c->aAijIeJe));
    EXPECT_EQ(c->aAijIeJe->owner,c.get());
    c->initializeLocally(); c->initializeGlobally(); c->postInput();
    EXPECT_TRUE(std::isfinite(c->aG));
    f.frames[0]->parameterIndex(21); ground->parameterIndex(24);
    c->iG = 25; c->useEquationNumbers(); c->lam = 1;
    auto before = FullColumn<double>::With(26,0);
    c->fillPosICError(before);
    f.frames[0]->parameterIndex(23); ground->parameterIndex(22);
    c->useEquationNumbers();
    auto after = FullColumn<double>::With(26,0);
    c->fillPosICError(after);
    EXPECT_NEAR(after->at(23),before->at(21),1e-12);
    EXPECT_NEAR(after->at(22),before->at(24),1e-12);
    EXPECT_DOUBLE_EQ(after->at(21),0); EXPECT_DOUBLE_EQ(after->at(24),0);
    ground->parameterIndex(SIZE_MAX);
    c->postPosICIteration();
    EXPECT_TRUE(std::isfinite(c->aG));
    auto unnumberedMatrix = std::make_shared<SparseMatrix<double>>(26,26);
    auto unnumberedResidual = FullColumn<double>::With(26,0);
    EXPECT_THROW(c->fillPosICJacob(unnumberedMatrix),SimulationStoppingError);
    EXPECT_THROW(c->fillPosICError(unnumberedResidual),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(unnumberedResidual->maxMagnitude(),0);
    for (size_t a = 0; a < 26; ++a) for (size_t b = 0; b < 26; ++b)
        EXPECT_DOUBLE_EQ(entry(unnumberedMatrix,a,b),0);

    EXPECT_THROW(DirectionCosineConstraintIesJeqs::With(f.frames[0],f.frames[1],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeqsJes::With(f.frames[0],f.frames[1],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeqsJeqs::With(ground,f.frames[1],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(f.frames[0],ground,3,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(nullptr,ground,0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(f.frames[0],f.frames[0],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(ground,ground,0,0),SimulationStoppingError);
    auto ordinary = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(f.frames[0],ordinary,0,0),SimulationStoppingError);
    DirectionCosineConstraintIeqJe raw(f.frames[0],ground,0,0);
    EXPECT_THROW(raw.initialize(),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeqtJeq::With(f.frames[0],f.frames[1],0,0),SimulationStoppingError);
    Roller other;
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(f.frames[0],other.track,0,0),SimulationStoppingError);
}

TEST(DirectionCosineConstraintContract, OrdinaryAndPrescribedQuantityConstructionHooks) {
    DisplacementFixture f;
    auto i = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto groundMarker = marker(f.system->asmFrame,"ordinary-ground");
    auto ground = groundMarker->endFrames->at(0);
    const std::array cases{
        DirectionCosineConstraintIeJe::With(i,j,0,1),
        DirectionCosineConstraintIeJe::With(ground,j,0,1),
        DirectionCosineConstraintIeJe::With(i,ground,0,1)};
    EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIeqJeq>(cases[0]->aAijIeJe));
    EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIeJeq>(cases[1]->aAijIeJe));
    EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIeqJe>(cases[2]->aAijIeJe));
    for (const auto& c : cases) {
        c->initializeLocally(); c->initializeGlobally(); c->postInput();
        c->iG = 24; c->useEquationNumbers();
        c->postPosICIteration();
        EXPECT_NEAR(c->aG,c->eFrmI->aAjOe(0)->dot(c->eFrmJ->aAjOe(1)),1e-12);
    }
    auto prescribedI = EndFrameqt::With();
    prescribedI->setMarkerFrame(i->getMarkerFrame());
    auto prescribedGround = EndFramet::With("prescribed-constraint-ground");
    prescribedGround->setMarkerFrame(groundMarker.get());
    auto a = DirectionCosineConstraintIeJe::With(prescribedI,j,0,1);
    auto b = DirectionCosineConstraintIeJe::With(prescribedGround,j,0,1);
    EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIeqtJeq>(a->aAijIeJe));
    EXPECT_TRUE(std::dynamic_pointer_cast<DirectionCosineIetJeq>(b->aAijIeJe));
}

namespace {
    void checkAtPointConstraint(DisplacementFixture& f,
        const std::shared_ptr<AtPointConstraintIeJe>& c) {
        c->initializeLocally();
        c->initializeGlobally();
        c->postInput();
        c->iG = f.stateSize;
        c->useEquationNumbers();
        c->setConstant(0.17);
        c->lam = 2.3;
        c->postPosICIteration();
        const auto state = f.state();
        const size_t n = f.stateSize+1;
        auto residual = [&]() {
            auto result = FullColumn<double>::With(n,0);
            c->fillPosICError(result);
            return result;
        };
        const auto value = [&]() {
            return c->eFrmJ->rOeO->at(c->axis)-c->eFrmI->rOeO->at(c->axis)-0.17;
        };
        const auto baseResidual = residual();
        EXPECT_NEAR(baseResidual->at(c->iG),value(),1e-12);
        auto jacobian = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosICJacob(jacobian);
        const double h = 1e-6;
        for (size_t b = 0; b < n; ++b) {
            SCOPED_TRACE(b);
            auto plus = state->copy(), minus = state->copy();
            if (b < f.stateSize) {
                plus->at(b) += h; minus->at(b) -= h;
                f.apply(plus);
            } else c->lam += h;
            c->postPosICIteration();
            const auto rp = residual();
            const auto vp = value();
            if (b < f.stateSize) f.apply(minus);
            else c->lam -= 2*h;
            c->postPosICIteration();
            const auto rm = residual();
            if (b < f.stateSize)
                EXPECT_NEAR(baseResidual->at(b),2.3*(vp-value())/(2*h),8e-8);
            for (size_t a = 0; a < n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jacobian,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam = 2.3;
            f.apply(state); c->postPosICIteration();
        }
        auto kine = std::make_shared<SparseMatrix<double>>(n,n);
        auto vel = std::make_shared<SparseMatrix<double>>(n,n);
        auto acc = std::make_shared<SparseMatrix<double>>(n,n);
        auto stat = std::make_shared<SparseMatrix<double>>(n,n);
        auto fpy = std::make_shared<SparseMatrix<double>>(n,n);
        auto fpydot = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosKineJacob(kine); c->fillVelICJacob(vel);
        c->fillAccICIterJacob(acc); c->fillStaticJacob(stat);
        c->fillpFpy(fpy); c->fillpFpydot(fpydot);
        for (size_t a = 0; a < n; ++a) for (size_t b = 0; b < n; ++b) {
            const double full = entry(jacobian,a,b);
            EXPECT_NEAR(entry(kine,a,b),a == c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(vel,a,b),(a == c->iG || b == c->iG) ? full : 0,1e-12);
            EXPECT_NEAR(entry(acc,a,b),entry(vel,a,b),1e-12);
            EXPECT_NEAR(entry(stat,a,b),full,1e-12);
            EXPECT_NEAR(entry(fpy,a,b),b != c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(fpydot,a,b),b == c->iG ? full : 0,1e-12);
        }
        auto sr = FullColumn<double>::With(n,0), dr = FullColumn<double>::With(n,0);
        c->fillStaticError(sr); c->fillDynError(dr);
        for (size_t a = 0; a < n; ++a) {
            EXPECT_NEAR(sr->at(a),baseResidual->at(a),1e-12);
            EXPECT_NEAR(dr->at(a),baseResidual->at(a),1e-12);
        }
        auto rates = FullColumn<double>::With(f.stateSize,0);
        auto acceleration = FullColumn<double>::With(f.stateSize,0);
        for (size_t a = 0; a < f.stateSize; ++a) {
            rates->at(a) = 0.07+0.013*a;
            acceleration->at(a) = -0.08+0.009*a;
        }
        f.system->asmFrame->setqsudot(rates);
        for (const auto& part : f.parts) {
            part->setqsudot(rates);
            auto pf = part->partFrame;
            pf->qXddotState = FullColumn<double>::With(3,0);
            pf->qEddotState = FullColumn<double>::With(4,0);
            for (size_t a = 0; a < 3; ++a) pf->qXddotState->at(a) = acceleration->at(pf->iqX()+a);
            for (size_t a = 0; a < 4; ++a) pf->qEddotState->at(a) = acceleration->at(pf->iqE()+a);
        }
        for (const auto& frame : {c->eFrmI,c->eFrmJ}) {
            std::vector<double> values(frame->sSize());
            for (size_t a = 0; a < values.size(); ++a) values[a] = acceleration->at(frame->parameterIndex()+a);
            frame->setParameterAccelerations(values);
        }
        c->preVelIC();
        auto velocityError = FullColumn<double>::With(n,0);
        c->fillVelICError(velocityError);
        EXPECT_DOUBLE_EQ(velocityError->maxMagnitude(),0);
        c->preAccIC(); c->lam = 2.3;
        auto accelerationError = FullColumn<double>::With(n,0);
        c->fillAccICIterError(accelerationError);
        const double dt = 1e-4, v0 = value();
        auto forward = state->copy(), backward = state->copy();
        for (size_t a = 0; a < f.stateSize; ++a) {
            forward->at(a) += dt*rates->at(a)+0.5*dt*dt*acceleration->at(a);
            backward->at(a) += -dt*rates->at(a)+0.5*dt*dt*acceleration->at(a);
        }
        f.apply(forward); const double vf = value();
        f.apply(backward); const double vb = value();
        EXPECT_NEAR(accelerationError->at(c->iG),(vf-2*v0+vb)/(dt*dt),2e-6);
        for (size_t a = 0; a < f.stateSize; ++a)
            EXPECT_NEAR(accelerationError->at(a),baseResidual->at(a),1e-12);
        f.apply(state); c->postPosICIteration();
        auto ti = FullColumn<double>::With(3,0), tj = FullColumn<double>::With(3,0);
        auto fi = FullColumn<double>::With(3,0), fj = FullColumn<double>::With(3,0);
        c->addToJointTorqueI(ti); c->addToJointTorqueJ(tj);
        c->addToJointForceI(fi); c->addToJointForceJ(fj);
        for (size_t a = 0; a < 3; ++a) {
            EXPECT_NEAR(fi->at(a),a == c->axis ? -c->lam : 0,1e-12);
            EXPECT_NEAR(fj->at(a),-fi->at(a),1e-12);
        }
        const auto separation = c->eFrmJ->rOeO->minusFullColumn(c->eFrmI->rOeO);
        const auto transfer = separation->cross(fi);
        for (size_t a = 0; a < 3; ++a) {
            EXPECT_NEAR(ti->at(a),c->eFrmI->has_qX() ? 0 : transfer->at(a),1e-12);
            EXPECT_NEAR(tj->at(a),c->eFrmJ->has_qX() ? 0 : transfer->at(a),1e-12);
        }
        // Generalized orientation reactions must reproduce the force moment
        // about each moving body's origin, independently of endpoint reporting.
        for (auto frame : {c->eFrmI,c->eFrmJ}) {
            if (!frame->has_qX()) continue;
            auto generalized = FullColumn<double>::With(4,0);
            for (size_t a = 0; a < 4; ++a) generalized->at(a) = baseResidual->at(frame->iqE()+a);
            const auto torque = frame->aBOp()->timesFullColumn(generalized)->times(0.5);
            const auto pf = dynamic_cast<PartFrame*>(frame->getPartFrame());
            ASSERT_NE(pf,nullptr);
            const auto lever = frame->rOeO->minusFullColumn(pf->rOpO());
            const auto expected = lever->cross(frame == c->eFrmI ? fi : fj);
            for (size_t a = 0; a < 3; ++a) EXPECT_NEAR(torque->at(a),expected->at(a),1e-12);
        }
    }
}

TEST(ParameterizedAtPointConstraint, FactoriesAndIndependentAssemblyChecks) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"at-point-ground"),
        std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
    ground->parameterIndex(24); f.stateSize = 25;
    ground->simUpdateAll();
    for (size_t axis = 0; axis < 3; ++axis) {
        auto both = AtPointConstraintIeJe::With(f.frames[0],f.frames[1],axis);
        auto fixedI = AtPointConstraintIeJe::With(ground,f.frames[0],axis);
        auto fixedJ = AtPointConstraintIeJe::With(f.frames[0],ground,axis);
        ASSERT_TRUE(std::dynamic_pointer_cast<AtPointConstraintIeqsJeqs>(both));
        ASSERT_TRUE(std::dynamic_pointer_cast<AtPointConstraintIesJeqs>(fixedI));
        ASSERT_TRUE(std::dynamic_pointer_cast<AtPointConstraintIeqsJes>(fixedJ));
        EXPECT_TRUE(std::dynamic_pointer_cast<AtPointConstraintIeqsJeqs>(
            AtPointConstraintIeqJeq::With(f.frames[0],f.frames[1],axis)));
        EXPECT_TRUE(std::dynamic_pointer_cast<AtPointConstraintIesJeqs>(
            AtPointConstraintIeJeq::With(ground,f.frames[0],axis)));
        EXPECT_TRUE(std::dynamic_pointer_cast<AtPointConstraintIeqsJes>(
            AtPointConstraintIeqJe::With(f.frames[0],ground,axis)));
        for (auto c : {both,fixedI,fixedJ}) {
            EXPECT_EQ(c->dispIeJeO->owner,c.get());
            checkAtPointConstraint(f,c);
        }
        // Reuse the same constraint objects after a finite change in geometry.
        f.frames[0]->setParameters({0.9+0.2*axis});
        ground->setParameters({-0.3+0.1*axis});
        f.apply(f.state());
        for (auto c : {both,fixedI,fixedJ}) checkAtPointConstraint(f,c);
    }
}

TEST(ParameterizedAtPointConstraint, MovingAndStationaryTwoParameterSurfaces) {
    DisplacementFixture f;
    auto surface = EndFrames::With(marker(f.parts[0]->partFrame,"moving-at-point-surface"),
        std::make_shared<SaddleGeometry>(),{0.3,-0.4});
    auto ground = EndFrames::With(marker(f.system->asmFrame,"stationary-at-point-surface"),
        std::make_shared<SaddleGeometry>(),{-0.2,0.5});
    f.parts[0]->initializeLocally(); f.system->asmFrame->initializeLocally();
    surface->parameterIndex(24); ground->parameterIndex(26); f.stateSize = 28;
    f.apply(f.state());
    for (size_t axis = 0; axis < 3; ++axis) {
        checkAtPointConstraint(f,AtPointConstraintIeqsJeqs::With(surface,f.frames[1],axis));
        checkAtPointConstraint(f,AtPointConstraintIesJeqs::With(ground,surface,axis));
        checkAtPointConstraint(f,AtPointConstraintIeqsJes::With(surface,ground,axis));
    }
}

TEST(ParameterizedAtPointConstraint, AnalyticCircleLineAndSharedJointRows) {
    Roller r; r.initialize();
    auto joint = JointIJ::With();
    joint->eFrmI = r.roller; joint->eFrmJ = r.track;
    r.system->addJoint(joint);
    auto x = AtPointConstraintIeJe::With(r.roller,r.track,0);
    auto y = AtPointConstraintIeJe::With(r.roller,r.track,1);
    joint->addConstraint(x); joint->addConstraint(y);
    EXPECT_EQ(x->dispIeJeO,y->dispIeJeO);
    joint->initializeLocally(); joint->initializeGlobally(); joint->postInput();
    r.part->iqX(0); r.part->iqE(3);
    EXPECT_EQ(r.system->numberContactParameters(7),9);
    x->iG = 9; y->iG = 10; joint->useEquationNumbers();
    const double theta = -0.4, u = 0.3;
    r.roller->setParameters({theta}); r.track->setParameters({u});
    r.part->postPosICIteration(); r.system->asmFrame->postPosICIteration();
    x->lam = 2; y->lam = -3;
    joint->postPosICIteration();
    auto residual = FullColumn<double>::With(11,0);
    joint->fillPosICError(residual);
    const double first = 2*std::sin(theta)+3*std::cos(theta);
    const double second = 2*std::cos(theta)-3*std::sin(theta);
    EXPECT_NEAR(residual->at(9),-u-std::cos(theta),1e-12);
    EXPECT_NEAR(residual->at(10),-1-std::sin(theta),1e-12);
    EXPECT_NEAR(residual->at(r.roller->parameterIndex()),first,1e-12);
    EXPECT_NEAR(residual->at(r.track->parameterIndex()),-2,1e-12);
    auto matrix = std::make_shared<SparseMatrix<double>>(11,11);
    joint->fillPosICJacob(matrix);
    const auto s = r.roller->parameterIndex(), t = r.track->parameterIndex();
    EXPECT_NEAR(entry(matrix,s,s),second,1e-12);
    EXPECT_NEAR(entry(matrix,5,s),2*second,1e-12);
    EXPECT_NEAR(entry(matrix,s,5),2*second,1e-12);
    EXPECT_NEAR(entry(matrix,s,9),std::sin(theta),1e-12);
    EXPECT_NEAR(entry(matrix,s,10),-std::cos(theta),1e-12);
    EXPECT_NEAR(entry(matrix,t,9),-1,1e-12);
    EXPECT_DOUBLE_EQ(entry(matrix,s,t),0);
    auto generalized = FullColumn<double>::With(4,0);
    for (size_t a = 0; a < 4; ++a) generalized->at(a) = residual->at(3+a);
    const auto bodyMoment = r.roller->aBOp()->timesFullColumn(generalized)->times(0.5);
    EXPECT_NEAR(bodyMoment->at(2),first,1e-12);
}

TEST(ParameterizedAtPointConstraint, LifecycleRenumberingAndRejectedConstruction) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"at-point-lifecycle-ground"),
        std::make_shared<CircleContactGeometry>(1),{0.2});
    f.frames[0]->parameterIndex(SIZE_MAX);
    auto c = AtPointConstraintIeqsJes::With(f.frames[0],ground,0);
    c->initializeLocally(); c->initializeGlobally(); c->postInput();
    EXPECT_TRUE(std::isfinite(c->aG));
    f.frames[0]->parameterIndex(21); ground->parameterIndex(24);
    c->iG = 25; c->useEquationNumbers(); c->lam = 1;
    auto before = FullColumn<double>::With(26,0);
    c->fillPosICError(before);
    f.frames[0]->parameterIndex(23); ground->parameterIndex(22);
    c->useEquationNumbers();
    auto after = FullColumn<double>::With(26,0);
    c->fillPosICError(after);
    EXPECT_NEAR(after->at(23),before->at(21),1e-12);
    EXPECT_NEAR(after->at(22),before->at(24),1e-12);
    EXPECT_DOUBLE_EQ(after->at(21),0); EXPECT_DOUBLE_EQ(after->at(24),0);
    ground->parameterIndex(SIZE_MAX); c->postPosICIteration();
    auto unnumbered = FullColumn<double>::With(26,0);
    auto matrix = std::make_shared<SparseMatrix<double>>(26,26);
    EXPECT_THROW(c->fillPosICError(unnumbered),SimulationStoppingError);
    EXPECT_THROW(c->fillPosICJacob(matrix),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(unnumbered->maxMagnitude(),0);
    for (size_t a = 0; a < 26; ++a) for (size_t b = 0; b < 26; ++b)
        EXPECT_DOUBLE_EQ(entry(matrix,a,b),0);

    EXPECT_THROW(AtPointConstraintIesJeqs::With(f.frames[0],f.frames[1],0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeqsJes::With(f.frames[0],f.frames[1],0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeqsJeqs::With(ground,f.frames[1],0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(f.frames[0],ground,3),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(nullptr,ground,0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(f.frames[0],f.frames[0],0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(ground,ground,0),SimulationStoppingError);
    auto ordinary = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    EXPECT_THROW(AtPointConstraintIeJe::With(f.frames[0],ordinary,0),SimulationStoppingError);
    AtPointConstraintIeqJe raw(f.frames[0],ground,0);
    EXPECT_THROW(raw.initialize(),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeqtJeq::With(f.frames[0],f.frames[1],0),SimulationStoppingError);
    Roller other;
    EXPECT_THROW(AtPointConstraintIeJe::With(f.frames[0],other.track,0),SimulationStoppingError);
}

TEST(ContactParameterAssembly, RejectsMismatchedDifferentialsBeforeWriting) {
    DisplacementFixture f;
    ContactParameterConstraint assembly;
    assembly.frames(f.frames[0],f.frames[1]);
    ASSERT_TRUE(assembly.useEquationNumbers());
    const size_t n = assembly.coordinateIndices().size();
    EXPECT_THROW(assembly.update(ContactDetail::Scalar(0,n-1)),SimulationStoppingError);
    auto row = FullColumn<double>::With(25,0);
    EXPECT_THROW(assembly.addResidual(row,1),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(row->maxMagnitude(),0);
    auto scalar = ContactDetail::Scalar(0,n);
    scalar.hessian[0].pop_back();
    EXPECT_THROW(assembly.update(scalar),SimulationStoppingError);
    assembly.update(ContactDetail::Scalar(0,n));
    EXPECT_NO_THROW(assembly.addResidual(row,1));
}

namespace {
    void checkTranslationConstraint(DisplacementFixture& f,
        const std::shared_ptr<TranslationConstraintIeJe>& c) {
        c->initializeLocally();
        c->initializeGlobally();
        c->postInput();
        c->iG = f.stateSize;
        c->useEquationNumbers();
        c->setConstant(0.17);
        c->lam = 2.3;
        c->postPosICIteration();
        const auto state = f.state();
        const size_t n = f.stateSize+1;
        auto residual = [&]() {
            auto result = FullColumn<double>::With(n,0);
            c->fillPosICError(result);
            return result;
        };
        const auto value = [&]() {
            const auto axis = c->eFrmI->aAjOe(c->axisI);
            const auto delta = c->eFrmJ->rOeO->minusFullColumn(c->eFrmI->rOeO);
            return axis->dot(delta)/axis->length()-0.17;
        };
        const auto baseResidual = residual();
        EXPECT_NEAR(baseResidual->at(c->iG),value(),1e-12);
        auto jacobian = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosICJacob(jacobian);
        const double h = 1e-6;
        for (size_t b = 0; b < n; ++b) {
            SCOPED_TRACE(b);
            auto plus = state->copy(), minus = state->copy();
            if (b < f.stateSize) {
                plus->at(b) += h; minus->at(b) -= h;
                f.apply(plus);
            } else c->lam += h;
            c->postPosICIteration();
            const auto rp = residual();
            const auto vp = value();
            if (b < f.stateSize) f.apply(minus);
            else c->lam -= 2*h;
            c->postPosICIteration();
            const auto rm = residual();
            if (b < f.stateSize)
                EXPECT_NEAR(baseResidual->at(b),2.3*(vp-value())/(2*h),8e-8);
            for (size_t a = 0; a < n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jacobian,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam = 2.3;
            f.apply(state); c->postPosICIteration();
        }
        auto kine = std::make_shared<SparseMatrix<double>>(n,n);
        auto vel = std::make_shared<SparseMatrix<double>>(n,n);
        auto acc = std::make_shared<SparseMatrix<double>>(n,n);
        auto stat = std::make_shared<SparseMatrix<double>>(n,n);
        auto fpy = std::make_shared<SparseMatrix<double>>(n,n);
        auto fpydot = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosKineJacob(kine); c->fillVelICJacob(vel);
        c->fillAccICIterJacob(acc); c->fillStaticJacob(stat);
        c->fillpFpy(fpy); c->fillpFpydot(fpydot);
        for (size_t a = 0; a < n; ++a) for (size_t b = 0; b < n; ++b) {
            const double full = entry(jacobian,a,b);
            EXPECT_NEAR(entry(kine,a,b),a == c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(vel,a,b),(a == c->iG || b == c->iG) ? full : 0,1e-12);
            EXPECT_NEAR(entry(acc,a,b),entry(vel,a,b),1e-12);
            EXPECT_NEAR(entry(stat,a,b),full,1e-12);
            EXPECT_NEAR(entry(fpy,a,b),b != c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(fpydot,a,b),b == c->iG ? full : 0,1e-12);
        }
        auto sr = FullColumn<double>::With(n,0), dr = FullColumn<double>::With(n,0);
        c->fillStaticError(sr); c->fillDynError(dr);
        for (size_t a = 0; a < n; ++a) {
            EXPECT_NEAR(sr->at(a),baseResidual->at(a),1e-12);
            EXPECT_NEAR(dr->at(a),baseResidual->at(a),1e-12);
        }
        auto rates = FullColumn<double>::With(f.stateSize,0);
        auto acceleration = FullColumn<double>::With(f.stateSize,0);
        for (size_t a = 0; a < f.stateSize; ++a) {
            rates->at(a) = 0.07+0.013*a;
            acceleration->at(a) = -0.08+0.009*a;
        }
        f.system->asmFrame->setqsudot(rates);
        for (const auto& part : f.parts) {
            part->setqsudot(rates);
            auto pf = part->partFrame;
            pf->qXddotState = FullColumn<double>::With(3,0);
            pf->qEddotState = FullColumn<double>::With(4,0);
            for (size_t a = 0; a < 3; ++a) pf->qXddotState->at(a) = acceleration->at(pf->iqX()+a);
            for (size_t a = 0; a < 4; ++a) pf->qEddotState->at(a) = acceleration->at(pf->iqE()+a);
        }
        for (const auto& frame : {c->eFrmI,c->eFrmJ}) {
            std::vector<double> values(frame->sSize());
            for (size_t a = 0; a < values.size(); ++a) values[a] = acceleration->at(frame->parameterIndex()+a);
            frame->setParameterAccelerations(values);
        }
        c->preVelIC();
        auto velocityError = FullColumn<double>::With(n,0);
        c->fillVelICError(velocityError);
        EXPECT_DOUBLE_EQ(velocityError->maxMagnitude(),0);
        c->preAccIC(); c->lam = 2.3;
        auto accelerationError = FullColumn<double>::With(n,0);
        c->fillAccICIterError(accelerationError);
        const double dt = 1e-4, v0 = value();
        auto forward = state->copy(), backward = state->copy();
        for (size_t a = 0; a < f.stateSize; ++a) {
            forward->at(a) += dt*rates->at(a)+0.5*dt*dt*acceleration->at(a);
            backward->at(a) += -dt*rates->at(a)+0.5*dt*dt*acceleration->at(a);
        }
        f.apply(forward); const double vf = value();
        f.apply(backward); const double vb = value();
        EXPECT_NEAR(accelerationError->at(c->iG),(vf-2*v0+vb)/(dt*dt),2e-6);
        for (size_t a = 0; a < f.stateSize; ++a)
            EXPECT_NEAR(accelerationError->at(a),baseResidual->at(a),1e-12);
        f.apply(state); c->postPosICIteration();
        auto ti = FullColumn<double>::With(3,0), tj = FullColumn<double>::With(3,0);
        auto fi = FullColumn<double>::With(3,0), fj = FullColumn<double>::With(3,0);
        c->addToJointTorqueI(ti); c->addToJointTorqueJ(tj);
        c->addToJointForceI(fi); c->addToJointForceJ(fj);
        const auto axis = c->eFrmI->aAjOe(c->axisI);
        for (size_t a = 0; a < 3; ++a) {
            EXPECT_NEAR(fi->at(a),-c->lam*axis->at(a)/axis->length(),1e-12);
            EXPECT_NEAR(fj->at(a),-fi->at(a),1e-12);
        }
        const auto separation = c->eFrmJ->rOeO->minusFullColumn(c->eFrmI->rOeO);
        const auto transfer = separation->cross(fi);
        for (size_t a = 0; a < 3; ++a) {
            EXPECT_NEAR(ti->at(a),transfer->at(a),1e-12);
            EXPECT_NEAR(tj->at(a),0,1e-12);
        }
        // Include the couple on I from rotating the measuring direction.
        const auto netMoment = c->eFrmI->rOeO->cross(fi)->plusFullColumn(ti)->plusFullColumn(
            c->eFrmJ->rOeO->cross(fj))->plusFullColumn(tj);
        EXPECT_NEAR(netMoment->length(),0,1e-12);
        // Generalized moments must agree with force lever arms and endpoint couples.
        for (auto frame : {c->eFrmI,c->eFrmJ}) {
            if (!frame->has_qX()) continue;
            auto generalized = FullColumn<double>::With(4,0);
            for (size_t a = 0; a < 4; ++a) generalized->at(a) = baseResidual->at(frame->iqE()+a);
            const auto torque = frame->aBOp()->timesFullColumn(generalized)->times(0.5);
            const auto pf = dynamic_cast<PartFrame*>(frame->getPartFrame());
            ASSERT_NE(pf,nullptr);
            const auto lever = frame->rOeO->minusFullColumn(pf->rOpO());
            const auto expected = lever->cross(frame == c->eFrmI ? fi : fj)->plusFullColumn(
                frame == c->eFrmI ? ti : tj);
            for (size_t a = 0; a < 3; ++a) EXPECT_NEAR(torque->at(a),expected->at(a),1e-12);
        }
    }
}

TEST(ParameterizedTranslationConstraint, FactoriesAndIndependentAssemblyChecks) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"translation-ground"),
        std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
    ground->parameterIndex(24); f.stateSize = 25;
    ground->simUpdateAll();
    for (size_t axis = 0; axis < 3; ++axis) {
        auto both = TranslationConstraintIeJe::With(f.frames[0],f.frames[1],axis);
        auto fixedI = TranslationConstraintIeJe::With(ground,f.frames[0],axis);
        auto fixedJ = TranslationConstraintIeJe::With(f.frames[0],ground,axis);
        ASSERT_TRUE(std::dynamic_pointer_cast<TranslationConstraintIeqsJeqs>(both));
        ASSERT_TRUE(std::dynamic_pointer_cast<TranslationConstraintIesJeqs>(fixedI));
        ASSERT_TRUE(std::dynamic_pointer_cast<TranslationConstraintIeqsJes>(fixedJ));
        EXPECT_TRUE(std::dynamic_pointer_cast<TranslationConstraintIeqsJeqs>(
            TranslationConstraintIeqJeq::With(f.frames[0],f.frames[1],axis)));
        EXPECT_TRUE(std::dynamic_pointer_cast<TranslationConstraintIesJeqs>(
            TranslationConstraintIeJeq::With(ground,f.frames[0],axis)));
        EXPECT_TRUE(std::dynamic_pointer_cast<TranslationConstraintIeqsJes>(
            TranslationConstraintIeqJe::With(f.frames[0],ground,axis)));
        for (auto c : {both,fixedI,fixedJ}) {
            EXPECT_EQ(c->dispIeJeO->owner,c.get());
            EXPECT_EQ(c->riIeJeIe->owner,c.get());
            EXPECT_EQ(c->riIeJeIe->dispIeJeIe->geteFrmK(),c->eFrmI);
            checkTranslationConstraint(f,c);
        }
        // Reuse the same constraint objects after a finite change in geometry.
        f.frames[0]->setParameters({0.9+0.2*axis});
        ground->setParameters({-0.3+0.1*axis});
        f.apply(f.state());
        for (auto c : {both,fixedI,fixedJ}) checkTranslationConstraint(f,c);
    }
}

TEST(ParameterizedTranslationConstraint, MovingAndStationaryTwoParameterSurfaces) {
    DisplacementFixture f;
    auto surface = EndFrames::With(marker(f.parts[0]->partFrame,"moving-translation-surface"),
        std::make_shared<SaddleGeometry>(),{0.3,-0.4});
    auto ground = EndFrames::With(marker(f.system->asmFrame,"stationary-translation-surface"),
        std::make_shared<SaddleGeometry>(),{-0.2,0.5});
    f.parts[0]->initializeLocally(); f.system->asmFrame->initializeLocally();
    surface->parameterIndex(24); ground->parameterIndex(26); f.stateSize = 28;
    f.apply(f.state());
    for (size_t axis = 0; axis < 3; ++axis) {
        checkTranslationConstraint(f,TranslationConstraintIeqsJeqs::With(surface,f.frames[1],axis));
        checkTranslationConstraint(f,TranslationConstraintIesJeqs::With(ground,surface,axis));
        checkTranslationConstraint(f,TranslationConstraintIeqsJes::With(surface,ground,axis));
    }
}

TEST(ParameterizedTranslationConstraint, AnalyticCircleLineAndSharedJointRows) {
    Roller r; r.initialize();
    auto joint = JointIJ::With();
    joint->eFrmI = r.roller; joint->eFrmJ = r.track;
    r.system->addJoint(joint);
    auto tangent = TranslationConstraintIeJe::With(r.roller,r.track,0);
    auto normal = TranslationConstraintIeJe::With(r.roller,r.track,2);
    joint->addConstraint(tangent); joint->addConstraint(normal);
    EXPECT_EQ(tangent->dispIeJeO,normal->dispIeJeO);
    EXPECT_EQ(tangent->riIeJeIe->dispIeJeIe,normal->riIeJeIe->dispIeJeIe);
    joint->initializeLocally(); joint->initializeGlobally(); joint->postInput();
    r.part->iqX(0); r.part->iqE(3);
    EXPECT_EQ(r.system->numberContactParameters(7),9);
    tangent->iG = 9; normal->iG = 10; joint->useEquationNumbers();
    const double theta = -0.4, u = 0.3;
    const double sn = std::sin(theta), cs = std::cos(theta);
    r.roller->setParameters({theta}); r.track->setParameters({u});
    r.part->postPosICIteration(); r.system->asmFrame->postPosICIteration();
    tangent->lam = 2; normal->lam = -3;
    joint->postPosICIteration();
    auto residual = FullColumn<double>::With(11,0);
    joint->fillPosICError(residual);
    const double firstI = 2*(u*cs+sn)-3*(u*sn-cs);
    const double firstJ = 2*sn+3*cs;
    const double secondII = 2*(-u*sn+cs)-3*(u*cs+sn);
    const double secondIJ = 2*cs-3*sn;
    // Circle center (0,1), radius 1; track position (-u,0).
    EXPECT_NEAR(residual->at(9),u*sn-cs,1e-12);
    EXPECT_NEAR(residual->at(10),-u*cs-sn-1,1e-12);
    const auto s = r.roller->parameterIndex(), t = r.track->parameterIndex();
    EXPECT_NEAR(residual->at(s),firstI,1e-12);
    EXPECT_NEAR(residual->at(t),firstJ,1e-12);
    auto matrix = std::make_shared<SparseMatrix<double>>(11,11);
    joint->fillPosICJacob(matrix);
    EXPECT_NEAR(entry(matrix,s,s),secondII,1e-12);
    EXPECT_NEAR(entry(matrix,5,s),2*secondII,1e-12);
    EXPECT_NEAR(entry(matrix,s,5),2*secondII,1e-12);
    EXPECT_NEAR(entry(matrix,s,9),u*cs+sn,1e-12);
    EXPECT_NEAR(entry(matrix,s,10),u*sn-cs,1e-12);
    EXPECT_NEAR(entry(matrix,t,9),sn,1e-12);
    EXPECT_NEAR(entry(matrix,t,10),-cs,1e-12);
    EXPECT_NEAR(entry(matrix,s,t),secondIJ,1e-12);
    EXPECT_NEAR(entry(matrix,t,s),secondIJ,1e-12);
    EXPECT_NEAR(entry(matrix,5,t),2*secondIJ,1e-12);
    EXPECT_DOUBLE_EQ(entry(matrix,t,t),0);
    auto local = std::dynamic_pointer_cast<DispIeqsJeqsKeqs>(tangent->riIeJeIe->dispIeJeIe);
    ASSERT_TRUE(local);
    EXPECT_EQ(local->coordinateIndices().size(),9); // K=I does not add coordinates.
    auto generalized = FullColumn<double>::With(4,0);
    for (size_t k = 0; k < 4; ++k) generalized->at(k) = residual->at(3+k);
    const auto bodyMoment = r.roller->aBOp()->timesFullColumn(generalized)->times(0.5);
    EXPECT_NEAR(bodyMoment->at(2),firstI,1e-12);
}

TEST(ParameterizedTranslationConstraint, LifecycleRenumberingAndRejectedConstruction) {
    DisplacementFixture f;
    auto ground = EndFrames::With(marker(f.system->asmFrame,"translation-lifecycle-ground"),
        std::make_shared<CircleContactGeometry>(1),{0.2});
    f.frames[0]->parameterIndex(SIZE_MAX);
    auto c = TranslationConstraintIeqsJes::With(f.frames[0],ground,0);
    c->initializeLocally(); c->initializeGlobally(); c->postInput();
    EXPECT_TRUE(std::isfinite(c->aG));
    f.frames[0]->parameterIndex(21); ground->parameterIndex(24);
    c->iG = 25; c->useEquationNumbers(); c->lam = 1;
    auto before = FullColumn<double>::With(26,0);
    c->fillPosICError(before);
    f.frames[0]->parameterIndex(23); ground->parameterIndex(22);
    c->useEquationNumbers();
    auto after = FullColumn<double>::With(26,0);
    c->fillPosICError(after);
    EXPECT_NEAR(after->at(23),before->at(21),1e-12);
    EXPECT_NEAR(after->at(22),before->at(24),1e-12);
    EXPECT_DOUBLE_EQ(after->at(21),0); EXPECT_DOUBLE_EQ(after->at(24),0);
    ground->parameterIndex(SIZE_MAX); c->postPosICIteration();
    auto unnumbered = FullColumn<double>::With(26,0);
    auto matrix = std::make_shared<SparseMatrix<double>>(26,26);
    EXPECT_THROW(c->fillPosICError(unnumbered),SimulationStoppingError);
    EXPECT_THROW(c->fillPosICJacob(matrix),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(unnumbered->maxMagnitude(),0);
    for (size_t a = 0; a < 26; ++a) for (size_t b = 0; b < 26; ++b)
        EXPECT_DOUBLE_EQ(entry(matrix,a,b),0);

    EXPECT_THROW(TranslationConstraintIesJeqs::With(f.frames[0],f.frames[1],0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeqsJes::With(f.frames[0],f.frames[1],0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeqsJeqs::With(ground,f.frames[1],0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],ground,3),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(nullptr,ground,0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],f.frames[0],0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(ground,ground,0),SimulationStoppingError);
    auto ordinary = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],ordinary,0),SimulationStoppingError);
    TranslationConstraintIeqJe raw(f.frames[0],ground,0);
    EXPECT_THROW(raw.initialize(),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeqtJeq::With(f.frames[0],f.frames[1],0),SimulationStoppingError);
    Roller other;
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],other.track,0),SimulationStoppingError);
}
