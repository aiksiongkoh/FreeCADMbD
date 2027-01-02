#include "pch.h"
#include "NumericalChecks.h"
#include "GearJoint.h"
#include "RevRevJoint.h"
#include "SphSphJoint.h"
#include "ScrewConstraintIeJe.h"
#include "RackPinConstraintIeJe.h"

#include "ContactGeometry.h"
#include "GeneralSpline.h"
#include "EndFrames.h"
#include "EndFrameqs.h"
#include "MarkerFrameq.h"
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
#include "TranslationConstraintIeJe.h"
#include "DirectionCosineConstraintIeJe.h"
#include "AllowZRotation.h"
#include "ZRotation.h"
#include "AllowZRotationConstraintIeJe.h"
#include "RedundantConstraint.h"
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
#include "Units.h"
#include "PhysicalTime.h"
#include "AccuracySurvey.h"
#include "ASMTCVCVContact.h"
#include "ASMTIntermittentCurveCurveContact.h"
#include "ASMTCurveMarker.h"
#include "DispIeqsJeqsO.h"
#include "DispIeqsJeqsKeqs.h"
#include "DispIesJeqsO.h"
#include "DispIesJeqsKes.h"
#include "DispCompiIeJeKe.h"
#include "DispCompiIeJeIe.h"
#include "DispIeJeIe.h"
#include "DispIeqJeIeq.h"
#include "DispIeqJeqIeq.h"
#include "DispIeqtJeqIeqt.h"
#include "DispIeJeqIe.h"
#include "DispIetJeqIet.h"
#include "DispIeqsJeqsIeqs.h"
#include "DispIeqsJesIeqs.h"
#include "DispIesJeqsIes.h"
#include "DistxyIeJe.h"
#include "DistancexyConstraintIeJe.h"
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
#include "FullMotion.h"
#include "EndFramet.h"
#include "ScrewJoint.h"
#include "ConstantVelocityJoint.h"
#include "ConstVelConstraintIeJe.h"
#include "RackPinJoint.h"
#include "SymTime.h"
#include "Constant.h"
#include "EulerAngles.h"
#include <type_traits>
#include "VelRadIeJe.h"
#include "DispIeqJeqO.h"
#include "ASMTvrIJ.h"
#include "DispIeqJeqO.h"
#include "VelIeJeO.h"
#include "VelIeJeqO.h"
#include "VelIeqJeO.h"
#include "VelIeqJeqO.h"
#include "VelIeJeKe.h"
#include "OmeIeJeO.h"
#include "OmeIeJeqO.h"
#include "OmeIeqJeO.h"
#include "OmeIeqJeqO.h"
#include "OmeIeJeKe.h"
#include "OmeCompiIeJeKe.h"
#include "VelCompiIeJeKe.h"
#include "ASMTvIJKi.h"
#include "OmeCompiIeJeO.h"
#include "VelCompiIeJeO.h"
#include "ASMTOmegaIJKi.h"
#include "VelTotalIeJeO.h"
#include "VelTotalIeJeKe.h"
#include "OmeTotalIeJeO.h"
#include "OmeTotalIeJeKe.h"
#include "DistIeJe.h"
#include "DistanceConstraintIeJe.h"
#include "ForceTorqueInLine.h"
#include "AngleZIeJe.h"
#include "AngleZConstraintIeJe.h"
#include "RotationLimitIJ.h"
#include "OrbitAnglezIeJe.h"
#include "GearConstraintIeJe.h"
#include "DAngleXIeJe.h"
#include "DAngleYIeJe.h"
#include "ASMTdAngleIJy.h"
#include "ASMTdAngleIJx.h"
#include "DirectionCosineIeJeq.h"
#include "DirectionCosineIeqJeq.h"
#include "ASMTAngleIJz.h"
#include "ForceTorqueGeneral.h"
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

    void systemPhase(std::shared_ptr<System> system, void(Item::*phase)()) {
        system->partsJointsMotionsLimitsDo([&](auto item) { (item.get()->*phase)(); });
    }

    // Individual numerical tests still use System's dependency schedule. Register
    // their quantities/constraints before dispatching the requested lifecycle phase.
    void systemLifecycle(std::shared_ptr<Item> target,
                         void(Item::*phase)() = &Item::postPosICIteration) {
        const auto constraintTarget=std::dynamic_pointer_cast<ConstraintIeJe>(target);
        const auto frameI=constraintTarget ? constraintTarget->eFrmI : target->geteFrmI();
        const auto frameJ=constraintTarget ? constraintTarget->eFrmJ : target->geteFrmJ();
        auto system=frameI->root();
        struct TemporaryRegistration {
            System* system;
            std::vector<std::shared_ptr<DispIeJeO>> worlds;
            std::vector<std::shared_ptr<DispIeJeKe>> locals;
            std::vector<std::shared_ptr<DispIeJeIe>> inI;
            bool restore;
            ~TemporaryRegistration() {
                if(restore) { *system->dispIeJeOs=std::move(worlds); *system->dispIeJeKes=std::move(locals); *system->dispIeJeIes=std::move(inI); }
            }
        } registration{system,*system->dispIeJeOs,*system->dispIeJeKes,*system->dispIeJeIes,
                       bool(std::dynamic_pointer_cast<KinematicVectorIeJe>(target))};
        bool added=false;
        for(auto frame : {frameI,frameJ,target->geteFrmK()}) {
            if(!frame) continue;
            auto& endpoints=*frame->getMarkerFrame()->endFrames;
            if(std::find(endpoints.begin(),endpoints.end(),frame)==endpoints.end()) {
                endpoints.push_back(frame);
                frame->initializeLocally();
            }
        }
        const auto addWorld=[&](std::shared_ptr<DispIeJeO> world) {
            auto& worlds=*system->dispIeJeOs;
            if(std::find(worlds.begin(),worlds.end(),world)==worlds.end()) {
                world->owner=system; worlds.push_back(world); added=true;
            }
        };
        if(auto local=std::dynamic_pointer_cast<DispIeJeKe>(target)) {
            addWorld(local->dispIeJeO);
            auto& locals=*system->dispIeJeKes;
            if(std::find(locals.begin(),locals.end(),local)==locals.end()) {
                local->owner=system; locals.push_back(local); added=true;
            }
        } else if(auto local=std::dynamic_pointer_cast<DispIeJeIe>(target)) {
            addWorld(local->dispIeJeO);
            auto& locals=*system->dispIeJeIes;
            if(std::find(locals.begin(),locals.end(),local)==locals.end()) {
                local->owner=system; locals.push_back(local); added=true;
            }
        } else if(auto world=std::dynamic_pointer_cast<DispIeJeO>(target)) addWorld(world);
        else if(auto constraint=std::dynamic_pointer_cast<ConstraintIeJe>(target)) {
            bool registered=false;
            for(auto joint : *system->joints)
                if(std::find(joint->constraints->begin(),joint->constraints->end(),constraint)!=joint->constraints->end())
                    registered=true;
            if(!registered) {
                auto joint=JointIJ::With(); system->addJoint(joint);
                joint->addConstraint(constraint); added=true;
            }
        } else throw SimulationStoppingError("Expected a displacement or displacement constraint in the test schedule.");
        const auto dispatch=[&](void(Item::*message)()) {
            system->partsJointsMotionsLimitsDo([&](auto item) {
                try { (item.get()->*message)(); }
                catch(const std::exception& error) {
                    throw SimulationStoppingError(std::string("Test lifecycle at ")+typeid(*item).name()+": "+error.what());
                }
            });
        };
        const auto vectorTarget=std::dynamic_pointer_cast<KinematicVectorIeJe>(target);
        const bool initialized=vectorTarget && bool(vectorTarget->getVector());
        if((added && !initialized) || phase==&Item::initializeGlobally) dispatch(&Item::initializeGlobally);
        if(phase!=&Item::initializeGlobally) dispatch(phase);
    }

    template<class Displacement>
    void checkDisplacementDerivatives(DisplacementFixture& fixture, std::shared_ptr<Displacement> displacement) {
        const auto state=fixture.state();
        systemLifecycle(displacement,&Item::useEquationNumbers);
        const auto columns=displacement->coordinateIndices();
        const auto exact=std::array{displacement->component(0),displacement->component(1),displacement->component(2)};
        const double h=1e-6;
        for (size_t coordinate=0; coordinate<columns.size(); ++coordinate) {
            SCOPED_TRACE(columns[coordinate]);
            auto plus=state->copy(), minus=state->copy();
            plus->at(columns[coordinate])+=h; minus->at(columns[coordinate])-=h;
            fixture.apply(plus); systemLifecycle(displacement,&Item::postPosICIteration);
            const auto plusValue=displacement->getVector()->copy();
            const auto plusGradient=std::array{displacement->component(0).gradient,displacement->component(1).gradient,displacement->component(2).gradient};
            fixture.apply(minus); systemLifecycle(displacement,&Item::postPosICIteration);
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
        fixture.apply(state); systemLifecycle(displacement,&Item::postPosICIteration);
    }
}

namespace {
    void checkVelocityVectorDerivatives(DisplacementFixture& f, EndFrmsptr i, EndFrmsptr j, EndFrmsptr k = nullptr,
                                       std::shared_ptr<KinematicVectorRateIeJe> velocity = nullptr) {
        if(!velocity) {
            if(k) velocity=VelIeJeKe::With(i,j,k);
            else velocity=VelIeJeO::With(i,j);
        }
        std::shared_ptr<KinematicVectorRateIeJe> rateVector=velocity;
        const auto state=f.state();
        auto rates=FullColumn<double>::With(f.stateSize,0);
        for(auto part : f.parts) part->fillqsudot(rates);
        auto update=[&]() { i->simUpdateAll(); j->simUpdateAll(); if(k) k->simUpdateAll(); velocity->simUpdateAll(); };
        auto applyRates=[&](FColDsptr value) {
            for(auto part : f.parts) part->setqsudot(value);
            f.apply(state); update();
        };
        update();
        const double h=1e-6;
        for(size_t body=0;body<3;++body) for(size_t q=0;q<7;++q) {
            SCOPED_TRACE(body);
            SCOPED_TRACE(q);
            auto frame=f.parts[body]->partFrame.get();
            auto coordinate=q<3 ? rateVector->getpVectorpX(frame) : rateVector->getpVectorpE(frame);
            auto rate=q<3 ? rateVector->getpVectorpXdot(frame) : rateVector->getpVectorpEdot(frame);
            const auto a=coordinate ? coordinate->copy() : nullptr;
            const auto b=rate ? rate->copy() : nullptr;
            const auto column=q<3 ? q : q-3;
            auto plus=state->copy(),minus=state->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            f.apply(plus); update(); const auto vp=velocity->getVector()->copy();
            f.apply(minus); update(); const auto vm=velocity->getVector()->copy();
            for(size_t axis=0;axis<3;++axis)
                EXPECT_NEAR(a ? a->at(axis)->at(column) : 0,(vp->at(axis)-vm->at(axis))/(2*h),3e-8);
            f.apply(state); update();
            plus=rates->copy(); minus=rates->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            applyRates(plus); const auto rp=velocity->getVector()->copy();
            applyRates(minus); const auto rm=velocity->getVector()->copy();
            for(size_t axis=0;axis<3;++axis)
                EXPECT_NEAR(b ? b->at(axis)->at(column) : 0,(rp->at(axis)-rm->at(axis))/(2*h),3e-8);
            applyRates(rates);
        }
    }
}

TEST(FrameReuse, UniqueProductsAreReusedAndRetainedProductsAreDetached) {
    MarkerFrameq marker;
    auto frame = EndFrameq::With();
    frame->setMarkerFrame(&marker);
    marker.prOmOpE = FullMatrix<double>::With(3, 4);
    marker.pAOmpE = std::make_shared<FullColumn<FMatDsptr>>(4);
    for (size_t i = 0; i < 4; ++i) {
        marker.pAOmpE->at(i) = FullMatrix<double>::identitysptr(3);
        for (size_t j = 0; j < 3; ++j)
            marker.prOmOpE->at(j)->at(i) = 10 * i + j;
    }
    marker.rOmO = col({5, 6, 7});
    marker.aAOm = FullMatrix<double>::With({{0,-1,0}, {1,0,0}, {0,0,1}});
    frame->rmem = col({1, 2, 3});
    frame->aAme = FullMatrix<double>::With({{1,0,0}, {0,0,-1}, {0,1,0}});
    frame->simUpdateAll();

    // Weak observers do not prevent reuse.
    std::weak_ptr<FullColumn<double>> position = frame->rOeO;
    std::weak_ptr<FullMatrix<double>> rotation = frame->aAOe;
    std::weak_ptr<FullMatrix<double>> derivative = frame->pAOepE->at(0);
    frame->simUpdateAll();
    EXPECT_EQ(position.lock(), frame->rOeO);
    EXPECT_EQ(rotation.lock(), frame->aAOe);
    EXPECT_EQ(derivative.lock(), frame->pAOepE->at(0));

    auto savedPosition = frame->rOeO;
    auto savedRotation = frame->aAOe;
    auto savedDerivative = frame->pAOepE->at(0);
    auto savedRow = frame->pAOepE->at(1)->at(1);
    frame->rmem->at(1) = 4;
    frame->aAme = FullMatrix<double>::identitysptr(3);
    frame->simUpdateAll();
    EXPECT_EQ(savedPosition->at(0), 3);
    EXPECT_EQ(frame->rOeO->at(0), 1);
    EXPECT_EQ(savedRotation->atij(0, 2), 1);
    EXPECT_EQ(frame->aAOe->atij(0, 2), 0);
    EXPECT_EQ(savedDerivative->atij(1, 2), -1);
    EXPECT_EQ(savedRow->at(2), -1);
    for (size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(frame->pAOepE->at(i)->atij(1, 2), 0);
        EXPECT_EQ(frame->prOeOpE->atij(1, i), 10 * i + 5);
    }

    // Products can be replaced, but the live derivative block must reject aliased rows.
    frame->aAOe->at(0) = frame->aAOe->at(1);
    frame->simUpdateAll();
    EXPECT_NE(frame->aAOe->at(0), frame->aAOe->at(1));
    EXPECT_EQ(frame->aAOe->atij(0, 1), -1);
    frame->prOeOpE->at(0) = frame->prOeOpE->at(1);
    EXPECT_THROW(frame->simUpdateAll(), SimulationStoppingError);
}

TEST(FrameReuse, SharedInputsAndDamagedDestinationRowsUseCheckedProducts) {
    MarkerFrameq marker;
    auto frame = EndFrame::With();
    frame->setMarkerFrame(&marker);
    marker.rOmO = col({1, 2, 3});
    frame->rmem = col({4, 5, 6});
    frame->aAme = FullMatrix<double>::With({{0,-1,0}, {1,0,0}, {0,0,1}});
    frame->rOeO = marker.rOmO;
    frame->aAOe = marker.aAOm;
    frame->simUpdateAll();
    EXPECT_EQ(marker.rOmO->at(0), 1);
    EXPECT_EQ(marker.aAOm->atij(0, 0), 1);
    EXPECT_EQ(frame->rOeO->at(0), 5);
    EXPECT_EQ(frame->aAOe->atij(0, 1), -1);

    frame->aAOe->at(1).reset();
    frame->simUpdateAll();
    EXPECT_EQ(frame->aAOe->atij(1, 0), 1);
    marker.aAOm->at(1).reset();
    EXPECT_THROW(frame->simUpdateAll(), SimulationStoppingError);
}

TEST(FrameReuse, MovingAndStationaryContactsRestoreAcceptedGeometry) {
    Roller r;
    r.initialize();
    for (const auto& frame : {r.roller, r.track}) {
        frame->setParameters({0});
        frame->setParameterRates({2});
        frame->setParameterAccelerations({-3});
        frame->simUpdateAll();
        frame->postDynStep();
        auto position = frame->rOeO;
        auto rotation = frame->aAOe;
        frame->setParameters({0.75});
        frame->setParameterRates({-1});
        frame->setParameterAccelerations({5});
        frame->postDynOutput();
        EXPECT_NE(position->at(0), frame->rOeO->at(0));
        frame->restoreAcceptedState();
        EXPECT_EQ(frame->parameters().at(0), 0);
        EXPECT_EQ(frame->parameterRates().at(0), 2);
        EXPECT_EQ(frame->parameterAccelerations().at(0), -3);
        for (size_t i = 0; i < 3; ++i) {
            EXPECT_EQ(frame->rOeO->at(i), position->at(i));
            for (size_t j = 0; j < 3; ++j)
                EXPECT_EQ(frame->aAOe->atij(i, j), rotation->atij(i, j));
        }
    }

    auto marker = dynamic_cast<MarkerFrameq*>(r.roller->markerFrame);
    ASSERT_NE(marker, nullptr);
    auto position = marker->rOmO;
    auto rotation = marker->aAOm;
    auto row = marker->pAOmpE->at(1)->at(2);
    auto contactPosition = r.roller->rOeO;
    r.part->setqX(col({4, 5, 6}));
    r.part->setqE(col({0, 0, 1, 0}));
    r.part->postPosICIteration();
    EXPECT_EQ(position->at(0), 0);
    EXPECT_EQ(marker->rOmO->at(0), 4);
    EXPECT_EQ(rotation->atij(0, 0), 1);
    EXPECT_EQ(marker->aAOm->atij(0, 0), -1);
    EXPECT_NE(marker->pAOmpE->at(1)->at(2), row);
    EXPECT_EQ(contactPosition->at(0), 1);
    EXPECT_EQ(r.roller->rOeO->at(0), 3);
}

TEST(VelocityVector, FactorySelectsEndpointCoordinateHierarchy) {
    static_assert(std::is_base_of_v<VelIeJeO,VelIeJeqO>);
    static_assert(std::is_base_of_v<VelIeJeO,VelIeqJeO>);
    static_assert(std::is_base_of_v<VelIeqJeO,VelIeqJeqO>);
    DisplacementFixture f;
    auto support=marker(f.system->asmFrame,"velocityHierarchyGround");
    auto fixed=support->endFrames->at(0);
    auto moving=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1}));
    f.parts[0]->setqXdot(col({1,2,3}));
    f.parts[0]->setomeOpO(col({0,0,0}));
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    f.system->asmFrame->postPosICIteration();
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally();
    f.parts[0]->postPosICIteration();

    auto base=VelIeJeO::With(fixed,fixed);
    auto j=VelIeJeO::With(fixed,moving);
    auto i=VelIeJeO::With(moving,fixed);
    auto both=VelIeJeO::With(moving,moving);
    EXPECT_EQ(typeid(*base),typeid(VelIeJeO));
    EXPECT_EQ(typeid(*j),typeid(VelIeJeqO));
    EXPECT_EQ(typeid(*i),typeid(VelIeqJeO));
    EXPECT_EQ(typeid(*both),typeid(VelIeqJeqO));
    for(auto v : {base,j,i,both}) v->simUpdateAll();
    for(size_t axis=0;axis<3;++axis) {
        EXPECT_DOUBLE_EQ(base->getVector()->at(axis),0);
        EXPECT_NEAR(j->getVector()->at(axis),double(axis+1),1e-12);
        EXPECT_NEAR(i->getVector()->at(axis),-double(axis+1),1e-12);
        EXPECT_DOUBLE_EQ(both->getVector()->at(axis),0);
        for(size_t column=0;column<3;++column) {
            EXPECT_DOUBLE_EQ(j->getpVectorpXdotJ()->at(axis)->at(column),axis==column ? 1 : 0);
            EXPECT_DOUBLE_EQ(i->getpVectorpXdotI()->at(axis)->at(column),axis==column ? -1 : 0);
        }
    }
    EXPECT_EQ(j->getpVectorpEI(),nullptr);
    EXPECT_EQ(i->getpVectorpEJ(),nullptr);
    EXPECT_EQ(j->getpVectorpXdotI(),nullptr);
    EXPECT_EQ(i->getpVectorpXdotJ(),nullptr);
    EXPECT_DOUBLE_EQ(both->getpVectorpXdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
    EXPECT_DOUBLE_EQ(both->getpVectorpEdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
    EXPECT_NE(VelIeJeqO::With(fixed,moving),nullptr);
    EXPECT_NE(VelIeqJeO::With(moving,fixed),nullptr);
    EXPECT_NE(VelIeqJeqO::With(moving,moving),nullptr);
}

TEST(VelocityVector, HierarchyAnalyticRigidMotionAndConstructionContracts) {
    static_assert(std::is_abstract_v<KinematicVectorRateIeJe>);
    static_assert(std::is_base_of_v<KinematicVectorIeJe,VelIeJeO>);
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    for(size_t n=0;n<2;++n) {
        f.parts[n]->setqE(col({0,0,0,1}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    f.parts[0]->setqXdot(col({1,0,0})); f.parts[0]->setomeOpO(col({0,0,2}));
    f.parts[1]->setqXdot(col({0,3,0})); f.parts[1]->setomeOpO(col({0,0,-1}));
    i->rmem=col({1,0,0}); j->rmem=col({0,2,0});
    for(size_t n=0;n<2;++n) { f.parts[n]->initializeLocally(); f.parts[n]->initializeGlobally(); f.parts[n]->postPosICIteration(); }
    auto v=VelIeJeO::With(i,j);
    std::shared_ptr<Item> item=v;
    EXPECT_FALSE(item->isKineIJ()); EXPECT_TRUE(item->isKinedotIJ());
    item->preVelIC(); // Inherited lifecycle dispatch must update the vector.
    for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(v->getVector()->at(axis),axis<2 ? 1 : 0,1e-12);
    EXPECT_EQ(v->getpVectorpEK(),nullptr); EXPECT_EQ(v->getppVectorpEKpt(),nullptr);
    EXPECT_THROW(VelIeJeO::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(VelIeJeO::With(i,nullptr),SimulationStoppingError);
    EXPECT_THROW(VelIeJeO::With(EndFrame::With(),j),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(VelIeJeO::With(i,other.frames[0]),SimulationStoppingError);
    auto zero=VelIeJeO::With(i,i); zero->simUpdateAll();
    EXPECT_DOUBLE_EQ(zero->getVector()->length(),0);
    EXPECT_DOUBLE_EQ(zero->getpVectorpE(f.parts[0]->partFrame.get())->maxMagnitude(),0);
    EXPECT_DOUBLE_EQ(zero->getpVectorpXdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
    EXPECT_DOUBLE_EQ(zero->getpVectorpEdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
}

TEST(VelocityVector, BodyCoordinateAndRateJacobiansMatchFiniteDifferences) {
    DisplacementFixture f;
    auto support=marker(f.system->asmFrame,"velocityGround");
    auto fixed=support->endFrames->at(0);
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    f.system->asmFrame->postPosICIteration();
    for(bool parameterized : {false,true}) {
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        checkVelocityVectorDerivatives(f,i,j);
        checkVelocityVectorDerivatives(f,fixed,j);
        checkVelocityVectorDerivatives(f,i,fixed);
    }
    auto v=VelIeJeO::With(fixed,fixed); v->simUpdateAll();
    EXPECT_DOUBLE_EQ(v->getVector()->length(),0);
    EXPECT_EQ(v->getpVectorpEI(),nullptr); EXPECT_EQ(v->getpVectorpEdotJ(),nullptr);
    auto sameBodySupport=marker(f.parts[0]->partFrame,"velocitySameBody");
    sameBodySupport->rpmp=col({0.5,0.2,-0.3});
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    checkVelocityVectorDerivatives(f,f.frames[0]->getMarkerFrame()->endFrames->at(0),sameBodySupport->endFrames->at(0));
}

TEST(VelocityVector, ContactParameterRatesDoNotEnterMaterialVelocity) {
    Roller r; r.initialize();
    auto v=VelIeJeO::With(r.track,r.roller);
    for(double rate : {-10.0,0.0,7.0}) {
        r.roller->setParameterRates({rate}); r.track->setParameterRates({-2*rate});
        v->simUpdateAll();
        EXPECT_NEAR(v->getVector()->at(0),2,1e-12);
        EXPECT_NEAR(v->getVector()->at(1),0,1e-12);
        EXPECT_DOUBLE_EQ(v->getpVectorpSdotI()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(v->getpVectorpSdotJ()->maxMagnitude(),0);
    }
    r.part->setomeOpO(col({0,0,3})); r.part->postPosICIteration();
    for(double s : {0.1,0.7}) {
        r.roller->setParameters({s}); r.roller->simUpdateAll(); v->simUpdateAll();
        EXPECT_NEAR(v->getVector()->at(0),2-3*std::sin(s),1e-12);
        EXPECT_NEAR(v->getVector()->at(1),3*std::cos(s),1e-12);
        auto ds=v->getpVectorpSJ();
        EXPECT_NEAR(ds->at(0)->at(0),-3*std::cos(s),1e-12);
        EXPECT_NEAR(ds->at(1)->at(0),-3*std::sin(s),1e-12);
    }
}

TEST(VelocityVector, PrescribedMotionOnEitherEndpointContributesToValueAndJacobians) {
    DisplacementFixture f;
    auto i=EndFrameqt::With("velocityQT_I"),j=EndFrameqt::With("velocityQT_J");
    i->setMarkerFrame(f.frames[0]->getMarkerFrame()); j->setMarkerFrame(f.frames[1]->getMarkerFrame());
    auto time=f.system->time; auto zero=Constant::With(0);
    auto square=Symbolic::times(time,time);
    i->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{square,zero,zero});
    j->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,square,zero});
    i->initializeLocally(); i->initializeGlobally(); j->initializeLocally(); j->initializeGlobally();
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t);
        checkVelocityVectorDerivatives(f,i,j);
    }
    auto support=marker(f.system->asmFrame,"prescribedVelocityGround");
    auto stationary=EndFramet::With("velocityT"); stationary->setMarkerFrame(support.get());
    stationary->rmemBlks=i->rmemBlks;
    stationary->initializeLocally(); stationary->initializeGlobally();
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    stationary->simUpdateAll();
    auto v=VelIeJeO::With(support->endFrames->at(0),stationary); v->simUpdateAll();
    EXPECT_NEAR(v->getVector()->at(0),1.6,1e-12);
    EXPECT_EQ(v->getpVectorpEJ(),nullptr);
    EXPECT_EQ(v->getpVectorpXdotJ(),nullptr);
}

TEST(LocalVelocityVector, ProjectionHasNoTransportVelocityAndReportsItsReferenceFrame) {
    static_assert(std::is_base_of_v<KinematicVectorRateIeJe,VelIeJeKe>);
    static_assert(!std::is_base_of_v<VelIeJeO,VelIeJeKe>);
    DisplacementFixture f;
    for(size_t n=0;n<3;++n) {
        f.parts[n]->setqE(col({0,0,0,1}));
        f.parts[n]->setqXdot(col({0,0,0})); f.parts[n]->setomeOpO(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    const double halfRoot=std::sqrt(0.5);
    f.parts[2]->setqE(col({0,0,halfRoot,halfRoot}));
    f.parts[1]->setqXdot(col({1,2,3}));
    f.parts[2]->setomeOpO(col({0,0,5}));
    for(auto p : f.parts) { p->initializeLocally(); p->initializeGlobally(); p->postPosICIteration(); }
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto k=f.frames[2]->getMarkerFrame()->endFrames->at(0);
    auto v=VelIeJeKe::With(i,j,k);
    std::shared_ptr<Item> item=v;
    EXPECT_EQ(item->geteFrmK(),k);
    EXPECT_EQ(VelIeJeKe::With(i,j)->geteFrmK(),i);
    item->preVelIC();
    EXPECT_NEAR(v->getVector()->at(0),2,1e-12);
    EXPECT_NEAR(v->getVector()->at(1),-1,1e-12);
    EXPECT_NEAR(v->getVector()->at(2),3,1e-12);
    EXPECT_NEAR(v->getVector()->length(),std::sqrt(14.0),1e-12);
    EXPECT_DOUBLE_EQ(v->getpVectorpEdotK()->maxMagnitude(),0);
    EXPECT_DOUBLE_EQ(v->getpVectorpEdot(f.parts[2]->partFrame.get())->maxMagnitude(),0);
    f.parts[2]->setomeOpO(col({0,0,-7})); f.parts[2]->postPosICIteration();
    v->simUpdateAll(); EXPECT_NEAR(v->getVector()->at(0),2,1e-12);
    auto a=marker(f.system->asmFrame,"velocityStationaryA");
    auto b=marker(f.system->asmFrame,"velocityStationaryB"); b->rpmp=col({2,1,0});
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto stationary=VelIeJeKe::With(a->endFrames->at(0),b->endFrames->at(0),k);
    stationary->simUpdateAll(); EXPECT_DOUBLE_EQ(stationary->getVector()->length(),0);
    EXPECT_THROW(VelIeJeKe::With(nullptr,j,k),SimulationStoppingError);
    EXPECT_THROW(VelIeJeKe::With(i,nullptr,k),SimulationStoppingError);
    EXPECT_THROW(VelIeJeKe::With(i,j,EndFrame::With()),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(VelIeJeKe::With(i,j,other.frames[0]),SimulationStoppingError);
}

TEST(LocalVelocityVector, PhysicalBodyJacobiansHandleIndependentAliasedAndSharedBodyReferences) {
    DisplacementFixture f;
    auto support=marker(f.parts[0]->partFrame,"localVelocitySharedBody");
    support->rpmp=col({0.4,0.2,-0.3});
    auto shared=EndFrames::With(support,std::make_shared<EllipseContactGeometry>(0.6,1.2),{0.7});
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    auto ground=marker(f.system->asmFrame,"localVelocityFixedK");
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    for(bool parameterized : {false,true}) {
        SCOPED_TRACE(parameterized);
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto third=parameterized ? f.frames[2] : f.frames[2]->getMarkerFrame()->endFrames->at(0);
        auto sameBody=parameterized ? shared : support->endFrames->at(0);
        for(auto k : {i,j,third,sameBody,ground->endFrames->at(0)})
            checkVelocityVectorDerivatives(f,i,j,k);
    }
    auto first=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    checkVelocityVectorDerivatives(f,first,support->endFrames->at(0),first);
}

TEST(LocalVelocityVector, ContactParameterJacobiansIncludeReferenceBasisAndIgnoreParameterRates) {
    DisplacementFixture f;
    auto surfaceSupport=marker(f.parts[2]->partFrame,"localVelocitySurface");
    auto surface=EndFrames::With(surfaceSupport,std::make_shared<SaddleGeometry>(),{0.2,-0.3});
    f.parts[2]->initializeLocally(); f.parts[2]->initializeGlobally(); f.parts[2]->postPosICIteration();
    auto fixedSupport=marker(f.system->asmFrame,"localVelocityParameterReference");
    auto fixed=EndFrames::With(fixedSupport,std::make_shared<CircleContactGeometry>(1),{0.4});
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto i=f.frames[0],j=f.frames[1];
    checkVelocityVectorDerivatives(f,i,j,surface);
    for(auto k : {i,j,f.frames[2],surface,fixed}) {
        auto v=VelIeJeKe::With(i,j,k);
        auto update=[&]() { for(auto frame : {i,j,k}) frame->simUpdateAll(); v->simUpdateAll(); };
        update();
        const auto value=v->getVector()->copy();
        for(auto frame : {i,j,k}) {
            // Each shared frame parameter receives all of its I/J/K role terms.
            FMatDsptr exact;
            for(auto term : {frame==i ? v->getpVectorpSI() : nullptr,
                             frame==j ? v->getpVectorpSJ() : nullptr,
                             frame==k ? v->getpVectorpSK() : nullptr})
                if(term) exact=exact ? exact->plusFullMatrix(term) : term;
            ASSERT_TRUE(exact);
            const auto parameters=frame->parameters();
            for(size_t s=0;s<parameters.size();++s) {
                auto plus=parameters,minus=parameters; plus[s]+=1e-6; minus[s]-=1e-6;
                frame->setParameters(plus); update(); const auto vp=v->getVector()->copy();
                frame->setParameters(minus); update();
                for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(exact->at(axis)->at(s),(vp->at(axis)-v->getVector()->at(axis))/(2e-6),3e-8);
                frame->setParameters(parameters); update();
            }
            frame->setParameterRates(std::vector<double>(frame->sSize(),9)); update();
            for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(v->getVector()->at(axis),value->at(axis),1e-12);
        }
        EXPECT_DOUBLE_EQ(v->getpVectorpSdotK()->maxMagnitude(),0);
    }
}

TEST(LocalVelocityVector, PrescribedReferenceRotationAndEndpointMotionRefreshTogether) {
    DisplacementFixture f;
    auto i=EndFrameqt::With("localVelocityQT_I"),j=EndFrameqt::With("localVelocityQT_J"),k=EndFrameqt::With("localVelocityQT_K");
    i->setMarkerFrame(f.frames[0]->getMarkerFrame()); j->setMarkerFrame(f.frames[1]->getMarkerFrame()); k->setMarkerFrame(f.frames[2]->getMarkerFrame());
    auto time=f.system->time; auto zero=Constant::With(0); auto square=Symbolic::times(time,time);
    i->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{square,zero,zero});
    j->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,square,zero});
    k->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,time}));
    for(auto frame : {i,j,k}) { frame->initializeLocally(); frame->initializeGlobally(); }
    for(double t : {0.2,0.8}) { f.system->mbdTimeValue(t); checkVelocityVectorDerivatives(f,i,j,k); }
}

TEST(AngularVelocityVector, FactorySelectsEndpointCoordinateHierarchy) {
    static_assert(std::is_base_of_v<OmeIeJeO,OmeIeJeqO>);
    static_assert(std::is_base_of_v<OmeIeJeO,OmeIeqJeO>);
    static_assert(std::is_base_of_v<OmeIeqJeO,OmeIeqJeqO>);
    DisplacementFixture f;
    auto support=marker(f.system->asmFrame,"angularHierarchyGround");
    auto fixed=support->endFrames->at(0);
    auto moving=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1}));
    f.parts[0]->setomeOpO(col({1,2,3}));
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    f.system->asmFrame->postPosICIteration();
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally();
    f.parts[0]->postPosICIteration();

    auto base=OmeIeJeO::With(fixed,fixed);
    auto j=OmeIeJeO::With(fixed,moving);
    auto i=OmeIeJeO::With(moving,fixed);
    auto both=OmeIeJeO::With(moving,moving);
    EXPECT_EQ(typeid(*base),typeid(OmeIeJeO));
    EXPECT_EQ(typeid(*j),typeid(OmeIeJeqO));
    EXPECT_EQ(typeid(*i),typeid(OmeIeqJeO));
    EXPECT_EQ(typeid(*both),typeid(OmeIeqJeqO));
    for(auto w : {base,j,i,both}) w->simUpdateAll();
    for(size_t axis=0;axis<3;++axis) {
        EXPECT_DOUBLE_EQ(base->getVector()->at(axis),0);
        EXPECT_NEAR(j->getVector()->at(axis),double(axis+1),1e-12);
        EXPECT_NEAR(i->getVector()->at(axis),-double(axis+1),1e-12);
        EXPECT_DOUBLE_EQ(both->getVector()->at(axis),0);
    }
    EXPECT_EQ(j->getpVectorpEI(),nullptr);
    EXPECT_EQ(i->getpVectorpEJ(),nullptr);
    EXPECT_NE(j->getpVectorpEdotJ(),nullptr);
    EXPECT_NE(i->getpVectorpEdotI(),nullptr);
    EXPECT_DOUBLE_EQ(both->getpVectorpEdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
    EXPECT_NE(OmeIeJeqO::With(fixed,moving),nullptr);
    EXPECT_NE(OmeIeqJeO::With(moving,fixed),nullptr);
    EXPECT_NE(OmeIeqJeqO::With(moving,moving),nullptr);
}

TEST(AngularVelocityVector, AnalyticRigidMotionAndConstructionContracts) {
    static_assert(std::is_base_of_v<KinematicVectorRateIeJe,OmeIeJeO>);
    DisplacementFixture f;
    auto i=f.frames[0],j=f.frames[1];
    for(size_t n=0;n<2;++n) f.parts[n]->setqE(col({0,0,0,1}));
    f.parts[0]->setomeOpO(col({1,2,3})); f.parts[1]->setomeOpO(col({-2,4,1}));
    for(size_t n=0;n<2;++n) {
        f.parts[n]->initializeLocally(); f.parts[n]->initializeGlobally(); f.parts[n]->postPosICIteration();
    }
    auto w=OmeIeJeO::With(i,j);
    std::shared_ptr<Item> item=w;
    EXPECT_FALSE(item->isKineIJ()); EXPECT_TRUE(item->isKinedotIJ());
    item->preVelIC();
    const auto expected=col({-3,2,-2});
    for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(w->getVector()->at(axis),expected->at(axis),1e-12);
    EXPECT_EQ(w->getpVectorpEK(),nullptr); EXPECT_EQ(w->getppVectorpEKpt(),nullptr);
    EXPECT_EQ(w->getpVectorpEdotK(),nullptr);
    EXPECT_THROW(OmeIeJeO::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(OmeIeJeO::With(i,nullptr),SimulationStoppingError);
    EXPECT_THROW(OmeIeJeO::With(EndFrame::With(),j),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(OmeIeJeO::With(i,other.frames[0]),SimulationStoppingError);
    auto zero=OmeIeJeO::With(i,i); zero->simUpdateAll();
    EXPECT_DOUBLE_EQ(zero->getVector()->length(),0);
    EXPECT_DOUBLE_EQ(zero->getpVectorpE(f.parts[0]->partFrame.get())->maxMagnitude(),0);
    EXPECT_DOUBLE_EQ(zero->getpVectorpEdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
}

TEST(AngularVelocityVector, BodyCoordinateAndRateJacobiansMatchFiniteDifferences) {
    DisplacementFixture f;
    auto support=marker(f.system->asmFrame,"angularGround");
    auto fixed=support->endFrames->at(0);
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    f.system->asmFrame->postPosICIteration();
    for(bool parameterized : {false,true}) {
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        checkVelocityVectorDerivatives(f,i,j,nullptr,OmeIeJeO::With(i,j));
        checkVelocityVectorDerivatives(f,fixed,j,nullptr,OmeIeJeO::With(fixed,j));
        checkVelocityVectorDerivatives(f,i,fixed,nullptr,OmeIeJeO::With(i,fixed));
    }
    auto sameBody=marker(f.parts[0]->partFrame,"angularSameBody")->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    checkVelocityVectorDerivatives(f,f.frames[0],sameBody,nullptr,OmeIeJeO::With(f.frames[0],sameBody));
    auto zero=OmeIeJeO::With(fixed,fixed); zero->simUpdateAll();
    EXPECT_DOUBLE_EQ(zero->getVector()->length(),0);
    EXPECT_EQ(zero->getpVectorpEI(),nullptr); EXPECT_EQ(zero->getpVectorpEdotJ(),nullptr);
}

TEST(AngularVelocityVector, ContactParameterPositionsAndRatesDoNotEnterMaterialSpin) {
    Roller r; r.initialize();
    r.part->setomeOpO(col({0,0,3})); r.part->postPosICIteration();
    auto w=OmeIeJeO::With(r.track,r.roller);
    for(double s : {0.1,0.7}) for(double rate : {-10.0,0.0,7.0}) {
        r.roller->setParameters({s}); r.roller->setParameterRates({rate});
        r.track->setParameters({2*s}); r.track->setParameterRates({-2*rate});
        r.roller->simUpdateAll(); r.track->simUpdateAll(); w->simUpdateAll();
        for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(w->getVector()->at(axis),axis==2 ? 3 : 0,1e-12);
        EXPECT_DOUBLE_EQ(w->getpVectorpSI()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(w->getpVectorpSJ()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(w->getpVectorpSdotI()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(w->getpVectorpSdotJ()->maxMagnitude(),0);
    }
}

TEST(AngularVelocityVector, PrescribedRotationContributesToValueAndJacobians) {
    DisplacementFixture f;
    auto i=EndFrameqt::With("angularQT_I"),j=EndFrameqt::With("angularQT_J");
    i->setMarkerFrame(f.frames[0]->getMarkerFrame()); j->setMarkerFrame(f.frames[1]->getMarkerFrame());
    auto time=f.system->time; auto zero=Constant::With(0); auto square=Symbolic::times(time,time);
    i->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{time,square,zero}));
    j->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,time,square}));
    for(auto frame : {i,j}) { frame->initializeLocally(); frame->initializeGlobally(); }
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t);
        checkVelocityVectorDerivatives(f,i,j,nullptr,OmeIeJeO::With(i,j));
        checkVelocityVectorDerivatives(f,i,i,nullptr,OmeIeJeO::With(i,i));
    }
    auto support=marker(f.system->asmFrame,"prescribedAngularGround");
    auto stationary=EndFramet::With("angularT"); stationary->setMarkerFrame(support.get());
    stationary->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,square}));
    stationary->initializeLocally(); stationary->initializeGlobally();
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    stationary->simUpdateAll();
    auto w=OmeIeJeO::With(support->endFrames->at(0),stationary); w->simUpdateAll();
    for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(w->getVector()->at(axis),axis==2 ? 1.6 : 0,1e-12);
    EXPECT_EQ(w->getpVectorpEJ(),nullptr); EXPECT_EQ(w->getpVectorpEdotJ(),nullptr);
}

TEST(LocalAngularVelocityVector, ProjectionHasNoTransportSpinAndReportsItsReferenceFrame) {
    static_assert(std::is_base_of_v<KinematicVectorRateIeJe,OmeIeJeKe>);
    static_assert(!std::is_base_of_v<OmeIeJeO,OmeIeJeKe>);
    DisplacementFixture f;
    f.parts[1]->setomeOpO(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    for(size_t n=0;n<3;++n) {
        f.parts[n]->setqE(col({0,0,0,1}));
        f.parts[n]->setqXdot(col({0,0,0})); f.parts[n]->setomeOpO(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    const double halfRoot=std::sqrt(0.5);
    f.parts[2]->setqE(col({0,0,halfRoot,halfRoot}));
    f.parts[1]->setomeOpO(col({1,2,3}));
    f.parts[2]->setomeOpO(col({0,0,5}));
    for(auto p : f.parts) { p->initializeLocally(); p->initializeGlobally(); p->postPosICIteration(); }
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto k=f.frames[2]->getMarkerFrame()->endFrames->at(0);
    auto v=OmeIeJeKe::With(i,j,k);
    std::shared_ptr<Item> item=v;
    EXPECT_EQ(item->geteFrmK(),k);
    EXPECT_EQ(OmeIeJeKe::With(i,j)->geteFrmK(),i);
    item->preVelIC();
    EXPECT_NEAR(v->getVector()->at(0),2,1e-12);
    EXPECT_NEAR(v->getVector()->at(1),-1,1e-12);
    EXPECT_NEAR(v->getVector()->at(2),3,1e-12);
    EXPECT_NEAR(v->getVector()->length(),std::sqrt(14.0),1e-12);
    EXPECT_DOUBLE_EQ(v->getpVectorpEdotK()->maxMagnitude(),0);
    EXPECT_DOUBLE_EQ(v->getpVectorpEdot(f.parts[2]->partFrame.get())->maxMagnitude(),0);
    f.parts[2]->setomeOpO(col({0,0,-7})); f.parts[2]->postPosICIteration();
    v->simUpdateAll(); EXPECT_NEAR(v->getVector()->at(0),2,1e-12);
    auto a=marker(f.system->asmFrame,"angularStationaryA");
    auto b=marker(f.system->asmFrame,"angularStationaryB"); b->rpmp=col({2,1,0});
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto stationary=OmeIeJeKe::With(a->endFrames->at(0),b->endFrames->at(0),k);
    stationary->simUpdateAll(); EXPECT_DOUBLE_EQ(stationary->getVector()->length(),0);
    EXPECT_THROW(OmeIeJeKe::With(nullptr,j,k),SimulationStoppingError);
    EXPECT_THROW(OmeIeJeKe::With(i,nullptr,k),SimulationStoppingError);
    EXPECT_THROW(OmeIeJeKe::With(i,j,EndFrame::With()),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(OmeIeJeKe::With(i,j,other.frames[0]),SimulationStoppingError);
}

TEST(LocalAngularVelocityVector, PhysicalBodyJacobiansHandleIndependentAliasedAndSharedBodyReferences) {
    DisplacementFixture f;
    f.parts[1]->setomeOpO(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    auto support=marker(f.parts[0]->partFrame,"localAngularVelocitySharedBody");
    support->rpmp=col({0.4,0.2,-0.3});
    auto shared=EndFrames::With(support,std::make_shared<EllipseContactGeometry>(0.6,1.2),{0.7});
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    auto ground=marker(f.system->asmFrame,"localAngularVelocityFixedK");
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    for(bool parameterized : {false,true}) {
        SCOPED_TRACE(parameterized);
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto third=parameterized ? f.frames[2] : f.frames[2]->getMarkerFrame()->endFrames->at(0);
        auto sameBody=parameterized ? shared : support->endFrames->at(0);
        for(auto k : {i,j,third,sameBody,ground->endFrames->at(0)})
            checkVelocityVectorDerivatives(f,i,j,k,OmeIeJeKe::With(i,j,k));
    }
    auto first=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    checkVelocityVectorDerivatives(f,first,support->endFrames->at(0),first,OmeIeJeKe::With(first,support->endFrames->at(0),first));
}

TEST(LocalAngularVelocityVector, ContactParameterJacobiansIncludeReferenceBasisAndIgnoreParameterRates) {
    DisplacementFixture f;
    f.parts[1]->setomeOpO(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    auto surfaceSupport=marker(f.parts[2]->partFrame,"localAngularVelocitySurface");
    auto surface=EndFrames::With(surfaceSupport,std::make_shared<SaddleGeometry>(),{0.2,-0.3});
    f.parts[2]->initializeLocally(); f.parts[2]->initializeGlobally(); f.parts[2]->postPosICIteration();
    auto fixedSupport=marker(f.system->asmFrame,"localAngularVelocityParameterReference");
    auto fixed=EndFrames::With(fixedSupport,std::make_shared<CircleContactGeometry>(1),{0.4});
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto i=f.frames[0],j=f.frames[1];
    checkVelocityVectorDerivatives(f,i,j,surface,OmeIeJeKe::With(i,j,surface));
    for(auto k : {i,j,f.frames[2],surface,fixed}) {
        auto v=OmeIeJeKe::With(i,j,k);
        auto update=[&]() { for(auto frame : {i,j,k}) frame->simUpdateAll(); v->simUpdateAll(); };
        update();
        const auto value=v->getVector()->copy();
        for(auto frame : {i,j,k}) {
            // Each shared frame parameter receives all of its I/J/K role terms.
            FMatDsptr exact;
            for(auto term : {frame==i ? v->getpVectorpSI() : nullptr,
                             frame==j ? v->getpVectorpSJ() : nullptr,
                             frame==k ? v->getpVectorpSK() : nullptr})
                if(term) exact=exact ? exact->plusFullMatrix(term) : term;
            ASSERT_TRUE(exact);
            const auto parameters=frame->parameters();
            for(size_t s=0;s<parameters.size();++s) {
                auto plus=parameters,minus=parameters; plus[s]+=1e-6; minus[s]-=1e-6;
                frame->setParameters(plus); update(); const auto vp=v->getVector()->copy();
                frame->setParameters(minus); update();
                for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(exact->at(axis)->at(s),(vp->at(axis)-v->getVector()->at(axis))/(2e-6),3e-8);
                frame->setParameters(parameters); update();
            }
            frame->setParameterRates(std::vector<double>(frame->sSize(),9)); update();
            for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(v->getVector()->at(axis),value->at(axis),1e-12);
        }
        EXPECT_DOUBLE_EQ(v->getpVectorpSdotK()->maxMagnitude(),0);
    }
}

TEST(LocalAngularVelocityVector, PrescribedReferenceRotationAndEndpointMotionRefreshTogether) {
    DisplacementFixture f;
    f.parts[1]->setomeOpO(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    auto i=EndFrameqt::With("localAngularVelocityQT_I"),j=EndFrameqt::With("localAngularVelocityQT_J"),k=EndFrameqt::With("localAngularVelocityQT_K");
    i->setMarkerFrame(f.frames[0]->getMarkerFrame()); j->setMarkerFrame(f.frames[1]->getMarkerFrame()); k->setMarkerFrame(f.frames[2]->getMarkerFrame());
    auto time=f.system->time; auto zero=Constant::With(0); auto square=Symbolic::times(time,time);
    i->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{time,square,zero}));
    j->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,time,square}));
    k->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,time}));
    for(auto frame : {i,j,k}) { frame->initializeLocally(); frame->initializeGlobally(); }
    for(double t : {0.2,0.8}) { f.system->mbdTimeValue(t); checkVelocityVectorDerivatives(f,i,j,k,OmeIeJeKe::With(i,j,k)); }
}

TEST(AngularVelocityComponent, AnalyticProjectionLifecycleAndConstruction) {
    DisplacementFixture f;
    for(auto part : f.parts) {
        part->setqE(col({0,0,0,1})); part->setomeOpO(col({0,0,0}));
    }
    const auto s=std::sqrt(0.5);
    f.parts[2]->setqE(col({0,0,s,s}));
    f.parts[1]->setomeOpO(col({1,2,3}));
    f.parts[2]->setomeOpO(col({0,0,5}));
    for(auto part : f.parts) part->postPosICIteration();
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto k=f.frames[2]->getMarkerFrame()->endFrames->at(0);
    const std::array<double,3> expected{2,-1,3};
    for(size_t axis=0;axis<3;++axis) {
        auto component=OmeCompiIeJeKe::With(i,j,k,axis);
        std::shared_ptr<KinematicScalarRateIeJe> rate=component;
        EXPECT_FALSE(rate->isKineIJ()); EXPECT_TRUE(rate->isKinedotIJ());
        EXPECT_EQ(rate->geteFrmK(),k);
        ASSERT_TRUE(component->omeIeJeKe);
        EXPECT_EQ(component->omeIeJeKe->owner,component.get());
        rate->initializeLocally(); rate->initializeGlobally(); rate->preVelIC();
        EXPECT_NEAR(rate->value(),expected[axis],1e-12);
        f.parts[1]->setomeOpO(col({2,4,6})); f.parts[1]->postPosICIteration();
        rate->postDynCorrectorIteration();
        EXPECT_NEAR(rate->value(),2*expected[axis],1e-12);
        f.parts[1]->setomeOpO(col({1,2,3})); f.parts[1]->postPosICIteration();
        EXPECT_DOUBLE_EQ(rate->pvaluepEdotK()->maxMagnitude(),0);
    }
    EXPECT_EQ(OmeCompiIeJeKe::With(i,j,nullptr,0)->geteFrmK(),i);
    auto asmt=ASMTOmegaIJKi::With();
    EXPECT_EQ(typeid(*asmt->kinematicWith(i,j,j,0)),typeid(OmeCompiIeJeKe));
    EXPECT_EQ(typeid(*asmt->mbdClassNew()),typeid(OmeCompiIeJeKe));
    EXPECT_THROW(OmeCompiIeJeKe::With(i,j,k,3),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeKe::With(nullptr,j,k,0),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeKe::With(i,nullptr,k,0),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeKe::With(nullptr,nullptr,k,0),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeKe::With(i,j,EndFrame::With(),0),SimulationStoppingError);
}

TEST(AngularVelocityComponent, BodyJacobiansMatchFiniteDifferencesWithAliasedReferences) {
    DisplacementFixture f;
    f.parts[1]->setomeOpO(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    auto i=f.frames[0],j=f.frames[1];
    auto shared=marker(f.parts[0]->partFrame,"angularComponentShared")->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    const auto state=f.state();
    auto rates=FullColumn<double>::With(f.stateSize,0);
    for(auto part : f.parts) part->fillqsudot(rates);
    const double h=1e-6;
    for(auto k : {f.frames[2],i,j,shared}) for(size_t axis=0;axis<3;++axis) {
        SCOPED_TRACE(axis);
        auto component=OmeCompiIeJeKe::With(i,j,k,axis);
        auto update=[&]() { i->simUpdateAll(); j->simUpdateAll(); k->simUpdateAll(); component->simUpdateAll(); };
        auto applyRates=[&](FColDsptr value) {
            for(auto part : f.parts) part->setqsudot(value);
            f.apply(state); update();
        };
        update();
        for(size_t body=0;body<3;++body) for(size_t q=0;q<7;++q) {
            SCOPED_TRACE(body);
            SCOPED_TRACE(q);
            auto frame=f.parts[body]->partFrame.get();
            const auto column=q<3 ? q : q-3;
            auto a=q<3 ? component->pvaluepX(frame) : component->pvaluepE(frame);
            auto b=q<3 ? component->pvaluepXdot(frame) : component->pvaluepEdot(frame);
            auto plus=state->copy(),minus=state->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            f.apply(plus); update(); const auto vp=component->value();
            f.apply(minus); update(); const auto vm=component->value();
            EXPECT_NEAR(a ? a->at(column) : 0,(vp-vm)/(2*h),3e-8);
            f.apply(state); update();
            plus=rates->copy(); minus=rates->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            applyRates(plus); const auto rp=component->value();
            applyRates(minus); const auto rm=component->value();
            EXPECT_NEAR(b ? b->at(column) : 0,(rp-rm)/(2*h),3e-8);
            applyRates(rates);
        }
        // Role getters remain separate even when K is I or J.
        for(size_t body=0;body<3;++body) {
            FRowDsptr sum;
            const std::array<EndFrmsptr,3> frames{i,j,k};
            const std::array<FRowDsptr,3> rows{component->pvaluepEI(),component->pvaluepEJ(),component->pvaluepEK()};
            for(size_t role=0;role<3;++role) if(frames[role]->getPartFrame()==f.parts[body]->partFrame.get() && rows[role])
                sum=sum ? sum->plusFullRow(rows[role]) : rows[role];
            auto actual=component->pvaluepE(f.parts[body]->partFrame.get());
            for(size_t q=0;q<4;++q) EXPECT_NEAR(actual ? actual->at(q) : 0,sum ? sum->at(q) : 0,1e-12);
        }
    }
}

TEST(AngularVelocityComponent, StationaryAndPrescribedEndpointsUseVectorFactory) {
    DisplacementFixture f;
    auto fixed=marker(f.system->asmFrame,"angularComponentGround")->endFrames->at(0);
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto moving=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1})); f.parts[0]->setomeOpO(col({1,2,3})); f.parts[0]->postPosICIteration();
    for(auto i : {fixed,moving}) for(auto j : {fixed,moving}) {
        auto c=OmeCompiIeJeKe::With(i,j,fixed,1); c->preVelIC();
        EXPECT_EQ(typeid(*c),typeid(OmeCompiIeJeKe));
        const double expected=(j==moving ? 2 : 0)-(i==moving ? 2 : 0);
        EXPECT_NEAR(c->value(),expected,1e-12);
        EXPECT_EQ(c->pvaluepEI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEK(),nullptr); EXPECT_EQ(c->pvaluepEdotK(),nullptr);
    }
    auto prescribed=EndFramet::With("angularComponentPrescribed");
    prescribed->setMarkerFrame(fixed->getMarkerFrame());
    auto zero=Constant::With(0);
    prescribed->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,f.system->time}));
    prescribed->initializeLocally(); prescribed->initializeGlobally();
    auto c=OmeCompiIeJeKe::With(fixed,prescribed,fixed,2);
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t); prescribed->simUpdateAll(); c->preVelIC();
        EXPECT_NEAR(c->value(),1,1e-12);
        EXPECT_EQ(c->pvaluepEdotJ(),nullptr);
    }
}

TEST(LinearVelocityComponent, AnalyticProjectionLifecycleAndConstruction) {
    DisplacementFixture f;
    for(auto part : f.parts) part->setomeOpO(col({0,0,0}));
    for(auto part : f.parts) {
        part->setqE(col({0,0,0,1})); part->setqXdot(col({0,0,0}));
    }
    const auto s=std::sqrt(0.5);
    f.parts[2]->setqE(col({0,0,s,s}));
    f.parts[1]->setqXdot(col({1,2,3}));
    f.parts[2]->setqXdot(col({0,0,5}));
    for(auto part : f.parts) part->postPosICIteration();
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto k=f.frames[2]->getMarkerFrame()->endFrames->at(0);
    const std::array<double,3> expected{2,-1,3};
    for(size_t axis=0;axis<3;++axis) {
        auto component=VelCompiIeJeKe::With(i,j,k,axis);
        std::shared_ptr<KinematicScalarRateIeJe> rate=component;
        EXPECT_FALSE(rate->isKineIJ()); EXPECT_TRUE(rate->isKinedotIJ());
        EXPECT_EQ(rate->geteFrmK(),k);
        ASSERT_TRUE(component->velIeJeKe);
        EXPECT_EQ(component->velIeJeKe->owner,component.get());
        rate->initializeLocally(); rate->initializeGlobally(); rate->preVelIC();
        EXPECT_NEAR(rate->value(),expected[axis],1e-12);
        f.parts[1]->setqXdot(col({2,4,6})); f.parts[1]->postPosICIteration();
        rate->postDynCorrectorIteration();
        EXPECT_NEAR(rate->value(),2*expected[axis],1e-12);
        f.parts[1]->setqXdot(col({1,2,3})); f.parts[1]->postPosICIteration();
        EXPECT_DOUBLE_EQ(rate->pvaluepEdotK()->maxMagnitude(),0);
    }
    EXPECT_EQ(VelCompiIeJeKe::With(i,j,nullptr,0)->geteFrmK(),i);
    auto asmt=ASMTvIJKi::With();
    EXPECT_EQ(typeid(*asmt->kinematicWith(i,j,j,0)),typeid(VelCompiIeJeKe));
    EXPECT_EQ(typeid(*asmt->mbdClassNew()),typeid(VelCompiIeJeKe));
    EXPECT_THROW(VelCompiIeJeKe::With(i,j,k,3),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeKe::With(nullptr,j,k,0),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeKe::With(i,nullptr,k,0),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeKe::With(nullptr,nullptr,k,0),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeKe::With(i,j,EndFrame::With(),0),SimulationStoppingError);
}

TEST(LinearVelocityComponent, BodyJacobiansMatchFiniteDifferencesWithAliasedReferences) {
    DisplacementFixture f;
    f.parts[1]->setqXdot(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    auto i=f.frames[0],j=f.frames[1];
    auto shared=marker(f.parts[0]->partFrame,"linearComponentShared")->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    const auto state=f.state();
    auto rates=FullColumn<double>::With(f.stateSize,0);
    for(auto part : f.parts) part->fillqsudot(rates);
    const double h=1e-6;
    for(auto k : {f.frames[2],i,j,shared}) for(size_t axis=0;axis<3;++axis) {
        SCOPED_TRACE(axis);
        auto component=VelCompiIeJeKe::With(i,j,k,axis);
        auto update=[&]() { i->simUpdateAll(); j->simUpdateAll(); k->simUpdateAll(); component->simUpdateAll(); };
        auto applyRates=[&](FColDsptr value) {
            for(auto part : f.parts) part->setqsudot(value);
            f.apply(state); update();
        };
        update();
        for(size_t body=0;body<3;++body) for(size_t q=0;q<7;++q) {
            SCOPED_TRACE(body);
            SCOPED_TRACE(q);
            auto frame=f.parts[body]->partFrame.get();
            const auto column=q<3 ? q : q-3;
            auto a=q<3 ? component->pvaluepX(frame) : component->pvaluepE(frame);
            auto b=q<3 ? component->pvaluepXdot(frame) : component->pvaluepEdot(frame);
            auto plus=state->copy(),minus=state->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            f.apply(plus); update(); const auto vp=component->value();
            f.apply(minus); update(); const auto vm=component->value();
            EXPECT_NEAR(a ? a->at(column) : 0,(vp-vm)/(2*h),3e-8);
            f.apply(state); update();
            plus=rates->copy(); minus=rates->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            applyRates(plus); const auto rp=component->value();
            applyRates(minus); const auto rm=component->value();
            EXPECT_NEAR(b ? b->at(column) : 0,(rp-rm)/(2*h),3e-8);
            applyRates(rates);
        }
        // Role getters remain separate even when K is I or J.
        for(size_t body=0;body<3;++body) {
            FRowDsptr sum;
            const std::array<EndFrmsptr,3> frames{i,j,k};
            const std::array<FRowDsptr,3> rows{component->pvaluepEI(),component->pvaluepEJ(),component->pvaluepEK()};
            for(size_t role=0;role<3;++role) if(frames[role]->getPartFrame()==f.parts[body]->partFrame.get() && rows[role])
                sum=sum ? sum->plusFullRow(rows[role]) : rows[role];
            auto actual=component->pvaluepE(f.parts[body]->partFrame.get());
            for(size_t q=0;q<4;++q) EXPECT_NEAR(actual ? actual->at(q) : 0,sum ? sum->at(q) : 0,1e-12);
        }
    }
}

TEST(LinearVelocityComponent, StationaryAndPrescribedEndpointsUseVectorFactory) {
    DisplacementFixture f;
    for(auto part : f.parts) part->setomeOpO(col({0,0,0}));
    auto fixed=marker(f.system->asmFrame,"linearComponentGround")->endFrames->at(0);
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto moving=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1})); f.parts[0]->setqXdot(col({1,2,3})); f.parts[0]->postPosICIteration();
    for(auto i : {fixed,moving}) for(auto j : {fixed,moving}) {
        auto c=VelCompiIeJeKe::With(i,j,fixed,1); c->preVelIC();
        EXPECT_EQ(typeid(*c),typeid(VelCompiIeJeKe));
        const double expected=(j==moving ? 2 : 0)-(i==moving ? 2 : 0);
        EXPECT_NEAR(c->value(),expected,1e-12);
        EXPECT_EQ(c->pvaluepEI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEK(),nullptr); EXPECT_EQ(c->pvaluepEdotK(),nullptr);
    }
    auto prescribed=EndFramet::With("linearComponentPrescribed");
    prescribed->setMarkerFrame(fixed->getMarkerFrame());
    auto zero=Constant::With(0);
    prescribed->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,f.system->time});
    prescribed->initializeLocally(); prescribed->initializeGlobally();
    auto c=VelCompiIeJeKe::With(fixed,prescribed,fixed,2);
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t); prescribed->simUpdateAll(); c->preVelIC();
        EXPECT_NEAR(c->value(),1,1e-12);
        EXPECT_EQ(c->pvaluepEdotJ(),nullptr);
    }
}

TEST(WorldAngularVelocityComponent, FactorySelectionAnalyticValuesAndLifecycle) {
    DisplacementFixture f;
    auto fixed=marker(f.system->asmFrame,"worldAngularComponentGround")->endFrames->at(0);
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto moving=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1})); f.parts[0]->setomeOpO(col({1,2,3})); f.parts[0]->postPosICIteration();
    for(auto i : {fixed,moving}) for(auto j : {fixed,moving}) for(size_t axis=0;axis<3;++axis) {
        auto c=OmeCompiIeJeO::With(i,j,axis);
        ASSERT_TRUE(c->omeIeJeO);
        EXPECT_EQ(c->omeIeJeO->owner,c.get());
        const auto& expectedType=i==moving ? (j==moving ? typeid(OmeIeqJeqO) : typeid(OmeIeqJeO))
                                                     : (j==moving ? typeid(OmeIeJeqO) : typeid(OmeIeJeO));
        EXPECT_EQ(typeid(*c->omeIeJeO),expectedType);
        EXPECT_EQ(typeid(*c),typeid(OmeCompiIeJeO));
        std::shared_ptr<KinematicScalarRateIeJe> rate=c;
        EXPECT_FALSE(rate->isKineIJ()); EXPECT_TRUE(rate->isKinedotIJ());
        rate->initializeLocally(); rate->initializeGlobally(); rate->preVelIC();
        const double sign=(j==moving ? 1 : 0)-(i==moving ? 1 : 0);
        EXPECT_NEAR(rate->value(),sign*(axis+1),1e-12);
        f.parts[0]->setomeOpO(col({2,4,6})); f.parts[0]->postPosICIteration();
        rate->postDynCorrectorIteration();
        EXPECT_NEAR(rate->value(),2*sign*(axis+1),1e-12);
        f.parts[0]->setomeOpO(col({1,2,3})); f.parts[0]->postPosICIteration();
        EXPECT_EQ(c->pvaluepEI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEK(),nullptr); EXPECT_EQ(c->pvaluepEdotK(),nullptr);
        if(i==moving && j==moving) {
            EXPECT_DOUBLE_EQ(c->pvaluepE(f.parts[0]->partFrame.get())->maxMagnitude(),0);
            EXPECT_DOUBLE_EQ(c->pvaluepEdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
        }
    }
    EXPECT_THROW(OmeCompiIeJeO::With(fixed,moving,3),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeO::With(fixed,moving,SIZE_MAX),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeO::With(nullptr,moving,0),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeO::With(fixed,nullptr,0),SimulationStoppingError);
    EXPECT_THROW(OmeCompiIeJeO::With(EndFrame::With(),moving,0),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(OmeCompiIeJeO::With(fixed,other.frames[0],0),SimulationStoppingError);
}

TEST(WorldAngularVelocityComponent, BodyCoordinateAndRateJacobiansMatchFiniteDifferences) {
    DisplacementFixture f;
    f.parts[1]->setomeOpO(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    auto shared=marker(f.parts[0]->partFrame,"worldAngularComponentShared")->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    const auto state=f.state();
    auto rates=FullColumn<double>::With(f.stateSize,0);
    for(auto part : f.parts) part->fillqsudot(rates);
    const double h=1e-6;
    for(auto j : {f.frames[1],f.frames[0],shared}) for(size_t axis=0;axis<3;++axis) {
        auto i=f.frames[0];
        auto c=OmeCompiIeJeO::With(i,j,axis);
        auto update=[&]() { i->simUpdateAll(); j->simUpdateAll(); c->simUpdateAll(); };
        auto applyRates=[&](FColDsptr value) {
            for(auto part : f.parts) part->setqsudot(value);
            f.apply(state); update();
        };
        update();
        for(size_t body=0;body<3;++body) for(size_t q=0;q<7;++q) {
            SCOPED_TRACE(body);
            SCOPED_TRACE(q);
            SCOPED_TRACE(axis);
            auto frame=f.parts[body]->partFrame.get();
            const auto column=q<3 ? q : q-3;
            auto a=q<3 ? c->pvaluepX(frame) : c->pvaluepE(frame);
            auto b=q<3 ? c->pvaluepXdot(frame) : c->pvaluepEdot(frame);
            auto plus=state->copy(),minus=state->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            f.apply(plus); update(); const auto vp=c->value();
            f.apply(minus); update(); const auto vm=c->value();
            EXPECT_NEAR(a ? a->at(column) : 0,(vp-vm)/(2*h),3e-8);
            f.apply(state); update();
            plus=rates->copy(); minus=rates->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            applyRates(plus); const auto rp=c->value();
            applyRates(minus); const auto rm=c->value();
            EXPECT_NEAR(b ? b->at(column) : 0,(rp-rm)/(2*h),3e-8);
            applyRates(rates);
        }
    }
}

TEST(WorldAngularVelocityComponent, PrescribedRotationRefreshesWithoutBodyCoordinates) {
    DisplacementFixture f;
    auto fixed=marker(f.system->asmFrame,"worldAngularComponentPrescribedGround")->endFrames->at(0);
    auto prescribed=EndFramet::With("worldAngularComponentPrescribed");
    prescribed->setMarkerFrame(fixed->getMarkerFrame());
    auto zero=Constant::With(0);
    auto square=Symbolic::times(f.system->time,f.system->time);
    prescribed->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,square}));
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    prescribed->initializeLocally(); prescribed->initializeGlobally();
    auto c=OmeCompiIeJeO::With(fixed,prescribed,2);
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t); f.system->asmFrame->postPosICIteration(); prescribed->simUpdateAll(); c->preVelIC();
        EXPECT_NEAR(c->value(),2*t,1e-12);
        EXPECT_EQ(c->pvaluepEI(),nullptr); EXPECT_EQ(c->pvaluepEJ(),nullptr);
        EXPECT_EQ(c->pvaluepEdotI(),nullptr); EXPECT_EQ(c->pvaluepEdotJ(),nullptr);
    }
}

TEST(WorldLinearVelocityComponent, FactorySelectionAnalyticValuesAndLifecycle) {
    DisplacementFixture f;
    for(auto part : f.parts) part->setomeOpO(col({0,0,0}));
    auto fixed=marker(f.system->asmFrame,"worldLinearComponentGround")->endFrames->at(0);
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    auto moving=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1})); f.parts[0]->setqXdot(col({1,2,3})); f.parts[0]->postPosICIteration();
    for(auto i : {fixed,moving}) for(auto j : {fixed,moving}) for(size_t axis=0;axis<3;++axis) {
        auto c=VelCompiIeJeO::With(i,j,axis);
        ASSERT_TRUE(c->velIeJeO);
        EXPECT_EQ(c->velIeJeO->owner,c.get());
        const auto& expectedType=i==moving ? (j==moving ? typeid(VelIeqJeqO) : typeid(VelIeqJeO))
                                                     : (j==moving ? typeid(VelIeJeqO) : typeid(VelIeJeO));
        EXPECT_EQ(typeid(*c->velIeJeO),expectedType);
        EXPECT_EQ(typeid(*c),typeid(VelCompiIeJeO));
        std::shared_ptr<KinematicScalarRateIeJe> rate=c;
        EXPECT_FALSE(rate->isKineIJ()); EXPECT_TRUE(rate->isKinedotIJ());
        rate->initializeLocally(); rate->initializeGlobally(); rate->preVelIC();
        const double sign=(j==moving ? 1 : 0)-(i==moving ? 1 : 0);
        EXPECT_NEAR(rate->value(),sign*(axis+1),1e-12);
        f.parts[0]->setqXdot(col({2,4,6})); f.parts[0]->postPosICIteration();
        rate->postDynCorrectorIteration();
        EXPECT_NEAR(rate->value(),2*sign*(axis+1),1e-12);
        f.parts[0]->setqXdot(col({1,2,3})); f.parts[0]->postPosICIteration();
        EXPECT_EQ(c->pvaluepEI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepEdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepXdotI()==nullptr,i==fixed);
        EXPECT_EQ(c->pvaluepXdotJ()==nullptr,j==fixed);
        EXPECT_EQ(c->pvaluepEK(),nullptr); EXPECT_EQ(c->pvaluepEdotK(),nullptr);
        if(i==moving && j==moving) {
            EXPECT_DOUBLE_EQ(c->pvaluepE(f.parts[0]->partFrame.get())->maxMagnitude(),0);
            EXPECT_DOUBLE_EQ(c->pvaluepEdot(f.parts[0]->partFrame.get())->maxMagnitude(),0);
        }
    }
    EXPECT_THROW(VelCompiIeJeO::With(fixed,moving,3),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeO::With(fixed,moving,SIZE_MAX),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeO::With(nullptr,moving,0),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeO::With(fixed,nullptr,0),SimulationStoppingError);
    EXPECT_THROW(VelCompiIeJeO::With(EndFrame::With(),moving,0),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(VelCompiIeJeO::With(fixed,other.frames[0],0),SimulationStoppingError);
}

TEST(WorldLinearVelocityComponent, BodyCoordinateAndRateJacobiansMatchFiniteDifferences) {
    DisplacementFixture f;
    f.parts[1]->setqXdot(col({0.7,-0.4,0.9})); f.parts[1]->postPosICIteration();
    auto shared=marker(f.parts[0]->partFrame,"worldLinearComponentShared")->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    const auto state=f.state();
    auto rates=FullColumn<double>::With(f.stateSize,0);
    for(auto part : f.parts) part->fillqsudot(rates);
    const double h=1e-6;
    for(auto j : {f.frames[1],f.frames[0],shared}) for(size_t axis=0;axis<3;++axis) {
        auto i=f.frames[0];
        auto c=VelCompiIeJeO::With(i,j,axis);
        auto update=[&]() { i->simUpdateAll(); j->simUpdateAll(); c->simUpdateAll(); };
        auto applyRates=[&](FColDsptr value) {
            for(auto part : f.parts) part->setqsudot(value);
            f.apply(state); update();
        };
        update();
        for(size_t body=0;body<3;++body) for(size_t q=0;q<7;++q) {
            SCOPED_TRACE(body);
            SCOPED_TRACE(q);
            SCOPED_TRACE(axis);
            auto frame=f.parts[body]->partFrame.get();
            const auto column=q<3 ? q : q-3;
            auto a=q<3 ? c->pvaluepX(frame) : c->pvaluepE(frame);
            auto b=q<3 ? c->pvaluepXdot(frame) : c->pvaluepEdot(frame);
            auto plus=state->copy(),minus=state->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            f.apply(plus); update(); const auto vp=c->value();
            f.apply(minus); update(); const auto vm=c->value();
            EXPECT_NEAR(a ? a->at(column) : 0,(vp-vm)/(2*h),3e-8);
            f.apply(state); update();
            plus=rates->copy(); minus=rates->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            applyRates(plus); const auto rp=c->value();
            applyRates(minus); const auto rm=c->value();
            EXPECT_NEAR(b ? b->at(column) : 0,(rp-rm)/(2*h),3e-8);
            applyRates(rates);
        }
    }
}

TEST(WorldLinearVelocityComponent, PrescribedTranslationRefreshesWithoutBodyCoordinates) {
    DisplacementFixture f;
    auto fixed=marker(f.system->asmFrame,"worldLinearComponentPrescribedGround")->endFrames->at(0);
    auto prescribed=EndFramet::With("worldLinearComponentPrescribed");
    prescribed->setMarkerFrame(fixed->getMarkerFrame());
    auto zero=Constant::With(0);
    auto square=Symbolic::times(f.system->time,f.system->time);
    prescribed->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,square});
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    prescribed->initializeLocally(); prescribed->initializeGlobally();
    auto c=VelCompiIeJeO::With(fixed,prescribed,2);
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t); f.system->asmFrame->postPosICIteration(); prescribed->simUpdateAll(); c->preVelIC();
        EXPECT_NEAR(c->value(),2*t,1e-12);
        EXPECT_EQ(c->pvaluepEI(),nullptr); EXPECT_EQ(c->pvaluepEJ(),nullptr);
        EXPECT_EQ(c->pvaluepEdotI(),nullptr); EXPECT_EQ(c->pvaluepEdotJ(),nullptr);
    }
}

TEST(TotalVelocityVector, OrdinaryMotionIncludesReferenceBasisRate) {
    static_assert(std::is_base_of_v<KinematicVectorRateIeJe,VelTotalIeJeKe>);
    static_assert(!std::is_base_of_v<VelIeJeKe,VelTotalIeJeKe>);
    DisplacementFixture f;
    for(size_t n=0;n<3;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({0,0,0}));
        f.parts[n]->setqXdot(col({0,0,0})); f.parts[n]->setomeOpO(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    f.parts[1]->setqX(col({1,2,0})); f.parts[2]->setomeOpO(col({0,0,2}));
    f.system->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto k=f.frames[2]->getMarkerFrame()->endFrames->at(0);
    auto world=VelTotalIeJeO::With(i,j); world->simUpdateAll();
    auto local=VelTotalIeJeKe::With(i,j,k);
    EXPECT_THROW(local->getVector(),SimulationStoppingError);
    std::shared_ptr<Item> item=local; item->preVelIC();
    EXPECT_TRUE(item->isKinedotIJ()); EXPECT_FALSE(item->isKineIJ());
    EXPECT_DOUBLE_EQ(world->getVector()->length(),0);
    const auto expected=col({4,-2,0});
    for(size_t a=0;a<3;++a) EXPECT_NEAR(local->getVector()->at(a),expected->at(a),1e-12);
    EXPECT_EQ(local->geteFrmK(),k); EXPECT_EQ(VelTotalIeJeKe::With(i,j)->geteFrmK(),i);
    EXPECT_PRED2(regression::finiteGreaterThan, local->getpVectorpEdotK()->maxMagnitude(), 0);
    EXPECT_EQ(world->getpVectorpEK(),nullptr); EXPECT_EQ(world->getppVectorpEKpt(),nullptr);
    EXPECT_THROW(VelTotalIeJeO::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(VelTotalIeJeKe::With(i,nullptr,k),SimulationStoppingError);
    EXPECT_THROW(VelTotalIeJeKe::With(i,j,EndFrame::With()),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(VelTotalIeJeKe::With(i,j,other.frames[0]),SimulationStoppingError);
    f.parts[1]->setqXdot(col({1,2,3}));
    f.system->partsJointsMotionsLimitsDo([](auto entry) { entry->postPosICIteration(); });
    world->simUpdateAll();
    for(size_t a=0;a<3;++a) EXPECT_NEAR(world->getVector()->at(a),double(a+1),1e-12);
}

TEST(TotalAngularVelocityVector, RotationOperatorIncludesReferenceBasisRate) {
    static_assert(std::is_base_of_v<KinematicVectorRateIeJe,OmeTotalIeJeKe>);
    DisplacementFixture f;
    for(size_t n=0;n<3;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setomeOpO(col({0,0,0}));
    }
    const double root=std::sqrt(0.5);
    f.parts[1]->setqE(col({0,0,root,root})); f.parts[2]->setomeOpO(col({1,0,0}));
    f.system->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto k=f.frames[2]->getMarkerFrame()->endFrames->at(0);
    auto world=OmeTotalIeJeO::With(i,j); world->simUpdateAll();
    auto local=OmeTotalIeJeKe::With(i,j,k); local->simUpdateAll();
    EXPECT_NEAR(world->getVector()->length(),0,1e-12);
    // Q=Rz(pi/2); K spins about x. axial(Qdot*Q^T)=Q*omegaK-omegaK.
    const auto expected=col({-1,1,0});
    for(size_t a=0;a<3;++a) EXPECT_NEAR(local->getVector()->at(a),expected->at(a),1e-12);
    f.parts[0]->setomeOpO(col({1,0,0})); f.parts[2]->setomeOpO(col({0,0,0}));
    f.system->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
    world->simUpdateAll();
    for(size_t a=0;a<3;++a) EXPECT_NEAR(world->getVector()->at(a),a==1 ? -1 : 0,1e-12);
    EXPECT_EQ(OmeTotalIeJeKe::With(i,j)->geteFrmK(),i);
    EXPECT_THROW(OmeTotalIeJeO::With(i,nullptr),SimulationStoppingError);
    EXPECT_THROW(OmeTotalIeJeKe::With(i,j,EndFrame::With()),SimulationStoppingError);
    auto identity=OmeTotalIeJeKe::With(i,i,k); identity->simUpdateAll();
    EXPECT_NEAR(identity->getVector()->length(),0,1e-12);
}

TEST(TotalRateVector, CircleLineParameterMotionHasAnalyticLinearAndAngularRates) {
    Roller r; r.initialize();
    r.roller->setParameters({0}); r.roller->setParameterRates({3}); r.track->setParameterRates({4});
    r.system->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
    auto velocity=VelTotalIeJeO::With(r.track,r.roller); velocity->simUpdateAll();
    auto angular=OmeTotalIeJeO::With(r.track,r.roller); angular->simUpdateAll();
    const auto expected=col({6,3,0}); // Roller translates at 2; the track location moves at -4.
    for(size_t a=0;a<3;++a) {
        EXPECT_NEAR(velocity->getVector()->at(a),expected->at(a),1e-12);
        EXPECT_NEAR(angular->getVector()->at(a),a==2 ? 3 : 0,1e-12);
    }
    EXPECT_NEAR(velocity->getpVectorpSdotJ()->at(1)->at(0),1,1e-12);
    EXPECT_NEAR(velocity->getpVectorpSdotI()->at(0)->at(0),1,1e-12);
}

TEST(TotalRateVector, BodyCoordinateAndRateJacobiansMatchFiniteDifferences) {
    DisplacementFixture f;
    auto support=marker(f.parts[0]->partFrame,"totalSharedBody");
    auto shared=EndFrames::With(support,std::make_shared<CircleContactGeometry>(1),{0.7});
    auto ground=marker(f.system->asmFrame,"totalFixed");
    f.parts[0]->initializeLocally(); f.system->asmFrame->initializeLocally();
    f.frames[0]->parameterIndex(21);
    f.system->initializeGlobally();
    f.system->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
    for(bool parameterized : {false,true}) {
        SCOPED_TRACE(parameterized);
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto third=parameterized ? f.frames[2] : f.frames[2]->getMarkerFrame()->endFrames->at(0);
        checkVelocityVectorDerivatives(f,i,j,nullptr,VelTotalIeJeO::With(i,j));
        checkVelocityVectorDerivatives(f,i,j,nullptr,OmeTotalIeJeO::With(i,j));
        for(auto k : {i,j,third,shared,ground->endFrames->at(0)}) {
            checkVelocityVectorDerivatives(f,i,j,k,VelTotalIeJeKe::With(i,j,k));
            checkVelocityVectorDerivatives(f,i,j,k,OmeTotalIeJeKe::With(i,j,k));
        }
    }
    auto fixed=ground->endFrames->at(0);
    checkVelocityVectorDerivatives(f,fixed,f.frames[1],fixed,VelTotalIeJeKe::With(fixed,f.frames[1],fixed));
    checkVelocityVectorDerivatives(f,f.frames[0],fixed,fixed,OmeTotalIeJeKe::With(f.frames[0],fixed,fixed));
    checkVelocityVectorDerivatives(f,f.frames[0],shared,shared,VelTotalIeJeKe::With(f.frames[0],shared,shared));
    checkVelocityVectorDerivatives(f,f.frames[0],shared,shared,OmeTotalIeJeKe::With(f.frames[0],shared,shared));
}

namespace {
    template<class Total>
    void checkTotalParameters(std::shared_ptr<Total> total,EndFrmsptr i,EndFrmsptr j,EndFrmsptr k=nullptr) {
        const auto update=[&]() {
            for(auto frame : {i,j,k}) if(frame) frame->simUpdateAll();
            total->simUpdateAll();
        };
        update();
        std::set<EndFrame*> checked;
        for(auto frame : {i,j,k}) {
            if(!frame || !frame->has_s() || !checked.insert(frame.get()).second) continue;
            FMatDsptr coordinate,rate;
            const auto add=[](FMatDsptr& sum,FMatDsptr term) { if(term) sum=sum ? sum->plusFullMatrix(term) : term; };
            if(frame==i) { add(coordinate,total->getpVectorpSI()); add(rate,total->getpVectorpSdotI()); }
            if(frame==j) { add(coordinate,total->getpVectorpSJ()); add(rate,total->getpVectorpSdotJ()); }
            if(frame==k) { add(coordinate,total->getpVectorpSK()); add(rate,total->getpVectorpSdotK()); }
            const auto parameters=frame->parameters(),rates=frame->parameterRates();
            for(size_t s=0;s<parameters.size();++s) {
                auto plus=parameters,minus=parameters; plus[s]+=1e-6; minus[s]-=1e-6;
                frame->setParameters(plus); update(); const auto vp=total->getVector()->copy();
                frame->setParameters(minus); update(); const auto vm=total->getVector()->copy();
                for(size_t a=0;a<3;++a) EXPECT_NEAR(coordinate->at(a)->at(s),(vp->at(a)-vm->at(a))/(2e-6),1e-7);
                frame->setParameters(parameters); update();
                plus=rates; minus=rates; plus[s]+=1e-6; minus[s]-=1e-6;
                frame->setParameterRates(plus); update(); const auto rp=total->getVector()->copy();
                frame->setParameterRates(minus); update(); const auto rm=total->getVector()->copy();
                for(size_t a=0;a<3;++a) EXPECT_NEAR(rate->at(a)->at(s),(rp->at(a)-rm->at(a))/(2e-6),1e-7);
                frame->setParameterRates(rates); update();
            }
        }
    }
}

TEST(TotalRateVector, ContactPositionAndRateJacobiansHandleCurveSurfaceAndAliasedRoles) {
    DisplacementFixture f;
    auto surface=EndFrames::With(marker(f.parts[2]->partFrame,"totalSurface"),std::make_shared<SaddleGeometry>(),{0.2,-0.3});
    surface->setParameterRates({0.4,-0.2});
    f.parts[2]->initializeLocally(); f.frames[2]->parameterIndex(23);
    f.system->initializeGlobally();
    f.system->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
    auto i=f.frames[0],j=f.frames[1];
    checkTotalParameters(VelTotalIeJeO::With(i,j),i,j);
    checkTotalParameters(OmeTotalIeJeO::With(i,j),i,j);
    for(auto k : {i,j,f.frames[2],surface}) {
        checkTotalParameters(VelTotalIeJeKe::With(i,j,k),i,j,k);
        checkTotalParameters(OmeTotalIeJeKe::With(i,j,k),i,j,k);
    }
}

namespace {
    void checkTotalTimeDerivative(DisplacementFixture& f,EndFrmsptr i,EndFrmsptr j,EndFrmsptr k) {
        const auto state=f.state();
        auto rates=FullColumn<double>::With(f.stateSize,0);
        for(auto part : f.parts) part->fillqsudot(rates);
        const double time=f.system->mbdTimeValue(),h=1e-6;
        const auto apply=[&](double delta) {
            auto q=state->copy(); for(size_t a=0;a<q->size();++a) q->at(a)+=delta*rates->at(a);
            f.system->mbdTimeValue(time+delta); f.apply(q);
            for(auto frame : {i,j,k}) if(frame) frame->simUpdateAll();
        };
        const auto displacement=[&]() {
            const auto world=j->rOeO->minusFullColumn(i->rOeO);
            return k ? k->aAOe->transposeTimesFullColumn(world) : world;
        };
        const auto rotation=[&]() {
            auto q=j->aAOe->timesTransposeFullMatrix(i->aAOe);
            return k ? k->aAOe->transposeTimesFullMatrix(q)->timesFullMatrix(k->aAOe) : q;
        };
        std::shared_ptr<KinematicVectorRateIeJe> velocity,angular;
        if(k) { velocity=VelTotalIeJeKe::With(i,j,k); angular=OmeTotalIeJeKe::With(i,j,k); }
        else { velocity=VelTotalIeJeO::With(i,j); angular=OmeTotalIeJeO::With(i,j); }
        apply(0); velocity->simUpdateAll(); angular->simUpdateAll();
        const auto v=velocity->getVector()->copy(),w=angular->getVector()->copy();
        const auto q=rotation();
        apply(h); const auto rp=displacement(); const auto qp=rotation();
        apply(-h); const auto rm=displacement(); const auto qm=rotation();
        auto spin=FullMatrix<double>::With(3,3);
        for(size_t a=0;a<3;++a) for(size_t b=0;b<3;++b) for(size_t c=0;c<3;++c)
            spin->at(a)->at(b)+=(qp->at(a)->at(c)-qm->at(a)->at(c))/(2*h)*q->at(b)->at(c);
        const auto expected=col({(spin->at(2)->at(1)-spin->at(1)->at(2))/2,
            (spin->at(0)->at(2)-spin->at(2)->at(0))/2,(spin->at(1)->at(0)-spin->at(0)->at(1))/2});
        for(size_t a=0;a<3;++a) {
            EXPECT_NEAR(v->at(a),(rp->at(a)-rm->at(a))/(2*h),1e-7);
            EXPECT_NEAR(w->at(a),expected->at(a),1e-7);
        }
        apply(0);
    }
}

TEST(TotalRateVector, ValuesDifferentiateCompleteExpressionsIncludingPrescribedTime) {
    DisplacementFixture f;
    for(bool parameterized : {false,true}) {
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        checkTotalTimeDerivative(f,i,j,nullptr);
        checkTotalTimeDerivative(f,i,j,i);
        checkTotalTimeDerivative(f,i,j,f.frames[2]);
    }
    auto i=EndFrameqt::With("totalQT_I"),j=EndFrameqt::With("totalQT_J"),k=EndFrameqt::With("totalQT_K");
    i->setMarkerFrame(f.frames[0]->getMarkerFrame()); j->setMarkerFrame(f.frames[1]->getMarkerFrame()); k->setMarkerFrame(f.frames[2]->getMarkerFrame());
    auto time=f.system->time; auto zero=Constant::With(0); auto square=Symbolic::times(time,time);
    i->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{square,zero,time});
    j->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,square,zero});
    i->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{time,square,zero}));
    j->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,time,square}));
    k->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{square,zero,time}));
    for(auto frame : {i,j,k}) { frame->initializeLocally(); frame->initializeGlobally(); }
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t);
        checkTotalTimeDerivative(f,i,j,nullptr); checkTotalTimeDerivative(f,i,j,k); checkTotalTimeDerivative(f,i,j,i);
    }
    checkVelocityVectorDerivatives(f,i,j,k,VelTotalIeJeKe::With(i,j,k));
    checkVelocityVectorDerivatives(f,i,j,k,OmeTotalIeJeKe::With(i,j,k));
}

TEST(TotalRateVector, StationaryPrescribedFramesHaveTimeRatesWithoutBodyBlocks) {
    DisplacementFixture f;
    auto support=marker(f.system->asmFrame,"totalTimeOnly");
    auto i=EndFramet::With("totalFixedI"),j=EndFramet::With("totalFixedJ"),k=EndFramet::With("totalFixedK");
    for(auto frame : {i,j,k}) frame->setMarkerFrame(support.get());
    auto time=f.system->time; auto zero=Constant::With(0); auto square=Symbolic::times(time,time);
    i->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{square,zero,zero});
    j->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{Constant::With(1),zero,zero});
    i->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{time,zero,zero}));
    k->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,time}));
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    for(auto frame : {i,j,k}) { frame->initializeLocally(); frame->initializeGlobally(); }
    for(double t : {0.2,0.8}) {
        f.system->mbdTimeValue(t);
        checkTotalTimeDerivative(f,i,j,nullptr); checkTotalTimeDerivative(f,i,j,k);
        auto v=VelTotalIeJeKe::With(i,j,k); v->simUpdateAll();
        EXPECT_NEAR(v->getVector()->at(0),-2*t*std::cos(t)-(1-t*t)*std::sin(t),1e-12);
        EXPECT_NEAR(v->getVector()->at(1),2*t*std::sin(t)-(1-t*t)*std::cos(t),1e-12);
        EXPECT_EQ(v->getpVectorpEI(),nullptr); EXPECT_EQ(v->getpVectorpEdotK(),nullptr);
        auto w=OmeTotalIeJeO::With(i,j); w->simUpdateAll();
        for(size_t a=0;a<3;++a) EXPECT_NEAR(w->getVector()->at(a),a==0 ? -1 : 0,1e-12);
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

TEST(SystemLimits, ClearRemovesLimitsFromSubsequentTraversals) {
    Roller r;
    auto limit = RotationLimitIJ::With();
    auto moving = marker(r.part->partFrame, "limitMoving");
    auto ground = marker(r.system->asmFrame, "limitGround");
    limit->connectsItoJ(moving->endFrames->at(0), ground->endFrames->at(0));
    r.system->addLimit(limit);
    std::weak_ptr<RotationLimitIJ> oldLimit = limit;
    limit.reset();
    r.system->clear();
    EXPECT_TRUE(r.system->limits->empty());
    EXPECT_TRUE(oldLimit.expired());
    EXPECT_TRUE(r.system->connectorList()->empty());
    EXPECT_TRUE(r.system->limitsSatisfied());

    // Reusing the System must visit only the new model's limits.
    auto replacement = RotationLimitIJ::With();
    r.system->addLimit(replacement);
    size_t visits = 0;
    r.system->jointsMotionsLimitsDo([&](auto item) { if (item == replacement) ++visits; });
    r.system->partsJointsMotionsLimitsDo([&](auto item) { if (item == replacement) ++visits; });
    r.system->partsJointsMotionsLimitsForcesTorquesDo([&](auto item) { if (item == replacement) ++visits; });
    EXPECT_EQ(visits, 3u);
    r.system->clear();
    EXPECT_TRUE(r.system->limits->empty());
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

TEST(AllowZRotation, OwnerReleasesBothFrameVariantsAfterPositionInitialization) {
    for (bool movingI : {false, true}) {
        SCOPED_TRACE(movingI ? "moving prescribed I" : "stationary prescribed I");
        auto system = System::With();
        auto part = Part::With();
        part->m = 1;
        part->aJ = DiagonalMatrix<double>::With({1, 1, 1});
        system->addPart(part);
        auto moving = marker(part->partFrame, "moving");
        auto ground = marker(system->asmFrame, "ground");
        system->initializeLocally();
        system->initializeGlobally();
        system->partsJointsMotionsLimitsDo([](auto item) { item->postInput(); });
        std::shared_ptr<EndFrame> i;
        if (movingI) {
            i = EndFrameqt::With("prescribedI");
            i->setMarkerFrame(moving.get());
        }
        else {
            i = EndFramet::With("prescribedI");
            i->setMarkerFrame(ground.get());
        }
        auto motion = AllowZRotation::With();
        motion->eFrmI = i;
        motion->eFrmJ = moving->endFrames->at(0);
        system->addMotion(motion);
        motion->initializeGlobally();
        ASSERT_EQ(motion->constraints->size(), 1u);
        auto original = motion->constraints->at(0);
        ASSERT_NE(std::dynamic_pointer_cast<AllowZRotationConstraintIeJe>(original), nullptr);

        auto active = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
        motion->fillConstraints(active);
        ASSERT_EQ(active->size(), 1u);
        EXPECT_EQ(active->at(0), original);
        // The inherited hook is harmless; only the owning motion releases it.
        EXPECT_NO_THROW(original->postPosIC());
        EXPECT_EQ(motion->constraints->at(0), original);

        // Exercise the actual solver completion traversal, without solving geometry.
        auto solver = PosICNewtonRaphson::With();
        solver->system = system->systemSolver.get();
        solver->postRun();
        auto released = std::dynamic_pointer_cast<RedundantConstraint>(motion->constraints->at(0));
        ASSERT_NE(released, nullptr);
        EXPECT_EQ(released->constraint, original);
        active->clear();
        motion->fillConstraints(active);
        EXPECT_TRUE(active->empty());
        auto essential = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
        motion->fillEssenConstraints(essential);
        EXPECT_TRUE(essential->empty());
    }
}

TEST(AllowZRotation, CapturesCanonicalXYZInitialAngleForBothFrames) {
    for (bool movingI : {false,true}) for (double middle : {0.0,0.4,2.1,-2.1}) for (double z : {-0.7,0.7}) {
        SCOPED_TRACE(::testing::Message()<<movingI<<":"<<middle<<":"<<z);
        DisplacementFixture f;
        auto support = movingI ? f.frames[0]->getMarkerFrame()
                              : marker(f.system->asmFrame,"allowZGround").get();
        support->aApm = FullMatrix<double>::rotatey(0.21);
        EndFrmsptr i = movingI ? std::static_pointer_cast<EndFrame>(EndFrameqt::With("allowZQT"))
                              : std::static_pointer_cast<EndFrame>(EndFramet::With("allowZT"));
        support->addEndFrame(i);
        f.system->initializeLocally(); f.system->initializeGlobally(); f.apply(f.state());
        auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        // Independent XYZ input includes pure Z rotation and angles outside
        // the canonical middle-angle range; do not use the converter as a reference.
        auto relative = FullMatrix<double>::rotatex(middle == 0 ? 0 : 0.3)->timesFullMatrix(
            FullMatrix<double>::rotatey(middle)->timesFullMatrix(FullMatrix<double>::rotatez(z)));
        auto worldJ = support->aAOm->timesFullMatrix(relative);
        f.parts[1]->setqE(worldJ->asEulerParameters());
        f.apply(f.state());
        auto motion = AllowZRotation::With();
        motion->eFrmI = i; motion->eFrmJ = j;
        motion->eulerAngleIJJBlks->at(0) = Constant::With(0.12); motion->eulerAngleIJJBlks->at(1) = Constant::With(-0.04);
        f.system->addMotion(motion);
        do { f.system->initializeLocally(); f.system->initializeGlobally(); } while (f.system->hasChanged);
        f.system->partsJointsMotionsLimitsDo([](auto item) { item->postInput(); });
        ASSERT_EQ(motion->constraints->size(),1u);
        auto constraint = std::dynamic_pointer_cast<AllowZRotationConstraintIeJe>(motion->constraints->front());
        ASSERT_TRUE(constraint);
        EXPECT_EQ(constraint->constraintSpec(),"AllowZRotationConstraintIJ");
        EXPECT_EQ(constraint->type(),essential);
        auto angles = movingI ? std::static_pointer_cast<EndFrameqt>(i)->eulerAnglesBlks
                              : std::static_pointer_cast<EndFramet>(i)->eulerAnglesBlks;
        const double expectedZ = std::abs(middle) < std::numbers::pi/2 ? z
            : std::atan2(-std::sin(z),-std::cos(z));
        EXPECT_NEAR(angles->at(2)->getValue(),expectedZ,1e-12);
        EXPECT_DOUBLE_EQ(angles->at(0)->getValue(),0.12);
        EXPECT_DOUBLE_EQ(angles->at(1)->getValue(),-0.04);
        EXPECT_TRUE(std::dynamic_pointer_cast<Constant>(angles->at(2)));
        auto expectedI = support->aAOm->timesFullMatrix(FullMatrix<double>::rotatex(0.12)->timesFullMatrix(
            FullMatrix<double>::rotatey(-0.04)->timesFullMatrix(FullMatrix<double>::rotatez(expectedZ))));
        for (size_t a = 0; a < 3; ++a) for (size_t b = 0; b < 3; ++b)
            EXPECT_NEAR(i->aAOe->at(a)->at(b),expectedI->at(a)->at(b),1e-12);
        double expectedG = 0;
        for (size_t a = 0; a < 3; ++a) expectedG += expectedI->at(a)->at(1)*worldJ->at(a)->at(0);
        EXPECT_NEAR(constraint->aG,expectedG,1e-12);
    }
}

TEST(AllowZRotation, CombinedConstraintRejectsUnsupportedFramesAndMissingAngleBlocks) {
    DisplacementFixture f;
    auto ordinary = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed = marker(f.system->asmFrame,"allowZInvalid")->endFrames->at(0);
    auto qt = EndFrameqt::With("allowZQT"); qt->setMarkerFrame(ordinary->getMarkerFrame());
    auto t = EndFramet::With("allowZT"); t->setMarkerFrame(fixed->getMarkerFrame());
    for (auto i : std::vector<EndFrmsptr>{nullptr,ordinary,fixed,f.frames[0]}) {
        EXPECT_THROW(AllowZRotationConstraintIeJe::With(i,j,1,0),SimulationStoppingError);
        AllowZRotationConstraintIeJe direct(i,j,1,0);
        EXPECT_THROW(direct.initialize(),SimulationStoppingError);
    }
    for (auto i : std::vector<EndFrmsptr>{qt,t}) {
        for (auto badJ : std::vector<EndFrmsptr>{nullptr,fixed,qt,t,f.frames[1]})
            EXPECT_THROW(AllowZRotationConstraintIeJe::With(i,badJ,1,0),SimulationStoppingError);
        EXPECT_THROW(AllowZRotationConstraintIeJe::With(i,j,3,0),SimulationStoppingError);
        auto c = AllowZRotationConstraintIeJe::With(i,j,1,0);
        EXPECT_THROW(c->postInput(),SimulationStoppingError);
        AllowZRotationConstraintIeJe direct(i,j,1,0);
        EXPECT_NO_THROW(direct.initialize());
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
        systemPhase(f.system,&Item::useEquationNumbers);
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
        EXPECT_THROW(systemPhase(f.system,&Item::useEquationNumbers),SimulationStoppingError);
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
            EXPECT_NO_THROW(systemPhase(f.system,&Item::useEquationNumbers));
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
    systemPhase(f.system,&Item::postPosICIteration);
    EXPECT_NEAR(f.i->rOeO->minusFullColumn(f.j->rOeO)->length(),0,1e-14);
    EXPECT_NEAR(f.i->keO()->dot(f.j->keO()),-1,1e-14);
    EXPECT_NO_THROW(systemPhase(f.system,&Item::useEquationNumbers));
    EXPECT_NO_THROW(f.contact->postPosIC());
}

TEST(CVCVContact, DetectsLossOfParameterRankAtCompletedStates) {
    CVCVUniquenessFixture f(std::make_shared<CubicContactCurve>(),
        std::make_shared<LineContactGeometry>(ContactVector{0,0,0},ContactVector{-1,0,0}),0.4);
    ASSERT_NO_THROW(systemPhase(f.system,&Item::useEquationNumbers));
    // At the cubic's inflection point its tangent and curvature match the
    // line. The contact pair is isolated, but the first-order rank is deficient.
    f.i->setParameters({0}); f.i->simUpdateAll();
    systemPhase(f.system,&Item::postPosICIteration);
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
            EXPECT_NO_THROW(systemPhase(f.system,&Item::useEquationNumbers));
            EXPECT_NO_THROW(f.contact->postPosIC());
            EXPECT_NO_THROW(f.contact->postStatic());
            EXPECT_NO_THROW(f.contact->postDynStep());
        } else EXPECT_THROW(systemPhase(f.system,&Item::useEquationNumbers),SimulationStoppingError);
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
    systemPhase(r.system,&Item::useEquationNumbers);
    const double theta=0.4, u=-0.3;
    r.roller->setParameters({theta}); r.track->setParameters({u});
    r.system->asmFrame->postPosICIteration();
    r.part->postPosICIteration();
    systemPhase(r.system,&Item::postPosICIteration);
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
    r.system->initializeGlobally();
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
    f.system->initializeGlobally(); systemPhase(f.system,&Item::postInput);
    const size_t n=f.stateSize+4;
    for (size_t k=0; k<4; ++k) {
        joint->constraints->at(k)->iG=f.stateSize+k;
        joint->constraints->at(k)->lam=0.7+0.3*k;
    }
    systemPhase(f.system,&Item::useEquationNumbers); systemPhase(f.system,&Item::postPosICIteration);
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
        systemPhase(f.system,&Item::postPosICIteration);
        auto rp=residual(); const auto vp=values();
        if (b<f.stateSize) f.apply(minus);
        else joint->constraints->at(b-f.stateSize)->lam-=2*h;
        systemPhase(f.system,&Item::postPosICIteration);
        auto rm=residual(); const auto vm=values();
        if (b<f.stateSize) {
            double generalized=0;
            for (size_t k=0; k<4; ++k) generalized+=(0.7+0.3*k)*(vp[k]-vm[k])/(2*h);
            EXPECT_NEAR(base->at(b),generalized,1e-7);
        }
        for (size_t a=0; a<n; ++a)
            EXPECT_NEAR(entry(matrix,a,b),(rp->at(a)-rm->at(a))/(2*h),1e-6);
        if (b>=f.stateSize) joint->constraints->at(b-f.stateSize)->lam=0.7+0.3*(b-f.stateSize);
        f.apply(state); systemPhase(f.system,&Item::postPosICIteration);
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

namespace {
    struct IntermittentRun {
        Roller r;
        CADSystem output;
        std::shared_ptr<IntermittentCVCVContact> joint;

        explicit IntermittentRun(bool separated) {
            r.system->joints->clear();
            r.system->contacts->clear();
            joint = separated ? IntermittentCVCVContact::WithSeparated(r.roller,r.track)
                              : IntermittentCVCVContact::With(r.roller,r.track);
            r.system->addContact(joint);
            output.mbdSystem = r.system;
            r.system->externalSystem->cadSystem = &output;
            r.system->externalSystem->asmtAssembly = nullptr;
        }

        void prepare(bool automatic, double start, double maximumStep, double integrationTolerance,
                     bool unified = false) {
            auto solver = r.system->systemSolver;
            solver->tstart = start;
            solver->tend = start + 0.5;
            solver->hout = 0.05;
            solver->hmax = maximumStep;
            solver->hmin = 1.0e-9;
            solver->corAbsTol = solver->corRelTol = 1.0e-9;
            solver->intAbsTol = solver->intRelTol = integrationTolerance;
            if (unified) {
                solver->errorTol(integrationTolerance);
                solver->hmin = integrationTolerance;
            }
            solver->iterMaxDyn = 10;
            solver->orderMax = 5;
            solver->translationLimit = 1.0e10;
            solver->rotationLimit = 0.5;
            r.system->externalSystem->preMbDrun(r.system);
            if (automatic) {
                r.system->nondimensionalize();
                EXPECT_NE(1.0, r.system->mbdUnits->length);
                EXPECT_NE(1.0, r.system->mbdUnits->time);
                EXPECT_NE(1.0, r.system->mbdUnits->force);
            } else r.system->nondimensionalize(Units());
            r.initialize();
            r.system->outputFor(INPUT);
            solver->runAllIC();
            r.system->outputFor(INITIALCONDITION);
            EXPECT_NEAR(start, r.system->physicalTime()->getValue(), 1.0e-12);
        }
    };
}

TEST(IntermittentScaling, DISABLED_DigitSurvey) {
    using Q = AccuracySurvey;
    class Ramp : public ConstantGravity {
    public:
        void fillDynError(FColDsptr result) override {
            gXYZ->at(1) = 10.0*(root()->physicalTime()->getValue()-0.213)/root()->mbdUnits->acceleration;
            ConstantGravity::fillDynError(result);
        }
    };
    for (bool falling : {false,true}) for (int digits=3; digits<=6; ++digits)
    for (bool automatic : {false,true}) {
        IntermittentRun run(falling);
        auto& r = run.r;
        if (falling) {
            r.part->setqX(col({0.0,1.3,0.0}));
            r.part->setomeOpO(col({0.0,0.0,3.0}));
        } else {
            auto field = std::make_shared<Ramp>();
            field->initialize();
            field->gXYZ = col({0.0,-2.13,0.0});
            r.system->fields->clear();
            r.system->addGravity(field);
        }
        // Same pre-conversion scales for both modes. Selection needs the SI time range.
        r.system->systemSolver->tstart = falling ? 0.1 : 0.0;
        r.system->systemSolver->tend = r.system->systemSolver->tstart + 0.5;
        const auto ref = r.system->candidateDimensions();
        Q q{falling ? "touchdown" : "liftOff",digits,automatic,ref.length(),ref.time(),ref.mass()};
        q.run([&] {
            const double target = std::pow(10.0,-digits);
            run.prepare(automatic, falling ? 0.1 : 0.0, falling ? 0.04 : 0.025, target*target, true);
            const auto u = r.system->mbdUnits;
            const auto joint = run.joint;
            q.observe(Q::Force,joint->contactForce()*u->force-(falling ? 0.0 : 4.26));
            auto solver = r.system->systemSolver;
            if (falling) {
                try { solver->runBasicDynamic(); }
                catch (const SimulationStoppingError& e) {
                    if (std::string(e.what()).find("Impact response required") == std::string::npos) throw;
                }
                ASSERT_TRUE(joint->touchdown() && joint->touchdown()->impactRequired);
                const double fall = std::sqrt(0.6/9.81);
                q.observe(Q::EventTime,joint->touchdown()->time*u->time-(0.1+fall));
                q.observe(Q::Position,joint->separation()*u->length);
                q.observe(Q::Velocity,joint->touchdown()->normalVelocity*u->velocity+9.81*fall);
                q.observe(Q::Spin,r.part->getomeOpO()->at(2)*u->omega-3.0);
            } else {
                solver->runBasicDynamic();
                ASSERT_FALSE(joint->isInContact());
                q.observe(Q::EventTime,joint->liftOffTime()*u->time-0.213);
                const auto dynamics = std::dynamic_pointer_cast<DynIntegrator>(solver->basicIntegrator);
                ASSERT_TRUE(dynamics);
                dynamics->interpolateAt(r.system->physicalTime()->solverTimeFor(0.5));
                const auto state = CurveCurveSeparation(r.roller,r.track).evaluate();
                constexpr double dt = 0.5-0.213;
                q.observe(Q::Position,state.gap*u->length-10.0*dt*dt*dt/6.0);
                q.observe(Q::Velocity,state.normalVelocity*u->velocity-5.0*dt*dt);
                q.observe(Q::Acceleration,r.part->getqXddot()->at(1)*u->acceleration-10.0*dt);
            }
            q.observe(Q::Force,joint->contactForce()*u->force);
            ++q.samples;
        });
    }
}

TEST(IntermittentScaling, LiftOffReactionAndFreeMotionInSI) {
    class RampedField : public ConstantGravity {
    public:
        void fillDynError(FColDsptr result) override {
            const double seconds = root()->physicalTime()->getValue();
            gXYZ->at(1) = 10.0*(seconds - 0.213)/root()->mbdUnits->acceleration;
            ConstantGravity::fillDynError(result);
        }
    };
    for (double h : {0.025,0.0125}) for (bool automatic : {false,true}) {
        SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " hmax=" << h);
        IntermittentRun run(false);
        auto& r = run.r;
        auto field = std::make_shared<RampedField>();
        field->initialize();
        field->gXYZ = col({0.0,-2.13,0.0});
        r.system->fields->clear();
        r.system->addGravity(field);
        run.prepare(automatic,0.0,h,1.0e-8);
        const auto units = r.system->mbdUnits;
        const auto joint = run.joint;
        ASSERT_TRUE(joint->isInContact());
        EXPECT_NEAR(2.0*2.13, joint->contactForce()*units->force, 1.0e-8);
        EXPECT_DOUBLE_EQ(0.0, joint->separation());
        auto solver = r.system->systemSolver;
        solver->runBasicDynamic();
        ASSERT_FALSE(joint->isInContact());
        ASSERT_FALSE(joint->touchdown());
        EXPECT_EQ(SIZE_MAX, r.roller->parameterIndex());
        EXPECT_EQ(SIZE_MAX, r.track->parameterIndex());
        EXPECT_TRUE(joint->constraints->empty());
        ASSERT_EQ(1u, solver->tstartPasts->size());
        const double release = joint->liftOffTime()*units->time;
        EXPECT_NEAR(0.213, release, 2.0e-6);
        auto dynamics = std::dynamic_pointer_cast<DynIntegrator>(solver->basicIntegrator);
        ASSERT_TRUE(dynamics);
        EXPECT_NEAR(0.55, dynamics->tout*units->time, 1.0e-12);
        dynamics->interpolateAt(r.system->physicalTime()->solverTimeFor(0.5));
        EXPECT_NEAR(0.5, r.system->physicalTime()->getValue(), 1.0e-12);
        // Integrate the free acceleration from zero gap and zero opening speed.
        constexpr double dt = 0.5 - 0.213;
        constexpr double gap = 10.0*dt*dt*dt/6.0, speed = 5.0*dt*dt;
        const auto state = CurveCurveSeparation(r.roller,r.track).evaluate();
        EXPECT_NEAR(gap, state.gap*units->length, 3.0e-6);
        EXPECT_NEAR(speed, state.normalVelocity*units->velocity, 3.0e-6);
        EXPECT_NEAR(1.0 + gap, r.part->getqX()->at(1)*units->length, 3.0e-6);
        EXPECT_NEAR(10.0*dt, r.part->getqXddot()->at(1)*units->acceleration, 3.0e-5);
        EXPECT_DOUBLE_EQ(0.0, joint->contactForce());
        std::cout << "LiftOffSI automatic=" << automatic << " hmax=" << h
                  << " timeError=" << release-0.213 << " gapError=" << state.gap*units->length-gap
                  << " speedError=" << state.normalVelocity*units->velocity-speed << '\n';
        r.system->externalSystem->postMbDrun();
    }
}

TEST(IntermittentScaling, DetectsBriefTensionAndIgnoresPositiveMinimum) {
    class Pulse : public ConstantGravity {
    public:
        double start = 0, peak = 0;
        double acceleration(double elapsed) const {
            const double u = elapsed - 0.213;
            return 100.0*(peak - u*u);
        }
        void fillDynError(FColDsptr result) override {
            gXYZ->at(1) = acceleration(root()->physicalTime()->getValue()-start)
                / root()->mbdUnits->acceleration;
            ConstantGravity::fillDynError(result);
        }
    };
    for (bool automatic : {false,true}) for (double start : {0.0,10000.0})
    for (bool releases : {false,true}) {
        SCOPED_TRACE(testing::Message() << automatic << " start=" << start << " release=" << releases);
        IntermittentRun run(false);
        auto field = std::make_shared<Pulse>();
        field->initialize();
        field->start = start;
        field->peak = releases ? 4e-6 : -4e-6;
        field->gXYZ = col({0,field->acceleration(0),0});
        auto system = run.r.system;
        system->fields->clear();
        system->addGravity(field);
        run.prepare(automatic,start,0.04,1e-8);
        ASSERT_TRUE(run.joint->isInContact());
        if (!releases) {
            ASSERT_NO_THROW(system->systemSolver->runBasicDynamic());
            EXPECT_TRUE(run.joint->isInContact());
            EXPECT_FALSE(std::isfinite(run.joint->liftOffTime()));
            continue;
        }
        // F = -m*a is tensile only between 0.211 and 0.215 s. The roller
        // subsequently returns to the track with restitution unset.
        EXPECT_THROW(system->systemSolver->runBasicDynamic(),SimulationStoppingError);
        EXPECT_NEAR(run.joint->liftOffTime()*system->mbdUnits->time-start,0.211,1e-7);
        const auto encounter = run.joint->touchdownSI();
        ASSERT_TRUE(encounter);
        EXPECT_GT(encounter->time-start,0.215);
    }
}

TEST(CVCVTouchdown, FirstInteriorEncounterInEitherDirection) {
    // Two narrow negative intervals. Both endpoints and the midpoint are clear.
    struct TwoPasses : BasicDAEIntegrator {
        FColDsptr position, velocity;
        size_t vertical;
        double width;
        FColDsptr yDerivat(size_t n, double time) override {
            const double u = time/t;
            const double a = (u-.231)*(u-.231) - width*width;
            const double b = (u-.763)*(u-.763) - width*width;
            auto state = (n ? velocity : position)->copy();
            state->at(vertical) = n ? 2*((u-.231)*b + (u-.763)*a)/t : 1 + a*b;
            return state;
        }
    };
    OutputCapture capture;
    IntermittentRun run(true);
    run.r.part->setqX(col({0,1.2,0}));
    run.prepare(false,0,.04,1e-8);
    auto system = run.r.system;
    auto dynamics = DynIntegrator::With();
    dynamics->setSystem(system->systemSolver.get());
    system->systemSolver->basicIntegrator = dynamics;
    auto path = std::make_shared<TwoPasses>();
    dynamics->integrator = path;
    dynamics->assignEquationNumbers();
    system->partsJointsMotionsLimitsForcesTorquesDo([](auto item){ item->useEquationNumbers(); });
    path->position = FullColumn<double>::With(dynamics->neqn,0);
    path->velocity = FullColumn<double>::With(dynamics->neqn,0);
    dynamics->fillY(path->position);
    dynamics->fillYdot(path->velocity);
    path->vertical = run.r.part->iqX()+1;
    for (double dt : {-.04,.04}) {
        path->t = dt;
        path->width = .001;
        EXPECT_NEAR(.230*dt,run.joint->checkForDynDiscontinuityBetweenand(0,dt),1e-12);
        EXPECT_EQ(.1*dt,run.joint->checkForDynDiscontinuityBetweenand(0,.1*dt));
        path->width = .00001; // Penetration below the solver uncertainty.
        EXPECT_EQ(dt,run.joint->checkForDynDiscontinuityBetweenand(0,dt));
    }
}

TEST(CVCVTouchdown, InteriorImpactGrazingAndNearMiss) {
    OutputCapture capture;
    for (bool automatic : {false,true}) for (bool high : {false,true}) for (int sign : {-1,0,1}) {
        SCOPED_TRACE(testing::Message() << automatic << " " << high << " " << sign);
        IntermittentRun run(true);
        auto system = run.r.system;
        auto gravity = ConstantGravity::With();
        gravity->gXYZ = col({0,10,0});
        system->fields->clear();
        system->addGravity(gravity);
        // Free gap = 5*((t-.213)^2 + sign*.002^2) metres.
        run.r.part->setqX(col({0,1+5*(.213*.213+sign*.002*.002),0}));
        run.r.part->setqXdot(col({0,-2.13,0}));
        run.r.part->setomeOpO(col({0,0,sign < 0 ? 0.0 : 3.0}));
        run.joint->coefficientOfRestitution(.5);
        system->systemSolver->highAccuracy = high;
        run.prepare(automatic,0,.04,1e-10);
        system->systemSolver->runBasicDynamic();
        const auto event = run.joint->touchdownSI();
        const auto impact = run.joint->collisionSI();
        if (sign >= 0) {
            EXPECT_FALSE(event);
            EXPECT_FALSE(impact);
            continue;
        }
        ASSERT_TRUE(event);
        ASSERT_TRUE(impact);
        EXPECT_NEAR(.211,event->time,1e-7);
        EXPECT_NEAR(-.02,event->normalVelocity,1e-6);
        EXPECT_NEAR(.01,impact->outgoingNormalVelocity,1e-6);
        EXPECT_NEAR(.06,impact->normalImpulse,1e-6);
    }
}

TEST(IntermittentScaling, TouchdownPrecisionAtShiftedOrigin) {
    for (bool automatic : {false,true}) {
        IntermittentRun run(true);
        constexpr double start = 10000.0;
        run.r.part->setqX(col({0,1.3,0}));
        run.r.part->setomeOpO(col({0,0,3}));
        run.prepare(automatic,start,0.04,1e-8);
        EXPECT_THROW(run.r.system->systemSolver->runBasicDynamic(),SimulationStoppingError);
        const auto event = run.joint->touchdownSI();
        ASSERT_TRUE(event);
        const double fall = std::sqrt(0.6/9.81);
        EXPECT_NEAR(event->time-start,fall,1e-8);
        EXPECT_NEAR(event->normalVelocity,-9.81*fall,1e-7);
    }
}

TEST(IntermittentScaling, SpinningCircleTouchdownUsesAbsolutePhysicalTime) {
    constexpr double start = 0.1, height = 0.3, gravity = 9.81;
    const double fall = std::sqrt(2.0*height/gravity);
    for (double h : {0.04,0.02}) for (bool automatic : {false,true}) {
        SCOPED_TRACE(testing::Message() << "automatic=" << automatic << " hmax=" << h);
        IntermittentRun run(true);
        auto& r = run.r;
        r.part->setqX(col({0.0,1.0+height,0.0}));
        r.part->setomeOpO(col({0.0,0.0,3.0}));
        // Angular velocity uses the interpolated quaternion derivative at the event.
        // At 1.0e-8 its peak error exceeded the 2.0e-6 rad/s budget on the coarse grid.
        run.prepare(automatic,start,h,1.0e-10);
        const auto units = r.system->mbdUnits;
        const auto joint = run.joint;
        EXPECT_NEAR(height, joint->separation()*units->length, 1.0e-12);
        EXPECT_DOUBLE_EQ(0.0, joint->contactForce());
        // Restitution is unset. Detection must stop before any impulse or projection.
        std::string diagnostic;
        try { r.system->systemSolver->runBasicDynamic(); }
        catch (const SimulationStoppingError& error) { diagnostic = error.what(); }
        ASSERT_NE(std::string::npos, diagnostic.find("Impact response required")) << diagnostic;
        ASSERT_TRUE(joint->touchdown());
        const auto event = joint->touchdownSI();
        ASSERT_TRUE(event);
        const double time = event->time, speed = event->normalVelocity;
        EXPECT_TRUE(event->impactRequired);
        EXPECT_FALSE(joint->collisionSI());
        EXPECT_EQ(time, joint->touchdown()->time*units->time);
        EXPECT_EQ(speed, joint->touchdown()->normalVelocity*units->velocity);
        const std::string velocityLabel = " s, material normal velocity=";
        const auto timePos = diagnostic.find("t=");
        const auto velocityPos = diagnostic.find(velocityLabel);
        ASSERT_NE(std::string::npos, timePos);
        ASSERT_NE(std::string::npos, velocityPos);
        EXPECT_NE(std::string::npos, diagnostic.find(" m/s."));
        EXPECT_NE(std::string::npos, diagnostic.find("restitution is unset"));
        EXPECT_NEAR(time, std::stod(diagnostic.substr(timePos+2)), 1.0e-14);
        EXPECT_NEAR(speed, std::stod(diagnostic.substr(velocityPos+velocityLabel.size())), 1.0e-14);
        EXPECT_NEAR(start+fall, time, 2.0e-6);
        EXPECT_NEAR(time, r.system->physicalTime()->getValue(), 1.0e-12);
        EXPECT_NEAR(-gravity*fall, speed, 2.0e-5);
        EXPECT_NEAR(-gravity*fall, r.part->getqXdot()->at(1)*units->velocity, 2.0e-5);
        EXPECT_NEAR(2.0*fall, r.part->getqX()->at(0)*units->length, 5.0e-6);
        const double spin = r.part->getomeOpO()->at(2)*units->omega;
        EXPECT_NEAR(3.0, spin, 2.0e-6);
        EXPECT_NEAR(0.0, joint->separation()*units->length, 2.0e-8);
        EXPECT_DOUBLE_EQ(0.0, joint->contactForce());
        EXPECT_FALSE(joint->isInContact());
        EXPECT_TRUE(joint->constraints->empty());
        std::cout << "TouchdownSI automatic=" << automatic << " hmax=" << h
                  << " timeError=" << time-(start+fall) << " speedError=" << speed+gravity*fall
                  << " spinError=" << spin-3.0 << '\n';
    }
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
        void setGravity(double time) { gXYZ=col({0,10*(time-0.213),0}); }
        void fillDynError(FColDsptr result) override {
            setGravity(root()->mbdTimeValue());
            ConstantGravity::fillDynError(result);
        }
    };
    OutputCapture capture;
    for (double maximumStep : {0.025,0.0125}) {
        SCOPED_TRACE(maximumStep);
        Roller r;
        r.system->joints->clear(); r.system->contacts->clear(); r.system->fields->clear();
        auto gravity=std::make_shared<RampedGravity>(); gravity->initialize();
        gravity->setGravity(0.0);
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
        void setGravity(double time) { gXYZ=col({0,1000*(time-0.2)*(0.4-time),0}); }
        void fillDynError(FColDsptr result) override {
            setGravity(root()->mbdTimeValue());
            ConstantGravity::fillDynError(result);
        }
    };
    OutputCapture capture;
    Roller r;
    r.system->joints->clear(); r.system->contacts->clear(); r.system->fields->clear();
    auto gravity=std::make_shared<ReversingGravity>(); gravity->initialize();
    gravity->setGravity(0.0);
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

TEST(Collision, SIEventCopiesPreserveSolverResults) {
    OutputCapture capture;
    IntermittentRun run(true);
    auto& joint = run.joint;
    EXPECT_FALSE(joint->touchdownSI());
    EXPECT_FALSE(joint->collisionSI());
    run.r.part->setqXdot(col({0.0,-3.0,0.0}));
    joint->coefficientOfRestitution(0.5);
    run.prepare(true,0.25,0.02,1.0e-9);
    const auto units = run.r.system->mbdUnits;
    ASSERT_NE(1.0, units->impulse);
    ASSERT_NE(1.0, units->velocity);
    ASSERT_TRUE(joint->collision());
    ASSERT_TRUE(joint->touchdown());
    const auto before = *joint->collision();
    const auto event = joint->touchdownSI();
    ASSERT_TRUE(event);
    EXPECT_NEAR(0.25, event->time, 1.0e-12);
    EXPECT_NEAR(-3.0, event->normalVelocity, 1.0e-10);
    EXPECT_TRUE(event->impactRequired);
    auto result = joint->collisionSI();
    ASSERT_TRUE(result);
    // A 2.0 kg roller loses 3.0 m/s at compression and rebounds at 1.5 m/s.
    EXPECT_NEAR(6.0, result->compressionImpulse, 2.0e-7);
    EXPECT_NEAR(9.0, result->normalImpulse, 3.0e-7);
    EXPECT_NEAR(-3.0, result->incomingNormalVelocity, 1.0e-10);
    EXPECT_NEAR(1.5, result->outgoingNormalVelocity, 2.0e-7);
    EXPECT_EQ(before.acceptedSteps, result->acceptedSteps);
    result->normalImpulse = 0.0;
    EXPECT_NEAR(9.0, joint->collisionSI()->normalImpulse, 3.0e-7);
    EXPECT_EQ(before.normalImpulse, joint->collision()->normalImpulse);
    EXPECT_EQ(before.compressionImpulse, joint->collision()->compressionImpulse);
    EXPECT_EQ(before.incomingNormalVelocity, joint->collision()->incomingNormalVelocity);
    EXPECT_EQ(before.outgoingNormalVelocity, joint->collision()->outgoingNormalVelocity);
    units->impulse *= 2.0;
    EXPECT_THROW(joint->collisionSI(), SimulationStoppingError);
    EXPECT_THROW(joint->touchdownSI(), SimulationStoppingError);
    units->calc();
    run.r.system->externalSystem->postMbDrun();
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
        // The latest position phase must reflect the topology after impact.
        // One Euler equation always remains. Sticking adds four contact equations.
        const auto& report = r.system->systemSolver->lastPositionAssemblyReport();
        ASSERT_TRUE(report && report->withinTolerance());
        EXPECT_EQ(report->equations.size(), restitution == 0.0 ? 5u : 1u);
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

namespace {
    // Vary T, M and L independently before combining them. All references below are SI.
    const std::vector<Units> prescribedImpactScales{
        {0.5,1.0,1.0,1.0}, {1.0,4.0,1.0,1.0}, {1.0,1.0,2.0,1.0},
        {0.5,4.0,2.0,1.0}, {1.5,0.75,0.6,1.0}
    };

    constexpr double impactStart = 0.25;

    Units prepareImpact(IntermittentRun& run, const Units* prescribed,
                        CharacteristicDimensions::Source expectedTime, double impulseStep=0.3) {
        auto& r = run.r;
        auto solver = r.system->systemSolver;
        collisionSettings(solver,impulseStep);
        solver->tstart = impactStart;
        solver->tend = impactStart + std::sqrt(0.6/9.81) + 0.1;
        solver->hout = 0.025;
        solver->hmax = 0.01;
        solver->hmin = 1.0e-9;
        solver->translationLimit = 1.0e10;
        solver->rotationLimit = 0.5;
        r.system->externalSystem->preMbDrun(r.system);
        if (prescribed) {
            r.system->nondimensionalize(*prescribed);
        } else {
            r.system->nondimensionalize();
            const auto& selected = r.system->selectedDimensions();
            EXPECT_TRUE(selected);
            if (selected) {
                EXPECT_EQ(CharacteristicDimensions::Source::MovingMass,selected->massSource());
                EXPECT_EQ(CharacteristicDimensions::Source::Radius,selected->lengthSource());
                EXPECT_EQ(expectedTime,selected->timeSource());
            }
            // Each body has unit principal inertias, so its SI radius is sqrt(1.5/m).
            // For two circles the mass and radius scales are geometric means.
            const double mass = r.system->parts->size()==2 ? std::sqrt(6.0) : 2.0;
            const double length = std::sqrt(1.5/mass);
            const double time = expectedTime==CharacteristicDimensions::Source::InitialMotion
                ? length/3.0 : std::sqrt(length/9.81);
            EXPECT_NEAR(mass,r.system->mbdUnits->mass,1.0e-14);
            EXPECT_NEAR(length,r.system->mbdUnits->length,1.0e-14);
            EXPECT_NEAR(time,r.system->mbdUnits->time,1.0e-14);
        }
        const auto installed = r.system->mbdUnits;
        const Units units = prescribed ? *prescribed : *installed;
        r.initialize();
        r.system->outputFor(INPUT);
        solver->runAllIC();
        r.system->outputFor(INITIALCONDITION);
        EXPECT_EQ(installed,r.system->mbdUnits);
        EXPECT_NO_THROW(r.system->requireUsablePreparation());
        EXPECT_EQ(impulseStep, solver->collisionMaxStep);
        EXPECT_NEAR(impactStart, r.system->physicalTime()->getValue(), 1.0e-12);
        return units;
    }

    void checkInitialImpact(IntermittentRun& run, const Units& units,
                            double compression, double incoming, double restitution) {
        const auto event = run.joint->touchdownSI();
        const auto result = run.joint->collisionSI();
        ASSERT_TRUE(event && result);
        EXPECT_TRUE(event->impactRequired);
        EXPECT_NEAR(impactStart,event->time,1.0e-12);
        EXPECT_NEAR(incoming,event->normalVelocity,1.0e-10);
        EXPECT_NEAR(incoming,result->incomingNormalVelocity,1.0e-10);
        EXPECT_NEAR(-restitution*incoming,result->outgoingNormalVelocity,3.0e-7);
        EXPECT_NEAR(compression,result->compressionImpulse,3.0e-7);
        const double impulse = compression*(1.0+restitution);
        EXPECT_NEAR(impulse,result->normalImpulse,3.0e-7);
        EXPECT_NEAR(impulse,run.joint->collision()->normalImpulse*units.impulse,3.0e-7);
        EXPECT_NEAR(-restitution*incoming,run.joint->materialNormalVelocity()*units.velocity,3.0e-7);
        EXPECT_GT(result->acceptedSteps,1u);
    }

    void verifyCirclePlaneRestitutionAndSticking(const Units* prescribed) {
        for (double e : {0.0,0.5,1.0})
            for (double step : {0.3,0.15}) {
                SCOPED_TRACE(testing::Message() << "e " << e << " step " << step);
                IntermittentRun run(true);
                run.r.part->setqXdot(col({0.0,-3.0,0.0}));
                run.joint->coefficientOfRestitution(e);
                const auto u = prepareImpact(run,prescribed,CharacteristicDimensions::Source::InitialMotion,step);
                checkInitialImpact(run,u,6.0,-3.0,e);
                EXPECT_NEAR(3.0*e,run.r.part->getqXdot()->at(1)*u.velocity,2.0e-7);
                EXPECT_NEAR(1.0,run.r.part->getqX()->at(1)*u.length,1.0e-12);
                EXPECT_EQ(e==0.0,run.joint->isInContact());
                EXPECT_NEAR(e==0.0 ? 19.62 : 0.0,run.joint->contactForce()*u.force,1.0e-7);
                run.r.system->externalSystem->postMbDrun();
            }
    }

    void verifyOffCenterAngularImpulseAndEnergyLoss(const Units* prescribed) {
        IntermittentRun run(true);
        run.r.roller->getMarkerFrame()->rpmp = col({0.4,0.0,0.0});
        run.r.part->setqXdot(col({0.0,-3.0,0.0}));
        run.joint->coefficientOfRestitution(0.5);
        const auto u = prepareImpact(run,prescribed,CharacteristicDimensions::Source::InitialMotion);
        const double mobility = 1.0/2.0 + 0.4*0.4/1.0;
        const double impulse = 4.5/mobility;
        checkInitialImpact(run,u,3.0/mobility,-3.0,0.5);
        const double vy = run.r.part->getqXdot()->at(1)*u.velocity;
        const double spin = run.r.part->getomeOpO()->at(2)*u.omega;
        EXPECT_NEAR(-3.0+impulse/2.0,vy,3.0e-7);
        EXPECT_NEAR(0.4*impulse,spin,3.0e-7);
        ASSERT_TRUE(run.joint->collision());
        const double arm = run.r.roller->getMarkerFrame()->rpmp->at(0);
        EXPECT_NEAR(0.4*impulse,arm*run.joint->collision()->normalImpulse*u.angularImpulse,3.0e-7);
        EXPECT_NEAR(9.0-0.75*9.0/(2.0*mobility),vy*vy+0.5*spin*spin,2.0e-6);
        run.r.system->externalSystem->postMbDrun();
    }

    void verifyElasticCirclesConserveMomentumAndEnergy(const Units* prescribed) {
        IntermittentRun run(true);
        run.r.part->setqXdot(col({0.0,-3.0,0.0}));
        auto second = Part::With();
        second->m = 3.0;
        second->aJ = DiagonalMatrix<double>::With({1.0,1.0,1.0});
        second->setqX(col({0.0,-1.0,0.0}));
        second->setqE(col({0.0,0.0,0.0,1.0}));
        second->setqXdot(col({0.0,0.0,0.0}));
        second->setomeOpO(col({0.0,0.0,0.0}));
        run.r.system->addPart(second);
        auto frame = EndFrames::With(marker(second->partFrame,"second-circle"),
            std::make_shared<CircleContactGeometry>(1.0),{std::numbers::pi/2.0});
        run.joint->connectsItoJ(run.r.roller,frame);
        run.joint->coefficientOfRestitution(1.0);
        const auto u = prepareImpact(run,prescribed,CharacteristicDimensions::Source::Gravity);
        checkInitialImpact(run,u,3.6,-3.0,1.0);
        const double vi = run.r.part->getqXdot()->at(1)*u.velocity;
        const double vj = second->getqXdot()->at(1)*u.velocity;
        EXPECT_NEAR(0.6,vi,3.0e-7);
        EXPECT_NEAR(-2.4,vj,3.0e-7);
        EXPECT_NEAR(-6.0,2.0*vi+3.0*vj,5.0e-7);
        EXPECT_NEAR(9.0,vi*vi+1.5*vj*vj,2.0e-6);
        run.r.system->externalSystem->postMbDrun();
    }

    void verifyRevoluteImpulsePreservesPivotVelocity(const Units* prescribed) {
        IntermittentRun run(true);
        auto& r = run.r;
        r.roller->getMarkerFrame()->rpmp = col({0.4,0.0,0.0});
        r.part->setqXdot(col({0.0,0.0,0.0}));
        r.part->setomeOpO(col({0.0,0.0,-3.0}));
        auto moving = marker(r.part->partFrame,"pivot");
        auto ground = marker(r.system->asmFrame,"fixed-pivot");
        ground->rpmp = col({0.0,1.0,0.0});
        auto hinge = RevoluteJoint::With();
        hinge->connectsItoJ(moving->endFrames->at(0),ground->endFrames->at(0));
        r.system->addJoint(hinge);
        run.joint->coefficientOfRestitution(0.5);
        const auto u = prepareImpact(run,prescribed,CharacteristicDimensions::Source::Gravity);
        checkInitialImpact(run,u,7.5,-1.2,0.5);
        EXPECT_NEAR(1.5,r.part->getomeOpO()->at(2)*u.omega,3.0e-7);
        EXPECT_NEAR(0.0,r.part->getqXdot()->length()*u.velocity,1.0e-10);
        r.system->externalSystem->postMbDrun();
    }

    void verifyUnsetRestitutionStopsBeforeImpulse(const Units* prescribed) {
        IntermittentRun run(true);
        run.r.part->setqXdot(col({0.0,-3.0,0.0}));
        std::string diagnostic;
        try { prepareImpact(run,prescribed,CharacteristicDimensions::Source::InitialMotion); }
        catch (const SimulationStoppingError& error) { diagnostic = error.what(); }
        ASSERT_NE(std::string::npos,diagnostic.find("Impact response required")) << diagnostic;
        const auto& u = *run.r.system->mbdUnits;
        const auto event = run.joint->touchdownSI();
        ASSERT_TRUE(event && event->impactRequired);
        EXPECT_NEAR(impactStart,event->time,1.0e-12);
        EXPECT_NEAR(-3.0,event->normalVelocity,1.0e-10);
        EXPECT_FALSE(run.joint->collisionSI());
        EXPECT_NEAR(-3.0,run.r.part->getqXdot()->at(1)*u.velocity,1.0e-10);
        run.r.system->externalSystem->postMbDrun();
    }

    void verifyBounceRestartsAtAbsoluteEventTime(const Units* prescribed) {
        IntermittentRun run(true);
        run.r.part->setqX(col({0.0,1.3,0.0}));
        run.joint->coefficientOfRestitution(0.5);
        const auto u = prepareImpact(run,prescribed,CharacteristicDimensions::Source::Gravity);
        auto solver = run.r.system->systemSolver;
        const auto installed = run.r.system->mbdUnits;
        solver->runBasicDynamic();
        EXPECT_EQ(installed,run.r.system->mbdUnits);
        EXPECT_NO_THROW(run.r.system->requireUsablePreparation());
        EXPECT_EQ(u.time,installed->time);
        EXPECT_EQ(u.mass,installed->mass);
        EXPECT_EQ(u.length,installed->length);
        ASSERT_EQ(1u,solver->tstartPasts->size());
        EXPECT_NEAR(impactStart,solver->tstartPasts->front()*u.time,1.0e-12);
        const auto event = run.joint->touchdownSI();
        const auto result = run.joint->collisionSI();
        ASSERT_TRUE(event && result);
        const double fall = std::sqrt(0.6/9.81), speed = 9.81*fall;
        EXPECT_NEAR(event->time,solver->tstart*u.time,1.0e-12);
        EXPECT_NEAR(impactStart+fall,event->time,2.0e-6);
        EXPECT_NEAR(-speed,result->incomingNormalVelocity,2.0e-5);
        EXPECT_NEAR(0.5*speed,result->outgoingNormalVelocity,1.0e-5);
        EXPECT_NEAR(3.0*speed,result->normalImpulse,6.0e-5);
        auto dynamics = std::dynamic_pointer_cast<DynIntegrator>(solver->basicIntegrator);
        ASSERT_TRUE(dynamics);
        // The original 0.025 s output grid continues across the collision.
        EXPECT_NEAR(0.6,dynamics->tout*u.time,1.0e-12);
        dynamics->interpolateAt(solver->tend);
        EXPECT_NEAR(impactStart+fall+0.1,run.r.system->physicalTime()->getValue(),1.0e-12);
        EXPECT_NEAR(1.0+0.5*speed*0.1-0.5*9.81*0.01,run.r.part->getqX()->at(1)*u.length,4.0e-6);
        EXPECT_NEAR(0.5*speed-9.81*0.1,run.r.part->getqXdot()->at(1)*u.velocity,4.0e-6);
        run.r.system->externalSystem->postMbDrun();
    }
    void verifyPrescribedImpacts(void (*verify)(const Units*)) {
        OutputCapture capture;
        for (const auto& u : prescribedImpactScales) {
            SCOPED_TRACE(testing::Message() << "T M L " << u.time << " " << u.mass << " " << u.length);
            verify(&u);
        }
    }
}

TEST(Collision, PrescribedCirclePlaneRestitutionAndSticking) {
    verifyPrescribedImpacts(verifyCirclePlaneRestitutionAndSticking);
}

TEST(Collision, AutomaticCirclePlaneRestitutionAndSticking) {
    OutputCapture capture;
    verifyCirclePlaneRestitutionAndSticking(nullptr);
}

TEST(Collision, PrescribedOffCenterAngularImpulseAndEnergyLoss) {
    verifyPrescribedImpacts(verifyOffCenterAngularImpulseAndEnergyLoss);
}

TEST(Collision, AutomaticOffCenterAngularImpulseAndEnergyLoss) {
    OutputCapture capture;
    verifyOffCenterAngularImpulseAndEnergyLoss(nullptr);
}

TEST(Collision, PrescribedElasticCirclesConserveMomentumAndEnergy) {
    verifyPrescribedImpacts(verifyElasticCirclesConserveMomentumAndEnergy);
}

TEST(Collision, AutomaticElasticCirclesConserveMomentumAndEnergy) {
    OutputCapture capture;
    verifyElasticCirclesConserveMomentumAndEnergy(nullptr);
}

TEST(Collision, PrescribedRevoluteImpulsePreservesPivotVelocity) {
    verifyPrescribedImpacts(verifyRevoluteImpulsePreservesPivotVelocity);
}

TEST(Collision, AutomaticRevoluteImpulsePreservesPivotVelocity) {
    OutputCapture capture;
    verifyRevoluteImpulsePreservesPivotVelocity(nullptr);
}

TEST(Collision, PrescribedUnsetRestitutionStopsBeforeImpulse) {
    verifyPrescribedImpacts(verifyUnsetRestitutionStopsBeforeImpulse);
}

TEST(Collision, AutomaticUnsetRestitutionStopsBeforeImpulse) {
    OutputCapture capture;
    verifyUnsetRestitutionStopsBeforeImpulse(nullptr);
}

TEST(Collision, PrescribedBounceRestartsAtAbsoluteEventTime) {
    verifyPrescribedImpacts(verifyBounceRestartsAtAbsoluteEventTime);
}

TEST(Collision, AutomaticBounceRestartsAtAbsoluteEventTime) {
    OutputCapture capture;
    verifyBounceRestartsAtAbsoluteEventTime(nullptr);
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
    EXPECT_PRED2(regression::finiteGreaterThan, solver->geteFrmI()->rmeO()->cross(force)->length(), 1);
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

TEST(ContactGeometry, TwoPointLinePreservesDimensionlessParameterAndScalesDerivatives) {
    auto curve = ASMTRefCurve::With();
    curve->profile = ASMTRefCurve::Profile::TwoPointLine;
    curve->linePoints = {{1.0,2.0,0.0},{4.0,6.0,0.0}};
    EXPECT_FALSE(curve->hasLengthParameter());
    for (double scale : {1.0, 0.125, 8.0}) {
        const auto geometry = curve->contactGeometry(scale);
        for (double s : {-1.0, 0.0, 0.5, 1.0, 2.0}) {
            const auto e = geometry->evaluate({s});
            EXPECT_EQ(e.position, (ContactVector{(1.0 + 3.0*s)*scale, (2.0 + 4.0*s)*scale, 0.0}));
            EXPECT_EQ(e.first[0], (ContactVector{3.0*scale, 4.0*scale, 0.0}));
            EXPECT_EQ(e.second[0][0], ContactVector{});
            EXPECT_EQ(e.third[0][0][0], ContactVector{});
        }
    }
    EXPECT_EQ(curve->linePoints.first, (ContactVector{1.0,2.0,0.0}));
    EXPECT_EQ(curve->linePoints.second, (ContactVector{4.0,6.0,0.0}));
    curve->linePoints.second = curve->linePoints.first;
    EXPECT_THROW(curve->contactGeometry(1.0), SimulationStoppingError);
    curve->linePoints.second = {4.0,6.0,1.0};
    EXPECT_THROW(curve->contactGeometry(1.0), SimulationStoppingError);
    curve->linePoints.second = {std::numeric_limits<double>::infinity(),6.0,0.0};
    EXPECT_THROW(curve->contactGeometry(1.0), SimulationStoppingError);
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
    for (auto constraint : *r.contact->constraints) constraint->iG=row++;
    systemPhase(r.system,&Item::useEquationNumbers);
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

TEST(ContactFrames, CustomSurfaceRequiresExplicitScalingSupport) {
    for (bool identity : {true, false}) {
        auto system = System::With();
        system->systemSolver->tstart = 0.0;
        system->systemSolver->tend = 1.0;
        system->systemSolver->hout = 0.1;
        system->systemSolver->translationLimit = 5.0;
        system->systemSolver->rotationLimit = 0.25;
        const auto surface = std::make_shared<SaddleGeometry>();
        auto frame = EndFrames::With(marker(system->asmFrame,"surface"), surface, {2.0,3.0});
        if (identity) {
            EXPECT_NO_THROW(system->nondimensionalize(Units()));
        } else {
            EXPECT_THROW(system->nondimensionalize(Units(0.5,1.0,4.0,1.0)), SimulationStoppingError);
            EXPECT_EQ(System::PreparationState::Failed, system->preparationState());
        }
        EXPECT_EQ(surface, frame->contactGeometry());
        EXPECT_DOUBLE_EQ(6.0, frame->rmem->at(2));
    }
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
    for (auto constraint : *r.contact->constraints) constraint->iG=row++;
    systemPhase(r.system,&Item::useEquationNumbers);
    auto state=FullColumn<double>::With(13,0);
    r.system->partsJointsMotionsLimitsDo([&](auto item) { item->fillqsu(state); });
    state->at(9)=0.7; state->at(10)=-2; state->at(11)=0.3;
    auto apply=[&](FColDsptr value) {
        r.system->asmFrame->setqsu(value); r.part->setqsu(value); r.contact->setqsulam(value);
        systemPhase(r.system,&Item::postPosICIteration);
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
    EXPECT_NO_THROW(systemPhase(r.system,&Item::useEquationNumbers));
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

TEST(ASMTContact, LineInputRequiresTwoCompletePointsOrLegacyDirection) {
    const auto parse = [](std::vector<std::string> fields) {
        std::vector<std::string> lines{"Position3D","0.0 0.0 0.0","RotationMatrix",
            "1.0 0.0 0.0","0.0 1.0 0.0","0.0 0.0 1.0","AnalyticLine"};
        lines.insert(lines.end(), fields.begin(), fields.end());
        lines.push_back("CurveMarkers");
        auto curve = ASMTRefCurve::With();
        curve->parseASMT(lines);
        return curve;
    };
    EXPECT_THROW(parse({"Point0","1.0 2.0 0.0"}), SimulationStoppingError);
    EXPECT_THROW(parse({"Point0","1.0 2.0","Point1","4.0 6.0 0.0"}), SimulationStoppingError);
    EXPECT_THROW(parse({"Point0","1.0 2.0 0.0","Point1","1.0 2.0 0.0"}), SimulationStoppingError);
    const auto legacy = parse({"Direction3D","3.0 4.0 0.0"});
    EXPECT_TRUE(legacy->hasLengthParameter());
    EXPECT_EQ(legacy->contactGeometry(1.0)->evaluate({5.0}).position, (ContactVector{3.0,4.0,0.0}));
}

TEST(ASMTContact, MaintainedBindingAndMigratedResultFile) {
    for (const auto& filename : {"camfollower_contact.asmt","camfollower_contact_results.asmt"}) {
        SCOPED_TRACE(filename);
        auto assembly=ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/"+filename);
        const auto line = assembly->partNamed("/CamFollower/Follower")->refCurves->at(0);
        const bool legacy = std::string(filename).find("results") != std::string::npos;
        EXPECT_EQ(line->hasLengthParameter(), legacy);
        const auto marker = std::dynamic_pointer_cast<ASMTCurveMarker>(line->markers->at(0));
        ASSERT_TRUE(marker);
        EXPECT_DOUBLE_EQ(marker->parameter, legacy ? 0.0 : 0.5);
        const auto point = line->contactGeometry(1.0)->evaluate({marker->parameter});
        EXPECT_EQ(point.position, ContactVector{});
        EXPECT_DOUBLE_EQ(point.first[0][0], legacy ? 1.0 : 2.0);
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
    for (const auto& invalid : {"-0.1", "1.1", "nan", "junk", "0.5 junk", "1e-999"})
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
    systemLifecycle(world,&Item::useEquationNumbers); systemLifecycle(local,&Item::useEquationNumbers);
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
    const auto worldCount=r.system->dispIeJeOs->size(), localCount=r.system->dispIeJeIes->size();
    auto translation=std::dynamic_pointer_cast<TranslationConstraintIeJe>(r.contact->constraints->front());
    auto local=std::dynamic_pointer_cast<DispIeqsJesIeqs>(translation->riIeJeIe->dispIeJeIe);
    ASSERT_TRUE(local);
    EXPECT_EQ(local->geteFrmK(),r.roller);
    auto component=DispCompiIeJeIe::With(r.roller,r.track,0);
    component->owner=r.system.get();
    component->useUniqueDispIeJeO(); component->useUniqueDispIeJeKe();
    EXPECT_EQ(component->dispIeJeIe,local);
    EXPECT_EQ(r.system->dispIeJeOs->size(),worldCount);
    EXPECT_EQ(r.system->dispIeJeIes->size(),localCount);
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    systemLifecycle(local,&Item::useEquationNumbers);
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
    systemLifecycle(world,&Item::useEquationNumbers); systemLifecycle(local,&Item::useEquationNumbers);
    EXPECT_NEAR(world->getVector()->at(0),-3,1e-12);
    EXPECT_NEAR(world->getVector()->at(1),-2,1e-12);
    EXPECT_NEAR(local->getVector()->at(0),3,1e-12);
    EXPECT_NEAR(local->getVector()->at(2),-2,1e-12);
    EXPECT_NEAR(local->getpVectorpSI()->at(0)->at(0),-1,1e-12);
    EXPECT_NEAR(local->getpVectorpSJ()->at(2)->at(0),1,1e-12);
    EXPECT_NEAR(local->getpVectorpEJ()->at(2)->at(2),2,1e-12);
    auto component=DispCompiIeJeKe::With(r.track,r.roller,r.track,2);
    systemLifecycle(component->dispIeJeKe,&Item::useEquationNumbers);
    ASSERT_TRUE(std::dynamic_pointer_cast<DispIesJeqsKes>(component->dispIeJeKe));
    EXPECT_NEAR(component->value(),-2,1e-12);
    EXPECT_NEAR(component->pvaluepEJ()->at(2),2,1e-12);
    EXPECT_EQ(component->dispIeJeKe->getpVectorpEI(),nullptr);
}

TEST(ParameterizedDisplacement, MovingVariantsHonorRequestedParentCalculationMessages) {
    DisplacementFixture fixture;
    std::shared_ptr<DispIeqJeqO> world=DispIeqsJeqsO::With(fixture.frames[0],fixture.frames[1]);
    std::shared_ptr<DispIeqJeqKeq> local=DispIeqsJeqsKeqs::With(fixture.frames[0],fixture.frames[1]);
    systemLifecycle(world,&Item::initializeGlobally); systemLifecycle(local,&Item::initializeGlobally);
    systemLifecycle(world,&Item::useEquationNumbers); systemLifecycle(local,&Item::useEquationNumbers);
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
    systemLifecycle(radial->dispIeJeO,&Item::postPosICIteration); radial->simUpdateAll();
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
        ep->copyElementsFrom(plus); em->copyElementsFrom(minus); ep->calcABC(); em->calcABC();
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
    ground->setMarkerFrame(groundSupport.get()); ground->eulerAnglesBlks=rotation;
    auto moving=EndFrameqt::With("rotatingBody");
    auto ordered=EndFrameqt::With("rotatingOrdered");
    for(auto frame : {moving,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->setMarkerFrame(movingSupport.get()); frame->eulerAnglesBlks=rotation;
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
    auto frame=EndFrameqt::With("translationOnly");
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

TEST(EulerAnglesDotContract, AngularVelocityFollowsSelectedAxes) {
    auto angles = EulerAngles<double>::With(3, 0.0);
    auto rates = EulerAnglesDot<double>::With();
    rates->aEulerAngles = angles.get();
    angles->setRotOrder(3, 2, 1);
    rates->at(0) = 1.0;
    rates->calc();
    for (size_t i = 0; i < 3; ++i) {
        EXPECT_DOUBLE_EQ(rates->omeF->at(i), i == 2 ? 1.0 : 0.0);
        EXPECT_DOUBLE_EQ(rates->omef->at(i), i == 2 ? 1.0 : 0.0);
    }

    const std::array<double, 3> initial{0.4, -0.7, 0.2};
    rates->at(0) = 0.8;
    rates->at(1) = -0.5;
    rates->at(2) = 1.3;
    const std::array<std::array<size_t, 3>, 3> orders{{{1,2,3}, {3,2,1}, {3,1,3}}};
    for (const auto& order : orders) {
        SCOPED_TRACE(::testing::Message() << order[0] << order[1] << order[2]);
        angles->setRotOrder(order[0], order[1], order[2]);
        auto rotation = [&](double t) {
            for (size_t i = 0; i < 3; ++i) angles->at(i) = initial[i] + t * rates->at(i);
            angles->calc();
            return angles->aA;
        };
        const double h = 1e-5;
        auto plus = rotation(h);
        auto minus = rotation(-h);
        auto center = rotation(0);
        auto derivative = plus->minusFullMatrix(minus)->times(0.5 / h);
        auto spinF = derivative->timesTransposeFullMatrix(center);
        auto spinf = center->transposeTimesFullMatrix(derivative);
        rates->calc();
        for (size_t i = 0; i < 3; ++i) {
            const size_t j = (i + 1) % 3, k = (i + 2) % 3;
            EXPECT_NEAR(rates->omeF->at(i), (spinF->at(k)->at(j) - spinF->at(j)->at(k)) / 2, 5e-10);
            EXPECT_NEAR(rates->omef->at(i), (spinf->at(k)->at(j) - spinf->at(j)->at(k)) / 2, 5e-10);
        }
    }
}

TEST(EndFrameContract, ClearingPrescribedRotationDiscardsDerivatives) {
    Roller r; r.initialize();
    auto fixed = marker(r.system->asmFrame, "fixedSupport");
    fixed->initializeLocally(); fixed->initializeGlobally(); fixed->postInput();
    auto angles = EulerAngles<Symsptr>::With(3, Constant::With(0));
    angles->at(2) = r.system->time;
    r.system->mbdTimeValue(0.4);
    auto check = [&](auto frame, auto support, bool runLocalInitialization) {
        SCOPED_TRACE(::testing::Message() << frame->name << ", local=" << runLocalInitialization);
        frame->setMarkerFrame(support);
        frame->eulerAnglesBlks = angles;
        frame->initializeLocally();
        frame->initializeGlobally();
        frame->simUpdateAll();
        ASSERT_PRED2(regression::finiteGreaterThan, frame->getpAOept()->maxMagnitude(), 0.0);
        ASSERT_PRED2(regression::finiteGreaterThan, frame->getppAOeptpt()->maxMagnitude(), 0.0);

        // Keep the old angles alive so an obsolete derivative is safe to detect.
        frame->eulerAnglesBlks.reset();
        if (runLocalInitialization) frame->initializeLocally();
        frame->initializeGlobally();
        frame->simUpdateAll();
        EXPECT_FALSE(frame->eulerAnglesDotBlks);
        EXPECT_FALSE(frame->eulerAnglesDDotBlks);
        for (size_t i = 0; i < 3; ++i)
            for (size_t j = 0; j < 3; ++j)
                EXPECT_DOUBLE_EQ(frame->aAme->at(i)->at(j), i == j ? 1.0 : 0.0);
        EXPECT_DOUBLE_EQ(frame->getpAOept()->maxMagnitude(), 0.0);
        EXPECT_DOUBLE_EQ(frame->getppAOeptpt()->maxMagnitude(), 0.0);
    };
    for (bool runLocal : {true, false}) {
        check(EndFramet::With("stationary"), fixed.get(), runLocal);
        check(EndFrameqt::With("moving"), r.roller->getMarkerFrame(), runLocal);
    }
}

TEST(EndFrameContract, ClearingPrescribedTranslationDiscardsDerivativesAndRecovers) {
    Roller r; r.initialize();
    auto fixed = marker(r.system->asmFrame, "translationResetSupport");
    fixed->initializeLocally(); fixed->initializeGlobally(); fixed->postInput();
    auto translation = FullColumn<Symsptr>::With(3,
        Symbolic::times(r.system->time, r.system->time));
    auto angles = EulerAngles<Symsptr>::With(3, Constant::With(0));
    angles->at(2) = r.system->time;
    r.system->mbdTimeValue(0.5);
    auto check = [&](auto frame, auto support, bool runLocal) {
        SCOPED_TRACE(::testing::Message() << frame->name << ", local=" << runLocal);
        frame->setMarkerFrame(support);
        frame->rmemBlks = translation;
        frame->eulerAnglesBlks = angles;
        frame->initializeLocally(); frame->initializeGlobally(); frame->simUpdateAll();
        for (size_t i = 0; i < 3; ++i) {
            EXPECT_DOUBLE_EQ(frame->rmem->at(i), 0.25);
            EXPECT_DOUBLE_EQ(frame->prmempt->at(i), 1.0);
            EXPECT_DOUBLE_EQ(frame->pprmemptpt->at(i), 2.0);
        }
        frame->rmemBlks.reset();
        if (runLocal) frame->initializeLocally();
        frame->initializeGlobally(); frame->simUpdateAll();
        EXPECT_FALSE(frame->prmemptBlks);
        EXPECT_FALSE(frame->pprmemptptBlks);
        EXPECT_DOUBLE_EQ(frame->rmem->maxMagnitude(), 0.0);
        EXPECT_DOUBLE_EQ(frame->getprOeOpt()->maxMagnitude(), 0.0);
        EXPECT_DOUBLE_EQ(frame->getpprOeOptpt()->maxMagnitude(), 0.0);
        for (size_t i = 0; i < 3; ++i)
            EXPECT_DOUBLE_EQ(frame->rOeO->at(i), support->rOmO->at(i));
        EXPECT_PRED2(regression::finiteGreaterThan, frame->getpAOept()->maxMagnitude(), 0.0);
        if constexpr (std::is_same_v<decltype(frame), std::shared_ptr<EndFrameqt>>)
            EXPECT_DOUBLE_EQ(frame->getpprOeOpEpt()->maxMagnitude(), 0.0);

        frame->rmemBlks = translation;
        frame->initializeGlobally(); frame->simUpdateAll();
        for (size_t i = 0; i < 3; ++i) {
            EXPECT_DOUBLE_EQ(frame->rmem->at(i), 0.25);
            EXPECT_DOUBLE_EQ(frame->prmempt->at(i), 1.0);
            EXPECT_DOUBLE_EQ(frame->pprmemptpt->at(i), 2.0);
        }
    };
    for (bool runLocal : {true, false}) {
        check(EndFramet::With("stationary"), fixed.get(), runLocal);
        check(EndFrameqt::With("moving"), r.roller->getMarkerFrame(), runLocal);
    }
}

TEST(EndFrameContract, CombinedPrescribedRotationPreservesOrdersAndTimeDerivatives) {
    Roller r; r.initialize();
    const std::array<std::array<size_t,3>,4> orders{{{1,2,3},{3,2,1},{2,3,1},{3,1,3}}};
    for(const auto& order : orders) for(bool legacyColumn : {false,true}) {
        if(legacyColumn && order != orders[0]) continue;
        SCOPED_TRACE(::testing::Message() << legacyColumn << " order "
            << order[0] << order[1] << order[2]);
        auto expressions=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{
            r.system->time,Symbolic::times(r.system->time,r.system->time),
            Symbolic::times(Constant::With(-0.4),r.system->time)});
        auto angles=EulerAngles<Symsptr>::With(expressions);
        angles->setRotOrder(order[0],order[1],order[2]);
        auto frame=EndFrameqt::With("combinedRotation");
        frame->setMarkerFrame(r.roller->getMarkerFrame());
        frame->eulerAnglesBlks=legacyColumn ? EulerAngles<Symsptr>::With(expressions) : angles;
        frame->initializeLocally(); frame->initializeGlobally();
        if(!legacyColumn) EXPECT_EQ(frame->eulerAnglesBlks,angles);
        ASSERT_TRUE(frame->eulerAnglesDotBlks); ASSERT_TRUE(frame->eulerAnglesDDotBlks);
        EXPECT_EQ(frame->eulerAnglesDotBlks->aEulerAngles,frame->eulerAnglesBlks.get());
        EXPECT_EQ(frame->eulerAnglesDDotBlks->aEulerAnglesDot,frame->eulerAnglesDotBlks.get());
        // Independently form the ordered elementary rotations, without EulerAngles.
        auto reference=[&](double t) {
            const std::array<double,3> values{t,t*t,-0.4*t};
            auto result=FullMatrix<double>::identitysptr(3);
            for(size_t k=0;k<3;++k) {
                const auto a=values[k];
                auto rotation=order[k]==1 ? FullMatrix<double>::rotatex(a) :
                    order[k]==2 ? FullMatrix<double>::rotatey(a) : FullMatrix<double>::rotatez(a);
                result=result->timesFullMatrix(rotation);
            }
            return frame->getMarkerFrame()->aAOm->timesFullMatrix(result);
        };
        for(double t : {0.0,0.3,0.9}) {
            r.system->mbdTimeValue(t); frame->simUpdateAll();
            const double h=1e-4;
            auto center=reference(t),plus=reference(t+h),minus=reference(t-h);
            for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j) {
                EXPECT_NEAR(frame->aAOe->at(i)->at(j),center->at(i)->at(j),1e-12);
                EXPECT_NEAR(frame->getpAOept()->at(i)->at(j),
                    (plus->at(i)->at(j)-minus->at(i)->at(j))/(2*h),5e-8);
                EXPECT_NEAR(frame->getppAOeptpt()->at(i)->at(j),
                    (plus->at(i)->at(j)-2*center->at(i)->at(j)+minus->at(i)->at(j))/(h*h),2e-7);
            }
        }
        frame->eulerAnglesBlks=EulerAngles<Symsptr>::With(3,Constant::With(0));
        frame->initializeGlobally(); frame->simUpdateAll();
        EXPECT_EQ(frame->eulerAnglesDotBlks->aEulerAngles,frame->eulerAnglesBlks.get());
        EXPECT_EQ(frame->eulerAnglesDDotBlks->aEulerAnglesDot,frame->eulerAnglesDotBlks.get());
        EXPECT_DOUBLE_EQ(frame->getpAOept()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(frame->getppAOeptpt()->maxMagnitude(),0);
    }
}

TEST(EndFrameContract, StationaryPrescribedRotationPreservesOrderAndDerivativeChain) {
    Roller r; r.initialize();
    auto support=marker(r.system->asmFrame,"stationaryOrdered");
    support->aApm=FullMatrix<double>::rotatex(0.3);
    support->initializeLocally(); support->initializeGlobally(); support->postInput();
    const std::array<std::array<size_t,3>,4> orders{{{1,2,3},{3,2,1},{2,3,1},{3,1,3}}};
    for(const auto& order : orders) {
        SCOPED_TRACE(::testing::Message()<<order[0]<<order[1]<<order[2]);
        auto angles=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{
            r.system->time,Symbolic::times(r.system->time,r.system->time),
            Symbolic::times(Constant::With(-0.4),r.system->time)}));
        angles->setRotOrder(order[0],order[1],order[2]);
        auto frame=EndFramet::With("stationaryRotation");
        frame->setMarkerFrame(support.get()); frame->eulerAnglesBlks=angles;
        frame->initializeLocally(); frame->initializeGlobally();
        EXPECT_EQ(frame->eulerAnglesBlks,angles);
        ASSERT_TRUE(frame->eulerAnglesDotBlks); ASSERT_TRUE(frame->eulerAnglesDDotBlks);
        EXPECT_EQ(frame->eulerAnglesDotBlks->aEulerAngles,angles.get());
        EXPECT_EQ(frame->eulerAnglesDDotBlks->aEulerAnglesDot,frame->eulerAnglesDotBlks.get());
        auto reference=[&](double t) {
            const std::array<double,3> values{t,t*t,-0.4*t};
            auto result=support->aAOm;
            for(size_t k=0;k<3;++k) {
                const auto a=values[k];
                auto rotation=order[k]==1 ? FullMatrix<double>::rotatex(a) :
                    order[k]==2 ? FullMatrix<double>::rotatey(a) : FullMatrix<double>::rotatez(a);
                result=result->timesFullMatrix(rotation);
            }
            return result;
        };
        for(double t : {0.0,0.3,0.9}) {
            r.system->mbdTimeValue(t); frame->simUpdateAll();
            const double h=1e-4;
            auto center=reference(t),plus=reference(t+h),minus=reference(t-h);
            for(size_t i=0;i<3;++i) for(size_t j=0;j<3;++j) {
                EXPECT_NEAR(frame->aAOe->at(i)->at(j),center->at(i)->at(j),1e-12);
                EXPECT_NEAR(frame->getpAOept()->at(i)->at(j),
                    (plus->at(i)->at(j)-minus->at(i)->at(j))/(2*h),5e-8);
                EXPECT_NEAR(frame->getppAOeptpt()->at(i)->at(j),
                    (plus->at(i)->at(j)-2*center->at(i)->at(j)+minus->at(i)->at(j))/(h*h),2e-7);
            }
        }
        // Replacing the expressions rebuilds both observing links at global initialization.
        frame->eulerAnglesBlks=EulerAngles<Symsptr>::With(3,Constant::With(0));
        frame->initializeGlobally(); frame->simUpdateAll();
        EXPECT_EQ(frame->eulerAnglesDotBlks->aEulerAngles,frame->eulerAnglesBlks.get());
        EXPECT_EQ(frame->eulerAnglesDDotBlks->aEulerAnglesDot,frame->eulerAnglesDotBlks.get());
        EXPECT_DOUBLE_EQ(frame->getpAOept()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(frame->getppAOeptpt()->maxMagnitude(),0);
    }
}

TEST(EndFrameContract, StationaryOrderedMotionThroughBothSystemTraversals) {
    for(bool full : {false,true}) for(bool alternateTraversal : {false,true}) {
        SCOPED_TRACE(::testing::Message()<<full<<","<<alternateTraversal);
        Roller r; r.system->fields->clear();
        auto support=marker(r.system->asmFrame,"stationaryMotion");
        auto original=support->endFrames->at(0);
        auto j=r.roller->getMarkerFrame()->endFrames->at(0);
        std::shared_ptr<PrescribedMotion> motion=full ? FullMotion::With() : PrescribedMotion::With("stationary");
        motion->dispIJIBlks->at(0)=r.system->time;
        motion->eulerAngleIJJBlks->setRotOrder(3,2,1);
        motion->eulerAngleIJJBlks->at(0)=Symbolic::times(r.system->time,r.system->time);
        motion->connectsItoJ(original,j); motion->initializeLocally(); motion->initMotions();
        r.system->addMotion(motion); r.initialize();
        auto frame=std::dynamic_pointer_cast<EndFramet>(support->endFrames->at(0));
        ASSERT_TRUE(frame); EXPECT_EQ(frame,original->endFramet);
        EXPECT_EQ(motion->geteFrmI(),frame);
        EXPECT_EQ(frame->eulerAnglesBlks,motion->eulerAngleIJJBlks);
        EXPECT_EQ(motion->constraints->size(),full ? 6u : 0u);
        size_t phaseIndex=0;
        for(auto phase : {&Item::prePosIC,&Item::postPosICIteration,&Item::preVelIC,
                         &Item::preAccIC,&Item::postDynPredictor,&Item::postDynCorrectorIteration,
                         &Item::preDynOutput}) {
            const double t=0.2+0.07*phaseIndex++;
            r.system->mbdTimeValue(t);
            auto send=[&](auto item) { ((*item).*phase)(); };
            if(alternateTraversal) r.system->partsJointsMotionsLimitsForcesTorquesDo(send);
            else r.system->partsJointsMotionsLimitsDo(send);
            EXPECT_NEAR(frame->rOeO->at(0),t,1e-12);
            EXPECT_NEAR(frame->getprOeOpt()->at(0),1,1e-12);
            EXPECT_NEAR(frame->getpprOeOptpt()->at(0),0,1e-12);
            EXPECT_NEAR(frame->aAOe->at(0)->at(1),-std::sin(t*t),1e-12);
            EXPECT_NEAR(frame->getpAOept()->at(0)->at(1),-2*t*std::cos(t*t),1e-12);
            EXPECT_NEAR(frame->getppAOeptpt()->at(0)->at(1),
                -2*std::cos(t*t)+4*t*t*std::sin(t*t),1e-12);
        }
    }
}

TEST(EndFrameContract, CombinedFrameServesBothMotionCallersThroughSystemLifecycle) {
    for(bool full : {false,true}) for(bool reverseOrder : {false,true})
    for(bool alternateTraversal : {false,true}) {
        SCOPED_TRACE(::testing::Message() << full << " reverse order " << reverseOrder
                                        << " traversal " << alternateTraversal);
        Roller r;
        // This frame test dispatches prePosIC, which gravity fields do not implement.
        r.system->fields->clear();
        auto support=marker(r.part->partFrame,"combinedMotion");
        auto original=std::dynamic_pointer_cast<EndFrameq>(support->endFrames->at(0));
        auto j=r.roller->getMarkerFrame()->endFrames->at(0);
        std::shared_ptr<PrescribedMotion> motion;
        if(full) {
            motion=FullMotion::With();
        } else {
            motion=PrescribedMotion::With("simple");
        }
        ASSERT_TRUE(motion->dispIJIBlks);
        ASSERT_TRUE(motion->eulerAngleIJJBlks);
        for(size_t i=0;i<3;++i) {
            EXPECT_DOUBLE_EQ(motion->dispIJIBlks->at(i)->getValue(),0.0);
            EXPECT_DOUBLE_EQ(motion->eulerAngleIJJBlks->at(i)->getValue(),0.0);
            EXPECT_EQ(motion->eulerAngleIJJBlks->axisOrder->at(i),i+1);
        }
        motion->dispIJIBlks->at(0)=r.system->time;
        if(reverseOrder) motion->eulerAngleIJJBlks->setRotOrder(3,2,1);
        motion->eulerAngleIJJBlks->at(reverseOrder ? 0 : 2)=
            Symbolic::times(r.system->time,r.system->time);
        ASSERT_NO_THROW(motion->connectsItoJ(original,j));
        ASSERT_NO_THROW(motion->initializeLocally());
        ASSERT_NO_THROW(motion->initMotions());
        r.system->addMotion(motion);
        ASSERT_NO_THROW(r.initialize());
        auto frame=std::dynamic_pointer_cast<EndFrameqt>(support->endFrames->at(0));
        ASSERT_TRUE(frame); EXPECT_EQ(frame,original->endFrameqt);
        EXPECT_EQ(motion->geteFrmI(),frame);
        EXPECT_EQ(frame->rmemBlks,motion->dispIJIBlks);
        EXPECT_EQ(frame->eulerAnglesBlks,motion->eulerAngleIJJBlks);
        EXPECT_EQ(motion->constraints->size(),full ? 6u : 0u);
        auto dispatch=[&](void(Item::*phase)()) {
            auto send=[&](auto item) { ((*item).*phase)(); };
            if(alternateTraversal) r.system->partsJointsMotionsLimitsForcesTorquesDo(send);
            else r.system->partsJointsMotionsLimitsDo(send);
        };
        size_t phaseIndex=0;
        for(auto phase : {&Item::prePosIC,&Item::postPosICIteration,&Item::preVelIC,
                         &Item::preAccIC,&Item::postDynPredictor,&Item::postDynCorrectorIteration,
                         &Item::preDynOutput}) {
            const double t=0.2+0.07*phaseIndex++;
            SCOPED_TRACE(phaseIndex);
            r.system->mbdTimeValue(t);
            ASSERT_NO_THROW(dispatch(phase));
            EXPECT_NEAR(frame->rmem->at(0),t,1e-12);
            EXPECT_NEAR(frame->prmempt->at(0),1,1e-12);
            EXPECT_NEAR(frame->pprmemptpt->at(0),0,1e-12);
            EXPECT_NEAR(frame->aAOe->at(0)->at(1),-std::sin(t*t),1e-12);
            EXPECT_NEAR(frame->getpAOept()->at(0)->at(1),-2*t*std::cos(t*t),1e-12);
            EXPECT_NEAR(frame->getppAOeptpt()->at(0)->at(1),
                -2*std::cos(t*t)+4*t*t*std::sin(t*t),1e-12);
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
    auto ordered=EndFrameqt::With("angularQT2");
    for(auto frame : {prescribed,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->setMarkerFrame(support.get()); frame->eulerAnglesBlks=rotation;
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
    auto ordered=EndFrameqt::With("restoredQT2");
    for(auto frame : {prescribed,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->rmemBlks=translation; frame->eulerAnglesBlks=rotation;
        moving->addEndFrame(frame);
    }
    auto stationary=EndFramet::With("restoredT");
    stationary->rmemBlks=translation; stationary->eulerAnglesBlks=rotation;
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
        systemLifecycle(displacement,&Item::initializeGlobally); systemLifecycle(displacement,&Item::postPosICIteration);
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

TEST(DisplacementContract, WorldDisplacementsReportAbsentKBlocksThroughParentInterfaces) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto ground=marker(f.system->asmFrame,"absentKGround");
    auto fixed=ground->endFrames->at(0);
    auto t=EndFramet::With("absentKT"); t->setMarkerFrame(ground.get());
    auto qt=EndFrameqt::With("absentKQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto stationary=EndFrames::With(ground,std::make_shared<CircleContactGeometry>(1),{0.3});
    const std::vector<std::pair<EndFrmsptr,EndFrmsptr>> pairs={
        {i,j},{fixed,j},{i,fixed},{t,j},{qt,j},
        {f.frames[0],f.frames[1]},{stationary,f.frames[1]}};
    for(const auto& pair : pairs) for(size_t axis=0;axis<3;++axis) {
        SCOPED_TRACE(axis);
        auto component=DispCompiIeJeO::With(pair.first,pair.second,axis);
        std::shared_ptr<KinematicVectorIeJe> vector=component->dispIeJeO;
        std::shared_ptr<KinematicScalarIeJe> scalar=component;
        EXPECT_EQ(vector->geteFrmK(),nullptr);
        EXPECT_EQ(vector->getpVectorpEK(),nullptr);
        EXPECT_EQ(vector->getppVectorpXIpEK(),nullptr);
        EXPECT_EQ(vector->getppVectorpEIpEK(),nullptr);
        EXPECT_EQ(vector->getppVectorpXJpEK(),nullptr);
        EXPECT_EQ(vector->getppVectorpEJpEK(),nullptr);
        EXPECT_EQ(vector->getppVectorpEKpEK(),nullptr);
        EXPECT_EQ(vector->getppVectorpEKpt(),nullptr);
        EXPECT_EQ(scalar->pvaluepEK(),nullptr);
        EXPECT_EQ(scalar->ppvaluepXIpEK(),nullptr);
        EXPECT_EQ(scalar->ppvaluepEIpEK(),nullptr);
        EXPECT_EQ(scalar->ppvaluepXJpEK(),nullptr);
        EXPECT_EQ(scalar->ppvaluepEJpEK(),nullptr);
        EXPECT_EQ(scalar->ppvaluepEKpEK(),nullptr);
        EXPECT_EQ(scalar->ppvaluepEKpt(),nullptr);
    }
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
            systemLifecycle(displacement,&Item::initializeGlobally); systemLifecycle(displacement,&Item::postPosICIteration);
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
    auto ordered=EndFrameqt::With("ordered");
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
        systemLifecycle(displacement,&Item::initializeGlobally);
        for(double t : {0.25,0.7,1.1}) {
            SCOPED_TRACE(t);
            SCOPED_TRACE(frame->name);
            r.system->mbdTimeValue(t);
            frame->simUpdateAll();
            if(t==0.25) {
                // Derivatives must be available even before the IC hooks.
                systemLifecycle(displacement,&Item::postPosICIteration);
            } else if(t==0.7) systemLifecycle(displacement,&Item::preDynOutput);
            else systemLifecycle(displacement,&Item::postDynCorrectorIteration);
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
                systemLifecycle(displacement,&Item::preVelIC);
                systemLifecycle(displacement,&Item::preAccIC);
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
    stationary->rmemBlks=translation; stationary->eulerAnglesBlks=rotation;
    auto moving=EndFrameqt::With("moving");
    auto ordered=EndFrameqt::With("ordered");
    for(auto frame : {moving,std::static_pointer_cast<EndFrameqt>(ordered)}) {
        frame->setMarkerFrame(r.roller->getMarkerFrame());
        frame->rmemBlks=translation; frame->eulerAnglesBlks=rotation;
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
    const std::array<FRowDsptr (KinematicScalarIeJe::*)(),4> first={
        &KinematicScalarIeJe::pvaluepXI,&KinematicScalarIeJe::pvaluepEI,
        &KinematicScalarIeJe::pvaluepXJ,&KinematicScalarIeJe::pvaluepEJ};
    struct Block { size_t a,b; FMatDsptr (KinematicScalarIeJe::*get)(); };
    const Block second[]={
        {0,0,&KinematicScalarIeJe::ppvaluepXIpXI},{0,1,&KinematicScalarIeJe::ppvaluepXIpEI},
        {0,2,&KinematicScalarIeJe::ppvaluepXIpXJ},{0,3,&KinematicScalarIeJe::ppvaluepXIpEJ},
        {1,1,&KinematicScalarIeJe::ppvaluepEIpEI},{1,2,&KinematicScalarIeJe::ppvaluepEIpXJ},
        {1,3,&KinematicScalarIeJe::ppvaluepEIpEJ},{2,2,&KinematicScalarIeJe::ppvaluepXJpXJ},
        {2,3,&KinematicScalarIeJe::ppvaluepXJpEJ},{3,3,&KinematicScalarIeJe::ppvaluepEJpEJ}};
    const size_t starts[]={0,3,7,10}, sizes[]={3,4,3,4};
    const double h=1e-6; // Central differences of values and gradients, in double precision.
    for(bool parameterized : {false,true}) for(size_t axis=0;axis<3;++axis) {
        SCOPED_TRACE(parameterized);
        SCOPED_TRACE(axis);
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto c=DispCompiIeJeIe::With(i,j,axis);
        systemLifecycle(c->dispIeJeIe,&Item::initializeGlobally); systemLifecycle(c->dispIeJeIe,&Item::postPosICIteration);
        if(parameterized) systemLifecycle(c->dispIeJeIe,&Item::useEquationNumbers);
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
            f.apply(plus); systemLifecycle(c->dispIeJeIe,&Item::postPosICIteration);
            auto plusValue=c->value(); auto plusGradient=readGradient();
            f.apply(minus); systemLifecycle(c->dispIeJeIe,&Item::postPosICIteration);
            EXPECT_NEAR(gradient[q],(plusValue-c->value())/(2*h),2e-8);
            auto minusGradient=readGradient();
            for(size_t r=0;r<14;++r)
                EXPECT_NEAR(hessian[r][q],(plusGradient[r]-minusGradient[r])/(2*h),2e-7);
        }
        f.apply(state); systemLifecycle(c->dispIeJeIe,&Item::postPosICIteration);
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
    auto ordered=EndFrameqt::With("orderedT"); ordered->setMarkerFrame(f.frames[0]->getMarkerFrame());
    auto zero=Constant::With(0); auto time=f.system->time;
    auto cube=Symbolic::times(Symbolic::times(time,time),time);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    for(EndFrmsptr i : {std::static_pointer_cast<EndFrame>(fixed),
                       std::static_pointer_cast<EndFrame>(moving),std::static_pointer_cast<EndFrame>(ordered)}) {
        auto translation=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{cube,zero,zero});
        auto angles=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,time});
        if(auto frame=std::dynamic_pointer_cast<EndFrameqt>(i)) {
            frame->rmemBlks=translation; frame->eulerAnglesBlks=EulerAngles<Symsptr>::With(angles);
        } else { fixed->rmemBlks=translation; fixed->eulerAnglesBlks=EulerAngles<Symsptr>::With(angles); }
        i->initializeLocally(); i->initializeGlobally();
        auto d=DispIeJeKe::With(i,j,i); systemLifecycle(d,&Item::initializeGlobally);
        for(double t : {0.25,0.7,1.1}) {
            SCOPED_TRACE(i->name);
            SCOPED_TRACE(t);
            auto update=[&](double value) { f.system->mbdTimeValue(value); i->simUpdateAll(); systemLifecycle(d,&Item::postPosICIteration); };
            f.system->mbdTimeValue(t); i->simUpdateAll();
            if(t==0.25) systemLifecycle(d,&Item::postPosICIteration); // Before either IC hook.
            else if(t==0.7) systemLifecycle(d,&Item::preDynOutput);
            else systemLifecycle(d,&Item::postDynCorrectorIteration);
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
            systemLifecycle(d,&Item::preVelIC); systemLifecycle(d,&Item::preAccIC);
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

namespace {
    template<class Base>
    class CountedWorldDisplacement : public Base {
    public:
        CountedWorldDisplacement(EndFrmsptr i,EndFrmsptr j) : Base(i,j) {}
        void initializeGlobally() override { ++initializations; Base::initializeGlobally(); }
        void simUpdateAll() override { ++updates; Base::simUpdateAll(); }
        void calcVector() override { ++calculations; Base::calcVector(); }
        size_t initializations=0,updates=0,calculations=0;
    };
}

TEST(RadialVelocity, AnalyticRadialTangentialMotionAndCoincidence) {
    DisplacementFixture f;
    for(size_t n=0;n<3;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({0,0,0}));
        f.parts[n]->setqXdot(col({0,0,0})); f.parts[n]->setomeOpO(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto radial=VelRadIeJe::With(i,j);
    EXPECT_THROW(radial->value(),SimulationStoppingError);
    systemLifecycle(radial->dispIeJeO,&Item::initializeGlobally);
    f.parts[1]->setqX(col({3,4,0})); f.parts[1]->setqXdot(col({6,8,2}));
    systemLifecycle(radial->dispIeJeO); radial->preVelIC();
    EXPECT_NEAR(radial->value(),10,1e-12);
    const auto dx=radial->pvaluepXJ(),dv=radial->pvaluepXdotJ();
    for(size_t a=0;a<3;++a) {
        EXPECT_NEAR(dx->at(a),a==2 ? 0.4 : 0,1e-12);
        EXPECT_NEAR(dv->at(a),a==0 ? 0.6 : a==1 ? 0.8 : 0,1e-12);
        EXPECT_NEAR(radial->pvaluepXI()->at(a),-dx->at(a),1e-12);
        EXPECT_NEAR(radial->pvaluepXdotI()->at(a),-dv->at(a),1e-12);
    }
    f.parts[1]->setqXdot(col({-4,3,0})); systemLifecycle(radial->dispIeJeO); radial->postDynCorrectorIteration();
    EXPECT_NEAR(radial->value(),0,1e-12);
    f.parts[1]->setqX(col({0,0,0})); systemLifecycle(radial->dispIeJeO);
    EXPECT_THROW(radial->simUpdateAll(),SimulationStoppingError);
    EXPECT_THROW(radial->value(),SimulationStoppingError);
    EXPECT_THROW(radial->pvaluepEJ(),SimulationStoppingError);
    EXPECT_THROW(radial->pvaluepEdot(f.parts[1]->partFrame.get()),SimulationStoppingError);
    f.parts[1]->setqX(col({3,4,0})); systemLifecycle(radial->dispIeJeO); radial->simUpdateAll();
    EXPECT_NEAR(radial->value(),0,1e-12);
}

TEST(RadialVelocity, FactoryCompositionAndFrameRestrictions) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"radialFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto c=VelRadIeJe::With(pair.first,pair.second);
        EXPECT_EQ(typeid(*c),typeid(VelRadIeJe));
        ASSERT_TRUE(c->velIeJeO); EXPECT_EQ(c->velIeJeO->owner,c.get());
        const auto& expected=pair.first==fixed ? typeid(VelIeJeqO) : pair.second==fixed ? typeid(VelIeqJeO) : typeid(VelIeqJeqO);
        EXPECT_EQ(typeid(*c->velIeJeO),expected);
        EXPECT_TRUE(c->isKinedotIJ()); EXPECT_FALSE(c->isKineIJ());
        systemLifecycle(c->dispIeJeO,&Item::initializeGlobally); systemLifecycle(c->dispIeJeO); c->simUpdateAll();
        EXPECT_EQ(c->pvaluepEI()==nullptr,pair.first==fixed);
        EXPECT_EQ(c->pvaluepEJ()==nullptr,pair.second==fixed);
        EXPECT_EQ(c->pvaluepEdotI()==nullptr,pair.first==fixed);
        EXPECT_EQ(c->pvaluepEdotJ()==nullptr,pair.second==fixed);
    }
    auto qt=EndFrameqt::With("radialQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("radialT"); t->setMarkerFrame(fixed->getMarkerFrame());
    EXPECT_NO_THROW(VelRadIeJe::With(qt,j));
    EXPECT_THROW(VelRadIeJe::With(qt,fixed),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(i,qt),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(t,j),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(i,t),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(f.frames[0],j),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(i,f.frames[1]),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(VelRadIeJe::With(i,nullptr),SimulationStoppingError);
    EXPECT_EQ(typeid(*ASMTvrIJ::With()->mbdClassNew()),typeid(VelRadIeJe));
}

TEST(RadialVelocity, AnalyticJacobiansMatchIndependentFiniteDifferences) {
    DisplacementFixture f;
    f.parts[1]->setqXdot(col({-0.3,0.5,0.7})); f.parts[1]->setomeOpO(col({0.7,-0.4,0.9}));
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto support=marker(f.parts[0]->partFrame,"radialSharedBody"); support->rpmp=col({1,0.4,-0.2});
    auto shared=support->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"radialDerivativeFixed")->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally(); f.system->asmFrame->postPosICIteration();
    const auto state=f.state(); auto rates=FullColumn<double>::With(f.stateSize,0);
    for(auto part : f.parts) part->fillqsudot(rates);
    for(auto pair : {std::pair{i,j},std::pair{i,shared},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto c=VelRadIeJe::With(pair.first,pair.second);
        systemLifecycle(c->dispIeJeO,&Item::initializeGlobally);
        auto update=[&]() { systemLifecycle(c->dispIeJeO); c->simUpdateAll(); };
        auto applyRates=[&](FColDsptr r) { for(auto part : f.parts) part->setqsudot(r); f.apply(state); update(); };
        update(); const double h=1e-6;
        for(size_t body=0;body<3;++body) for(size_t q=0;q<7;++q) {
            SCOPED_TRACE(body);
            SCOPED_TRACE(q);
            auto frame=f.parts[body]->partFrame.get(); const auto column=q<3 ? q : q-3;
            auto a=q<3 ? c->pvaluepX(frame) : c->pvaluepE(frame);
            auto b=q<3 ? c->pvaluepXdot(frame) : c->pvaluepEdot(frame);
            auto plus=state->copy(),minus=state->copy(); plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            f.apply(plus); update(); const auto vp=c->value();
            f.apply(minus); update(); const auto vm=c->value();
            EXPECT_NEAR(a ? a->at(column) : 0,(vp-vm)/(2*h),3e-8);
            f.apply(state); update(); plus=rates->copy(); minus=rates->copy();
            plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            applyRates(plus); const auto rp=c->value(); applyRates(minus); const auto rm=c->value();
            EXPECT_NEAR(b ? b->at(column) : 0,(rp-rm)/(2*h),3e-8);
            applyRates(rates);
        }
    }
}

TEST(RadialVelocity, PrescribedIMotionUsesVelocityAndDisplacementDerivatives) {
    DisplacementFixture f;
    auto i=EndFrameqt::With("radialPrescribedI"); i->setMarkerFrame(f.frames[0]->getMarkerFrame());
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto zero=Constant::With(0);
    auto square=Symbolic::times(f.system->time,f.system->time);
    i->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{square,zero,zero});
    i->initializeLocally(); i->initializeGlobally();
    auto c=VelRadIeJe::With(i,j); systemLifecycle(c->dispIeJeO,&Item::initializeGlobally);
    for(double time : {0.2,0.8}) {
        f.system->mbdTimeValue(time); systemLifecycle(c->dispIeJeO); c->simUpdateAll();
        const auto d=j->rOeO->minusFullColumn(i->rOeO);
        const auto v=j->vOeO()->minusFullColumn(i->vOeO());
        EXPECT_NEAR(c->value(),d->dot(v)/d->length(),1e-12);
        const auto state=f.state();
        const auto exact=c->pvaluepEI(); const double h=1e-6;
        for(size_t q=0;q<4;++q) {
            auto plus=state->copy(),minus=state->copy(); plus->at(3+q)+=h; minus->at(3+q)-=h;
            f.apply(plus); systemLifecycle(c->dispIeJeO); c->simUpdateAll(); const double vp=c->value();
            f.apply(minus); systemLifecycle(c->dispIeJeO); c->simUpdateAll(); const double vm=c->value();
            EXPECT_NEAR(exact->at(q),(vp-vm)/(2*h),3e-8);
            f.apply(state); systemLifecycle(c->dispIeJeO); c->simUpdateAll();
        }
    }
}

TEST(RadialVelocity, SystemSchedulesDisplacementWithoutNestedUpdates) {
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqJeqO>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        auto c=VelRadIeJe::With(i,j); c->owner=f.system.get(); c->useUniqueDispIeJeO(); c->initializeLocally();
        ASSERT_EQ(c->dispIeJeO,world);
        auto consumer=JointIJ::With(); f.system->addJoint(consumer);
        f.system->initializeGlobally();
        const std::array<void(Item::*)(),6> phases={&Item::postInput,&Item::postPosICIteration,
            &Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for(size_t n=0;n<phases.size();++n) {
            f.parts[1]->setqX(col({2+double(n),1,3}));
            f.parts[1]->setqXdot(col({0.4+0.2*n,-0.7,0.3}));
            world->updates=world->calculations=0; bool reached=false;
            const auto dispatch=[&](auto item) {
                (item.get()->*phases[n])();
                if(item.get()==consumer.get()) {
                    reached=true; (c.get()->*phases[n])();
                    const auto d=j->rOeO->minusFullColumn(i->rOeO);
                    const auto v=j->vOeO()->minusFullColumn(i->vOeO());
                    EXPECT_NEAR(c->value(),d->dot(v)/d->length(),1e-12);
                    EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
            EXPECT_TRUE(reached); EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
        }
    }
}

TEST(DisplacementContract, SystemUpdatesEachSharedWorldOncePerLifecyclePass) {
    const std::array<void(Item::*)(),7> phases={&Item::postInput,&Item::postPosICIteration,
        &Item::useEquationNumbers,&Item::preVelIC,&Item::preAccIC,
        &Item::postDynCorrectorIteration,&Item::preDynOutput};
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        auto ordinaryI=f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto ordinaryJ=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto support=marker(f.system->asmFrame,"oncePerPassGround");
        auto fixed=support->endFrames->at(0);
        auto contact=EndFrames::With(support,std::make_shared<CircleContactGeometry>(1),{0.2});
        contact->parameterIndex(24);
        f.system->initializeGlobally();
        f.system->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
        const auto check=[&]<class Base>(EndFrmsptr i,EndFrmsptr j) {
            f.system->joints->clear(); f.system->dispIeJeOs->clear(); f.system->dispIeJeKes->clear(); f.system->dispIeJeIes->clear();
            auto world=std::make_shared<CountedWorldDisplacement<Base>>(i,j);
            world->initialize(); world->owner=f.system.get();
            f.system->dispIeJeOs->push_back(world);
            // Distinct local projections and constraints must all read this same
            // counted world, including translation's K=I local displacement.
            auto a=DispCompiIeJeKe::With(i,j,i,0),b=DispCompiIeJeKe::With(i,j,i,1);
            for(auto client : {a,b}) {
                client->owner=f.system.get(); client->useUniqueDispIeJeO(); client->useUniqueDispIeJeKe();
            }
            auto joint=JointIJ::With(); f.system->addJoint(joint);
            joint->addConstraint(AtPointConstraintIeJe::With(i,j,0));
            joint->addConstraint(TranslationConstraintIeJe::With(i,j,1));
            ASSERT_EQ(f.system->dispIeJeOs->size(),1u);
            ASSERT_EQ(a->dispIeJeKe->dispIeJeO,world);
            f.system->initializeGlobally();
            EXPECT_EQ(world->initializations,1u);
            // Parameterized worlds initialize their numbered differential cache
            // in their own phase; no dependent may refresh it a second time.
            EXPECT_EQ(world->updates,i->has_s() ? 1u : 0u);
            EXPECT_EQ(world->calculations,i->has_s() ? 1u : 0u);
            for(size_t phase=0;phase<phases.size();++phase) {
                SCOPED_TRACE(phase);
                world->updates=world->calculations=0;
                const auto dispatch=[&](auto item) { (item.get()->*phases[phase])(); };
                if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
                else f.system->partsJointsMotionsLimitsDo(dispatch);
                const size_t expected=phases[phase]==&Item::useEquationNumbers && !i->has_s() ? 0 : 1;
                EXPECT_EQ(world->updates,expected);
                EXPECT_EQ(world->calculations,expected);
                EXPECT_TRUE(std::isfinite(a->value())); EXPECT_TRUE(std::isfinite(b->value()));
            }
        };
        check.template operator()<DispIeqJeqO>(ordinaryI,ordinaryJ);
        check.template operator()<DispIeJeqO>(fixed,ordinaryJ);
        check.template operator()<DispIeqJeO>(ordinaryI,fixed);
        check.template operator()<DispIeqsJeqsO>(f.frames[0],f.frames[1]);
        check.template operator()<DispIesJeqsO>(contact,f.frames[1]);
        check.template operator()<DispIeqsJeqsO>(f.frames[0],contact);
    }
}

TEST(DisplacementContract, SystemLifecycleUpdatesSharedWorldAndLocalValuesBeforeConsumers) {
    const std::array<void(Item::*)(),6> phases={&Item::postInput,&Item::postPosICIteration,
        &Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput};
    for(bool parameterized : {false,true}) for(bool withForces : {false,true}) {
        SCOPED_TRACE(parameterized);
        SCOPED_TRACE(withForces);
        DisplacementFixture f;
        for(size_t n=0;n<3;++n) {
            f.parts[n]->setqE(col({0,0,0,1}));
            f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
        }
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto k=parameterized ? f.frames[2] : f.frames[2]->getMarkerFrame()->endFrames->at(0);
        auto x=DispCompiIeJeKe::With(i,j,k,0),y=DispCompiIeJeKe::With(i,j,k,1);
        auto relativeToI=DispCompiIeJeKe::With(i,j,i,0);
        for(auto client : {x,y,relativeToI}) {
            client->owner=f.system.get();
            client->useUniqueDispIeJeO(); client->useUniqueDispIeJeKe();
        }
        ASSERT_EQ(f.system->dispIeJeOs->size(),1u);
        ASSERT_EQ(f.system->dispIeJeKes->size(),2u);
        EXPECT_EQ(x->dispIeJeKe,y->dispIeJeKe);
        EXPECT_EQ(x->dispIeJeKe->dispIeJeO,relativeToI->dispIeJeKe->dispIeJeO);
        auto consumer=JointIJ::With(); f.system->addJoint(consumer);
        f.system->initializeGlobally();
        for(size_t phase=0;phase<phases.size();++phase) {
            SCOPED_TRACE(phase);
            const double p=double(phase);
            f.parts[0]->setqX(col({0.2*p,0,0}));
            f.parts[1]->setqX(col({1+p,2-p,3+0.5*p}));
            const double sI=0.1+0.2*p,sJ=-0.2+0.1*p,sK=0.3-0.15*p;
            f.frames[0]->setParameters({sI}); f.frames[1]->setParameters({sJ}); f.frames[2]->setParameters({sK});
            const double halfRoot=std::sqrt(0.5);
            const bool rotated=!parameterized && phase%2;
            f.parts[2]->setqE(rotated ? col({0,0,halfRoot,halfRoot}) : col({0,0,0,1}));
            double dx=1+0.8*p,dy=2-p,dz=3+0.5*p;
            if(parameterized) {
                dx+=1.1*std::cos(sJ)-1.3*std::cos(sI);
                dy+=0.8*std::sin(sJ)-0.7*std::sin(sI);
            }
            const auto expectedWorld=col({dx,dy,dz});
            auto expectedLocal=rotated ? col({dy,-dx,dz}) : expectedWorld;
            double expectedI=dx;
            if(parameterized) {
                // Ellipse tangent is (-a sin(s), b cos(s), 0); the second
                // basis axis is global z and the third is (t_y,-t_x,0).
                const double lengthK=std::hypot(0.9*std::sin(sK),0.9*std::cos(sK));
                const double txK=-0.9*std::sin(sK)/lengthK,tyK=0.9*std::cos(sK)/lengthK;
                expectedLocal=col({txK*dx+tyK*dy,dz,tyK*dx-txK*dy});
                const double lengthI=std::hypot(1.3*std::sin(sI),0.7*std::cos(sI));
                expectedI=(-1.3*std::sin(sI)*dx+0.7*std::cos(sI)*dy)/lengthI;
            }
            size_t worldVisits=0,localVisits=0,consumerVisits=0;
            const auto dispatch=[&](std::shared_ptr<Item> item) {
                const auto world=std::dynamic_pointer_cast<DispIeJeO>(item);
                const auto local=std::dynamic_pointer_cast<DispIeJeKe>(item);
                if(local) EXPECT_EQ(worldVisits,1u);
                (item.get()->*phases[phase])();
                if(world) {
                    ++worldVisits;
                    for(size_t axis=0;axis<3;++axis) EXPECT_NEAR(world->getVector()->at(axis),expectedWorld->at(axis),1e-12);
                }
                if(local) ++localVisits;
                if(item==consumer) {
                    ++consumerVisits; EXPECT_EQ(localVisits,2u);
                    EXPECT_NEAR(x->value(),expectedLocal->at(0),1e-12);
                    EXPECT_NEAR(y->value(),expectedLocal->at(1),1e-12);
                    EXPECT_NEAR(relativeToI->value(),expectedI,1e-12);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
            EXPECT_EQ(worldVisits,1u); EXPECT_EQ(localVisits,2u); EXPECT_EQ(consumerVisits,1u);
        }
    }
}

TEST(DisplacementContract, SystemLifecycleRefreshesPrescribedMotionBeforeConsumerReads) {
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        for(size_t n=0;n<3;++n) {
            f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({0,0,0}));
            f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
        }
        f.parts[1]->setqX(col({2,3,4}));
        auto i=EndFrameqt::With("scheduledI"),k=EndFrameqt::With("scheduledK");
        auto iMarker=f.frames[0]->getMarkerFrame(),kMarker=f.frames[2]->getMarkerFrame();
        i->setMarkerFrame(iMarker); k->setMarkerFrame(kMarker);
        iMarker->endFrames->push_back(i); kMarker->endFrames->push_back(k);
        auto time=f.system->time; auto zero=Constant::With(0); auto square=Symbolic::times(time,time);
        i->rmemBlks=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{square,zero,zero});
        k->eulerAnglesBlks=EulerAngles<Symsptr>::With(std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{zero,zero,time}));
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto client=DispCompiIeJeKe::With(i,j,k,0); client->owner=f.system.get();
        client->useUniqueDispIeJeO(); client->useUniqueDispIeJeKe();
        auto consumer=JointIJ::With(); f.system->addJoint(consumer);
        f.system->initializeLocally(); f.system->initializeGlobally();
        for(double t : {0.2,0.8}) {
            f.system->mbdTimeValue(t);
            const auto dispatch=[&](std::shared_ptr<Item> item) {
                item->postInput();
                if(item==consumer) {
                    EXPECT_NEAR(client->value(),std::cos(t)*(2-t*t)+std::sin(t)*3,1e-12);
                    EXPECT_NEAR(client->dispIeJeKe->getpVectorpt()->at(0),
                        -std::sin(t)*(2-t*t)-2*t*std::cos(t)+3*std::cos(t),1e-12);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
        }
    }
}

TEST(DisplacementContract, RegisteredDisplacementsOutliveTheirCreatingClients) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    using ClientAndDisplacement=std::pair<std::shared_ptr<Item>,std::shared_ptr<KinematicVectorIeJe>>;
    const std::vector<std::function<ClientAndDisplacement()>> factories={
        [&]() { auto c=AtPointConstraintIeJe::With(i,j,0); return ClientAndDisplacement{c,c->dispIeJeO}; },
        [&]() { auto c=DistIeJe::With(i,j); return ClientAndDisplacement{c,c->dispIeJeO}; },
        [&]() { auto c=VelRadIeJe::With(i,j); return ClientAndDisplacement{c,c->dispIeJeO}; },
        [&]() { auto c=ForceTorqueGeneral::With(i,j,i); return ClientAndDisplacement{c,c->dispIeJeO}; },
        [&]() { auto c=DispCompiIeJeO::With(i,j,0); return ClientAndDisplacement{c,c->dispIeJeO}; },
        [&]() { auto c=DispCompiIeJeKe::With(i,j,i,0); return ClientAndDisplacement{c,c->dispIeJeKe}; },
        [&]() { auto c=DispCompiIeJeIe::With(i,j,0); return ClientAndDisplacement{c,c->dispIeJeIe}; },
        [&]() { auto c=DispIeJeKe::With(i,j,i); return ClientAndDisplacement{c,c->dispIeJeO}; },
        [&]() { auto c=DispCompiIeJeO::With(f.frames[0],f.frames[1],0); return ClientAndDisplacement{c,c->dispIeJeO}; },
        [&]() { auto c=DispCompiIeJeKe::With(f.frames[0],f.frames[1],f.frames[0],0); return ClientAndDisplacement{c,c->dispIeJeKe}; },
        [&]() { auto c=DispCompiIeJeIe::With(f.frames[0],f.frames[1],0); return ClientAndDisplacement{c,c->dispIeJeIe}; }
    };
    for(size_t n=0;n<factories.size();++n) {
        SCOPED_TRACE(n);
        f.system->dispIeJeOs->clear(); f.system->dispIeJeKes->clear();
        f.system->dispIeJeIes->clear();
        auto [first,cached]=factories[n]();
        first->owner=f.system.get();
        first->useUniqueDispIeJeO(); first->useUniqueDispIeJeKe();
        auto [second,unused]=factories[n]();
        second->owner=f.system.get();
        second->useUniqueDispIeJeO(); second->useUniqueDispIeJeKe();
        EXPECT_EQ(cached->owner,f.system.get());
        const std::weak_ptr<Item> firstLifetime=first;
        first.reset();
        EXPECT_TRUE(firstLifetime.expired());
        EXPECT_EQ(cached->root(),f.system.get());
        // Re-registering through the surviving client traverses the shared root.
        second->useUniqueDispIeJeO(); second->useUniqueDispIeJeKe();
        const std::weak_ptr<Item> secondLifetime=second;
        second.reset(); unused.reset();
        EXPECT_TRUE(secondLifetime.expired());
        f.system->initializeGlobally();
        f.system->partsJointsMotionsLimitsDo([](auto item) { item->postPosICIteration(); });
        for(const auto& world : *f.system->dispIeJeOs) {
            EXPECT_EQ(world->owner,f.system.get());
            EXPECT_EQ(world->root(),f.system.get());
        }
        for(const auto& local : *f.system->dispIeJeKes) {
            EXPECT_EQ(local->owner,f.system.get());
            EXPECT_EQ(local->root(),f.system.get());
        }
    }
}

TEST(DisplacementContract, SameBodyPhysicalDerivativesCombineBothMarkerRoles) {
    DisplacementFixture f;
    auto support=marker(f.parts[0]->partFrame,"sameBodySecondMarker");
    support->rpmp=col({0.7,0.2,-0.4});
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally();
    f.parts[0]->postPosICIteration();
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=support->endFrames->at(0);
    auto k=f.frames[2]->getMarkerFrame()->endFrames->at(0);
    const auto state=f.state();
    const double h=1e-6;
    for(size_t axis=0;axis<3;++axis) {
        SCOPED_TRACE(axis);
        auto world=DispCompiIeJeO::With(i,j,axis);
        auto local=DispCompiIeJeKe::With(i,j,k,axis);
        auto measuredInI=DispCompiIeJeIe::With(i,j,axis);
        const std::vector<std::pair<std::shared_ptr<KinematicScalarIeJe>,std::shared_ptr<KinematicVectorIeJe>>> components={
            {world,world->dispIeJeO},{local,local->dispIeJeKe},{measuredInI,measuredInI->dispIeJeIe}};
        for(const auto& [component,vector] : components) {
            component->initializeLocally(); systemLifecycle(vector,&Item::initializeGlobally); systemLifecycle(vector,&Item::postPosICIteration);
            auto translation=component->pvaluepX(f.parts[0]->partFrame.get());
            auto rotation=component->pvaluepE(f.parts[0]->partFrame.get());
            ASSERT_TRUE(translation); ASSERT_EQ(translation->size(),3);
            ASSERT_TRUE(rotation); ASSERT_EQ(rotation->size(),4);
            EXPECT_DOUBLE_EQ(translation->maxMagnitude(),0);
            EXPECT_EQ(component->pvaluepX(f.parts[1]->partFrame.get()),nullptr);
            EXPECT_EQ(component->pvaluepE(f.parts[1]->partFrame.get()),nullptr);
            // Check against independently evaluated component values under body motion.
            for(size_t q=0;q<7;++q) {
                auto plus=state->copy(),minus=state->copy();
                plus->at(q)+=h; minus->at(q)-=h;
                f.apply(plus); systemLifecycle(vector,&Item::postPosICIteration); const auto plusValue=component->value();
                f.apply(minus); systemLifecycle(vector,&Item::postPosICIteration);
                EXPECT_NEAR(q<3 ? translation->at(q) : rotation->at(q-3),
                            (plusValue-component->value())/(2*h),3e-8);
                f.apply(state); systemLifecycle(vector,&Item::postPosICIteration);
            }
        }
    }
}

TEST(LocalDisplacementContract, PhysicalBodyRotationDerivativesIncludeReferenceFrame) {
    DisplacementFixture f;
    auto support=marker(f.parts[0]->partFrame,"sharedBodyReference");
    support->rpmp=col({0.4,0.1,-0.2});
    auto shared=EndFrames::With(support,std::make_shared<EllipseContactGeometry>(0.6,1.2),{0.7});
    auto groundSupport=marker(f.system->asmFrame,"fixedReference");
    auto fixed=EndFrames::With(groundSupport,std::make_shared<CircleContactGeometry>(1),{0.3});
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    f.system->asmFrame->postPosICIteration();
    shared->parameterIndex(24); fixed->parameterIndex(25); f.stateSize=26;
    const auto state=f.state();
    const double h=1e-6;
    for(bool parameterized : {false,true}) {
        auto i=parameterized ? f.frames[0] : f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=parameterized ? f.frames[1] : f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto independent=parameterized ? f.frames[2] : f.frames[2]->getMarkerFrame()->endFrames->at(0);
        auto sharedReference=parameterized ? shared : support->endFrames->at(0);
        auto fixedReference=parameterized ? fixed : groundSupport->endFrames->at(0);
        for(auto k : {i,j,independent,sharedReference,fixedReference}) for(size_t axis=0;axis<3;++axis) {
            SCOPED_TRACE(parameterized);
            SCOPED_TRACE(k->name);
            SCOPED_TRACE(axis);
            auto c=DispCompiIeJeKe::With(i,j,k,axis);
            c->initializeLocally(); systemLifecycle(c->dispIeJeKe,&Item::initializeGlobally);
            systemLifecycle(c->dispIeJeKe,&Item::postPosICIteration);
            std::shared_ptr<KinematicScalarIeJe> scalar=c;
            EXPECT_EQ(scalar->pvaluepE(f.system->asmFrame.get()),nullptr);
            for(size_t body=0;body<3;++body) {
                auto exact=scalar->pvaluepE(f.parts[body]->partFrame.get());
                const bool present=body<2 || k->getPartFrame()==f.parts[body]->partFrame.get();
                if(present) { ASSERT_TRUE(exact); ASSERT_EQ(exact->size(),4); }
                else EXPECT_EQ(exact,nullptr);
                for(size_t q=0;q<4;++q) {
                    const auto coordinate=7*body+3+q;
                    auto plus=state->copy(),minus=state->copy();
                    plus->at(coordinate)+=h; minus->at(coordinate)-=h;
                    f.apply(plus); systemLifecycle(c->dispIeJeKe,&Item::postPosICIteration); const auto plusValue=c->value();
                    f.apply(minus); systemLifecycle(c->dispIeJeKe,&Item::postPosICIteration);
                    EXPECT_NEAR(exact ? exact->at(q) : 0,(plusValue-c->value())/(2*h),3e-8);
                    f.apply(state); systemLifecycle(c->dispIeJeKe,&Item::postPosICIteration);
                }
            }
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
    const std::array<FRowDsptr (KinematicScalarIeJe::*)(),5> first={
        &KinematicScalarIeJe::pvaluepXI,&KinematicScalarIeJe::pvaluepEI,&KinematicScalarIeJe::pvaluepXJ,
        &KinematicScalarIeJe::pvaluepEJ,&KinematicScalarIeJe::pvaluepEK};
    const std::array<FRowDsptr (KinematicScalarIeJe::*)(),5> time={
        &KinematicScalarIeJe::ppvaluepXIpt,&KinematicScalarIeJe::ppvaluepEIpt,&KinematicScalarIeJe::ppvaluepXJpt,
        &KinematicScalarIeJe::ppvaluepEJpt,&KinematicScalarIeJe::ppvaluepEKpt};
    struct Block { size_t a,b; FMatDsptr (KinematicScalarIeJe::*get)(); };
    const Block second[]={
        {0,0,&KinematicScalarIeJe::ppvaluepXIpXI},{0,1,&KinematicScalarIeJe::ppvaluepXIpEI},
        {0,2,&KinematicScalarIeJe::ppvaluepXIpXJ},{0,3,&KinematicScalarIeJe::ppvaluepXIpEJ},
        {1,1,&KinematicScalarIeJe::ppvaluepEIpEI},{1,2,&KinematicScalarIeJe::ppvaluepEIpXJ},
        {1,3,&KinematicScalarIeJe::ppvaluepEIpEJ},{2,2,&KinematicScalarIeJe::ppvaluepXJpXJ},
        {2,3,&KinematicScalarIeJe::ppvaluepXJpEJ},{3,3,&KinematicScalarIeJe::ppvaluepEJpEJ},
        {0,4,&KinematicScalarIeJe::ppvaluepXIpEK},{1,4,&KinematicScalarIeJe::ppvaluepEIpEK},
        {2,4,&KinematicScalarIeJe::ppvaluepXJpEK},{3,4,&KinematicScalarIeJe::ppvaluepEJpEK},
        {4,4,&KinematicScalarIeJe::ppvaluepEKpEK}};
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
        const std::array<std::pair<std::shared_ptr<KinematicScalarIeJe>,std::shared_ptr<KinematicVectorIeJe>>,3> wrappers={
            std::pair{world,world->dispIeJeO},std::pair{local,local->dispIeJeKe},std::pair{measuredInI,measuredInI->dispIeJeIe}};
        const bool present[]={!fixedI,!fixedI,fixedI,fixedI,!fixedI};
        for(size_t wrapper=0;wrapper<wrappers.size();++wrapper) {
            SCOPED_TRACE(wrapper);
            auto [component,vector]=wrappers[wrapper];
            systemLifecycle(vector,&Item::initializeGlobally); systemLifecycle(vector,&Item::postPosICIteration); systemLifecycle(vector,&Item::useEquationNumbers);
            for(size_t block=0;block<(wrapper==0 ? 4 : 5);++block) {
                auto row=(component.get()->*first[block])();
                auto mixed=(component.get()->*time[block])();
                if(!present[block] || (wrapper==2 && block==4)) { EXPECT_EQ(row,nullptr); EXPECT_EQ(mixed,nullptr); }
                else {
                    ASSERT_TRUE(row); EXPECT_EQ(row->size(),widths[block]);
                    ASSERT_TRUE(mixed); EXPECT_EQ(mixed->size(),widths[block]);
                    EXPECT_DOUBLE_EQ(mixed->maxMagnitude(),0);
                }
            }
            for(const auto& block : second) {
                if(wrapper==0 && block.b==4) continue; // A world displacement has no K role.
                auto matrix=(component.get()->*block.get)();
                if(!present[block.a] || !present[block.b] || (wrapper==2 && block.b==4)) EXPECT_EQ(matrix,nullptr);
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
    EXPECT_EQ(DirectionCosineConstraintIeJe::With(f.frames[0],ground,0,0)->type(),essential);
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
            return (c->eFrmI->has_s() ? i->dot(j)/(i->length()*j->length()) : i->dot(j))-0.17;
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
            if (!frame->has_s()) continue;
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
            EXPECT_NEAR(tj->at(a),c->eFrmI->has_s() ? -expectedTorque->at(a) : 0.0,1e-12);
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
    for (size_t axisI = 0; axisI < 3; ++axisI) for (size_t axisJ = 0; axisJ < 3; ++axisJ) {
        const std::array axes{axisI,axisJ};
        auto both = DirectionCosineConstraintIeJe::With(f.frames[0],f.frames[1],axes[0],axes[1]);
        auto fixedI = DirectionCosineConstraintIeJe::With(ground,f.frames[0],axes[0],axes[1]);
        auto fixedJ = DirectionCosineConstraintIeJe::With(f.frames[0],ground,axes[0],axes[1]);
        EXPECT_EQ(both->constraintSpec(),"DirectionCosineConstraintIeqsJeqs");
        EXPECT_EQ(fixedI->constraintSpec(),"DirectionCosineConstraintIesJeqs");
        EXPECT_EQ(fixedJ->constraintSpec(),"DirectionCosineConstraintIeqsJes");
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
    checkDirectionCosineConstraint(f,DirectionCosineConstraintIeJe::With(surface,f.frames[1],0,2));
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
    auto c = DirectionCosineConstraintIeJe::With(f.frames[0],ground,0,2);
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

    EXPECT_THROW(DirectionCosineConstraintIeJe::With(f.frames[0],ground,3,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(nullptr,ground,0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(f.frames[0],f.frames[0],0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(ground,ground,0,0),SimulationStoppingError);
    auto ordinary = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(f.frames[0],ordinary,0,0),SimulationStoppingError);
    DirectionCosineConstraintIeJe raw(f.frames[0],ordinary,0,0);
    EXPECT_THROW(raw.initialize(),SimulationStoppingError);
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

TEST(DirectionCosineConstraintContract, OrdinaryAssemblyAllAxesAndSharedBody) {
    DisplacementFixture f;
    auto i = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed = marker(f.system->asmFrame,"cosineGround")->endFrames->at(0);
    auto same = marker(f.parts[0]->partFrame,"cosineSameBody")->endFrames->at(0);
    auto rotation = EulerParameters<double>::With({0.2,-0.1,0.3,0.9});
    rotation->normalizeSelf(); rotation->calcABC();
    fixed->getMarkerFrame()->aApm = rotation->aA;
    same->getMarkerFrame()->aApm = rotation->aA;
    fixed->getMarkerFrame()->initializeLocally(); same->getMarkerFrame()->initializeLocally();
    f.system->initializeGlobally();
    f.apply(f.state());
    for (const auto& [a,b] : {std::pair{i,j},std::pair{i,fixed},std::pair{fixed,j},std::pair{i,same}}) {
        for (size_t axisI = 0; axisI < 3; ++axisI) for (size_t axisJ = 0; axisJ < 3; ++axisJ) {
            SCOPED_TRACE(::testing::Message()<<a->has_qX()<<":"<<b->has_qX()<<":"<<axisI<<":"<<axisJ);
            auto c = DirectionCosineConstraintIeJe::With(a,b,axisI,axisJ);
            EXPECT_EQ(typeid(*c),typeid(DirectionCosineConstraintIeJe));
            EXPECT_EQ(c->type(),perpendicular);
            checkDirectionCosineConstraint(f,c);
        }
    }
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(fixed,fixed,0,0),SimulationStoppingError);
    EXPECT_THROW(DirectionCosineConstraintIeJe::With(i,j,0,3),SimulationStoppingError);
    DirectionCosineConstraintIeJe invalid(i,j,3,0);
    EXPECT_THROW(invalid.initialize(),SimulationStoppingError);
    DirectionCosineConstraintIeJe direct(i,j,1,2);
    EXPECT_NO_THROW(direct.initialize());
}

namespace {
    void checkAtPointConstraint(DisplacementFixture& f,
        const std::shared_ptr<AtPointConstraintIeJe>& c) {
        c->initializeLocally();
        systemLifecycle(c,&Item::initializeGlobally);
        systemLifecycle(c,&Item::postInput);
        c->iG = f.stateSize;
        systemLifecycle(c,&Item::useEquationNumbers);
        c->setConstant(0.17);
        c->lam = 2.3;
        systemLifecycle(c,&Item::postPosICIteration);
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
            systemLifecycle(c,&Item::postPosICIteration);
            const auto rp = residual();
            const auto vp = value();
            if (b < f.stateSize) f.apply(minus);
            else c->lam -= 2*h;
            systemLifecycle(c,&Item::postPosICIteration);
            const auto rm = residual();
            if (b < f.stateSize)
                EXPECT_NEAR(baseResidual->at(b),2.3*(vp-value())/(2*h),8e-8);
            for (size_t a = 0; a < n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jacobian,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam = 2.3;
            f.apply(state); systemLifecycle(c,&Item::postPosICIteration);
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
        systemLifecycle(c,&Item::preVelIC);
        systemLifecycle(c,&Item::preAccIC);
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
            if (!frame->has_s()) continue;
            std::vector<double> values(frame->sSize());
            for (size_t a = 0; a < values.size(); ++a) values[a] = acceleration->at(frame->parameterIndex()+a);
            frame->setParameterAccelerations(values);
        }
        systemLifecycle(c,&Item::postPosICIteration);
        auto velocityError = FullColumn<double>::With(n,0);
        c->fillVelICError(velocityError);
        EXPECT_DOUBLE_EQ(velocityError->maxMagnitude(),0);
        c->lam = 2.3;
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
        f.apply(state); systemLifecycle(c,&Item::postPosICIteration);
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
            auto expected = lever->cross(frame == c->eFrmI ? fi : fj);
            const auto other = frame == c->eFrmI ? c->eFrmJ : c->eFrmI;
            if (other->has_qX() && other->getPartFrame() == frame->getPartFrame()) {
                const auto otherLever = other->rOeO->minusFullColumn(pf->rOpO());
                expected->equalSelfPlus(otherLever->cross(frame == c->eFrmI ? fj : fi));
            }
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
        for (auto c : {both,fixedI,fixedJ}) {
            EXPECT_EQ(typeid(*c),typeid(AtPointConstraintIeJe));
            EXPECT_EQ(c->type(),essential);
        }
        EXPECT_EQ(both->constraintSpec(),"AtPointConstraintIeqsJeqs");
        EXPECT_EQ(fixedI->constraintSpec(),"AtPointConstraintIesJeqs");
        EXPECT_EQ(fixedJ->constraintSpec(),"AtPointConstraintIeqsJes");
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
        checkAtPointConstraint(f,AtPointConstraintIeJe::With(surface,f.frames[1],axis));
        checkAtPointConstraint(f,AtPointConstraintIeJe::With(ground,surface,axis));
        checkAtPointConstraint(f,AtPointConstraintIeJe::With(surface,ground,axis));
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
    joint->initializeLocally(); systemLifecycle(x,&Item::initializeGlobally); systemLifecycle(x,&Item::postInput);
    r.part->iqX(0); r.part->iqE(3);
    EXPECT_EQ(r.system->numberContactParameters(7),9);
    x->iG = 9; y->iG = 10; systemLifecycle(x,&Item::useEquationNumbers);
    const double theta = -0.4, u = 0.3;
    r.roller->setParameters({theta}); r.track->setParameters({u});
    r.part->postPosICIteration(); r.system->asmFrame->postPosICIteration();
    x->lam = 2; y->lam = -3;
    systemLifecycle(x,&Item::postPosICIteration);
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
    auto c = AtPointConstraintIeJe::With(f.frames[0],ground,0);
    c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally); systemLifecycle(c,&Item::postInput);
    EXPECT_TRUE(std::isfinite(c->aG));
    f.frames[0]->parameterIndex(21); ground->parameterIndex(24);
    c->iG = 25; systemLifecycle(c,&Item::useEquationNumbers); c->lam = 1;
    auto before = FullColumn<double>::With(26,0);
    c->fillPosICError(before);
    f.frames[0]->parameterIndex(23); ground->parameterIndex(22);
    systemLifecycle(c,&Item::useEquationNumbers);
    auto after = FullColumn<double>::With(26,0);
    c->fillPosICError(after);
    EXPECT_NEAR(after->at(23),before->at(21),1e-12);
    EXPECT_NEAR(after->at(22),before->at(24),1e-12);
    EXPECT_DOUBLE_EQ(after->at(21),0); EXPECT_DOUBLE_EQ(after->at(24),0);
    ground->parameterIndex(SIZE_MAX); systemLifecycle(c,&Item::postPosICIteration);
    auto unnumbered = FullColumn<double>::With(26,0);
    auto matrix = std::make_shared<SparseMatrix<double>>(26,26);
    EXPECT_THROW(c->fillPosICError(unnumbered),SimulationStoppingError);
    EXPECT_THROW(c->fillPosICJacob(matrix),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(unnumbered->maxMagnitude(),0);
    for (size_t a = 0; a < 26; ++a) for (size_t b = 0; b < 26; ++b)
        EXPECT_DOUBLE_EQ(entry(matrix,a,b),0);

    EXPECT_THROW(AtPointConstraintIeJe::With(f.frames[0],ground,3),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(nullptr,ground,0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(f.frames[0],f.frames[0],0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(ground,ground,0),SimulationStoppingError);
    auto ordinary = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    EXPECT_THROW(AtPointConstraintIeJe::With(f.frames[0],ordinary,0),SimulationStoppingError);
    AtPointConstraintIeJe raw(f.frames[0],ordinary,0);
    EXPECT_THROW(raw.initialize(),SimulationStoppingError);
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
        systemLifecycle(c,&Item::initializeGlobally);
        systemLifecycle(c,&Item::postInput);
        c->iG = f.stateSize;
        systemLifecycle(c,&Item::useEquationNumbers);
        c->setConstant(0.17);
        c->lam = 2.3;
        systemLifecycle(c,&Item::postPosICIteration);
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
            return axis->dot(delta)/(c->eFrmI->has_s() ? axis->length() : 1.0)-0.17;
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
            systemLifecycle(c,&Item::postPosICIteration);
            const auto rp = residual();
            const auto vp = value();
            if (b < f.stateSize) f.apply(minus);
            else c->lam -= 2*h;
            systemLifecycle(c,&Item::postPosICIteration);
            const auto rm = residual();
            if (b < f.stateSize)
                EXPECT_NEAR(baseResidual->at(b),2.3*(vp-value())/(2*h),8e-8);
            for (size_t a = 0; a < n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jacobian,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam = 2.3;
            f.apply(state); systemLifecycle(c,&Item::postPosICIteration);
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
        systemLifecycle(c,&Item::preVelIC);
        systemLifecycle(c,&Item::preAccIC);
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
            if (!frame->has_s()) continue;
            std::vector<double> values(frame->sSize());
            for (size_t a = 0; a < values.size(); ++a) values[a] = acceleration->at(frame->parameterIndex()+a);
            frame->setParameterAccelerations(values);
        }
        systemLifecycle(c,&Item::postPosICIteration);
        auto velocityError = FullColumn<double>::With(n,0);
        c->fillVelICError(velocityError);
        EXPECT_DOUBLE_EQ(velocityError->maxMagnitude(),0);
        c->lam = 2.3;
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
        f.apply(state); systemLifecycle(c,&Item::postPosICIteration);
        auto ti = FullColumn<double>::With(3,0), tj = FullColumn<double>::With(3,0);
        auto fi = FullColumn<double>::With(3,0), fj = FullColumn<double>::With(3,0);
        c->addToJointTorqueI(ti); c->addToJointTorqueJ(tj);
        c->addToJointForceI(fi); c->addToJointForceJ(fj);
        const auto axis = c->eFrmI->aAjOe(c->axisI);
        if (!c->eFrmI->has_s()) {
            const auto force = axis->times(-c->lam);
            const auto separation = c->eFrmJ->rOeO->minusFullColumn(c->eFrmI->rOeO);
            const auto torque = separation->cross(force);
            for (size_t a = 0; a < 3; ++a) {
                EXPECT_NEAR(fi->at(a),force->at(a),1e-12);
                EXPECT_NEAR(ti->at(a),torque->at(a),1e-12);
            }
            // Preserve the existing ordinary J reporting contract in this stage.
            EXPECT_DOUBLE_EQ(fj->maxMagnitude(),0);
            EXPECT_DOUBLE_EQ(tj->maxMagnitude(),0);
            return;
        }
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
        EXPECT_EQ(typeid(*both),typeid(TranslationConstraintIeJe));
        EXPECT_EQ(typeid(*fixedI),typeid(TranslationConstraintIeJe));
        EXPECT_EQ(typeid(*fixedJ),typeid(TranslationConstraintIeJe));
        EXPECT_EQ(both->constraintSpec(),"TranslationConstraintIeqsJeqs");
        EXPECT_EQ(fixedI->constraintSpec(),"TranslationConstraintIesJeqs");
        EXPECT_EQ(fixedJ->constraintSpec(),"TranslationConstraintIeqsJes");
        for (auto c : {both,fixedI,fixedJ}) {
            EXPECT_EQ(c->type(),essential);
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
        checkTranslationConstraint(f,TranslationConstraintIeJe::With(surface,f.frames[1],axis));
        checkTranslationConstraint(f,TranslationConstraintIeJe::With(ground,surface,axis));
        checkTranslationConstraint(f,TranslationConstraintIeJe::With(surface,ground,axis));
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
    joint->initializeLocally(); systemLifecycle(tangent,&Item::initializeGlobally); systemLifecycle(tangent,&Item::postInput);
    r.part->iqX(0); r.part->iqE(3);
    EXPECT_EQ(r.system->numberContactParameters(7),9);
    tangent->iG = 9; normal->iG = 10; systemLifecycle(tangent,&Item::useEquationNumbers);
    const double theta = -0.4, u = 0.3;
    const double sn = std::sin(theta), cs = std::cos(theta);
    r.roller->setParameters({theta}); r.track->setParameters({u});
    r.part->postPosICIteration(); r.system->asmFrame->postPosICIteration();
    tangent->lam = 2; normal->lam = -3;
    systemLifecycle(tangent,&Item::postPosICIteration);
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
    auto local = std::dynamic_pointer_cast<DispIeqsJesIeqs>(tangent->riIeJeIe->dispIeJeIe);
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
    auto c = TranslationConstraintIeJe::With(f.frames[0],ground,0);
    c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally); systemLifecycle(c,&Item::postInput);
    EXPECT_TRUE(std::isfinite(c->aG));
    f.frames[0]->parameterIndex(21); ground->parameterIndex(24);
    c->iG = 25; systemLifecycle(c,&Item::useEquationNumbers); c->lam = 1;
    auto before = FullColumn<double>::With(26,0);
    c->fillPosICError(before);
    f.frames[0]->parameterIndex(23); ground->parameterIndex(22);
    systemLifecycle(c,&Item::useEquationNumbers);
    auto after = FullColumn<double>::With(26,0);
    c->fillPosICError(after);
    EXPECT_NEAR(after->at(23),before->at(21),1e-12);
    EXPECT_NEAR(after->at(22),before->at(24),1e-12);
    EXPECT_DOUBLE_EQ(after->at(21),0); EXPECT_DOUBLE_EQ(after->at(24),0);
    ground->parameterIndex(SIZE_MAX); systemLifecycle(c,&Item::postPosICIteration);
    auto unnumbered = FullColumn<double>::With(26,0);
    auto matrix = std::make_shared<SparseMatrix<double>>(26,26);
    EXPECT_THROW(c->fillPosICError(unnumbered),SimulationStoppingError);
    EXPECT_THROW(c->fillPosICJacob(matrix),SimulationStoppingError);
    EXPECT_DOUBLE_EQ(unnumbered->maxMagnitude(),0);
    for (size_t a = 0; a < 26; ++a) for (size_t b = 0; b < 26; ++b)
        EXPECT_DOUBLE_EQ(entry(matrix,a,b),0);

    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],ground,3),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(nullptr,ground,0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],f.frames[0],0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(ground,ground,0),SimulationStoppingError);
    auto ordinary = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],ordinary,0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(ordinary,ground,0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],nullptr,0),SimulationStoppingError);
    auto prescribed = EndFrameqt::With("translationUnsupportedContactTime");
    prescribed->setMarkerFrame(ordinary->getMarkerFrame());
    EXPECT_THROW(TranslationConstraintIeJe::With(prescribed,ground,0),SimulationStoppingError);
    Roller other;
    EXPECT_THROW(TranslationConstraintIeJe::With(f.frames[0],other.track,0),SimulationStoppingError);
}

TEST(AtPointConstraintContract, RootFactoryAndDirectInitializationValidateFrames) {
    DisplacementFixture f;
    auto q = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto fixed = marker(f.system->asmFrame,"at-point-factory-ground")->endFrames->at(0);
    auto t = EndFramet::With("at-point-t"); t->setMarkerFrame(fixed->getMarkerFrame());
    auto qt = EndFrameqt::With("at-point-qt"); qt->setMarkerFrame(q->getMarkerFrame());
    auto ordered = EndFrameqt::With("at-point-ordered"); ordered->setMarkerFrame(q->getMarkerFrame());
    const std::vector<EndFrmsptr> frames = {fixed,q,t,qt,ordered};
    for (auto i : frames) for (auto j : frames) for (size_t axis = 0; axis < 3; ++axis) {
        const bool compatible = (j == q) || (i == q && j == fixed);
        if (compatible) {
            auto c = AtPointConstraintIeJe::With(i,j,axis);
            EXPECT_EQ(typeid(*c),typeid(AtPointConstraintIeJe));
            EXPECT_EQ(c->type(),(i == t || i == qt || i == ordered) ? essential : displacement);
            AtPointConstraintIeJe raw(i,j,axis); EXPECT_NO_THROW(raw.initialize());
        } else {
            EXPECT_THROW(AtPointConstraintIeJe::With(i,j,axis),SimulationStoppingError);
            AtPointConstraintIeJe raw(i,j,axis); EXPECT_THROW(raw.initialize(),SimulationStoppingError);
        }
    }
    EXPECT_THROW(AtPointConstraintIeJe::With(nullptr,q,0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(q,nullptr,0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(q,fixed,3),SimulationStoppingError);
}
TEST(AtPointConstraintContract, OrdinaryAndPrescribedEndpointReactionsAccumulate) {
    DisplacementFixture f;
    auto i = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed = marker(f.system->asmFrame,"at-point-reaction-ground")->endFrames->at(0);
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    f.system->asmFrame->postInput();
    auto t = EndFramet::With("at-point-reaction-t"); t->setMarkerFrame(fixed->getMarkerFrame());
    auto qt = EndFrameqt::With("at-point-reaction-qt"); qt->setMarkerFrame(i->getMarkerFrame());
    for (EndFrmsptr frame : {std::static_pointer_cast<EndFrame>(t),std::static_pointer_cast<EndFrame>(qt)}) {
        frame->initializeLocally(); frame->initializeGlobally(); frame->postInput();
    }
    const std::vector<std::pair<EndFrmsptr,EndFrmsptr>> pairs = {{i,fixed},{fixed,j},{i,j},{t,j},{qt,j}};
    for (const auto& [a,b] : pairs) for (size_t axis = 0; axis < 3; ++axis) {
        auto c = AtPointConstraintIeJe::With(a,b,axis);
        systemLifecycle(c->dispIeJeO,&Item::initializeGlobally); systemLifecycle(c->dispIeJeO,&Item::postInput);
        systemLifecycle(c,&Item::initializeGlobally); systemLifecycle(c,&Item::postInput); c->lam = 2.3;
        auto fi = FullColumn<double>::With(3,0), ti = FullColumn<double>::With(3,0);
        auto fj = FullColumn<double>::With(3,0.4), tj = FullColumn<double>::With(3,0.7);
        c->addToJointForceI(fi); c->addToJointTorqueI(ti);
        c->addToJointForceJ(fj); c->addToJointTorqueJ(tj);
        const auto separation = b->rOeO->minusFullColumn(a->rOeO);
        auto transfer = separation->cross(fi);
        for (size_t k = 0; k < 3; ++k) {
            EXPECT_NEAR(fi->at(k),k == axis ? -2.3 : 0,1e-12);
            EXPECT_NEAR(fj->at(k),0.4-fi->at(k),1e-12);
            EXPECT_NEAR(ti->at(k),a->has_qX() ? 0 : transfer->at(k),1e-12);
            EXPECT_NEAR(tj->at(k),0.7+(b->has_qX() ? 0 : transfer->at(k)),1e-12);
        }
    }
}

TEST(AtPointConstraintContract, RootFactoryPreservesBodyAndPrescribedVelocityTerms) {
    DisplacementFixture f;
    auto i = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto t = EndFramet::With("at-point-unit-motion");
    t->setMarkerFrame(marker(f.system->asmFrame,"at-point-time-ground").get());
    auto zero = Constant::With(0);
    t->rmemBlks = std::make_shared<FullColumn<Symsptr>>(
        std::initializer_list<Symsptr>{f.system->time,zero,zero});
    t->initializeLocally(); t->initializeGlobally(); t->postInput();
    for (EndFrmsptr a : {i,std::static_pointer_cast<EndFrame>(t)}) {
        auto c = AtPointConstraintIeJe::With(a,j,0);
        systemLifecycle(c->dispIeJeO,&Item::initializeGlobally); systemLifecycle(c->dispIeJeO,&Item::postInput);
        systemLifecycle(c,&Item::initializeGlobally); systemLifecycle(c,&Item::postInput); c->iG = 24; systemLifecycle(c,&Item::useEquationNumbers);
        systemLifecycle(c->dispIeJeO,&Item::preVelIC); systemLifecycle(c,&Item::preVelIC);
        auto matrix = std::make_shared<SparseMatrix<double>>(25,25);
        c->fillPosKineJacob(matrix);
        EXPECT_DOUBLE_EQ(entry(matrix,24,j->iqX()),1);
        if (a == i) EXPECT_DOUBLE_EQ(entry(matrix,24,i->iqX()),-1);
        auto velocity = FullColumn<double>::With(25,0);
        c->fillVelICError(velocity);
        EXPECT_DOUBLE_EQ(velocity->at(24),a == i ? 0 : 1);
    }
}

TEST(AngleZ, CompositionFactoryAndDeferredConstruction) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"angleFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto angle=AngleZIeJe::With(pair.first,pair.second);
        EXPECT_EQ(typeid(*angle),typeid(AngleZIeJe));
        const auto& expected=pair.first==fixed ? typeid(DirectionCosineIeJeq)
            : pair.second==fixed ? typeid(DirectionCosineIeqJe) : typeid(DirectionCosineIeqJeq);
        for(auto cosine : {angle->aA00IeJe,angle->aA10IeJe}) {
            EXPECT_EQ(typeid(*cosine),expected);
            EXPECT_EQ(cosine->owner,angle.get());
            EXPECT_EQ(cosine->axisJ,0);
        }
        EXPECT_EQ(angle->aA00IeJe->axisI,0);
        EXPECT_EQ(angle->aA10IeJe->axisI,1);
        angle->initializeLocally(); angle->initializeGlobally(); angle->postInput();
        EXPECT_EQ(angle->pvaluepEI()==nullptr,pair.first==fixed);
        EXPECT_EQ(angle->pvaluepEJ()==nullptr,pair.second==fixed);
        if(pair.first==fixed) EXPECT_THROW(angle->ppvaluepEIpEI(),SimulationStoppingError);
        if(pair.second==fixed) EXPECT_THROW(angle->ppvaluepEJpEJ(),SimulationStoppingError);
        if(pair.first==fixed || pair.second==fixed)
            EXPECT_THROW(angle->ppvaluepEIpEJ(),SimulationStoppingError);
        auto deferred=AngleZIeJe::With();
        EXPECT_FALSE(deferred->aA00IeJe);
        deferred->eFrmI=pair.first; deferred->eFrmJ=pair.second;
        deferred->initializeLocally(); deferred->initializeGlobally(); deferred->postInput();
        EXPECT_NEAR(deferred->value(),angle->value(),1e-14);
        EXPECT_EQ(typeid(*ASMTAngleIJz::With()->mbdKineIeJeWith(pair.first,pair.second)),typeid(AngleZIeJe));
    }
    auto qt=EndFrameqt::With("angleQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("angleT"); t->setMarkerFrame(fixed->getMarkerFrame());
    for(auto frame : {std::static_pointer_cast<EndFrame>(qt),std::static_pointer_cast<EndFrame>(t),f.frames[0]}) {
        EXPECT_THROW(AngleZIeJe::With(frame,j),SimulationStoppingError);
        EXPECT_THROW(AngleZIeJe::With(i,frame),SimulationStoppingError);
    }
    EXPECT_THROW(AngleZIeJe::With(fixed,fixed),SimulationStoppingError);
    EXPECT_THROW(AngleZIeJe::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(AngleZIeJe::With(i,nullptr),SimulationStoppingError);
    EXPECT_EQ(typeid(*ASMTAngleIJz::With()->mbdClassNew()),typeid(AngleZIeJe));
}

TEST(AngleZ, AnalyticRotationAndContinuousRevolutions) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1}));
    f.parts[1]->setqE(col({0,0,std::sin(-0.15),std::cos(-0.15)}));
    f.apply(f.state());
    auto angle=AngleZIeJe::With(i,j);
    angle->initializeLocally(); angle->initializeGlobally(); angle->postInput();
    EXPECT_NEAR(angle->value(),-0.3,1e-13);
    for(int step=0;step<=80;++step) {
        const double theta=-0.3+0.2*step;
        f.parts[1]->setqE(col({0,0,std::sin(theta/2),std::cos(theta/2)}));
        f.apply(f.state()); angle->postPosICIteration();
        EXPECT_NEAR(angle->value(),theta,2e-13);
    }
    for(int step=80;step>=-40;--step) {
        const double theta=-0.3+0.2*step;
        f.parts[1]->setqE(col({0,0,std::sin(theta/2),std::cos(theta/2)}));
        f.apply(f.state()); angle->postDynCorrectorIteration();
        EXPECT_NEAR(angle->value(),theta,2e-13);
    }
}

TEST(AngleZ, GradientsAndHessiansMatchIndependentScalarDifferences) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"angleDerivativeFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto angle=AngleZIeJe::With(pair.first,pair.second);
        angle->initializeLocally(); angle->initializeGlobally(); angle->postInput();
        auto state=f.state();
        const auto scalar=[&](FColDsptr q) {
            f.apply(q);
            // Independent defining expression from the updated endpoint axes.
            auto x=pair.second->aAjOe(0);
            return std::atan2(pair.first->aAjOe(1)->dot(x),pair.first->aAjOe(0)->dot(x));
        };
        const double value=scalar(state);
        angle->preVelIC(); EXPECT_NEAR(angle->value(),value,1e-13);
        std::vector<size_t> columns;
        std::vector<double> gradient;
        std::vector<std::vector<double>> hessian;
        for(size_t role=0;role<2;++role) {
            if((role==0 ? pair.first : pair.second)==fixed) continue;
            auto row=role==0 ? angle->pvaluepEI() : angle->pvaluepEJ();
            for(size_t a=0;a<4;++a) {
                columns.push_back(7*role+3+a); gradient.push_back(row->at(a));
            }
        }
        for(size_t a=0;a<columns.size();++a) {
            hessian.emplace_back();
            const bool aI=columns[a]<7;
            for(size_t b=0;b<columns.size();++b) {
                const bool bI=columns[b]<7;
                auto block=aI && bI ? angle->ppvaluepEIpEI() : !aI && !bI
                    ? angle->ppvaluepEJpEJ() : angle->ppvaluepEIpEJ();
                size_t u=columns[a]%7-3,v=columns[b]%7-3;
                hessian.back().push_back(block->at(aI || !bI ? u : v)->at(aI || !bI ? v : u));
            }
        }
        constexpr double h=1e-4;
        for(size_t a=0;a<columns.size();++a) {
            auto plus=state->copy(),minus=state->copy();
            plus->atiplusNumber(columns[a],h); minus->atiplusNumber(columns[a],-h);
            EXPECT_NEAR(gradient[a],(scalar(plus)-scalar(minus))/(2*h),2e-7);
            for(size_t b=0;b<columns.size();++b) {
                double numerical;
                if(a==b) numerical=(scalar(plus)-2*value+scalar(minus))/(h*h);
                else {
                    auto pp=plus->copy(),pm=plus->copy(),mp=minus->copy(),mm=minus->copy();
                    pp->atiplusNumber(columns[b],h); pm->atiplusNumber(columns[b],-h);
                    mp->atiplusNumber(columns[b],h); mm->atiplusNumber(columns[b],-h);
                    numerical=(scalar(pp)-scalar(pm)-scalar(mp)+scalar(mm))/(4*h*h);
                }
                EXPECT_NEAR(hessian[a][b],numerical,2e-6) << "columns " << columns[a] << ", " << columns[b];
            }
        }
        f.apply(state);
    }
}
TEST(DAngleX, ConstructionAndASMTFactories) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"smallAngleFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto angle=DAngleXIeJe::With(pair.first,pair.second);
        auto cosine=angle->aA23IeJe;
        const auto& expected=pair.first==fixed ? typeid(DirectionCosineIeJeq)
            : pair.second==fixed ? typeid(DirectionCosineIeqJe) : typeid(DirectionCosineIeqJeq);
        EXPECT_EQ(typeid(*cosine),expected);
        EXPECT_EQ(cosine->owner,angle.get());
        EXPECT_EQ(cosine->axisI,1);
        EXPECT_EQ(cosine->axisJ,2);
        angle->initializeLocally(); angle->initializeGlobally(); angle->postInput();
        EXPECT_EQ(angle->pvaluepEI()==nullptr,pair.first==fixed);
        EXPECT_EQ(angle->pvaluepEJ()==nullptr,pair.second==fixed);
        if(pair.first==fixed) EXPECT_THROW(angle->ppvaluepEIpEI(),SimulationStoppingError);
        if(pair.second==fixed) EXPECT_THROW(angle->ppvaluepEJpEJ(),SimulationStoppingError);
        if(pair.first==fixed || pair.second==fixed)
            EXPECT_THROW(angle->ppvaluepEIpEJ(),SimulationStoppingError);
        auto deferred=ASMTdAngleIJx::With()->mbdClassNew();
        ASSERT_TRUE(std::dynamic_pointer_cast<DAngleXIeJe>(deferred));
        deferred->eFrmI=pair.first; deferred->eFrmJ=pair.second;
        deferred->initializeLocally(); deferred->initializeGlobally(); deferred->postInput();
        EXPECT_NEAR(deferred->value(),angle->value(),1e-14);
        auto asmt=ASMTdAngleIJx::With()->mbdKineIeJeWith(pair.first,pair.second);
        ASSERT_TRUE(std::dynamic_pointer_cast<DAngleXIeJe>(asmt));
        asmt->initializeLocally(); asmt->initializeGlobally(); asmt->postInput();
        EXPECT_NEAR(asmt->value(),angle->value(),1e-14);
    }
    auto qt=EndFrameqt::With("smallAngleQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("smallAngleT"); t->setMarkerFrame(fixed->getMarkerFrame());
    for(auto frame : {std::static_pointer_cast<EndFrame>(qt),std::static_pointer_cast<EndFrame>(t),f.frames[0]}) {
        EXPECT_THROW(DAngleXIeJe::With(frame,j),SimulationStoppingError);
        EXPECT_THROW(DAngleXIeJe::With(i,frame),SimulationStoppingError);
    }
    EXPECT_THROW(DAngleXIeJe::With(fixed,fixed),SimulationStoppingError);
    EXPECT_THROW(DAngleXIeJe::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(DAngleXIeJe::With(i,nullptr),SimulationStoppingError);
    auto unattached=DAngleXIeJe::With();
    EXPECT_THROW(unattached->initializeLocally(),SimulationStoppingError);
}

TEST(DAngleX, AnalyticRotationThroughLifecycleUpdates) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1}));
    f.apply(f.state());
    auto angle=DAngleXIeJe::With(i,j);
    angle->initializeLocally(); angle->initializeGlobally();
    double theta=-0.4;
    for(auto phase : {&Item::postInput,&Item::prePosIC,&Item::postPosICIteration,
        &Item::preVelIC,&Item::preAccIC,&Item::preStatic,&Item::postStaticIteration,
        &Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput,
        &Item::simUpdateAll}) {
        f.parts[1]->setqE(col({std::sin(theta/2),0,0,std::cos(theta/2)}));
        f.apply(f.state());
        (angle.get()->*phase)();
        // For a pure relative X rotation, -A23 = sin(theta), in radians
        // to first order only; this quantity is not the finite rotation angle.
        EXPECT_NEAR(angle->value(),std::sin(theta),1e-13);
        theta+=0.17;
    }
}

TEST(DAngleX, GradientsAndHessiansMatchIndependentScalarDifferences) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"smallAngleDerivativeFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto angle=DAngleXIeJe::With(pair.first,pair.second);
        angle->initializeLocally(); angle->initializeGlobally(); angle->postInput();
        auto state=f.state();
        const auto scalar=[&](FColDsptr q) {
            f.apply(q);
            // Independent defining expression from the updated endpoint axes.
            return -pair.first->aAjOe(1)->dot(pair.second->aAjOe(2));
        };
        const double value=scalar(state);
        angle->preVelIC(); EXPECT_NEAR(angle->value(),value,1e-13);
        std::vector<size_t> columns;
        std::vector<double> gradient;
        std::vector<std::vector<double>> hessian;
        for(size_t role=0;role<2;++role) {
            if((role==0 ? pair.first : pair.second)==fixed) continue;
            auto row=role==0 ? angle->pvaluepEI() : angle->pvaluepEJ();
            for(size_t a=0;a<4;++a) {
                columns.push_back(7*role+3+a); gradient.push_back(row->at(a));
            }
        }
        for(size_t a=0;a<columns.size();++a) {
            hessian.emplace_back();
            const bool aI=columns[a]<7;
            for(size_t b=0;b<columns.size();++b) {
                const bool bI=columns[b]<7;
                auto block=aI && bI ? angle->ppvaluepEIpEI() : !aI && !bI
                    ? angle->ppvaluepEJpEJ() : angle->ppvaluepEIpEJ();
                size_t u=columns[a]%7-3,v=columns[b]%7-3;
                hessian.back().push_back(block->at(aI || !bI ? u : v)->at(aI || !bI ? v : u));
            }
        }
        constexpr double h=1e-4;
        for(size_t a=0;a<columns.size();++a) {
            auto plus=state->copy(),minus=state->copy();
            plus->atiplusNumber(columns[a],h); minus->atiplusNumber(columns[a],-h);
            EXPECT_NEAR(gradient[a],(scalar(plus)-scalar(minus))/(2*h),2e-7);
            for(size_t b=0;b<columns.size();++b) {
                double numerical;
                if(a==b) numerical=(scalar(plus)-2*value+scalar(minus))/(h*h);
                else {
                    auto pp=plus->copy(),pm=plus->copy(),mp=minus->copy(),mm=minus->copy();
                    pp->atiplusNumber(columns[b],h); pm->atiplusNumber(columns[b],-h);
                    mp->atiplusNumber(columns[b],h); mm->atiplusNumber(columns[b],-h);
                    numerical=(scalar(pp)-scalar(pm)-scalar(mp)+scalar(mm))/(4*h*h);
                }
                EXPECT_NEAR(hessian[a][b],numerical,2e-6) << "columns " << columns[a] << ", " << columns[b];
            }
        }
        f.apply(state);
    }
}

TEST(DAngleY, ConstructionAndASMTFactories) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"smallYAngleFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto angle=DAngleYIeJe::With(pair.first,pair.second);
        auto cosine=angle->aA13IeJe;
        const auto& expected=pair.first==fixed ? typeid(DirectionCosineIeJeq)
            : pair.second==fixed ? typeid(DirectionCosineIeqJe) : typeid(DirectionCosineIeqJeq);
        EXPECT_EQ(typeid(*cosine),expected);
        EXPECT_EQ(cosine->owner,angle.get());
        EXPECT_EQ(cosine->axisI,0);
        EXPECT_EQ(cosine->axisJ,2);
        angle->initializeLocally(); angle->initializeGlobally(); angle->postInput();
        EXPECT_EQ(angle->pvaluepEI()==nullptr,pair.first==fixed);
        EXPECT_EQ(angle->pvaluepEJ()==nullptr,pair.second==fixed);
        if(pair.first==fixed) EXPECT_THROW(angle->ppvaluepEIpEI(),SimulationStoppingError);
        if(pair.second==fixed) EXPECT_THROW(angle->ppvaluepEJpEJ(),SimulationStoppingError);
        if(pair.first==fixed || pair.second==fixed)
            EXPECT_THROW(angle->ppvaluepEIpEJ(),SimulationStoppingError);
        auto deferred=ASMTdAngleIJy::With()->mbdClassNew();
        ASSERT_TRUE(std::dynamic_pointer_cast<DAngleYIeJe>(deferred));
        deferred->eFrmI=pair.first; deferred->eFrmJ=pair.second;
        deferred->initializeLocally(); deferred->initializeGlobally(); deferred->postInput();
        EXPECT_NEAR(deferred->value(),angle->value(),1e-14);
        auto asmt=ASMTdAngleIJy::With()->mbdKineIeJeWith(pair.first,pair.second);
        ASSERT_TRUE(std::dynamic_pointer_cast<DAngleYIeJe>(asmt));
        asmt->initializeLocally(); asmt->initializeGlobally(); asmt->postInput();
        EXPECT_NEAR(asmt->value(),angle->value(),1e-14);
    }
    auto qt=EndFrameqt::With("smallYAngleQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("smallYAngleT"); t->setMarkerFrame(fixed->getMarkerFrame());
    for(auto frame : {std::static_pointer_cast<EndFrame>(qt),std::static_pointer_cast<EndFrame>(t),f.frames[0]}) {
        EXPECT_THROW(DAngleYIeJe::With(frame,j),SimulationStoppingError);
        EXPECT_THROW(DAngleYIeJe::With(i,frame),SimulationStoppingError);
    }
    EXPECT_THROW(DAngleYIeJe::With(fixed,fixed),SimulationStoppingError);
    EXPECT_THROW(DAngleYIeJe::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(DAngleYIeJe::With(i,nullptr),SimulationStoppingError);
    auto unattached=DAngleYIeJe::With();
    EXPECT_THROW(unattached->initializeLocally(),SimulationStoppingError);
}

TEST(DAngleY, AnalyticRotationThroughLifecycleUpdates) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1}));
    f.apply(f.state());
    auto angle=DAngleYIeJe::With(i,j);
    angle->initializeLocally(); angle->initializeGlobally();
    double theta=-0.4;
    for(auto phase : {&Item::postInput,&Item::prePosIC,&Item::postPosICIteration,
        &Item::preVelIC,&Item::preAccIC,&Item::preStatic,&Item::postStaticIteration,
        &Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput,
        &Item::simUpdateAll}) {
        f.parts[1]->setqE(col({0,std::sin(theta/2),0,std::cos(theta/2)}));
        f.apply(f.state());
        (angle.get()->*phase)();
        // For a pure relative Y rotation, A13 = sin(theta), in radians
        // to first order only; this quantity is not the finite rotation angle.
        EXPECT_NEAR(angle->value(),std::sin(theta),1e-13);
        theta+=0.17;
    }
}

TEST(DAngleY, GradientsAndHessiansMatchIndependentScalarDifferences) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"smallYAngleDerivativeFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto angle=DAngleYIeJe::With(pair.first,pair.second);
        angle->initializeLocally(); angle->initializeGlobally(); angle->postInput();
        auto state=f.state();
        const auto scalar=[&](FColDsptr q) {
            f.apply(q);
            // Independent defining expression from the updated endpoint axes.
            return pair.first->aAjOe(0)->dot(pair.second->aAjOe(2));
        };
        const double value=scalar(state);
        angle->preVelIC(); EXPECT_NEAR(angle->value(),value,1e-13);
        std::vector<size_t> columns;
        std::vector<double> gradient;
        std::vector<std::vector<double>> hessian;
        for(size_t role=0;role<2;++role) {
            if((role==0 ? pair.first : pair.second)==fixed) continue;
            auto row=role==0 ? angle->pvaluepEI() : angle->pvaluepEJ();
            for(size_t a=0;a<4;++a) {
                columns.push_back(7*role+3+a); gradient.push_back(row->at(a));
            }
        }
        for(size_t a=0;a<columns.size();++a) {
            hessian.emplace_back();
            const bool aI=columns[a]<7;
            for(size_t b=0;b<columns.size();++b) {
                const bool bI=columns[b]<7;
                auto block=aI && bI ? angle->ppvaluepEIpEI() : !aI && !bI
                    ? angle->ppvaluepEJpEJ() : angle->ppvaluepEIpEJ();
                size_t u=columns[a]%7-3,v=columns[b]%7-3;
                hessian.back().push_back(block->at(aI || !bI ? u : v)->at(aI || !bI ? v : u));
            }
        }
        constexpr double h=1e-4;
        for(size_t a=0;a<columns.size();++a) {
            auto plus=state->copy(),minus=state->copy();
            plus->atiplusNumber(columns[a],h); minus->atiplusNumber(columns[a],-h);
            EXPECT_NEAR(gradient[a],(scalar(plus)-scalar(minus))/(2*h),2e-7);
            for(size_t b=0;b<columns.size();++b) {
                double numerical;
                if(a==b) numerical=(scalar(plus)-2*value+scalar(minus))/(h*h);
                else {
                    auto pp=plus->copy(),pm=plus->copy(),mp=minus->copy(),mm=minus->copy();
                    pp->atiplusNumber(columns[b],h); pm->atiplusNumber(columns[b],-h);
                    mp->atiplusNumber(columns[b],h); mm->atiplusNumber(columns[b],-h);
                    numerical=(scalar(pp)-scalar(pm)-scalar(mp)+scalar(mm))/(4*h*h);
                }
                EXPECT_NEAR(hessian[a][b],numerical,2e-6) << "columns " << columns[a] << ", " << columns[b];
            }
        }
        f.apply(state);
    }
}

// Distance consumes endpoint specialization through its shared world displacement.
TEST(Distance, AnalyticNormDerivativesAndFailedUpdateRecovery) {
    DisplacementFixture f;
    for(size_t n=0;n<3;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto c=DistIeJe::With(i,j);
    EXPECT_THROW(c->value(),SimulationStoppingError);
    systemLifecycle(c->dispIeJeO,&Item::initializeGlobally);
    f.parts[1]->setqX(col({3,4,0})); systemLifecycle(c->dispIeJeO); c->simUpdateAll();
    EXPECT_NEAR(c->value(),5,1e-12);
    const double u[]={0.6,0.8,0};
    auto g=c->pvaluepXJ(); auto h=c->ppvaluepXJpXJ();
    auto mixed=c->ppvaluepXIpXJ(); auto du=c->puIeJeOpXJ();
    for(size_t a=0;a<3;++a) {
        EXPECT_NEAR(g->at(a),u[a],1e-12);
        EXPECT_NEAR(c->pvaluepXI()->at(a),-u[a],1e-12);
        for(size_t b=0;b<3;++b) {
            const double expected=((a==b ? 1.0 : 0.0)-u[a]*u[b])/5;
            EXPECT_NEAR(h->at(a)->at(b),expected,1e-12);
            EXPECT_NEAR(mixed->at(a)->at(b),-expected,1e-12);
            EXPECT_NEAR(du->at(a)->at(b),expected,1e-12);
        }
    }
    EXPECT_DOUBLE_EQ(c->pvaluept(),0);
    EXPECT_DOUBLE_EQ(c->ppvalueptpt(),0);
    f.parts[1]->setqX(col({0,0,0})); systemLifecycle(c->dispIeJeO);
    EXPECT_THROW(c->simUpdateAll(),SimulationStoppingError);
    EXPECT_FALSE(c->uIeJeO); EXPECT_FALSE(c->muIeJeO);
    EXPECT_THROW(c->value(),SimulationStoppingError);
    EXPECT_THROW(c->pvaluepXI(),SimulationStoppingError);
    EXPECT_THROW(c->ppvaluepEIpEJ(),SimulationStoppingError);
    EXPECT_THROW(c->puIeJeOpXJ(),SimulationStoppingError);
    EXPECT_THROW(c->pvaluept(),SimulationStoppingError);
    f.parts[1]->setqX(col({3,4,0})); systemLifecycle(c->dispIeJeO); c->simUpdateAll();
    EXPECT_NEAR(c->value(),5,1e-12);
}

TEST(Distance, FactoryCompositionAndFrameRestrictions) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"distanceFixed")->endFrames->at(0);
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed}}) {
        auto c=DistIeJe::With(pair.first,pair.second);
        EXPECT_EQ(typeid(*c),typeid(DistIeJe));
        EXPECT_EQ(c->dispIeJeO->owner,c.get());
        const auto& expected=pair.first==fixed ? typeid(DispIeJeqO) : pair.second==fixed ? typeid(DispIeqJeO) : typeid(DispIeqJeqO);
        EXPECT_EQ(typeid(*c->dispIeJeO),expected);
        systemLifecycle(c->dispIeJeO,&Item::initializeGlobally); systemLifecycle(c->dispIeJeO); c->simUpdateAll();
        EXPECT_EQ(c->pvaluepXI()==nullptr,pair.first==fixed);
        EXPECT_EQ(c->pvaluepEI()==nullptr,pair.first==fixed);
        EXPECT_EQ(c->pvaluepXJ()==nullptr,pair.second==fixed);
        EXPECT_EQ(c->pvaluepEJ()==nullptr,pair.second==fixed);
        EXPECT_EQ(c->ppvaluepEIpEJ()==nullptr,pair.first==fixed || pair.second==fixed);
    }
    auto qt=EndFrameqt::With("distanceQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("distanceT"); t->setMarkerFrame(fixed->getMarkerFrame());
    EXPECT_NO_THROW(DistIeJe::With(qt,j));
    EXPECT_NO_THROW(DistIeJe::With(t,j));
    EXPECT_THROW(DistIeJe::With(qt,fixed),SimulationStoppingError);
    EXPECT_THROW(DistIeJe::With(i,qt),SimulationStoppingError);
    EXPECT_THROW(DistIeJe::With(i,t),SimulationStoppingError);
    EXPECT_THROW(DistIeJe::With(fixed,fixed),SimulationStoppingError);
    EXPECT_THROW(DistIeJe::With(f.frames[0],j),SimulationStoppingError);
    EXPECT_THROW(DistIeJe::With(i,f.frames[1]),SimulationStoppingError);
    EXPECT_THROW(DistIeJe::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(DistIeJe::With(i,nullptr),SimulationStoppingError);
}

TEST(Distance, GradientsDirectionsAndAllHessianBlocksMatchIndependentDifferences) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"distanceDerivativeFixed")->endFrames->at(0);
    auto support=marker(f.parts[0]->partFrame,"distanceSharedBody"); support->rpmp=col({1,0.4,-0.2});
    auto shared=support->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    const auto state=f.state();
    using Hessian=FMatDsptr(DistIeJe::*)();
    struct Block {size_t a,b; Hessian getter;};
    const Block blocks[]={
        {0,0,&DistIeJe::ppvaluepXIpXI},{0,1,&DistIeJe::ppvaluepXIpEI},{1,1,&DistIeJe::ppvaluepEIpEI},
        {0,2,&DistIeJe::ppvaluepXIpXJ},{0,3,&DistIeJe::ppvaluepXIpEJ},{1,2,&DistIeJe::ppvaluepEIpXJ},
        {1,3,&DistIeJe::ppvaluepEIpEJ},{2,2,&DistIeJe::ppvaluepXJpXJ},{2,3,&DistIeJe::ppvaluepXJpEJ},
        {3,3,&DistIeJe::ppvaluepEJpEJ}};
    for(auto pair : {std::pair{i,j},std::pair{fixed,j},std::pair{i,fixed},std::pair{i,shared}}) {
        auto c=DistIeJe::With(pair.first,pair.second);
        systemLifecycle(c->dispIeJeO,&Item::initializeGlobally);
        auto update=[&](FColDsptr q) {f.apply(q); systemLifecycle(c->dispIeJeO); c->simUpdateAll();};
        // Reference values come directly from independently updated endpoint positions.
        auto length=[&](FColDsptr q) {update(q); return pair.second->rOeO->minusFullColumn(pair.first->rOeO)->length();};
        update(state);
        const double h=1e-6;
        for(size_t body=0;body<3;++body) for(size_t q=0;q<7;++q) {
            auto frame=f.parts[body]->partFrame.get(); const size_t column=q<3 ? q : q-3;
            auto g=q<3 ? c->pvaluepX(frame) : c->pvaluepE(frame);
            auto du=q<3 ? c->puIeJeOpX(frame) : c->puIeJeOpE(frame);
            auto plus=state->copy(),minus=state->copy(); plus->at(7*body+q)+=h; minus->at(7*body+q)-=h;
            const double vp=length(plus); auto up=pair.second->rOeO->minusFullColumn(pair.first->rOeO)->times(1.0/vp);
            const double vm=length(minus); auto um=pair.second->rOeO->minusFullColumn(pair.first->rOeO)->times(1.0/vm);
            EXPECT_NEAR(g ? g->at(column) : 0,(vp-vm)/(2*h),3e-8);
            for(size_t k=0;k<3;++k) EXPECT_NEAR(du ? du->at(k)->at(column) : 0,(up->at(k)-um->at(k))/(2*h),3e-8);
            update(state);
        }
        // Independent endpoint roles share coordinates in the shared-body case;
        // that case is checked above through the summed body query instead.
        if(pair.second==shared) continue;
        const size_t offsets[]={0,3,7,10}, sizes[]={3,4,3,4};
        const bool active[]={pair.first!=fixed,pair.first!=fixed,pair.second!=fixed,pair.second!=fixed};
        const double hh=2e-4;
        for(const auto& block : blocks) {
            auto exact=(c.get()->*block.getter)();
            if(!active[block.a] || !active[block.b]) {EXPECT_FALSE(exact); continue;}
            ASSERT_TRUE(exact);
            for(size_t a=0;a<sizes[block.a];++a) for(size_t b=0;b<sizes[block.b];++b) {
                SCOPED_TRACE(::testing::Message()<<block.a<<","<<block.b<<":"<<a<<","<<b);
                const size_t qa=offsets[block.a]+a,qb=offsets[block.b]+b;
                auto pp=state->copy(),pm=state->copy(),mp=state->copy(),mm=state->copy();
                pp->at(qa)+=hh; pp->at(qb)+=hh; pm->at(qa)+=hh; pm->at(qb)-=hh;
                mp->at(qa)-=hh; mp->at(qb)+=hh; mm->at(qa)-=hh; mm->at(qb)-=hh;
                const double numerical=(length(pp)-length(pm)-length(mp)+length(mm))/(4*hh*hh);
                EXPECT_NEAR(exact->at(a)->at(b),numerical,2e-6);
            }
            update(state);
        }
    }
}

TEST(Distance, PrescribedTimeDerivativesFollowNormChainRule) {
    for(bool movingBody : {false,true}) {
        DisplacementFixture f;
        auto groundSupport=marker(f.system->asmFrame,"distancePrescribedGround");
        auto support=movingBody ? f.frames[0]->getMarkerFrame() : groundSupport.get();
        EndFrmsptr i=movingBody ? std::static_pointer_cast<EndFrame>(EndFrameqt::With("distanceQT"))
                               : std::static_pointer_cast<EndFrame>(EndFramet::With("distanceT"));
        i->setMarkerFrame(support);
        auto zero=Constant::With(0),one=Constant::With(0.3);
        auto expression=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{
            Symbolic::times(f.system->time,f.system->time),Symbolic::times(one,f.system->time),zero});
        if(movingBody) std::dynamic_pointer_cast<EndFrameqt>(i)->rmemBlks=expression;
        else std::dynamic_pointer_cast<EndFramet>(i)->rmemBlks=expression;
        i->initializeLocally(); i->initializeGlobally();
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto c=DistIeJe::With(i,j); systemLifecycle(c->dispIeJeO,&Item::initializeGlobally);
        auto update=[&](double time) {f.system->mbdTimeValue(time); systemLifecycle(c->dispIeJeO); c->simUpdateAll();};
        auto length=[&](double time) {update(time); return j->rOeO->minusFullColumn(i->rOeO)->length();};
        const std::array<FRowDsptr(DistIeJe::*)(),4> gs={&DistIeJe::pvaluepXI,&DistIeJe::pvaluepEI,&DistIeJe::pvaluepXJ,&DistIeJe::pvaluepEJ};
        const std::array<FRowDsptr(DistIeJe::*)(),4> mts={&DistIeJe::ppvaluepXIpt,&DistIeJe::ppvaluepEIpt,&DistIeJe::ppvaluepXJpt,&DistIeJe::ppvaluepEJpt};
        for(double time : {0.2,0.8}) {
            update(time); const double first=c->pvaluept(),second=c->ppvalueptpt(),h=2e-4;
            const double vp=length(time+h),vm=length(time-h),v=length(time);
            EXPECT_NEAR(first,(vp-vm)/(2*h),3e-7);
            EXPECT_NEAR(second,(vp-2*v+vm)/(h*h),2e-6);
            for(size_t block=0;block<4;++block) {
                auto exact=(c.get()->*mts[block])();
                // A smaller step avoids second-order truncation error in mixed derivatives.
                const double mixedStep=1e-5;
                update(time+mixedStep); auto gp=(c.get()->*gs[block])();
                update(time-mixedStep); auto gm=(c.get()->*gs[block])();
                if(exact) for(size_t q=0;q<exact->size();++q) EXPECT_NEAR(exact->at(q),(gp->at(q)-gm->at(q))/(2*mixedStep),3e-8);
                else {EXPECT_FALSE(gp); EXPECT_FALSE(gm);}
                update(time);
            }
        }
    }
}

TEST(Distance, SystemSchedulesSharedDisplacementWithoutNestedUpdates) {
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqJeqO>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        auto c=DistIeJe::With(i,j); c->owner=f.system.get(); c->useUniqueDispIeJeO(); c->initializeLocally();
        ASSERT_EQ(c->dispIeJeO,world);
        auto consumer=JointIJ::With(); f.system->addJoint(consumer);
        f.system->initializeGlobally();
        const std::array<void(Item::*)(),6> phases={&Item::postInput,&Item::postPosICIteration,
            &Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for(size_t n=0;n<phases.size();++n) {
            f.parts[1]->setqX(col({2+double(n),1,3}));
            world->updates=world->calculations=0; bool reached=false;
            const auto dispatch=[&](auto item) {
                (item.get()->*phases[n])();
                if(item.get()==consumer.get()) {
                    reached=true; (c.get()->*phases[n])();
                    EXPECT_NEAR(c->value(),j->rOeO->minusFullColumn(i->rOeO)->length(),1e-12);
                    EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
            EXPECT_TRUE(reached); EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
        }
    }
}

TEST(Distance, ConstraintAndInlineForceConsumeSharedScheduledResults) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto constraint=DistanceConstraintIeJe::With(i,j);
    constraint->aConstant=0.7;
    auto joint=JointIJ::With(); f.system->addJoint(joint); joint->addConstraint(constraint);
    auto force=ForceTorqueInLine::With(i,j); f.system->addForceTorque(force);
    force->setTension(Constant::With(2)); force->setTwist(Constant::With(0));
    f.system->initializeLocally();
    ASSERT_EQ(constraint->distIeJe->dispIeJeO,force->distIeJe->dispIeJeO);
    ASSERT_EQ(force->dispIeJeO,force->distIeJe->dispIeJeO);
    f.system->initializeGlobally();
    for(auto phase : {&Item::postInput,&Item::postPosICIteration,&Item::preVelIC,&Item::preAccIC,
                      &Item::postDynCorrectorIteration,&Item::preDynOutput}) {
        f.parts[1]->setqX(col({2,1,3}));
        f.system->partsJointsMotionsLimitsForcesTorquesDo([&](auto item) {(item.get()->*phase)();});
        const auto r=j->rOeO->minusFullColumn(i->rOeO); const double d=r->length(); auto u=r->times(1.0/d);
        EXPECT_NEAR(constraint->aG,d-0.7,1e-12);
        for(size_t k=0;k<3;++k) {
            EXPECT_NEAR(constraint->pGpXJ->at(k),u->at(k),1e-12);
            EXPECT_NEAR(force->aFIeO->at(k),2*u->at(k),1e-12);
            EXPECT_NEAR(force->aFJeO->at(k),-2*u->at(k),1e-12);
            for(size_t q=0;q<3;++q) {
                const double expected=((k==q ? 1.0 : 0.0)-u->at(k)*u->at(q))/d;
                EXPECT_NEAR(constraint->ppGpXJpXJ->at(k)->at(q),expected,1e-12);
                EXPECT_NEAR(force->pFIeOpXJ->at(k)->at(q),2*expected,1e-12);
            }
        }
    }
}

namespace {
    FColDsptr independentIe(EndFrmsptr i,EndFrmsptr j) {
        return i->aAOe->transposeTimesFullColumn(j->rOeO->minusFullColumn(i->rOeO));
    }

    // All ten Hessian blocks, including finite differences outside normalized qE.
    template<class Quantity,class Reference>
    void checkIeOrPlanarDerivatives(DisplacementFixture& f,std::shared_ptr<Quantity> c,
                                    std::shared_ptr<DispIeJeIe> v,Reference reference) {
        const auto state=f.state();
        using Scalar=KinematicScalarIeJe;
        const std::array<FRowDsptr(Scalar::*)(),4> first={&Scalar::pvaluepXI,&Scalar::pvaluepEI,&Scalar::pvaluepXJ,&Scalar::pvaluepEJ};
        struct Block {size_t a,b; FMatDsptr(Scalar::*getter)();};
        const Block second[]={
            {0,0,&Scalar::ppvaluepXIpXI},{0,1,&Scalar::ppvaluepXIpEI},{1,1,&Scalar::ppvaluepEIpEI},
            {0,2,&Scalar::ppvaluepXIpXJ},{0,3,&Scalar::ppvaluepXIpEJ},{1,2,&Scalar::ppvaluepEIpXJ},
            {1,3,&Scalar::ppvaluepEIpEJ},{2,2,&Scalar::ppvaluepXJpXJ},{2,3,&Scalar::ppvaluepXJpEJ},
            {3,3,&Scalar::ppvaluepEJpEJ}};
        const size_t widths[]={3,4,3,4}, offsets[]={0,3,7,10};
        const bool active[]={v->eFrmI->has_qX(),v->eFrmI->has_qX(),v->eFrmJ->has_qX(),v->eFrmJ->has_qX()};
        auto update=[&](FColDsptr q) {f.apply(q); systemLifecycle(v); c->simUpdateAll();};
        auto value=[&](FColDsptr q) {update(q); return reference();};
        update(state); EXPECT_NEAR(c->value(),reference(),1e-12);
        const double h=1e-6,hh=2e-4;
        for(size_t block=0;block<4;++block) {
            auto exact=(c.get()->*first[block])();
            if(!active[block]) {EXPECT_FALSE(exact); continue;}
            ASSERT_TRUE(exact);
            for(size_t q=0;q<widths[block];++q) {
                auto plus=state->copy(),minus=state->copy(); plus->at(offsets[block]+q)+=h; minus->at(offsets[block]+q)-=h;
                EXPECT_NEAR(exact->at(q),(value(plus)-value(minus))/(2*h),3e-8);
            }
            update(state);
        }
        for(const auto& block : second) {
            auto exact=(c.get()->*block.getter)();
            if(!active[block.a] || !active[block.b]) {EXPECT_FALSE(exact); continue;}
            ASSERT_TRUE(exact);
            for(size_t a=0;a<widths[block.a];++a) for(size_t b=0;b<widths[block.b];++b) {
                SCOPED_TRACE(::testing::Message()<<block.a<<","<<block.b<<":"<<a<<","<<b);
                const size_t qa=offsets[block.a]+a,qb=offsets[block.b]+b;
                auto pp=state->copy(),pm=state->copy(),mp=state->copy(),mm=state->copy();
                pp->at(qa)+=hh; pp->at(qb)+=hh; pm->at(qa)+=hh; pm->at(qb)-=hh;
                mp->at(qa)-=hh; mp->at(qb)+=hh; mm->at(qa)-=hh; mm->at(qb)-=hh;
                EXPECT_NEAR(exact->at(a)->at(b),(value(pp)-value(pm)-value(mp)+value(mm))/(4*hh*hh),3e-6);
            }
            update(state);
        }
    }
}

TEST(OrbitAngle, GradientsAndAllTenHessiansMatchIndependentEndpointExpression) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"orbitFixed")->endFrames->at(0);
    auto orientation=EulerParameters<double>::With({0.2,-0.1,0.3,0.9});
    orientation->normalizeSelf(); orientation->calcABC(); fixed->getMarkerFrame()->aApm=orientation->aA;
    for(auto pair : {std::pair{i,j},std::pair{i,fixed},std::pair{fixed,j}}) {
        auto c=OrbitAngleZIeJe::With(pair.first,pair.second); c->owner=f.system.get();
        c->useUniqueDispIeJeO(); c->useUniqueDispIeJeKe(); c->initializeLocally();
        EXPECT_EQ(typeid(*c),typeid(OrbitAngleZIeJe));
        ASSERT_EQ(c->xIeJeIe->dispIeJeIe,c->yIeJeIe->dispIeJeIe);
        auto v=c->xIeJeIe->dispIeJeIe;
        systemLifecycle(v,&Item::initializeGlobally);
        // Keep the independent atan2 reference on the same continuous branch.
        auto r=independentIe(pair.first,pair.second); c->thez=std::atan2(r->at(1),r->at(0));
        checkIeOrPlanarDerivatives(f,c,v,[&]() {
            auto r=independentIe(pair.first,pair.second); return std::atan2(r->at(1),r->at(0));
        });
    }
    EXPECT_THROW(OrbitAngleZIeJe::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(OrbitAngleZIeJe::With(fixed,fixed),SimulationStoppingError);
    EXPECT_THROW(OrbitAngleZIeJe::With(f.frames[0],j),SimulationStoppingError);
    auto qt=EndFrameqt::With("orbitQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("orbitT"); t->setMarkerFrame(fixed->getMarkerFrame());
    for(auto pair : {std::pair<EndFrmsptr,EndFrmsptr>{qt,j},{i,qt},{t,j},{i,t}})
        EXPECT_THROW(OrbitAngleZIeJe::With(pair.first,pair.second),SimulationStoppingError);
    // Frameless construction defers the owned components until endpoint assignment.
    auto deferred=std::make_shared<OrbitAngleZIeJe>(); deferred->initialize();
    deferred->eFrmI=i; deferred->eFrmJ=j; deferred->initializeLocally();
    EXPECT_TRUE(deferred->xIeJeIe); EXPECT_TRUE(deferred->yIeJeIe);
}

TEST(OrbitAngle, AnalyticDerivativesRevolutionsAndSingularityRecovery) {
    DisplacementFixture f;
    for(size_t n=0;n<2;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto c=OrbitAngleZIeJe::With(i,j); c->owner=f.system.get();
    c->useUniqueDispIeJeO(); c->useUniqueDispIeJeKe(); c->initializeLocally();
    auto update=[&](double x,double y,double z=0.0) {
        f.parts[1]->setqX(col({x,y,z})); systemLifecycle(c->xIeJeIe->dispIeJeIe);
    };
    systemLifecycle(c->xIeJeIe->dispIeJeIe,&Item::initializeGlobally);
    EXPECT_THROW(c->value(),SimulationStoppingError);
    EXPECT_THROW(c->pvaluepXI(),SimulationStoppingError);
    update(3,4); c->postInput();
    EXPECT_NEAR(c->value(),std::atan2(4.0,3.0),1e-12);
    auto g=c->pvaluepXJ();
    auto h=c->ppvaluepXJpXJ();
    EXPECT_NEAR(g->at(0),-4.0/25,1e-12); EXPECT_NEAR(g->at(1),3.0/25,1e-12); EXPECT_EQ(g->at(2),0);
    EXPECT_NEAR(h->at(0)->at(0),24.0/625,1e-12);
    EXPECT_NEAR(h->at(0)->at(1),7.0/625,1e-12);
    EXPECT_NEAR(h->at(1)->at(1),-24.0/625,1e-12);
    for(int n=0;n<=90;++n) {
        const double angle=0.2*n; update(std::cos(angle),std::sin(angle)); c->postPosICIteration();
        EXPECT_NEAR(c->value(),angle,2e-12);
    }
    for(int n=90;n>=-40;--n) {
        const double angle=0.2*n; update(std::cos(angle),std::sin(angle)); c->postDynCorrectorIteration();
        EXPECT_NEAR(c->value(),angle,2e-12);
    }
    const double history=c->thez;
    update(0,0,12); EXPECT_THROW(c->simUpdateAll(),SimulationStoppingError);
    EXPECT_THROW(c->value(),SimulationStoppingError);
    EXPECT_THROW(c->pvaluepEI(),SimulationStoppingError);
    EXPECT_THROW(c->ppvaluepEIpEJ(),SimulationStoppingError); EXPECT_EQ(c->thez,history);
    update(std::cos(history),std::sin(history)); c->simUpdateAll(); EXPECT_NEAR(c->value(),history,1e-12);
    update(std::numeric_limits<double>::quiet_NaN(),0);
    EXPECT_THROW(c->postInput(),SimulationStoppingError);
    EXPECT_THROW(c->value(),SimulationStoppingError);
    update(std::cos(history),std::sin(history)); c->simUpdateAll(); EXPECT_NEAR(c->value(),history,1e-12);
}

TEST(OrbitAngle, SharedBodyQueriesSumBothEndpointRoles) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto support=marker(f.parts[0]->partFrame,"orbitShared"); support->rpmp=col({0.8,0.4,-0.3});
    auto j=support->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    auto c=OrbitAngleZIeJe::With(i,j); c->owner=f.system.get();
    c->useUniqueDispIeJeO(); c->useUniqueDispIeJeKe(); c->initializeLocally();
    systemLifecycle(c->xIeJeIe->dispIeJeIe,&Item::initializeGlobally);
    systemLifecycle(c->xIeJeIe->dispIeJeIe); c->simUpdateAll();
    auto dx=c->pvaluepX(f.parts[0]->partFrame.get()),de=c->pvaluepE(f.parts[0]->partFrame.get());
    EXPECT_NEAR(dx->maxMagnitude(),0,1e-12);
    EXPECT_FALSE(c->pvaluepE(f.parts[1]->partFrame.get()));
    const auto state=f.state(); const double h=1e-6;
    for(size_t q=0;q<7;++q) {
        auto p=state->copy(),m=state->copy(); p->at(q)+=h; m->at(q)-=h;
        f.apply(p); auto rp=independentIe(i,j); f.apply(m); auto rm=independentIe(i,j);
        const double numerical=std::remainder(std::atan2(rp->at(1),rp->at(0))-std::atan2(rm->at(1),rm->at(0)),2*std::numbers::pi)/(2*h);
        EXPECT_NEAR(q<3 ? dx->at(q) : de->at(q-3),numerical,3e-8);
    }
}

TEST(OrbitAngle, GearConsumerAndBothTraversalsUpdateSharedDisplacementsExactlyOnce) {
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqJeqO>>(i,j);
        auto local=std::make_shared<CountedWorldDisplacement<DispIeqJeqIeq>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        local->initialize(); f.system->useUniqueDispIeJeIe(local);
        auto c=GearConstraintIeJe::With(i,j); c->radiusI=2; c->radiusJ=3; c->aConstant=0.7;
        auto joint=JointIJ::With(); f.system->addJoint(joint); joint->addConstraint(c);
        f.system->initializeLocally(); f.system->initializeGlobally();
        auto orbit=c->orbitIeJe;
        EXPECT_EQ(orbit->xIeJeIe->dispIeJeIe,local); EXPECT_EQ(orbit->yIeJeIe->dispIeJeIe,local);
        EXPECT_EQ(local->dispIeJeO,world); EXPECT_EQ(local->owner,f.system.get()); EXPECT_EQ(world->owner,f.system.get());
        EXPECT_EQ(world->initializations,1u); EXPECT_EQ(local->initializations,1u);
        for(auto phase : {&Item::postInput,&Item::prePosIC,&Item::postPosICIteration,&Item::preVelIC,&Item::preAccIC,
                          &Item::preStatic,&Item::postStaticIteration,&Item::postDynPredictor,
                          &Item::postDynCorrectorIteration,&Item::preDynOutput}) {
            f.parts[0]->setqE(col({0.1,-0.2,0.3,0.9})); f.parts[1]->setqX(col({2,1,3}));
            world->updates=world->calculations=local->updates=local->calculations=0;
            bool reached=false;
            const auto dispatch=[&](auto item) {
                if(item.get()==local.get()) EXPECT_EQ(world->updates,1u);
                (item.get()->*phase)();
                if(item==joint) {
                    reached=true;
                    auto r=independentIe(i,j),s=independentIe(j,i);
                    const double a=std::atan2(r->at(1),r->at(0)),b=std::atan2(s->at(1),s->at(0));
                    EXPECT_NEAR(std::remainder(orbit->value()-a,2*std::numbers::pi),0,1e-12);
                    EXPECT_NEAR(std::remainder(c->orbitJeIe->value()-b,2*std::numbers::pi),0,1e-12);
                    EXPECT_NEAR(c->aG,c->orbitJeIe->value()+(2.0/3)*orbit->value()-0.7,1e-12);
                    EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
            EXPECT_TRUE(reached); EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
            EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
        }
        // prePosIC retires equation numbers; restore this fixture's state layout.
        for(size_t n=0;n<3;++n) {
            f.parts[n]->iqX(7*n); f.parts[n]->iqE(7*n+3); f.frames[n]->parameterIndex(21+n);
        }
        // Check the consumer's assembled derivatives against the gear expression.
        const auto state=f.state(); const double h=1e-6;
        const std::array<FRowDsptr,4> gradients={c->pGpXI,c->pGpEI,c->pGpXJ,c->pGpEJ};
        const size_t widths[]={3,4,3,4},offsets[]={0,3,7,10};
        const auto reference=[&](FColDsptr q) {
            f.apply(q); auto r=independentIe(i,j),s=independentIe(j,i);
            return std::atan2(s->at(1),s->at(0))+(2.0/3)*std::atan2(r->at(1),r->at(0))-0.7;
        };
        for(size_t block=0;block<4;++block) for(size_t a=0;a<widths[block];++a) {
            auto p=state->copy(),m=state->copy(); p->at(offsets[block]+a)+=h; m->at(offsets[block]+a)-=h;
            EXPECT_NEAR(gradients[block]->at(a),(reference(p)-reference(m))/(2*h),3e-8);
        }
        struct Block {size_t a,b; FMatDsptr matrix;};
        const Block hessians[]={
            {0,0,c->ppGpXIpXI},{0,1,c->ppGpXIpEI},{1,1,c->ppGpEIpEI},{0,2,c->ppGpXIpXJ},
            {0,3,c->ppGpXIpEJ},{1,2,c->ppGpEIpXJ},{1,3,c->ppGpEIpEJ},{2,2,c->ppGpXJpXJ},
            {2,3,c->ppGpXJpEJ},{3,3,c->ppGpEJpEJ}};
        const double hh=2e-4;
        for(const auto& block : hessians) {
            for(size_t a=0;a<widths[block.a];++a) for(size_t b=0;b<widths[block.b];++b) {
                SCOPED_TRACE(::testing::Message()<<block.a<<","<<block.b<<":"<<a<<","<<b);
                const size_t qa=offsets[block.a]+a,qb=offsets[block.b]+b;
                auto pp=state->copy(),pm=state->copy(),mp=state->copy(),mm=state->copy();
                pp->at(qa)+=hh; pp->at(qb)+=hh; pm->at(qa)+=hh; pm->at(qb)-=hh;
                mp->at(qa)-=hh; mp->at(qb)+=hh; mm->at(qa)-=hh; mm->at(qb)-=hh;
                EXPECT_NEAR(block.matrix->at(a)->at(b),(reference(pp)-reference(pm)-reference(mp)+reference(mm))/(4*hh*hh),3e-6);
            }
        }
    }
}

TEST(IeDisplacement, ApprovedHierarchyFactoriesAndIndependentWorldComposition) {
    static_assert(std::is_base_of_v<KinematicVectorIeJe,DispIeJeIe>);
    static_assert(!std::is_base_of_v<DispIeJeKe,DispIeJeIe>);
    static_assert(std::is_base_of_v<DispIeqJeIeq,DispIeqJeqIeq>);
    static_assert(std::is_base_of_v<DispIeqJeqIeq,DispIeqtJeqIeqt>);
    static_assert(std::is_base_of_v<DispIeJeqIe,DispIetJeqIet>);
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"ieFixed")->endFrames->at(0);
    EXPECT_EQ(typeid(*DispIeJeIe::With(i,j)),typeid(DispIeqJeqIeq));
    EXPECT_EQ(typeid(*DispIeJeIe::With(i,fixed)),typeid(DispIeqJeIeq));
    EXPECT_EQ(typeid(*DispIeJeIe::With(fixed,j)),typeid(DispIeJeqIe));
    auto qt=EndFrameqt::With("ieQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("ieT"); t->setMarkerFrame(fixed->getMarkerFrame());
    EXPECT_EQ(typeid(*DispIeJeIe::With(qt,j)),typeid(DispIeqtJeqIeqt));
    EXPECT_EQ(typeid(*DispIeJeIe::With(t,j)),typeid(DispIetJeqIet));
    EXPECT_THROW(DispIeqJeIeq::With(i,j),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(i,qt),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(i,t),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(qt,fixed),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(fixed,fixed),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(f.frames[0],j),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(i,f.frames[1]),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(nullptr,j),SimulationStoppingError);
    auto c=DispCompiIeJeIe::With(i,j,0);
    auto v=std::dynamic_pointer_cast<DispIeJeIe>(c->dispIeJeIe); ASSERT_TRUE(v);
    auto xy=DistxyIeJe::With(i,j); c->owner=f.system.get(); xy->owner=f.system.get();
    c->useUniqueDispIeJeO(); c->useUniqueDispIeJeKe(); xy->useUniqueDispIeJeO(); xy->useUniqueDispIeJeKe();
    EXPECT_EQ(xy->dispIeJeIe,c->dispIeJeIe);
    EXPECT_EQ(f.system->dispIeJeOs->size(),1u); EXPECT_EQ(f.system->dispIeJeIes->size(),1u);
    EXPECT_TRUE(f.system->dispIeJeKes->empty()); EXPECT_EQ(v->owner,f.system.get());
    auto unattached=DispIeJeIe::With(i,j);
    EXPECT_EQ(f.system->useUniqueDispIeJeIe(unattached),v);
    f.system->initializeGlobally();
    systemLifecycle(v); xy->simUpdateAll();
    EXPECT_FALSE(v->getpVectorpEK()); EXPECT_FALSE(v->getppVectorpEKpEK());
    f.system->clear(); EXPECT_TRUE(f.system->dispIeJeIes->empty());
}

TEST(IeDisplacement, DirectGradientsAndHessiansMatchIndependentEndpointExpressions) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"ieDerivativeFixed")->endFrames->at(0);
    // A rotated stationary reference exercises projection without I coordinate blocks.
    auto fixedOrientation=EulerParameters<double>::With({0.2,-0.1,0.3,0.9});
    fixedOrientation->normalizeSelf(); fixedOrientation->calcABC();
    fixed->getMarkerFrame()->aApm=fixedOrientation->aA;
    for(auto pair : {std::pair{i,j},std::pair{i,fixed},std::pair{fixed,j}}) {
        for(size_t axis=0;axis<3;++axis) {
            auto c=DispCompiIeJeIe::With(pair.first,pair.second,axis);
            auto v=std::dynamic_pointer_cast<DispIeJeIe>(c->dispIeJeIe); ASSERT_TRUE(v);
            systemLifecycle(v,&Item::initializeGlobally);
            checkIeOrPlanarDerivatives(f,c,v,[&]() {return independentIe(pair.first,pair.second)->at(axis);});
        }
        auto xy=DistxyIeJe::With(pair.first,pair.second);
        systemLifecycle(xy->dispIeJeIe,&Item::initializeGlobally);
        checkIeOrPlanarDerivatives(f,xy,xy->dispIeJeIe,[&]() {auto r=independentIe(pair.first,pair.second); return std::hypot(r->at(0),r->at(1));});
    }
}

TEST(PlanarDistance, RotatingIProjectedSingularityAndRecovery) {
    DisplacementFixture f;
    for(size_t n=0;n<2;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto c=DistxyIeJe::With(i,j); EXPECT_THROW(c->value(),SimulationStoppingError);
    f.parts[1]->setqX(col({3,4,12})); systemLifecycle(c->dispIeJeIe); c->simUpdateAll();
    EXPECT_NEAR(c->value(),5,1e-12);
    EXPECT_NEAR(c->pvaluepXJ()->at(0),0.6,1e-12); EXPECT_NEAR(c->pvaluepXJ()->at(1),0.8,1e-12);
    EXPECT_NEAR(c->pvaluepXJ()->at(2),0,1e-12);
    const double root=std::sqrt(0.5);
    f.parts[0]->setqE(col({0,root,0,root})); systemLifecycle(c->dispIeJeIe); c->simUpdateAll();
    EXPECT_NEAR(c->value(),std::sqrt(160.0),1e-12);
    f.parts[0]->setqE(col({0,0,0,1})); f.parts[1]->setqX(col({0,0,12})); systemLifecycle(c->dispIeJeIe);
    EXPECT_THROW(c->simUpdateAll(),SimulationStoppingError);
    EXPECT_THROW(c->value(),SimulationStoppingError);
    EXPECT_THROW(c->pvaluepEI(),SimulationStoppingError);
    EXPECT_THROW(c->ppvaluepEIpEJ(),SimulationStoppingError);
    EXPECT_THROW(c->ppvalueptpt(),SimulationStoppingError);
    f.parts[1]->setqX(col({3,4,12})); systemLifecycle(c->dispIeJeIe); c->simUpdateAll();
    EXPECT_NEAR(c->value(),5,1e-12);
}

TEST(IeDisplacement, PrescribedTranslationRotationAndMixedPartials) {
    for(bool moving : {false,true}) {
        DisplacementFixture f;
        auto ground=marker(f.system->asmFrame,"iePrescribedGround");
        EndFrmsptr i=moving ? std::static_pointer_cast<EndFrame>(EndFrameqt::With("ieQT"))
                           : std::static_pointer_cast<EndFrame>(EndFramet::With("ieT"));
        i->setMarkerFrame(moving ? f.frames[0]->getMarkerFrame() : ground.get());
        auto zero=Constant::With(0);
        auto time=f.system->time;
        auto translation=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{Symbolic::times(time,time),zero,zero});
        auto angles=std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{time,zero,time});
        if(moving) {auto p=std::dynamic_pointer_cast<EndFrameqt>(i); p->rmemBlks=translation; p->eulerAnglesBlks=EulerAngles<Symsptr>::With(angles);}
        else {auto p=std::dynamic_pointer_cast<EndFramet>(i); p->rmemBlks=translation; p->eulerAnglesBlks=EulerAngles<Symsptr>::With(angles);}
        i->initializeLocally(); i->initializeGlobally();
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        const std::array<FMatDsptr(KinematicVectorIeJe::*)(),4> first={&KinematicVectorIeJe::getpVectorpXI,&KinematicVectorIeJe::getpVectorpEI,&KinematicVectorIeJe::getpVectorpXJ,&KinematicVectorIeJe::getpVectorpEJ};
        const std::array<FMatDsptr(KinematicVectorIeJe::*)(),4> mixed={&KinematicVectorIeJe::getppVectorpXIpt,&KinematicVectorIeJe::getppVectorpEIpt,&KinematicVectorIeJe::getppVectorpXJpt,&KinematicVectorIeJe::getppVectorpEJpt};
        const std::array<FRowDsptr(KinematicScalarIeJe::*)(),4> distanceFirst={&KinematicScalarIeJe::pvaluepXI,&KinematicScalarIeJe::pvaluepEI,&KinematicScalarIeJe::pvaluepXJ,&KinematicScalarIeJe::pvaluepEJ};
        const std::array<FRowDsptr(KinematicScalarIeJe::*)(),4> distanceMixed={&KinematicScalarIeJe::ppvaluepXIpt,&KinematicScalarIeJe::ppvaluepEIpt,&KinematicScalarIeJe::ppvaluepXJpt,&KinematicScalarIeJe::ppvaluepEJpt};
        auto v=DispIeJeIe::With(i,j); auto xy=DistxyIeJe::With(i,j); xy->dispIeJeIe=v;
        systemLifecycle(v,&Item::initializeGlobally);
        auto update=[&](double t) {f.system->mbdTimeValue(t); systemLifecycle(v); xy->simUpdateAll();};
        const double t=0.4,h=1e-5,hh=2e-4;
        update(t); const auto exact=v->getpVectorpt()->copy(),exact2=v->getppVectorptpt()->copy();
        const double d1=xy->pvaluept(),d2=xy->ppvalueptpt();
        update(t+h); auto plus=independentIe(i,j);
        update(t-h); auto minus=independentIe(i,j);
        for(size_t k=0;k<3;++k) EXPECT_NEAR(exact->at(k),(plus->at(k)-minus->at(k))/(2*h),3e-8);
        EXPECT_NEAR(d1,(std::hypot(plus->at(0),plus->at(1))-std::hypot(minus->at(0),minus->at(1)))/(2*h),3e-8);
        update(t+hh); plus=independentIe(i,j); update(t-hh); minus=independentIe(i,j); update(t); auto center=independentIe(i,j);
        for(size_t k=0;k<3;++k) EXPECT_NEAR(exact2->at(k),(plus->at(k)-2*center->at(k)+minus->at(k))/(hh*hh),3e-6);
        EXPECT_NEAR(d2,(std::hypot(plus->at(0),plus->at(1))-2*std::hypot(center->at(0),center->at(1))+std::hypot(minus->at(0),minus->at(1)))/(hh*hh),3e-6);
        for(size_t b=0;b<4;++b) {
            auto exactMixed=(v.get()->*mixed[b])();
            auto exactDistanceMixed=(xy.get()->*distanceMixed[b])();
            update(t+h); auto p=(v.get()->*first[b])(); auto dp=(xy.get()->*distanceFirst[b])();
            update(t-h); auto m=(v.get()->*first[b])(); auto dm=(xy.get()->*distanceFirst[b])();
            if(exactMixed) for(size_t k=0;k<3;++k) for(size_t q=0;q<exactMixed->ncol();++q)
                EXPECT_NEAR(exactMixed->at(k)->at(q),(p->at(k)->at(q)-m->at(k)->at(q))/(2*h),4e-8);
            else {EXPECT_FALSE(p); EXPECT_FALSE(m);}
            if(exactDistanceMixed) for(size_t q=0;q<exactDistanceMixed->size();++q)
                EXPECT_NEAR(exactDistanceMixed->at(q),(dp->at(q)-dm->at(q))/(2*h),4e-8);
            else {EXPECT_FALSE(dp); EXPECT_FALSE(dm);}
            update(t);
        }
        // Prescribed coordinate Hessians also include I's moving endpoint and changing basis.
        auto component=DispCompiIeJeIe::With(i,j,0); component->dispIeJeIe=v;
        checkIeOrPlanarDerivatives(f,component,v,[&]() {return independentIe(i,j)->at(0);});
        checkIeOrPlanarDerivatives(f,xy,v,[&]() {auto r=independentIe(i,j); return std::hypot(r->at(0),r->at(1));});
    }
}

TEST(IeDisplacement, SharedBodyQueriesSumEndpointAndReferenceContributions) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto support=marker(f.parts[0]->partFrame,"ieShared"); support->rpmp=col({0.8,0.4,-0.3});
    auto j=support->endFrames->at(0);
    f.parts[0]->initializeLocally(); f.parts[0]->initializeGlobally(); f.parts[0]->postPosICIteration();
    auto xy=DistxyIeJe::With(i,j); systemLifecycle(xy->dispIeJeIe); xy->simUpdateAll();
    auto state=f.state(); const double h=1e-6;
    auto dx=xy->pvaluepX(f.parts[0]->partFrame.get()),de=xy->pvaluepE(f.parts[0]->partFrame.get());
    EXPECT_NEAR(dx->maxMagnitude(),0,1e-12);
    EXPECT_FALSE(xy->pvaluepE(f.parts[1]->partFrame.get()));
    for(size_t q=0;q<7;++q) {
        auto plus=state->copy(),minus=state->copy(); plus->at(q)+=h; minus->at(q)-=h;
        f.apply(plus); auto p=independentIe(i,j); f.apply(minus); auto m=independentIe(i,j);
        const double numerical=(std::hypot(p->at(0),p->at(1))-std::hypot(m->at(0),m->at(1)))/(2*h);
        EXPECT_NEAR(q<3 ? dx->at(q) : de->at(q-3),numerical,3e-8);
    }
}

TEST(IeDisplacement, BothSystemTraversalsScheduleSharedWorldAndIeExactlyOnce) {
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqJeqO>>(i,j);
        auto local=std::make_shared<CountedWorldDisplacement<DispIeqJeqIeq>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        local->initialize(); local->owner=f.system.get(); f.system->useUniqueDispIeJeIe(local);
        auto c=DistxyIeJe::With(i,j); c->owner=f.system.get(); c->useUniqueDispIeJeO(); c->useUniqueDispIeJeKe(); c->initializeLocally();
        auto x=DispCompiIeJeIe::With(i,j,0); x->owner=f.system.get(); x->useUniqueDispIeJeO(); x->useUniqueDispIeJeKe();
        ASSERT_EQ(c->dispIeJeIe,local); ASSERT_EQ(x->dispIeJeIe,local); ASSERT_EQ(local->dispIeJeO,world);
        auto consumer=JointIJ::With(); f.system->addJoint(consumer); f.system->initializeGlobally();
        EXPECT_EQ(world->initializations,1u); EXPECT_EQ(local->initializations,1u);
        const std::array<void(Item::*)(),6> phases={&Item::postInput,&Item::postPosICIteration,&Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for(size_t n=0;n<phases.size();++n) {
            f.parts[0]->setqE(col({0.1+0.02*n,-0.2,0.3,0.9})); f.parts[1]->setqX(col({2+double(n),1,3}));
            world->updates=world->calculations=local->updates=local->calculations=0;
            bool reached=false;
            const auto dispatch=[&](auto item) {
                if(item.get()==local.get()) EXPECT_EQ(world->updates,1u);
                (item.get()->*phases[n])();
                if(item==consumer) {
                    reached=true; (c.get()->*phases[n])();
                    auto expected=independentIe(i,j);
                    EXPECT_NEAR(c->value(),std::hypot(expected->at(0),expected->at(1)),1e-12);
                    EXPECT_NEAR(x->value(),expected->at(0),1e-12);
                    EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
            EXPECT_TRUE(reached); EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
            EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
        }
    }
}

TEST(PlanarDistance, ExistingSquaredConstraintUsesIeAndRemainsRegularOnAxis) {
    DisplacementFixture f;
    for(size_t n=0;n<2;++n) {
        f.parts[n]->setqE(col({0,0,0,1})); f.parts[n]->setqX(col({0,0,0}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
    }
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0),j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto constraint=DistancexyConstraintIeJe::With(i,j); constraint->aConstant=2;
    auto joint=JointIJ::With(); f.system->addJoint(joint); joint->addConstraint(constraint);
    auto xy=DistxyIeJe::With(i,j); xy->owner=f.system.get(); xy->useUniqueDispIeJeO(); xy->useUniqueDispIeJeKe();
    EXPECT_EQ(constraint->xIeJeIe->dispIeJeIe,xy->dispIeJeIe);
    EXPECT_EQ(constraint->yIeJeIe->dispIeJeIe,xy->dispIeJeIe);
    f.system->initializeLocally(); f.system->initializeGlobally();
    for(double x : {3.0,0.0}) {
        f.parts[1]->setqX(col({x,0,10}));
        for(auto phase : {&Item::postInput,&Item::postPosICIteration,&Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput}) {
            f.system->partsJointsMotionsLimitsDo([&](auto item) {(item.get()->*phase)();});
            EXPECT_NEAR(constraint->aG,x*x-4,1e-12);
            for(size_t a=0;a<3;++a) {
                EXPECT_NEAR(constraint->pGpXJ->at(a),a==0 ? 2*x : 0,1e-12);
                for(size_t b=0;b<3;++b)
                    EXPECT_NEAR(constraint->ppGpXJpXJ->at(a)->at(b),a==b && a<2 ? 2 : 0,1e-12);
            }
        }
        if(x==0) EXPECT_THROW(xy->simUpdateAll(),SimulationStoppingError);
        else {xy->simUpdateAll(); EXPECT_NEAR(xy->value(),3,1e-12);}
    }
}

TEST(ParameterizedIeDisplacement, FactoriesParentContractsAndAnalyticContactAxes) {
    static_assert(std::is_base_of_v<DispIeqJeqIeq,DispIeqsJeqsIeqs>);
    static_assert(std::is_base_of_v<DispIeJeqIe,DispIesJeqsIes>);
    static_assert(!std::is_base_of_v<DispIeJeKe,DispIeqsJeqsIeqs>);
    Roller r;
    r.part->setqX(col({0,0,0})); r.roller->setParameters({0});
    r.track->getMarkerFrame()->rpmp=col({4,2,0}); r.initialize();
    r.part->iqX(0); r.part->iqE(3); r.system->numberContactParameters(7);
    auto moving=DispIeqsJesIeqs::With(r.roller,r.track);
    auto stationary=DispIesJeqsIes::With(r.track,r.roller);
    EXPECT_EQ(typeid(*DispIeJeIe::With(r.roller,r.track)),typeid(DispIeqsJesIeqs));
    EXPECT_EQ(typeid(*DispIeJeIe::With(r.track,r.roller)),typeid(DispIesJeqsIes));
    EXPECT_THROW(DispIesJeqsIes::With(r.roller,r.track),SimulationStoppingError);
    EXPECT_THROW(DispIeqsJeqsIeqs::With(r.track,r.roller),SimulationStoppingError);
    systemLifecycle(moving,&Item::useEquationNumbers); systemLifecycle(stationary,&Item::useEquationNumbers);
    EXPECT_NEAR(moving->getVector()->at(0),2,1e-12);
    EXPECT_NEAR(moving->getVector()->at(1),0,1e-12);
    EXPECT_NEAR(moving->getVector()->at(2),3,1e-12);
    EXPECT_EQ(moving->coordinateIndices().size(),9u);
    EXPECT_EQ(stationary->coordinateIndices().size(),9u);
    std::shared_ptr<DispIeqJeIeq> parentMoving=moving;
    std::shared_ptr<DispIeJeqIe> parentStationary=stationary;
    EXPECT_FALSE(parentMoving->getpVectorpEJ()); EXPECT_FALSE(parentStationary->getpVectorpEI());
    EXPECT_FALSE(parentMoving->getpVectorpEK()); EXPECT_FALSE(parentStationary->getppVectorpEKpEK());
    parentMoving->calcpVectorpXI(); parentMoving->calcpVectorpEI(); parentMoving->calcppVectorpXIpEI();
    parentMoving->calcppVectorpEIpEI();
    parentStationary->calcpVectorpXJ(); parentStationary->calcpVectorpEJ(); parentStationary->calcppVectorpEJpEJ();
    EXPECT_NEAR(parentMoving->getppCompipEIpEI(0)->at(2)->at(2),
                moving->component(0).hessian[5][5],1e-12);
    EXPECT_TRUE(moving->getpVectorpSI()); EXPECT_TRUE(moving->getpVectorpSJ());
    EXPECT_DOUBLE_EQ(parentMoving->getpVectorpt()->length(),0);
    EXPECT_DOUBLE_EQ(parentStationary->getppVectorptpt()->length(),0);
}

TEST(ParameterizedIeDisplacement, CurveAndSurfaceBodyParameterGradientsAndHessians) {
    DisplacementFixture f;
    auto support=marker(f.system->asmFrame,"parameterizedIeGround");
    auto ground=EndFrames::With(support,std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
    ground->parameterIndex(24); f.stateSize=25;
    f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
    auto surface=EndFrames::With(marker(f.parts[2]->partFrame,"parameterizedIeSurface"),std::make_shared<SaddleGeometry>(),{0.2,-0.3});
    surface->parameterIndex(25); f.stateSize=27;
    f.parts[2]->initializeLocally(); f.parts[2]->initializeGlobally();
    auto moving=DispIeqsJeqsIeqs::With(f.frames[0],f.frames[1]);
    auto groundJ=DispIeqsJesIeqs::With(f.frames[0],ground);
    auto groundI=DispIesJeqsIes::With(ground,f.frames[1]);
    auto surfaceI=DispIeqsJeqsIeqs::With(surface,f.frames[1]);
    auto surfaceJ=DispIesJeqsIes::With(ground,surface);
    checkDisplacementDerivatives(f,moving); checkDisplacementDerivatives(f,groundJ);
    checkDisplacementDerivatives(f,groundI); checkDisplacementDerivatives(f,surfaceI); checkDisplacementDerivatives(f,surfaceJ);
    EXPECT_EQ(surfaceI->getpVectorpSI()->ncol(),2u); EXPECT_EQ(surfaceJ->getpVectorpSJ()->ncol(),2u);
    EXPECT_EQ(surfaceI->secondDerivative(DisplacementCoordinate::SI,DisplacementCoordinate::SJ)->nrow(),2u);
    EXPECT_FALSE(surfaceI->firstDerivative(DisplacementCoordinate::SK));
    EXPECT_EQ(moving->coordinateIndices().size(),16u); // I's reference role adds no columns.
    for(const auto& v : {std::static_pointer_cast<DispIeJeIe>(moving),std::static_pointer_cast<DispIeJeIe>(groundI)}) {
        systemLifecycle(v);
        auto world=v->eFrmJ->rOeO->minusFullColumn(v->eFrmI->rOeO);
        for(size_t axis=0;axis<3;++axis) {
            auto direction=v->eFrmI->aAjOe(axis); direction=direction->times(1/direction->length());
            EXPECT_NEAR(v->getVector()->at(axis),direction->dot(world),1e-12);
        }
    }
    // Coordinate contractions contain endpoint/reference-I motion once.
    systemLifecycle(moving); const auto state=f.state(); const auto rates=moving->coordinateRates();
    const auto acceleration=moving->coordinateAccelerations(); const auto columns=moving->coordinateIndices();
    const auto components=std::array{moving->component(0),moving->component(1),moving->component(2)};
    auto forward=state->copy(),backward=state->copy(); const double dt=1e-4;
    for(size_t a=0;a<columns.size();++a) {
        forward->at(columns[a])+=dt*rates[a]+0.5*dt*dt*acceleration[a];
        backward->at(columns[a])+=-dt*rates[a]+0.5*dt*dt*acceleration[a];
    }
    f.apply(forward); systemLifecycle(moving); auto vp=moving->getVector()->copy();
    f.apply(backward); systemLifecycle(moving); auto vm=moving->getVector()->copy();
    f.apply(state); systemLifecycle(moving);
    for(size_t k=0;k<3;++k) {
        double velocity=0,second=0;
        for(size_t a=0;a<columns.size();++a) {
            velocity+=components[k].gradient[a]*rates[a]; second+=components[k].gradient[a]*acceleration[a];
            for(size_t b=0;b<columns.size();++b) second+=rates[a]*components[k].hessian[a][b]*rates[b];
        }
        EXPECT_NEAR(velocity,(vp->at(k)-vm->at(k))/(2*dt),2e-6);
        EXPECT_NEAR(second,(vp->at(k)-2*moving->getVector()->at(k)+vm->at(k))/(dt*dt),2e-6);
    }
}

TEST(ParameterizedIeDisplacement, RejectsMixedSupportsCrossSystemAndSharedBodyFrames) {
    DisplacementFixture f;
    auto ordinary=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    EXPECT_THROW(DispIeJeIe::With(ordinary,f.frames[1]),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(f.frames[0],ordinary),SimulationStoppingError);
    EXPECT_THROW(DispIeJeIe::With(f.frames[0],f.frames[0]),SimulationStoppingError);
    auto shared=EndFrames::With(marker(f.parts[0]->partFrame,"parameterizedIeShared"),std::make_shared<CircleContactGeometry>(1),{0.3});
    EXPECT_THROW(DispIeJeIe::With(shared,f.frames[0]),SimulationStoppingError);
    DisplacementFixture other;
    EXPECT_THROW(DispIeJeIe::With(f.frames[0],other.frames[1]),SimulationStoppingError);
    auto invalid=std::make_shared<DispIesJeqsIes>(f.frames[0],f.frames[1]);
    EXPECT_THROW(invalid->initialize(),SimulationStoppingError);
    EXPECT_THROW(DistxyIeJe::With(f.frames[0],f.frames[1]),SimulationStoppingError);
}

TEST(ParameterizedIeDisplacement, NumberingChangesSharingAndBothSystemSchedules) {
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        auto i=f.frames[0],j=f.frames[1];
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqsJeqsO>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        auto local=std::make_shared<CountedWorldDisplacement<DispIeqsJeqsIeqs>>(i,j);
        local->initialize(); f.system->useUniqueDispIeJeIe(local);
        auto x=DispCompiIeJeIe::With(i,j,0),y=DispCompiIeJeIe::With(i,j,1);
        for(auto c : {x,y}) {c->owner=f.system.get(); c->useUniqueDispIeJeO(); c->useUniqueDispIeJeKe(); c->initializeLocally();}
        ASSERT_EQ(x->dispIeJeIe,local); ASSERT_EQ(y->dispIeJeIe,local);
        EXPECT_TRUE(f.system->dispIeJeKes->empty()); EXPECT_EQ(local->dispIeJeO,world);
        auto consumer=JointIJ::With(); f.system->addJoint(consumer); f.system->initializeGlobally();
        EXPECT_EQ(world->initializations,1u); EXPECT_EQ(local->initializations,1u);
        const std::array<void(Item::*)(),7> phases={&Item::postInput,&Item::postPosICIteration,&Item::useEquationNumbers,
            &Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for(size_t phase=0;phase<phases.size();++phase) {
            i->setParameters({0.3+0.08*phase}); j->setParameters({-0.2+0.03*phase});
            f.parts[1]->setqX(col({2+double(phase),1,3}));
            world->updates=world->calculations=local->updates=local->calculations=0;
            bool reached=false;
            const auto dispatch=[&](auto item) {
                if(item.get()==local.get()) EXPECT_EQ(world->updates,1u);
                (item.get()->*phases[phase])();
                if(item==consumer) {
                    reached=true;
                    auto delta=j->rOeO->minusFullColumn(i->rOeO);
                    auto tangent=i->aAjOe(0); tangent=tangent->times(1/tangent->length());
                    EXPECT_NEAR(x->value(),tangent->dot(delta),1e-12);
                    EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
            EXPECT_TRUE(reached); EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
            EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
        }
        i->parameterIndex(24); j->parameterIndex(25);
        f.system->partsJointsMotionsLimitsDo([](auto item) {item->useEquationNumbers();});
        EXPECT_EQ(local->coordinateIndices().size(),16u);
        EXPECT_NE(std::find(local->coordinateIndices().begin(),local->coordinateIndices().end(),24),local->coordinateIndices().end());
        i->parameterIndex(SIZE_MAX); f.system->partsJointsMotionsLimitsDo([](auto item) {item->useEquationNumbers();});
        EXPECT_THROW(local->getpVectorpSI(),SimulationStoppingError);
        EXPECT_TRUE(std::isfinite(x->value()));
        i->parameterIndex(24); f.system->partsJointsMotionsLimitsDo([](auto item) {item->useEquationNumbers();});
        EXPECT_EQ(local->getpVectorpSI()->ncol(),1u);
    }
}

TEST(ParameterizedIeDisplacement, StationaryJSubtypeFactoryDerivativesAndScheduledLifetime) {
    static_assert(std::is_base_of_v<DispIeqJeIeq,DispIeqsJesIeqs>);
    static_assert(!std::is_base_of_v<DispIeqJeqIeq,DispIeqsJesIeqs>);
    for(bool withForces : {false,true}) {
        DisplacementFixture f;
        auto i=f.frames[0];
        auto ground=EndFrames::With(marker(f.system->asmFrame,"ieStationaryJSurface"),
            std::make_shared<SaddleGeometry>(),{0.25,-0.2});
        ground->parameterIndex(24); f.stateSize=26;
        f.system->asmFrame->initializeLocally(); f.system->asmFrame->initializeGlobally();
        auto direct=DispIeqsJesIeqs::With(i,ground);
        EXPECT_EQ(typeid(*DispIeJeIe::With(i,ground)),typeid(DispIeqsJesIeqs));
        EXPECT_EQ(typeid(*DispIeJeIe::With(i,f.frames[1])),typeid(DispIeqsJeqsIeqs));
        EXPECT_THROW(DispIeqsJeqsIeqs::With(i,ground),SimulationStoppingError);
        EXPECT_THROW(DispIeqsJesIeqs::With(i,f.frames[1]),SimulationStoppingError);
        auto invalid=std::make_shared<DispIeqsJesIeqs>(i,f.frames[1]);
        EXPECT_THROW(invalid->initialize(),SimulationStoppingError);
        auto invalidBoth=std::make_shared<DispIeqsJeqsIeqs>(i,ground);
        EXPECT_THROW(invalidBoth->initialize(),SimulationStoppingError);
        auto ordinary=i->getMarkerFrame()->endFrames->at(0);
        EXPECT_THROW(DispIeqsJesIeqs::With(ordinary,ground),SimulationStoppingError);
        if(!withForces) {
            checkDisplacementDerivatives(f,direct);
            EXPECT_EQ(direct->getpVectorpSJ()->ncol(),2u);
            EXPECT_EQ(direct->secondDerivative(DisplacementCoordinate::SI,DisplacementCoordinate::SJ)->ncol(),2u);
            DisplacementFixture other;
            auto foreign=EndFrames::With(marker(other.system->asmFrame,"foreignStationaryJ"),
                std::make_shared<CircleContactGeometry>(1),{0.2});
            EXPECT_THROW(DispIeqsJesIeqs::With(i,foreign),SimulationStoppingError);
        }
        std::shared_ptr<DispIeqJeIeq> parent=direct;
        systemLifecycle(parent,&Item::useEquationNumbers);
        parent->calcpVectorpXI(); parent->calcpVectorpEI(); parent->calcppVectorpXIpEI(); parent->calcppVectorpEIpEI();
        EXPECT_FALSE(parent->getpVectorpXJ()); EXPECT_FALSE(parent->getpVectorpEJ());
        EXPECT_FALSE(parent->getppVectorpEIpXJ()); EXPECT_FALSE(parent->getppVectorpEIpEJ());
        EXPECT_FALSE(parent->getppVectorpXJpXJ()); EXPECT_FALSE(parent->getppVectorpXJpEJ()); EXPECT_FALSE(parent->getppVectorpEJpEJ());
        EXPECT_FALSE(parent->getpVectorpEK()); EXPECT_FALSE(parent->getppVectorpXJpt());
        EXPECT_DOUBLE_EQ(parent->getppVectorpEIpt()->maxMagnitude(),0);
        EXPECT_DOUBLE_EQ(parent->getpVectorpt()->length(),0);
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqsJeqsO>>(i,ground);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        auto local=std::make_shared<CountedWorldDisplacement<DispIeqsJesIeqs>>(i,ground);
        local->initialize(); f.system->useUniqueDispIeJeIe(local);
        auto x=DispCompiIeJeIe::With(i,ground,0),y=DispCompiIeJeIe::With(i,ground,1);
        for(auto c : {x,y}) { c->owner=f.system.get(); c->useUniqueDispIeJeO(); c->useUniqueDispIeJeKe(); c->initializeLocally(); }
        ASSERT_EQ(x->dispIeJeIe,local); ASSERT_EQ(y->dispIeJeIe,local); ASSERT_EQ(local->dispIeJeO,world);
        EXPECT_TRUE(f.system->dispIeJeKes->empty()); EXPECT_EQ(local->owner,f.system.get());
        auto consumer=JointIJ::With(); f.system->addJoint(consumer); f.system->initializeGlobally();
        EXPECT_EQ(world->initializations,1u); EXPECT_EQ(local->initializations,1u);
        const std::array<void(Item::*)(),7> phases={&Item::postInput,&Item::postPosICIteration,&Item::useEquationNumbers,
            &Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for(size_t p=0;p<phases.size();++p) {
            i->setParameters({0.4+0.03*p}); ground->setParameters({0.2+0.02*p,-0.3+0.01*p});
            f.parts[0]->setqX(col({0.2*double(p),-0.4,0.3}));
            world->updates=world->calculations=local->updates=local->calculations=0;
            bool reached=false;
            const auto dispatch=[&](auto item) {
                if(item.get()==local.get()) EXPECT_EQ(world->updates,1u);
                (item.get()->*phases[p])();
                if(item==consumer) {
                    reached=true;
                    auto delta=ground->rOeO->minusFullColumn(i->rOeO);
                    auto axis=i->aAjOe(0); axis=axis->times(1/axis->length());
                    EXPECT_NEAR(x->value(),axis->dot(delta),1e-12);
                    EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
                }
            };
            if(withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
            else f.system->partsJointsMotionsLimitsDo(dispatch);
            EXPECT_TRUE(reached); EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
            EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
        }
        ground->parameterIndex(26); f.system->partsJointsMotionsLimitsDo([](auto item) {item->useEquationNumbers();});
        EXPECT_EQ(local->coordinateIndices().size(),10u);
        EXPECT_NE(std::find(local->coordinateIndices().begin(),local->coordinateIndices().end(),27),local->coordinateIndices().end());
        ground->parameterIndex(SIZE_MAX); f.system->partsJointsMotionsLimitsDo([](auto item) {item->useEquationNumbers();});
        EXPECT_THROW(local->getpVectorpSJ(),SimulationStoppingError);
        EXPECT_TRUE(std::isfinite(x->value()));
        ground->parameterIndex(24); f.system->partsJointsMotionsLimitsDo([](auto item) {item->useEquationNumbers();});
        EXPECT_EQ(local->getpVectorpSJ()->ncol(),2u);
    }
}

TEST(TranslationConstraintContract, OrdinaryFactoryAssemblesIndependentExpression) {
    DisplacementFixture f;
    auto i = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed = marker(f.system->asmFrame,"translationGround")->endFrames->at(0);
    auto same = marker(f.parts[0]->partFrame,"translationSameBody")->endFrames->at(0);
    auto rotation = EulerParameters<double>::With({0.2,-0.1,0.3,0.9});
    rotation->normalizeSelf(); rotation->calcABC(); fixed->getMarkerFrame()->aApm = rotation->aA;
    fixed->getMarkerFrame()->initializeLocally(); same->getMarkerFrame()->initializeLocally();
    for (const auto& [a,b] : {std::pair{i,j},std::pair{i,fixed},std::pair{fixed,j},std::pair{i,same}}) {
        for (size_t axis = 0; axis < 3; ++axis) {
            SCOPED_TRACE(::testing::Message()<<a->has_qX()<<","<<b->has_qX()<<":"<<axis);
            auto base = TranslationConstraintIeJe::With(a,b,axis);
            EXPECT_EQ(typeid(*base),typeid(TranslationConstraintIeJe));
            EXPECT_EQ(base->type(),displacement);
            checkTranslationConstraint(f,base);
        }
    }
    EXPECT_THROW(TranslationConstraintIeJe::With(fixed,fixed,0),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(i,j,3),SimulationStoppingError);
    EXPECT_THROW(TranslationConstraintIeJe::With(nullptr,j,0),SimulationStoppingError);
}

namespace {
    EndFrmsptr prescribedTranslationFrame(DisplacementFixture& f, bool moving, bool rotating = true) {
        EndFrmsptr i = moving ? std::static_pointer_cast<EndFrame>(EndFrameqt::With("translationQT"))
                             : std::static_pointer_cast<EndFrame>(EndFramet::With("translationT"));
        i->setMarkerFrame(moving ? f.frames[0]->getMarkerFrame()
                                : marker(f.system->asmFrame,"translationTimeGround").get());
        auto zero = Constant::With(0);
        auto time = f.system->time;
        auto translation = std::make_shared<FullColumn<Symsptr>>(
            std::initializer_list<Symsptr>{Symbolic::times(time,time),zero,zero});
        Symsptr angle = zero;
        if (rotating) angle = time;
        auto angles = std::make_shared<FullColumn<Symsptr>>(
            std::initializer_list<Symsptr>{angle,zero,angle});
        if (moving) {
            auto frame = std::dynamic_pointer_cast<EndFrameqt>(i);
            frame->rmemBlks = translation; frame->eulerAnglesBlks = EulerAngles<Symsptr>::With(angles);
        } else {
            auto frame = std::dynamic_pointer_cast<EndFramet>(i);
            frame->rmemBlks = translation; frame->eulerAnglesBlks = EulerAngles<Symsptr>::With(angles);
        }
        i->initializeLocally(); i->initializeGlobally();
        i->getMarkerFrame()->addEndFrame(i);
        return i;
    }
}

TEST(DirectionCosineConstraintContract, PrescribedForcingAndAssemblyAllAxes) {
    for (bool moving : {false,true}) for (bool sharedBody : {false,true}) {
        DisplacementFixture f;
        auto i = prescribedTranslationFrame(f,moving);
        auto j = f.frames[sharedBody && moving ? 0 : 1]->getMarkerFrame()->endFrames->at(0);
        for (size_t axisI = 0; axisI < 3; ++axisI) for (size_t axisJ = 0; axisJ < 3; ++axisJ) {
            auto c = DirectionCosineConstraintIeJe::With(i,j,axisI,axisJ);
            c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
            systemLifecycle(c,&Item::postInput); c->iG = 24; c->useEquationNumbers();
            c->setConstant(0.17);
            auto essentialGroup = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
            auto perpendicularGroup = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
            c->fillEssenConstraints(essentialGroup); c->fillPerpenConstraints(perpendicularGroup);
            ASSERT_EQ(essentialGroup->size(),1u); EXPECT_TRUE(perpendicularGroup->empty());
            const auto state = f.state();
            const auto reference = [&](double timeValue, FColDsptr q) {
                f.system->mbdTimeValue(timeValue); f.apply(q); systemLifecycle(c);
                return i->aAjOe(axisI)->dot(j->aAjOe(axisJ))-0.17;
            };
            for (double t : {0.0,0.4,0.9}) {
                SCOPED_TRACE(::testing::Message()<<moving<<":"<<sharedBody<<":"<<axisI<<":"<<axisJ<<":"<<t);
                const double center = reference(t,state);
                EXPECT_NEAR(c->aG,center,1e-12);
                c->lam = 2.3;
                auto kine = std::make_shared<SparseMatrix<double>>(25,25);
                c->fillPosKineJacob(kine);
                auto jacobian = std::make_shared<SparseMatrix<double>>(25,25);
                c->fillPosICJacob(jacobian);
                const auto residual = [&]() {
                    auto result = FullColumn<double>::With(25,0);
                    c->fillPosICError(result); return result;
                };
                for (size_t a = 0; a < f.stateSize; ++a) {
                    auto plus = state->copy(), minus = state->copy();
                    plus->at(a) += 1e-6; minus->at(a) -= 1e-6;
                    const auto vp = reference(t,plus); const auto rp = residual();
                    const auto vm = reference(t,minus); const auto rm = residual();
                    EXPECT_NEAR(entry(kine,24,a),(vp-vm)/(2e-6),8e-8);
                    for (size_t b = 0; b < 25; ++b)
                        EXPECT_NEAR(entry(jacobian,b,a),(rp->at(b)-rm->at(b))/(2e-6),8e-7);
                    EXPECT_NEAR(entry(jacobian,a,24),entry(kine,24,a),1e-12);
                }
                reference(t,state); systemLifecycle(c,&Item::preVelIC);
                auto velocity = FullColumn<double>::With(25,0.61); c->fillVelICError(velocity);
                EXPECT_NEAR(velocity->at(24),0.61-
                    (reference(t+1e-5,state)-reference(t-1e-5,state))/(2e-5),4e-8);
                for (size_t a = 0; a < 24; ++a) EXPECT_DOUBLE_EQ(velocity->at(a),0.61);
                // Separate I/J rates as well as simultaneous rates expose missing mixed-time terms.
                for (int rateCase = 0; rateCase < 3; ++rateCase) {
                    reference(t,state); systemLifecycle(c,&Item::preAccIC);
                    auto rates = FullColumn<double>::With(f.stateSize,0);
                    auto accelerations = FullColumn<double>::With(f.stateSize,0);
                    for (auto part : f.parts) {
                        auto pf = part->partFrame;
                        const bool active = rateCase == 0 ||
                            (rateCase == 1 && pf.get() == i->getPartFrame()) ||
                            (rateCase == 2 && pf.get() == j->getPartFrame());
                        if (active) for (size_t a = pf->iqE(); a < pf->iqE()+4; ++a) {
                            rates->at(a) = 0.07+0.013*a;
                            accelerations->at(a) = -0.08+0.009*a;
                        }
                        part->setqsudot(rates);
                        pf->qEddotState = FullColumn<double>::With(4,0);
                        for (size_t a = 0; a < 4; ++a) pf->qEddotState->at(a) = accelerations->at(pf->iqE()+a);
                    }
                    c->lam = 2.3;
                    auto acceleration = FullColumn<double>::With(25,0); c->fillAccICIterError(acceleration);
                    const double dt = 2e-4;
                    auto forward = state->copy(), backward = state->copy();
                    for (size_t a = 0; a < f.stateSize; ++a) {
                        forward->at(a) += dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                        backward->at(a) += -dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                        EXPECT_NEAR(acceleration->at(a),2.3*entry(kine,24,a),1e-12);
                    }
                    EXPECT_NEAR(acceleration->at(24),
                        (reference(t+dt,forward)-2*center+reference(t-dt,backward))/(dt*dt),5e-6);
                }
                reference(t,state);
            }
        }
    }
}

TEST(DirectionCosineConstraintContract, EssentialAtZeroTimeRateAndRejectsUnsupportedFrames) {
    for (bool moving : {false,true}) {
        DisplacementFixture f;
        auto i = prescribedTranslationFrame(f,moving);
        auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto zero = Constant::With(0);
        auto angles = std::make_shared<FullColumn<Symsptr>>(std::initializer_list<Symsptr>{
            zero,zero,Symbolic::times(f.system->time,f.system->time)});
        if (moving) std::static_pointer_cast<EndFrameqt>(i)->eulerAnglesBlks = EulerAngles<Symsptr>::With(angles);
        else std::static_pointer_cast<EndFramet>(i)->eulerAnglesBlks = EulerAngles<Symsptr>::With(angles);
        i->initializeGlobally();
        for (auto part : f.parts) { part->setqE(col({0,0,0,1})); part->setqsudot(FullColumn<double>::With(24,0)); }
        f.system->mbdTimeValue(0);
        auto c = DirectionCosineConstraintIeJe::With(i,j,0,1);
        c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
        systemLifecycle(c,&Item::postInput); c->iG = 24; c->useEquationNumbers();
        systemLifecycle(c,&Item::preVelIC);
        auto velocity = FullColumn<double>::With(25,0); c->fillVelICError(velocity);
        EXPECT_DOUBLE_EQ(velocity->maxMagnitude(),0); EXPECT_EQ(c->type(),essential);
        systemLifecycle(c,&Item::preAccIC);
        auto acceleration = FullColumn<double>::With(25,0); c->fillAccICIterError(acceleration);
        // G(t)=sin(t^2), so G_t(0)=0 while G_tt(0)=2.
        EXPECT_NEAR(acceleration->at(24),2,1e-12);
        auto fixed = marker(f.system->asmFrame,"cosineUnsupported")->endFrames->at(0);
        for (const auto& [a,b] : {std::pair{j,i},std::pair{i,i},std::pair{i,fixed},std::pair{i,f.frames[0]}}) {
            EXPECT_THROW(DirectionCosineConstraintIeJe::With(a,b,0,0),SimulationStoppingError);
            DirectionCosineConstraintIeJe direct(a,b,0,0);
            EXPECT_THROW(direct.initialize(),SimulationStoppingError);
        }
    }
}

TEST(TranslationConstraintContract, PrescribedFactoryRetainsTimeTermsAndClassification) {
    for (bool moving : {false,true}) {
        DisplacementFixture f;
        auto i = prescribedTranslationFrame(f,moving);
        auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        for (size_t axis = 0; axis < 3; ++axis) {
            auto c = TranslationConstraintIeJe::With(i,j,axis);
            EXPECT_EQ(typeid(*c),typeid(TranslationConstraintIeJe));
            c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
            systemLifecycle(c,&Item::postInput); c->iG = 24;
            systemLifecycle(c,&Item::useEquationNumbers);
            c->setConstant(0.17);
            auto essentialConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
            auto displacementConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
            c->fillEssenConstraints(essentialConstraints); c->fillDispConstraints(displacementConstraints);
            ASSERT_EQ(essentialConstraints->size(),1u); EXPECT_EQ(essentialConstraints->front(),c);
            EXPECT_TRUE(displacementConstraints->empty());
            const auto state = f.state();
            const auto reference = [&](double timeValue, FColDsptr q) {
                f.system->mbdTimeValue(timeValue); f.apply(q); systemLifecycle(c);
                return independentIe(i,j)->at(axis)-0.17;
            };
            for (double t : {0.0,0.4,0.9}) {
                SCOPED_TRACE(::testing::Message()<<moving<<":"<<axis<<":"<<t<<":"<<typeid(*c).name());
                EXPECT_EQ(c->type(),essential);
                const double center = reference(t,state);
                EXPECT_NEAR(c->aG,center,1e-12);
                auto kine = std::make_shared<SparseMatrix<double>>(25,25);
                c->fillPosKineJacob(kine);
                const double h = 1e-6;
                for (size_t a = 0; a < f.stateSize; ++a) {
                    auto plus = state->copy(), minus = state->copy();
                    plus->at(a) += h; minus->at(a) -= h;
                    EXPECT_NEAR(entry(kine,24,a),
                        (reference(t,plus)-reference(t,minus))/(2*h),5e-8);
                }
                reference(t,state); systemLifecycle(c,&Item::preVelIC);
                auto velocity = FullColumn<double>::With(25,0.61); c->fillVelICError(velocity);
                const double ht = 1e-5;
                EXPECT_NEAR(velocity->at(24),0.61-
                    (reference(t+ht,state)-reference(t-ht,state))/(2*ht),4e-8);
                for (size_t a = 0; a < 24; ++a) EXPECT_DOUBLE_EQ(velocity->at(a),0.61);
                reference(t,state); systemLifecycle(c,&Item::preAccIC);
                EXPECT_EQ(c->ppGpXIpt == nullptr,!moving);
                EXPECT_EQ(c->ppGpEIpt == nullptr,!moving);
                ASSERT_TRUE(c->ppGpXJpt); ASSERT_TRUE(c->ppGpEJpt);
                auto rates = FullColumn<double>::With(f.stateSize,0);
                auto accelerations = FullColumn<double>::With(f.stateSize,0);
                for (size_t a = 0; a < 21; ++a) {
                    rates->at(a) = 0.07+0.013*a;
                    accelerations->at(a) = -0.08+0.009*a;
                }
                for (auto part : f.parts) {
                    part->setqsudot(rates);
                    auto pf = part->partFrame;
                    pf->qXddotState = FullColumn<double>::With(3,0);
                    pf->qEddotState = FullColumn<double>::With(4,0);
                    for (size_t a = 0; a < 3; ++a) pf->qXddotState->at(a) = accelerations->at(pf->iqX()+a);
                    for (size_t a = 0; a < 4; ++a) pf->qEddotState->at(a) = accelerations->at(pf->iqE()+a);
                }
                reference(t,state); c->lam = 2.3;
                auto acceleration = FullColumn<double>::With(25,0); c->fillAccICIterError(acceleration);
                const double dt = 2e-4;
                auto forward = state->copy(), backward = state->copy();
                for (size_t a = 0; a < f.stateSize; ++a) {
                    forward->at(a) += dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                    backward->at(a) += -dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                    EXPECT_NEAR(acceleration->at(a),2.3*entry(kine,24,a),1e-12);
                }
                EXPECT_NEAR(acceleration->at(24),
                    (reference(t+dt,forward)-2*center+reference(t-dt,backward))/(dt*dt),5e-6);
                reference(t,state);
            }
        }
    }
}

TEST(TranslationConstraintContract, PrescribedClassificationAtZeroRateAndUnsupportedPairs) {
    for (bool moving : {false,true}) {
        DisplacementFixture f;
        auto i = prescribedTranslationFrame(f,moving,false);
        auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto c = TranslationConstraintIeJe::With(i,j,0);
        c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
        systemLifecycle(c,&Item::postInput); c->iG = 24;
        systemLifecycle(c,&Item::useEquationNumbers);
        f.system->mbdTimeValue(0); systemLifecycle(c,&Item::preVelIC);
        EXPECT_DOUBLE_EQ(c->pGpt,0); EXPECT_EQ(c->type(),essential);
        auto velocity = FullColumn<double>::With(25,0); c->fillVelICError(velocity);
        EXPECT_DOUBLE_EQ(velocity->maxMagnitude(),0);
        systemLifecycle(c,&Item::preAccIC);
        // rmem(t) = (t^2,0,0) is expressed in I's support frame. Projection
        // into I cancels the support rotation at these unit-quaternion states.
        EXPECT_NEAR(c->ppGptpt,-2,1e-12);
        auto ordinary = f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto fixed = marker(f.system->asmFrame,"translationUnsupportedGround")->endFrames->at(0);
        EXPECT_THROW(TranslationConstraintIeJe::With(ordinary,i,0),SimulationStoppingError);
        EXPECT_THROW(TranslationConstraintIeJe::With(i,i,0),SimulationStoppingError);
        EXPECT_THROW(TranslationConstraintIeJe::With(i,fixed,0),SimulationStoppingError);
        EXPECT_THROW(TranslationConstraintIeJe::With(i,j,3),SimulationStoppingError);
        EXPECT_THROW(TranslationConstraintIeJe::With(nullptr,j,0),SimulationStoppingError);
    }
}

TEST(TranslationConstraintContract, PrescribedBothTraversalsConsumeScheduledDisplacementsExactlyOnce) {
    for (bool moving : {false,true}) for (bool withForces : {false,true}) {
        DisplacementFixture f;
        auto i = prescribedTranslationFrame(f,moving);
        auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        const auto check = [&]<class World,class Local>() {
            auto world = std::make_shared<CountedWorldDisplacement<World>>(i,j);
            auto local = std::make_shared<CountedWorldDisplacement<Local>>(i,j);
            world->initialize(); world->owner = f.system.get(); f.system->dispIeJeOs->push_back(world);
            local->initialize(); f.system->useUniqueDispIeJeIe(local);
            auto c = TranslationConstraintIeJe::With(i,j,1);
            auto joint = JointIJ::With(); f.system->addJoint(joint); joint->addConstraint(c);
            c->initializeLocally(); f.system->initializeGlobally();
            EXPECT_EQ(c->dispIeJeO,world); EXPECT_EQ(c->riIeJeIe->dispIeJeIe,local);
            EXPECT_EQ(world->initializations,1u); EXPECT_EQ(local->initializations,1u);
            const std::array<void(Item::*)(),6> phases = {&Item::postInput,&Item::postPosICIteration,
                &Item::preVelIC,&Item::preAccIC,&Item::postDynCorrectorIteration,&Item::preDynOutput};
            for (size_t phase = 0; phase < phases.size(); ++phase) {
                SCOPED_TRACE(::testing::Message()<<moving<<":"<<withForces<<":"<<phase);
                f.system->mbdTimeValue(0.1+0.07*phase);
                f.parts[1]->setqX(col({2+0.1*phase,1,3}));
                world->updates = world->calculations = local->updates = local->calculations = 0;
                bool reached = false;
                const auto dispatch = [&](auto item) {
                    if (item.get() == local.get()) EXPECT_EQ(world->updates,1u);
                    (item.get()->*phases[phase])();
                    if (item == joint) {
                        reached = true;
                        EXPECT_NEAR(c->aG,independentIe(i,j)->at(1),1e-12);
                        EXPECT_EQ(c->type(),essential);
                        EXPECT_EQ(world->updates,1u); EXPECT_EQ(local->updates,1u);
                    }
                };
                if (withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(dispatch);
                else f.system->partsJointsMotionsLimitsDo(dispatch);
                EXPECT_TRUE(reached);
                EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
                EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
                if (phases[phase] == &Item::preVelIC) EXPECT_NEAR(c->pGpt,c->riIeJeIe->pvaluept(),1e-12);
                if (phases[phase] == &Item::preAccIC) EXPECT_NEAR(c->ppGptpt,c->riIeJeIe->ppvalueptpt(),1e-12);
            }
        };
        if (moving) check.template operator()<DispIeqtJeqO,DispIeqtJeqIeqt>();
        else check.template operator()<DispIetJeqO,DispIetJeqIet>();
    }
}

TEST(ParameterizedTranslationConstraint, ConsumersShareScheduledCachesRetireAndRecover) {
    for (size_t configuration = 0; configuration < 3; ++configuration) for (bool withForces : {false,true}) {
        SCOPED_TRACE(::testing::Message()<<configuration<<":"<<withForces);
        DisplacementFixture f;
        auto ground = EndFrames::With(marker(f.system->asmFrame,"translationScheduleGround"),
            std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
        ground->parameterIndex(24); f.stateSize = 25;
        auto i = configuration == 1 ? ground : f.frames[0];
        auto j = configuration == 2 ? ground : f.frames[1];
        const auto check = [&]<class World,class Local>() {
            auto world = std::make_shared<CountedWorldDisplacement<World>>(i,j);
            auto local = std::make_shared<CountedWorldDisplacement<Local>>(i,j);
            world->initialize(); world->owner = f.system.get(); f.system->dispIeJeOs->push_back(world);
            local->initialize(); f.system->useUniqueDispIeJeIe(local);
            auto root = TranslationConstraintIeJe::With(i,j,0);
            auto shared = TranslationConstraintIeJe::With(i,j,0);
            auto joint = JointIJ::With(); f.system->addJoint(joint);
            for (const auto& c : {root,shared}) {
                joint->addConstraint(c); c->initializeLocally();
                EXPECT_EQ(c->dispIeJeO,world); EXPECT_EQ(c->riIeJeIe->dispIeJeIe,local);
                EXPECT_EQ(c->type(),essential);
            }
            EXPECT_EQ(typeid(*root),typeid(TranslationConstraintIeJe));
            EXPECT_NE(root,shared);
            auto component = DispCompiIeJeIe::With(i,j,0);
            component->owner = f.system.get(); component->useUniqueDispIeJeO();
            component->useUniqueDispIeJeKe(); component->initializeLocally();
            ASSERT_EQ(component->dispIeJeIe,local);
            f.system->initializeGlobally();
            EXPECT_EQ(world->initializations,1u); EXPECT_EQ(local->initializations,1u);
            EXPECT_EQ(world->owner,f.system.get()); EXPECT_EQ(local->owner,f.system.get());
            EXPECT_TRUE(f.system->dispIeJeKes->empty());
            root->iG = 25; shared->iG = 26;
            const auto dispatch = [&](void(Item::*phase)()) {
                bool reached = false;
                const auto visit = [&](auto item) {
                    if (item.get() == local.get()) EXPECT_EQ(world->updates,1u);
                    (item.get()->*phase)();
                    if (item == joint) {
                        reached = true;
                        const auto axis = i->aAjOe(0);
                        const double expected = axis->dot(j->rOeO->minusFullColumn(i->rOeO))/axis->length();
                        EXPECT_NEAR(root->aG,expected,1e-12); EXPECT_NEAR(shared->aG,expected,1e-12);
                        EXPECT_NEAR(component->value(),expected,1e-12);
                        EXPECT_EQ(world->updates,1u); EXPECT_EQ(local->updates,1u);
                    }
                };
                world->updates = world->calculations = local->updates = local->calculations = 0;
                if (withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(visit);
                else f.system->partsJointsMotionsLimitsDo(visit);
                EXPECT_TRUE(reached);
                EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
                EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u);
            };
            const std::array<void(Item::*)(),7> phases = {&Item::postInput,&Item::useEquationNumbers,
                &Item::postPosICIteration,&Item::preVelIC,&Item::preAccIC,
                &Item::postDynCorrectorIteration,&Item::preDynOutput};
            for (size_t n = 0; n < phases.size(); ++n) {
                SCOPED_TRACE(n);
                i->setParameters({0.25+0.06*n}); j->setParameters({-0.35+0.04*n});
                f.parts[0]->setqX(col({0.3+0.1*n,-0.7,0.2}));
                // Numbering consumes current frame geometry; it does not update it.
                if (phases[n] == &Item::useEquationNumbers) dispatch(&Item::postPosICIteration);
                dispatch(phases[n]);
                for (const auto& c : {root,shared}) {
                    c->lam = 2.3;
                    auto force = FullColumn<double>::With(3,0.41), torque = FullColumn<double>::With(3,0.71);
                    c->addToJointForceJ(force); c->addToJointTorqueJ(torque);
                    const auto axis = i->aAjOe(0);
                    for (size_t a = 0; a < 3; ++a) {
                        EXPECT_NEAR(force->at(a),0.41+2.3*axis->at(a)/axis->length(),1e-12);
                        EXPECT_NEAR(torque->at(a),0.71,1e-12);
                    }
                }
            }
            auto before = FullColumn<double>::With(34,0); root->fillPosICError(before);
            const auto oldI = i->parameterIndex(), oldJ = j->parameterIndex();
            i->parameterIndex(30); j->parameterIndex(31); dispatch(&Item::useEquationNumbers);
            auto after = FullColumn<double>::With(34,0); root->fillPosICError(after);
            EXPECT_NEAR(after->at(30),before->at(oldI),1e-12);
            EXPECT_NEAR(after->at(31),before->at(oldJ),1e-12);
            EXPECT_DOUBLE_EQ(after->at(oldI),0); EXPECT_DOUBLE_EQ(after->at(oldJ),0);
            j->parameterIndex(SIZE_MAX); i->setParameters({0.9});
            dispatch(&Item::postPosICIteration);
            for (const auto& c : {root,shared}) {
                auto col = FullColumn<double>::With(34,0);
                auto matrix = std::make_shared<SparseMatrix<double>>(34,34);
                EXPECT_THROW(c->fillPosICError(col),SimulationStoppingError);
                EXPECT_THROW(c->fillAccICIterError(col),SimulationStoppingError);
                EXPECT_THROW(c->fillPosICJacob(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillPosKineJacob(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillVelICJacob(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillpFpy(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillpFpydot(matrix),SimulationStoppingError);
                EXPECT_DOUBLE_EQ(col->maxMagnitude(),0);
                for (size_t a = 0; a < 34; ++a) for (size_t b = 0; b < 34; ++b)
                    EXPECT_DOUBLE_EQ(entry(matrix,a,b),0);
            }
            j->parameterIndex(31); dispatch(&Item::useEquationNumbers);
            for (const auto& c : {root,shared}) {
                auto recovered = FullColumn<double>::With(34,0);
                EXPECT_NO_THROW(c->fillPosICError(recovered));
                EXPECT_NEAR(recovered->at(c->iG),c->aG,1e-12);
            }
        };
        if (configuration == 1) check.template operator()<DispIesJeqsO,DispIesJeqsIes>();
        else if (configuration == 2) check.template operator()<DispIeqsJeqsO,DispIeqsJesIeqs>();
        else check.template operator()<DispIeqsJeqsO,DispIeqsJeqsIeqs>();
    }
}

namespace {
    double independentConstraintAngle(const std::shared_ptr<AngleZConstraintIeJe>& c) {
        const auto x = c->eFrmJ->aAjOe(0);
        return std::atan2(c->eFrmI->aAjOe(1)->dot(x), c->eFrmI->aAjOe(0)->dot(x));
    }

    void checkAngleConstraint(DisplacementFixture& f, EndFrmsptr i, EndFrmsptr j) {
        auto c = AngleZConstraintIeJe::With(i,j);
        EXPECT_EQ(typeid(*c),typeid(AngleZConstraintIeJe));
        EXPECT_EQ(c->type(),essential);
        EXPECT_EQ(c->constraintSpec(),"AngleZConstraintIeJe");
        EXPECT_EQ(c->thezIeJe->owner,c.get());
        c->setConstant(0.17);
        c->initializeLocally(); c->initializeGlobally(); c->postInput();
        c->iG = f.stateSize; c->useEquationNumbers(); c->lam = 2.3;
        const auto state = f.state();
        const size_t n = f.stateSize+1;
        const auto update = [&](FColDsptr q) { f.apply(q); c->postPosICIteration(); };
        const auto residual = [&]() {
            auto result = FullColumn<double>::With(n,0);
            c->fillPosICError(result); return result;
        };
        update(state);
        const auto base = residual();
        EXPECT_NEAR(base->at(c->iG),independentConstraintAngle(c)-0.17,1e-13);
        auto jac = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosICJacob(jac);
        constexpr double h = 1e-6;
        auto numericalGradient = FullColumn<double>::With(f.stateSize,0);
        for (size_t b=0; b<n; ++b) {
            SCOPED_TRACE(b);
            auto plus=state->copy(),minus=state->copy();
            if (b<f.stateSize) { plus->at(b)+=h; minus->at(b)-=h; }
            else c->lam=2.3+h;
            update(plus); const auto rp=residual(); const auto vp=independentConstraintAngle(c);
            if (b==f.stateSize) c->lam=2.3-h;
            update(minus); const auto rm=residual(); const auto vm=independentConstraintAngle(c);
            if (b<f.stateSize) {
                numericalGradient->at(b)=(vp-vm)/(2*h);
                EXPECT_NEAR(base->at(b),2.3*numericalGradient->at(b),8e-8);
            }
            for (size_t a=0; a<n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jac,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam=2.3; update(state);
        }
        auto kine=std::make_shared<SparseMatrix<double>>(n,n);
        auto vel=std::make_shared<SparseMatrix<double>>(n,n);
        auto acc=std::make_shared<SparseMatrix<double>>(n,n);
        auto stat=std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosKineJacob(kine); c->fillVelICJacob(vel);
        c->fillAccICIterJacob(acc); c->fillStaticJacob(stat);
        for (size_t a=0; a<n; ++a) for (size_t b=0; b<n; ++b) {
            const double full=entry(jac,a,b);
            EXPECT_NEAR(entry(kine,a,b),a==c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(vel,a,b),(a==c->iG || b==c->iG) ? full : 0,1e-12);
            EXPECT_NEAR(entry(acc,a,b),entry(vel,a,b),1e-12);
            EXPECT_NEAR(entry(stat,a,b),full,1e-12);
        }
        // Independent time difference includes both endpoint rates and accelerations.
        auto rates=FullColumn<double>::With(f.stateSize,0);
        auto accelerations=FullColumn<double>::With(f.stateSize,0);
        for (size_t a=0; a<f.stateSize; ++a) {
            rates->at(a)=0.07+0.013*a; accelerations->at(a)=-0.08+0.009*a;
        }
        for (auto part : f.parts) {
            part->setqsudot(rates);
            auto pf=part->partFrame;
            pf->qEddotState=FullColumn<double>::With(4,0);
            for (size_t a=0; a<4; ++a) pf->qEddotState->at(a)=accelerations->at(pf->iqE()+a);
        }
        c->preAccIC();
        c->lam=2.3;
        auto error=FullColumn<double>::With(n,0);
        c->fillAccICIterError(error);
        const double dt=1e-4, v0=independentConstraintAngle(c);
        auto forward=state->copy(),backward=state->copy();
        for (size_t a=0; a<f.stateSize; ++a) {
            forward->at(a)+=dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
            backward->at(a)+=-dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
        }
        f.apply(forward); const double vf=independentConstraintAngle(c);
        f.apply(backward); const double vb=independentConstraintAngle(c);
        EXPECT_NEAR(error->at(c->iG),(vf-2*v0+vb)/(dt*dt),2e-6);
        for (size_t a=0; a<f.stateSize; ++a) EXPECT_NEAR(error->at(a),base->at(a),1e-12);
        update(state);
        // Reaction reporting must add to the caller's existing force/torque.
        auto force=FullColumn<double>::With(3,0.41),torque=FullColumn<double>::With(3,0.71);
        c->addToJointForceI(force); c->addToJointTorqueI(torque);
        for (size_t a=0; a<3; ++a) EXPECT_DOUBLE_EQ(force->at(a),0.41);
        if (i->getPartFrame()!=j->getPartFrame()) {
            const auto frame=i->has_qX() ? i : j;
            auto generalized=FullColumn<double>::With(4,0);
            for (size_t a=0; a<4; ++a) generalized->at(a)=numericalGradient->at(frame->iqE()+a);
            const auto expected=frame->aBOp()->timesFullColumn(generalized)->times(i->has_qX() ? 1.15 : -1.15);
            for (size_t a=0; a<3; ++a) EXPECT_NEAR(torque->at(a),0.71+expected->at(a),1e-8);
        }
    }
}

TEST(AngleZConstraint, FactoryAssemblyAccelerationAndReactions) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"angleConstraintFixed")->endFrames->at(0);
    auto rotation=EulerParameters<double>::With({0.2,-0.1,0.3,0.9}); rotation->normalizeSelf(); rotation->calcABC();
    fixed->getMarkerFrame()->aApm=rotation->aA;
    auto same=marker(f.parts[0]->partFrame,"angleConstraintShared")->endFrames->at(0);
    same->getMarkerFrame()->aApm=rotation->aA;
    fixed->getMarkerFrame()->initializeLocally(); same->getMarkerFrame()->initializeLocally();
    fixed->getMarkerFrame()->initializeGlobally(); same->getMarkerFrame()->initializeGlobally();
    f.apply(f.state());
    for (auto pair : {std::pair{i,j},std::pair{i,fixed},std::pair{fixed,j},std::pair{i,same}}) {
        SCOPED_TRACE(::testing::Message()<<pair.first->has_qX()<<","<<pair.second->has_qX()
            <<","<<(pair.first->getPartFrame()==pair.second->getPartFrame()));
        checkAngleConstraint(f,pair.first,pair.second);
    }
    auto qt=EndFrameqt::With("angleConstraintQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("angleConstraintT"); t->setMarkerFrame(fixed->getMarkerFrame());
    for (EndFrmsptr frame : {std::static_pointer_cast<EndFrame>(qt),std::static_pointer_cast<EndFrame>(t),f.frames[0]}) {
        EXPECT_THROW(AngleZConstraintIeJe::With(frame,j),SimulationStoppingError);
        EXPECT_THROW(AngleZConstraintIeJe::With(i,frame),SimulationStoppingError);
    }
    EXPECT_THROW(AngleZConstraintIeJe::With(nullptr,j),SimulationStoppingError);
    EXPECT_THROW(AngleZConstraintIeJe::With(i,nullptr),SimulationStoppingError);
    EXPECT_THROW(AngleZConstraintIeJe::With(fixed,fixed),SimulationStoppingError);
}

TEST(AngleZConstraint, RotationLimitLifecycleAndContinuousRevolutions) {
    for (bool forcesTraversal : {false,true}) for (int pair=0; pair<3; ++pair) {
        SCOPED_TRACE(::testing::Message()<<forcesTraversal<<","<<pair);
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto fixed=marker(f.system->asmFrame,"rotationLimitGround")->endFrames->at(0);
        if (pair==1) j=fixed;
        if (pair==2) i=fixed;
        f.parts[0]->setqE(col({0,0,0,1})); f.parts[1]->setqE(col({0,0,0,1}));
        auto limit=RotationLimitIJ::With(); f.system->addLimit(limit);
        limit->connectsItoJ(i,j); limit->limit=0.4; limit->type="=<"; limit->tol=1e-10; limit->activate();
        // New constraints are created globally, then initialized in the next pass.
        do { f.system->initializeLocally(); f.system->initializeGlobally(); } while (f.system->hasChanged);
        const auto dispatch=[&](void(Item::*phase)()) {
            const auto action=[&](auto item) { (item.get()->*phase)(); };
            if (forcesTraversal) f.system->partsJointsMotionsLimitsForcesTorquesDo(action);
            else f.system->partsJointsMotionsLimitsDo(action);
        };
        dispatch(&Item::postInput);
        ASSERT_EQ(limit->constraints->size(),1);
        auto c=std::dynamic_pointer_cast<AngleZConstraintIeJe>(limit->constraints->front());
        ASSERT_NE(c,nullptr); EXPECT_EQ(typeid(*c),typeid(AngleZConstraintIeJe));
        EXPECT_NEAR(c->aG,-0.4,1e-13); EXPECT_TRUE(limit->satisfied());
        const std::array<void(Item::*)(),9> phases={&Item::postPosICIteration,&Item::prePosIC,
            &Item::preVelIC,&Item::preAccIC,&Item::preStatic,&Item::postStaticIteration,
            &Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for (int step=0; step<=90; ++step) {
            const double theta=0.2*step;
            auto part=pair==1 ? f.parts[0] : f.parts[1];
            const double sign=pair==1 ? -1 : 1;
            part->setqE(col({0,0,std::sin(sign*theta/2),std::cos(sign*theta/2)}));
            dispatch(phases[step%phases.size()]);
            EXPECT_NEAR(c->aG,theta-0.4,3e-13);
            EXPECT_EQ(limit->satisfied(),theta<0.4+limit->tol);
        }
        for (int step=90; step>=-40; --step) {
            const double theta=0.2*step;
            auto part=pair==1 ? f.parts[0] : f.parts[1];
            const double sign=pair==1 ? -1 : 1;
            part->setqE(col({0,0,std::sin(sign*theta/2),std::cos(sign*theta/2)}));
            dispatch(&Item::postDynCorrectorIteration); dispatch(&Item::postDynOutput);
            EXPECT_NEAR(c->aG,theta-0.4,3e-13);
        }
    }
}

TEST(AtPointConstraintContract, OrdinaryFactoryAssemblesIndependentExpression) {
    DisplacementFixture f;
    auto i = f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed = marker(f.system->asmFrame,"translationGround")->endFrames->at(0);
    auto same = marker(f.parts[0]->partFrame,"translationSameBody")->endFrames->at(0);
    auto rotation = EulerParameters<double>::With({0.2,-0.1,0.3,0.9});
    rotation->normalizeSelf(); rotation->calcABC(); fixed->getMarkerFrame()->aApm = rotation->aA;
    fixed->getMarkerFrame()->initializeLocally(); same->getMarkerFrame()->initializeLocally();
    for (const auto& [a,b] : {std::pair{i,j},std::pair{i,fixed},std::pair{fixed,j},std::pair{i,same}}) {
        for (size_t axis = 0; axis < 3; ++axis) {
            SCOPED_TRACE(::testing::Message()<<a->has_qX()<<","<<b->has_qX()<<":"<<axis);
            auto base = AtPointConstraintIeJe::With(a,b,axis);
            EXPECT_EQ(typeid(*base),typeid(AtPointConstraintIeJe));
            EXPECT_EQ(base->type(),displacement);
            checkAtPointConstraint(f,base);
        }
    }
    EXPECT_THROW(AtPointConstraintIeJe::With(fixed,fixed,0),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(i,j,3),SimulationStoppingError);
    EXPECT_THROW(AtPointConstraintIeJe::With(nullptr,j,0),SimulationStoppingError);
}

TEST(AtPointConstraintContract, PrescribedFactoryRetainsTimeTermsAndClassification) {
    for (bool moving : {false,true}) {
        DisplacementFixture f;
        auto i = prescribedTranslationFrame(f,moving);
        auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        for (size_t axis = 0; axis < 3; ++axis) {
            auto c = AtPointConstraintIeJe::With(i,j,axis);
            EXPECT_EQ(typeid(*c),typeid(AtPointConstraintIeJe));
            c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
            systemLifecycle(c,&Item::postInput); c->iG = 24;
            systemLifecycle(c,&Item::useEquationNumbers);
            c->setConstant(0.17);
            auto essentialConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
            auto displacementConstraints = std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
            c->fillEssenConstraints(essentialConstraints); c->fillDispConstraints(displacementConstraints);
            ASSERT_EQ(essentialConstraints->size(),1u); EXPECT_EQ(essentialConstraints->front(),c);
            EXPECT_TRUE(displacementConstraints->empty());
            const auto state = f.state();
            const auto reference = [&](double timeValue, FColDsptr q) {
                f.system->mbdTimeValue(timeValue); f.apply(q); systemLifecycle(c);
                return j->rOeO->at(axis)-i->rOeO->at(axis)-0.17;
            };
            for (double t : {0.0,0.4,0.9}) {
                SCOPED_TRACE(::testing::Message()<<moving<<":"<<axis<<":"<<t<<":"<<typeid(*c).name());
                EXPECT_EQ(c->type(),essential);
                const double center = reference(t,state);
                EXPECT_NEAR(c->aG,center,1e-12);
                auto kine = std::make_shared<SparseMatrix<double>>(25,25);
                c->fillPosKineJacob(kine);
                const double h = 1e-6;
                for (size_t a = 0; a < f.stateSize; ++a) {
                    auto plus = state->copy(), minus = state->copy();
                    plus->at(a) += h; minus->at(a) -= h;
                    EXPECT_NEAR(entry(kine,24,a),
                        (reference(t,plus)-reference(t,minus))/(2*h),5e-8);
                }
                reference(t,state); systemLifecycle(c,&Item::preVelIC);
                auto velocity = FullColumn<double>::With(25,0.61); c->fillVelICError(velocity);
                const double ht = 1e-5;
                EXPECT_NEAR(velocity->at(24),0.61-
                    (reference(t+ht,state)-reference(t-ht,state))/(2*ht),4e-8);
                for (size_t a = 0; a < 24; ++a) EXPECT_DOUBLE_EQ(velocity->at(a),0.61);
                reference(t,state); systemLifecycle(c,&Item::preAccIC);
                EXPECT_EQ(c->ppGpEIpt == nullptr,!moving);
                auto rates = FullColumn<double>::With(f.stateSize,0);
                auto accelerations = FullColumn<double>::With(f.stateSize,0);
                for (size_t a = 0; a < 21; ++a) {
                    rates->at(a) = 0.07+0.013*a;
                    accelerations->at(a) = -0.08+0.009*a;
                }
                for (auto part : f.parts) {
                    part->setqsudot(rates);
                    auto pf = part->partFrame;
                    pf->qXddotState = FullColumn<double>::With(3,0);
                    pf->qEddotState = FullColumn<double>::With(4,0);
                    for (size_t a = 0; a < 3; ++a) pf->qXddotState->at(a) = accelerations->at(pf->iqX()+a);
                    for (size_t a = 0; a < 4; ++a) pf->qEddotState->at(a) = accelerations->at(pf->iqE()+a);
                }
                reference(t,state); c->lam = 2.3;
                auto acceleration = FullColumn<double>::With(25,0); c->fillAccICIterError(acceleration);
                const double dt = 2e-4;
                auto forward = state->copy(), backward = state->copy();
                for (size_t a = 0; a < f.stateSize; ++a) {
                    forward->at(a) += dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                    backward->at(a) += -dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                    EXPECT_NEAR(acceleration->at(a),2.3*entry(kine,24,a),1e-12);
                }
                EXPECT_NEAR(acceleration->at(24),
                    (reference(t+dt,forward)-2*center+reference(t-dt,backward))/(dt*dt),5e-6);
                reference(t,state);
            }
        }
    }
}

TEST(AtPointConstraintContract, PrescribedClassificationAtZeroRateAndUnsupportedPairs) {
    for (bool moving : {false,true}) {
        DisplacementFixture f;
        auto i = prescribedTranslationFrame(f,moving,false);
        auto j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto c = AtPointConstraintIeJe::With(i,j,0);
        c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
        systemLifecycle(c,&Item::postInput); c->iG = 24;
        systemLifecycle(c,&Item::useEquationNumbers);
        f.system->mbdTimeValue(0); systemLifecycle(c,&Item::preVelIC);
        EXPECT_DOUBLE_EQ(c->pGpt,0); EXPECT_EQ(c->type(),essential);
        auto velocity = FullColumn<double>::With(25,0); c->fillVelICError(velocity);
        EXPECT_DOUBLE_EQ(velocity->maxMagnitude(),0);
        systemLifecycle(c,&Item::preAccIC);
        const auto value = [&](double time) {
            f.system->mbdTimeValue(time); systemLifecycle(c);
            return j->rOeO->at(0)-i->rOeO->at(0);
        };
        const double center = value(0), h = 2e-4;
        EXPECT_NEAR(c->ppGptpt,(value(h)-2*center+value(-h))/(h*h),1e-7);
        auto ordinary = f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto fixed = marker(f.system->asmFrame,"translationUnsupportedGround")->endFrames->at(0);
        EXPECT_THROW(AtPointConstraintIeJe::With(ordinary,i,0),SimulationStoppingError);
        EXPECT_THROW(AtPointConstraintIeJe::With(i,i,0),SimulationStoppingError);
        EXPECT_THROW(AtPointConstraintIeJe::With(i,fixed,0),SimulationStoppingError);
        EXPECT_THROW(AtPointConstraintIeJe::With(i,j,3),SimulationStoppingError);
        EXPECT_THROW(AtPointConstraintIeJe::With(nullptr,j,0),SimulationStoppingError);
    }
}


TEST(AtPointConstraintContract, BothTraversalsConsumeSharedWorldCacheExactlyOnce) {
    for (size_t configuration = 0; configuration < 6; ++configuration) for (bool withForces : {false,true}) {
        SCOPED_TRACE(::testing::Message()<<configuration<<":"<<withForces);
        DisplacementFixture f;
        const bool contact = configuration < 3;
        auto ground = EndFrames::With(marker(f.system->asmFrame,"atPointScheduleGround"),
            std::make_shared<EllipseContactGeometry>(1.4,0.6),{0.7});
        ground->parameterIndex(24); f.stateSize = 25;
        EndFrmsptr i = configuration == 1 ? ground : f.frames[0];
        EndFrmsptr j = configuration == 2 ? ground : f.frames[1];
        if (!contact) {
            i = configuration == 5 ? f.frames[0]->getMarkerFrame()->endFrames->at(0)
                                   : prescribedTranslationFrame(f,configuration == 3);
            j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        }
        const auto check = [&]<class World>() {
            auto world = std::make_shared<CountedWorldDisplacement<World>>(i,j);
            world->initialize(); world->owner = f.system.get(); f.system->dispIeJeOs->push_back(world);
            auto root = AtPointConstraintIeJe::With(i,j,0);
            auto shared = AtPointConstraintIeJe::With(i,j,0);
            auto joint = JointIJ::With(); f.system->addJoint(joint);
            for (const auto& c : {root,shared}) {
                joint->addConstraint(c); c->initializeLocally();
                EXPECT_EQ(c->dispIeJeO,world);
            }
            auto component = DispCompiIeJeO::With(i,j,0);
            component->owner = f.system.get(); component->useUniqueDispIeJeO();
            ASSERT_EQ(component->dispIeJeO,world);
            f.system->initializeGlobally();
            EXPECT_EQ(world->initializations,1u);
            EXPECT_EQ(world->owner,f.system.get());
            ASSERT_EQ(f.system->dispIeJeOs->size(),1u);
            const auto dispatch = [&](void(Item::*phase)()) {
                bool reached = false;
                world->updates = world->calculations = 0;
                const auto visit = [&](auto item) {
                    (item.get()->*phase)();
                    if (item == joint) {
                        reached = true;
                        const double expected = j->rOeO->at(0)-i->rOeO->at(0);
                        EXPECT_NEAR(root->aG,expected,1e-12);
                        EXPECT_NEAR(shared->aG,expected,1e-12);
                        EXPECT_NEAR(component->value(),expected,1e-12);
                    }
                };
                if (withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(visit);
                else f.system->partsJointsMotionsLimitsDo(visit);
                EXPECT_TRUE(reached);
                const size_t expectedUpdates = phase == &Item::useEquationNumbers && !contact ? 0 : 1;
                EXPECT_EQ(world->updates,expectedUpdates);
                EXPECT_EQ(world->calculations,expectedUpdates);
            };
            const std::array<void(Item::*)(),10> phases = {&Item::postInput,&Item::postPosICIteration,
                &Item::preVelIC,&Item::preAccIC,&Item::preStatic,&Item::postStaticIteration,
                &Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput,
                &Item::useEquationNumbers};
            const auto initialI = contact ? i->parameterIndex() : SIZE_MAX;
            const auto initialJ = contact ? j->parameterIndex() : SIZE_MAX;
            for (size_t n = 0; n < phases.size(); ++n) {
                SCOPED_TRACE(n);
                if (contact) { i->setParameters({0.25+0.06*n}); j->setParameters({-0.35+0.04*n}); }
                f.system->mbdTimeValue(0.1+0.07*n);
                f.parts[0]->setqX(col({0.3+0.1*n,-0.7,0.2}));
                if (phases[n] == &Item::useEquationNumbers) dispatch(&Item::postPosICIteration);
                dispatch(phases[n]);
                if (contact && phases[n] == &Item::preStatic) {
                    i->parameterIndex(initialI); j->parameterIndex(initialJ);
                    dispatch(&Item::useEquationNumbers);
                }
            }
            root->iG = 25; shared->iG = 26;
            if (!contact) return;
            root->lam = shared->lam = 2.3;
            auto before = FullColumn<double>::With(34,0); root->fillPosICError(before);
            const auto oldI = i->parameterIndex(), oldJ = j->parameterIndex();
            i->parameterIndex(30); j->parameterIndex(31); dispatch(&Item::useEquationNumbers);
            auto after = FullColumn<double>::With(34,0); root->fillPosICError(after);
            EXPECT_NEAR(after->at(30),before->at(oldI),1e-12);
            EXPECT_NEAR(after->at(31),before->at(oldJ),1e-12);
            EXPECT_DOUBLE_EQ(after->at(oldI),0); EXPECT_DOUBLE_EQ(after->at(oldJ),0);
            j->parameterIndex(SIZE_MAX); i->setParameters({0.9});
            dispatch(&Item::postPosICIteration);
            for (const auto& c : {root,shared}) {
                auto col = FullColumn<double>::With(34,0);
                auto matrix = std::make_shared<SparseMatrix<double>>(34,34);
                EXPECT_THROW(c->fillPosICError(col),SimulationStoppingError);
                EXPECT_THROW(c->fillAccICIterError(col),SimulationStoppingError);
                EXPECT_THROW(c->fillPosICJacob(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillPosKineJacob(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillVelICJacob(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillpFpy(matrix),SimulationStoppingError);
                EXPECT_THROW(c->fillpFpydot(matrix),SimulationStoppingError);
                EXPECT_DOUBLE_EQ(col->maxMagnitude(),0);
                for (size_t a = 0; a < 34; ++a) for (size_t b = 0; b < 34; ++b)
                    EXPECT_DOUBLE_EQ(entry(matrix,a,b),0);
            }
            j->parameterIndex(31); dispatch(&Item::useEquationNumbers);
            for (const auto& c : {root,shared}) {
                auto recovered = FullColumn<double>::With(34,0);
                EXPECT_NO_THROW(c->fillPosICError(recovered));
                EXPECT_NEAR(recovered->at(c->iG),c->aG,1e-12);
            }
        };
        if (configuration == 1) check.template operator()<DispIesJeqsO>();
        else if (contact) check.template operator()<DispIeqsJeqsO>();
        else if (configuration == 3) check.template operator()<DispIeqtJeqO>();
        else if (configuration == 4) check.template operator()<DispIetJeqO>();
        else check.template operator()<DispIeqJeqO>();
    }
}

namespace {
    double independentConstVelExpression(const std::shared_ptr<ConstVelConstraintIeJe>& c) {
        return c->eFrmI->aAjOe(0)->dot(c->eFrmJ->aAjOe(1))
             + c->eFrmI->aAjOe(1)->dot(c->eFrmJ->aAjOe(0));
    }

    void checkConstVelConstraint(DisplacementFixture& f, EndFrmsptr i, EndFrmsptr j) {
        auto c = ConstVelConstraintIeJe::With(i,j);
        EXPECT_EQ(typeid(*c),typeid(ConstVelConstraintIeJe));
        EXPECT_EQ(c->type(),essential);
        EXPECT_EQ(c->constraintSpec(),"ConstVelConstraintIeJe");
        EXPECT_EQ(c->aA01IeJe->owner,c.get());
        EXPECT_EQ(c->aA10IeJe->owner,c.get());
        c->setConstant(0.17);
        c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally); systemLifecycle(c,&Item::postInput);
        c->iG = f.stateSize; c->useEquationNumbers(); c->lam = 2.3;
        const auto state = f.state();
        const size_t n = f.stateSize+1;
        const auto update = [&](FColDsptr q) { f.apply(q); systemLifecycle(c,&Item::postPosICIteration); };
        const auto residual = [&]() {
            auto result = FullColumn<double>::With(n,0);
            c->fillPosICError(result); return result;
        };
        update(state);
        const auto base = residual();
        EXPECT_NEAR(base->at(c->iG),independentConstVelExpression(c)-0.17,1e-13);
        auto jac = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosICJacob(jac);
        constexpr double h = 1e-6;
        auto numericalGradient = FullColumn<double>::With(f.stateSize,0);
        for (size_t b=0; b<n; ++b) {
            SCOPED_TRACE(b);
            auto plus=state->copy(),minus=state->copy();
            if (b<f.stateSize) { plus->at(b)+=h; minus->at(b)-=h; }
            else c->lam=2.3+h;
            update(plus); const auto rp=residual(); const auto vp=independentConstVelExpression(c);
            if (b==f.stateSize) c->lam=2.3-h;
            update(minus); const auto rm=residual(); const auto vm=independentConstVelExpression(c);
            if (b<f.stateSize) {
                numericalGradient->at(b)=(vp-vm)/(2*h);
                EXPECT_NEAR(base->at(b),2.3*numericalGradient->at(b),8e-8);
            }
            for (size_t a=0; a<n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jac,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam=2.3; update(state);
        }
        auto kine=std::make_shared<SparseMatrix<double>>(n,n);
        auto vel=std::make_shared<SparseMatrix<double>>(n,n);
        auto acc=std::make_shared<SparseMatrix<double>>(n,n);
        auto stat=std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosKineJacob(kine); c->fillVelICJacob(vel);
        c->fillAccICIterJacob(acc); c->fillStaticJacob(stat);
        for (size_t a=0; a<n; ++a) for (size_t b=0; b<n; ++b) {
            const double full=entry(jac,a,b);
            EXPECT_NEAR(entry(kine,a,b),a==c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(vel,a,b),(a==c->iG || b==c->iG) ? full : 0,1e-12);
            EXPECT_NEAR(entry(acc,a,b),entry(vel,a,b),1e-12);
            EXPECT_NEAR(entry(stat,a,b),full,1e-12);
        }
        auto fpy=std::make_shared<SparseMatrix<double>>(n,n);
        auto fpydot=std::make_shared<SparseMatrix<double>>(n,n);
        c->fillpFpy(fpy); c->fillpFpydot(fpydot);
        for (size_t a=0; a<n; ++a) for (size_t b=0; b<n; ++b) {
            EXPECT_NEAR(entry(fpy,a,b),b!=c->iG ? entry(jac,a,b) : 0,1e-12);
            EXPECT_NEAR(entry(fpydot,a,b),b==c->iG ? entry(jac,a,b) : 0,1e-12);
        }
        // Check curvature against the endpoint-axis expression itself, without
        // normalizing perturbed Euler parameters. Include aliased body roles.
        std::vector<size_t> orientations;
        for (auto frame : {i,j}) if (frame->has_qX()) for (size_t a=0; a<4; ++a) {
            const size_t index=frame->iqE()+a;
            if (std::find(orientations.begin(),orientations.end(),index)==orientations.end())
                orientations.push_back(index);
        }
        const double h2=2e-4, center=independentConstVelExpression(c);
        const auto value=[&](FColDsptr q) { f.apply(q); return independentConstVelExpression(c); };
        for (auto a : orientations) for (auto b : orientations) {
            SCOPED_TRACE(::testing::Message()<<a<<","<<b);
            double expected;
            if (a==b) {
                auto plus=state->copy(),minus=state->copy(); plus->at(a)+=h2; minus->at(a)-=h2;
                expected=(value(plus)-2*center+value(minus))/(h2*h2);
            } else {
                auto pp=state->copy(),pm=state->copy(),mp=state->copy(),mm=state->copy();
                pp->at(a)+=h2; pp->at(b)+=h2; pm->at(a)+=h2; pm->at(b)-=h2;
                mp->at(a)-=h2; mp->at(b)+=h2; mm->at(a)-=h2; mm->at(b)-=h2;
                expected=(value(pp)-value(pm)-value(mp)+value(mm))/(4*h2*h2);
            }
            EXPECT_NEAR(entry(jac,a,b),2.3*expected,8e-6);
        }
        update(state);
        auto staticError=FullColumn<double>::With(n,0),dynError=FullColumn<double>::With(n,0);
        c->fillStaticError(staticError); c->fillDynError(dynError);
        for (size_t a=0; a<n; ++a) {
            EXPECT_NEAR(staticError->at(a),base->at(a),1e-12);
            EXPECT_NEAR(dynError->at(a),base->at(a),1e-12);
        }
        auto velocity=FullColumn<double>::With(n,0.61);
        systemLifecycle(c,&Item::preVelIC); c->fillVelICError(velocity);
        for (size_t a=0; a<n; ++a) EXPECT_DOUBLE_EQ(velocity->at(a),0.61);
        // Independent time difference includes both endpoint rates and accelerations.
        auto rates=FullColumn<double>::With(f.stateSize,0);
        auto accelerations=FullColumn<double>::With(f.stateSize,0);
        for (size_t a=0; a<f.stateSize; ++a) {
            rates->at(a)=0.07+0.013*a; accelerations->at(a)=-0.08+0.009*a;
        }
        // System preparation clears accelerations; assign the independent state afterwards.
        systemLifecycle(c,&Item::preAccIC);
        for (auto part : f.parts) {
            part->setqsudot(rates);
            auto pf=part->partFrame;
            pf->qEddotState=FullColumn<double>::With(4,0);
            for (size_t a=0; a<4; ++a) pf->qEddotState->at(a)=accelerations->at(pf->iqE()+a);
        }

        c->lam=2.3;
        auto error=FullColumn<double>::With(n,0);
        c->fillAccICIterError(error);
        const double dt=1e-4, v0=independentConstVelExpression(c);
        auto forward=state->copy(),backward=state->copy();
        for (size_t a=0; a<f.stateSize; ++a) {
            forward->at(a)+=dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
            backward->at(a)+=-dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
        }
        f.apply(forward); const double vf=independentConstVelExpression(c);
        f.apply(backward); const double vb=independentConstVelExpression(c);
        EXPECT_NEAR(error->at(c->iG),(vf-2*v0+vb)/(dt*dt),2e-6);
        for (size_t a=0; a<f.stateSize; ++a) EXPECT_NEAR(error->at(a),base->at(a),1e-12);
        update(state);
        // Reaction reporting must add to the caller's existing force/torque.
        auto force=FullColumn<double>::With(3,0.41),torque=FullColumn<double>::With(3,0.71);
        c->addToJointForceI(force); c->addToJointTorqueI(torque);
        for (size_t a=0; a<3; ++a) EXPECT_DOUBLE_EQ(force->at(a),0.41);
        if (i->getPartFrame()!=j->getPartFrame()) {
            const auto frame=i->has_qX() ? i : j;
            auto generalized=FullColumn<double>::With(4,0);
            for (size_t a=0; a<4; ++a) generalized->at(a)=numericalGradient->at(frame->iqE()+a);
            const auto expected=frame->aBOp()->timesFullColumn(generalized)->times(i->has_qX() ? 1.15 : -1.15);
            for (size_t a=0; a<3; ++a) EXPECT_NEAR(torque->at(a),0.71+expected->at(a),1e-8);
        }
    }
}

TEST(ConstVelConstraint, FactoryAssemblyAccelerationAndReactions) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"constVelFixed")->endFrames->at(0);
    auto same=marker(f.parts[0]->partFrame,"constVelShared")->endFrames->at(0);
    auto rotation=EulerParameters<double>::With({0.2,-0.1,0.3,0.9}); rotation->normalizeSelf(); rotation->calcABC();
    fixed->getMarkerFrame()->aApm=rotation->aA;
    same->getMarkerFrame()->aApm=rotation->aA;
    fixed->getMarkerFrame()->initializeLocally(); same->getMarkerFrame()->initializeLocally();
    fixed->getMarkerFrame()->initializeGlobally(); same->getMarkerFrame()->initializeGlobally();
    f.apply(f.state());
    for (auto pair : {std::pair{i,j},std::pair{i,fixed},std::pair{i,same}}) {
        SCOPED_TRACE(::testing::Message()<<pair.second->has_qX()
            <<","<<(pair.first->getPartFrame()==pair.second->getPartFrame()));
        checkConstVelConstraint(f,pair.first,pair.second);
    }
}

TEST(ConstVelConstraint, RootFactoryAndDirectConstructionValidateEndpointCases) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"constVelFactoryFixed")->endFrames->at(0);
    auto qt=EndFrameqt::With("constVelQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("constVelT"); t->setMarkerFrame(fixed->getMarkerFrame());
    const std::vector<EndFrmsptr> frames={nullptr,i,j,fixed,qt,t,f.frames[0]};
    for (auto a : frames) for (auto b : frames) {
        const bool supported=(a==i || a==j) && (b==i || b==j || b==fixed);
        SCOPED_TRACE(::testing::Message()<<a.get()<<","<<b.get());
        if (supported) {
            auto c=ConstVelConstraintIeJe::With(a,b);
            EXPECT_EQ(typeid(*c),typeid(ConstVelConstraintIeJe));
            ConstVelConstraintIeJe direct(a,b); EXPECT_NO_THROW(direct.initialize());
            for (const auto& cosine : {c->aA01IeJe,c->aA10IeJe}) {
                EXPECT_EQ(cosine->owner,c.get());
                if (b==fixed) EXPECT_EQ(typeid(*cosine),typeid(DirectionCosineIeqJe));
                else EXPECT_EQ(typeid(*cosine),typeid(DirectionCosineIeqJeq));
            }
        } else {
            EXPECT_THROW(ConstVelConstraintIeJe::With(a,b),SimulationStoppingError);
            ConstVelConstraintIeJe direct(a,b); EXPECT_THROW(direct.initialize(),SimulationStoppingError);
        }
    }
}

TEST(ConstVelConstraint, AnalyticAxisRotation) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    f.parts[0]->setqE(col({0,0,0,1}));
    auto c=ConstVelConstraintIeJe::With(i,j);
    c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
    c->setConstant(0.17);
    // Rodrigues: R01+R10=2*(1-cos(theta))*nx*ny for n=(1,1,0)/sqrt(2).
    for (double theta : {-1.1,0.0,0.4,1.7}) {
        const double s=std::sin(theta/2)/std::sqrt(2.0);
        f.parts[1]->setqE(col({s,s,0,std::cos(theta/2)}));
        systemLifecycle(c,&Item::postPosICIteration);
        EXPECT_NEAR(c->aG,1-std::cos(theta)-0.17,1e-12);
    }
}

namespace {
    template<class Base>
    class CountedConstVelCosine : public Base {
    public:
        CountedConstVelCosine(EndFrmsptr i,EndFrmsptr j,size_t a,size_t b) : Base(i,j,a,b) {}
        void initializeGlobally() override { ++initializations; Base::initializeGlobally(); }
        void simUpdateAll() override { ++updates; Base::simUpdateAll(); }
        size_t initializations=0,updates=0;
    };
}

TEST(DirectionCosineConstraintContract, ActualConsumersUpdateOwnedCosineOnceInBothTraversals) {
    for (bool withForces : {false,true}) for (int mode = 0; mode < 4; ++mode) {
        SCOPED_TRACE(::testing::Message()<<withForces<<":"<<mode);
        DisplacementFixture f;
        EndFrmsptr i = f.frames[0]->getMarkerFrame()->endFrames->at(0);
        EndFrmsptr j = f.frames[1]->getMarkerFrame()->endFrames->at(0);
        std::shared_ptr<ConstraintSet> consumer;
        if (mode == 0) {
            auto joint = RevoluteJoint::With(); joint->connectsItoJ(i,j);
            f.system->addJoint(joint); consumer = joint;
        }
        else if (mode < 3) {
            i = prescribedTranslationFrame(f,mode == 1);
            auto motion = ZRotation::With(); motion->eFrmI = i; motion->eFrmJ = j;
            motion->eulerAngleIJJBlks->at(0) = motion->eulerAngleIJJBlks->at(2) = f.system->time;
            f.system->addMotion(motion); consumer = motion;
        }
        else {
            i = f.frames[0]; j = f.frames[1];
            auto contact = CVCVContact::With(i,j);
            f.system->addContact(contact); consumer = contact;
        }
        const auto check = [&]<class Cosine,class World>() {
            auto world = std::make_shared<CountedWorldDisplacement<World>>(i,j);
            world->initialize(); world->owner = f.system.get(); f.system->dispIeJeOs->push_back(world);
            consumer->initializeGlobally();
            std::shared_ptr<DirectionCosineConstraintIeJe> c;
            for (auto candidate : *consumer->constraints)
                if (auto cosine = std::dynamic_pointer_cast<DirectionCosineConstraintIeJe>(candidate)) { c = cosine; break; }
            ASSERT_TRUE(c);
            auto cosine = std::make_shared<CountedConstVelCosine<Cosine>>(i,j,c->axisI,c->axisJ);
            cosine->initialize(); cosine->owner = c.get(); c->aAijIeJe = cosine;
            consumer->initializeLocally(); f.system->initializeGlobally();
            EXPECT_EQ(c->dispIeJeO,world); EXPECT_EQ(world->owner,f.system.get());
            EXPECT_EQ(cosine->owner,c.get()); EXPECT_EQ(cosine->initializations,1u);
            const auto dispatch = [&](void(Item::*phase)(), bool updating) {
                cosine->updates = world->updates = world->calculations = 0;
                bool reached = false;
                const auto visit = [&](auto item) {
                    (item.get()->*phase)();
                    if (item == consumer) {
                        reached = true;
                        auto a = i->aAjOe(c->axisI), b = j->aAjOe(c->axisJ);
                        const double value = a->dot(b)/(mode == 3 ? a->length()*b->length() : 1.0);
                        EXPECT_NEAR(c->aG,value-c->aConstant,1e-12);
                        EXPECT_EQ(cosine->updates,updating ? 1u : 0u);
                        EXPECT_EQ(world->updates,updating ? 1u : 0u);
                        EXPECT_EQ(world->calculations,updating ? 1u : 0u);
                    }
                };
                if (withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(visit);
                else f.system->partsJointsMotionsLimitsDo(visit);
                EXPECT_TRUE(reached);
            };
            const std::array<void(Item::*)(),10> phases = {&Item::postInput,&Item::prePosIC,
                &Item::postPosICIteration,&Item::preVelIC,&Item::preAccIC,&Item::preStatic,
                &Item::postStaticIteration,&Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput};
            for (size_t phase = 0; phase < phases.size(); ++phase) {
                SCOPED_TRACE(phase);
                f.system->mbdTimeValue(0.1+0.07*phase);
                auto orientation = col({0.1+0.02*phase,-0.2,0.05,0.96}); orientation->normalizeSelf();
                f.parts[1]->setqE(orientation);
                f.parts[1]->setqX(col({2+0.1*phase,1,3}));
                if (mode == 3) j->setParameters({0.2+0.03*phase});
                dispatch(phases[phase],true);
            }
            dispatch(&Item::preDyn,false); dispatch(&Item::postDynOutput,false);
            EXPECT_EQ(cosine->initializations,1u); EXPECT_EQ(world->initializations,1u);
        };
        if (mode == 0) check.template operator()<DirectionCosineIeqJeq,DispIeqJeqO>();
        else if (mode == 1) check.template operator()<DirectionCosineIeqtJeq,DispIeqtJeqO>();
        else if (mode == 2) check.template operator()<DirectionCosineIetJeq,DispIetJeqO>();
        else check.template operator()<DirectionCosineIeqsJeqs,DispIeqsJeqsO>();
    }
}

TEST(ConstVelConstraint, ConstantVelocityJointLifecycleAndOwnedCosines) {
    for (bool withForces : {false,true}) {
        SCOPED_TRACE(withForces);
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto joint=ConstantVelocityJoint::With(); f.system->addJoint(joint);
        joint->connectsItoJ(i,j); i=joint->eFrmI; j=joint->eFrmJ;
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqJeqO>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        // This pass creates the joint's constraints; the ordered System pass
        // then initializes their registered dependencies before the consumers.
        joint->initializeGlobally();
        ASSERT_EQ(joint->constraints->size(),4u);
        auto c=std::dynamic_pointer_cast<ConstVelConstraintIeJe>(joint->constraints->back());
        ASSERT_TRUE(c); EXPECT_EQ(typeid(*c),typeid(ConstVelConstraintIeJe));
        auto a01=std::make_shared<CountedConstVelCosine<DirectionCosineIeqJeq>>(i,j,0,1);
        auto a10=std::make_shared<CountedConstVelCosine<DirectionCosineIeqJeq>>(i,j,1,0);
        for (const auto& cosine : {a01,a10}) { cosine->initialize(); cosine->owner=c.get(); }
        c->aA01IeJe=a01; c->aA10IeJe=a10;
        c->initializeLocally(); f.system->initializeGlobally();
        EXPECT_EQ(c->dispIeJeO,world);
        EXPECT_EQ(world->owner,f.system.get());
        EXPECT_EQ(world->initializations,1u);
        EXPECT_EQ(a01->initializations,1u); EXPECT_EQ(a10->initializations,1u);
        EXPECT_EQ(a01->root(),f.system.get()); EXPECT_EQ(a10->root(),f.system.get());
        ASSERT_EQ(f.system->dispIeJeOs->size(),1u);
        const auto dispatch=[&](void(Item::*phase)(),bool updating) {
            world->updates=world->calculations=a01->updates=a10->updates=0;
            bool reached=false;
            const auto visit=[&](auto item) {
                (item.get()->*phase)();
                if (item==joint) {
                    reached=true;
                    EXPECT_NEAR(c->aG,independentConstVelExpression(c),1e-12);
                    EXPECT_EQ(world->updates,updating ? 1u : 0u);
                    EXPECT_EQ(world->calculations,updating ? 1u : 0u);
                    EXPECT_EQ(a01->updates,updating ? 1u : 0u);
                    EXPECT_EQ(a10->updates,updating ? 1u : 0u);
                    EXPECT_EQ(c->type(),essential);
                }
            };
            if (withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(visit);
            else f.system->partsJointsMotionsLimitsDo(visit);
            EXPECT_TRUE(reached);
        };
        const std::array<void(Item::*)(),10> phases={&Item::postInput,&Item::postPosICIteration,
            &Item::preVelIC,&Item::preAccIC,&Item::preStatic,&Item::postStaticIteration,
            &Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput,&Item::prePosIC};
        for (size_t n=0; n<phases.size(); ++n) {
            SCOPED_TRACE(n);
            auto q=col({0.11+0.01*n,-0.07,0.19-0.005*n,0.97}); q->normalizeSelf();
            f.parts[0]->setqE(q);
            f.parts[1]->setqX(col({1.1+0.13*n,0.8,-0.4}));
            dispatch(phases[n],true);
            // Output completion does not refresh these ordinary quantities.
            dispatch(&Item::postDynOutput,false);
        }
        for (size_t n=0; n<3; ++n) { f.parts[n]->iqX(7*n); f.parts[n]->iqE(7*n+3); }
        c->iG=24; dispatch(&Item::useEquationNumbers,false); c->lam=2.3;
        auto row=FullColumn<double>::With(25,0); c->fillPosICError(row);
        EXPECT_NEAR(row->at(24),independentConstVelExpression(c),1e-12);
        // Translation does not enter this orientation constraint.
        for (size_t n=0; n<3; ++n) for (size_t a=0; a<3; ++a) EXPECT_DOUBLE_EQ(row->at(7*n+a),0);
        EXPECT_EQ(world->initializations,1u);
        EXPECT_EQ(a01->initializations,1u); EXPECT_EQ(a10->initializations,1u);
    }
}

namespace {
    template<class T,class Reference>
    void checkConsolidatedConstraint(DisplacementFixture& f,const std::shared_ptr<T>& c,Reference reference) {
        const auto i=c->eFrmI,j=c->eFrmJ;
        EXPECT_EQ(typeid(*c),typeid(T));
        c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally); systemLifecycle(c,&Item::postInput); c->setConstant(0.17);
        c->iG = f.stateSize; c->useEquationNumbers(); c->lam = 2.3;
        const auto state = f.state();
        const size_t n = f.stateSize+1;
        const auto update = [&](FColDsptr q) { f.apply(q); systemLifecycle(c,&Item::postPosICIteration); };
        const auto residual = [&]() {
            auto result = FullColumn<double>::With(n,0);
            c->fillPosICError(result); return result;
        };
        update(state);
        const auto base = residual();
        EXPECT_NEAR(base->at(c->iG),reference(),1e-13);
        auto jac = std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosICJacob(jac);
        constexpr double h = 1e-6;
        auto numericalGradient = FullColumn<double>::With(f.stateSize,0);
        for (size_t b=0; b<n; ++b) {
            SCOPED_TRACE(b);
            auto plus=state->copy(),minus=state->copy();
            if (b<f.stateSize) { plus->at(b)+=h; minus->at(b)-=h; }
            else c->lam=2.3+h;
            update(plus); const auto rp=residual(); const auto vp=reference();
            if (b==f.stateSize) c->lam=2.3-h;
            update(minus); const auto rm=residual(); const auto vm=reference();
            if (b<f.stateSize) {
                numericalGradient->at(b)=(vp-vm)/(2*h);
                EXPECT_NEAR(base->at(b),2.3*numericalGradient->at(b),8e-8);
            }
            for (size_t a=0; a<n; ++a) {
                SCOPED_TRACE(a);
                EXPECT_NEAR(entry(jac,a,b),(rp->at(a)-rm->at(a))/(2*h),8e-7);
            }
            c->lam=2.3; update(state);
        }
        auto kine=std::make_shared<SparseMatrix<double>>(n,n);
        auto vel=std::make_shared<SparseMatrix<double>>(n,n);
        auto acc=std::make_shared<SparseMatrix<double>>(n,n);
        auto stat=std::make_shared<SparseMatrix<double>>(n,n);
        c->fillPosKineJacob(kine); c->fillVelICJacob(vel);
        c->fillAccICIterJacob(acc); c->fillStaticJacob(stat);
        for (size_t a=0; a<n; ++a) for (size_t b=0; b<n; ++b) {
            const double full=entry(jac,a,b);
            EXPECT_NEAR(entry(kine,a,b),a==c->iG ? full : 0,1e-12);
            EXPECT_NEAR(entry(vel,a,b),(a==c->iG || b==c->iG) ? full : 0,1e-12);
            EXPECT_NEAR(entry(acc,a,b),entry(vel,a,b),1e-12);
            EXPECT_NEAR(entry(stat,a,b),full,1e-12);
        }
        auto fpy=std::make_shared<SparseMatrix<double>>(n,n);
        auto fpydot=std::make_shared<SparseMatrix<double>>(n,n);
        c->fillpFpy(fpy); c->fillpFpydot(fpydot);
        for (size_t a=0; a<n; ++a) for (size_t b=0; b<n; ++b) {
            EXPECT_NEAR(entry(fpy,a,b),b!=c->iG ? entry(jac,a,b) : 0,1e-12);
            EXPECT_NEAR(entry(fpydot,a,b),b==c->iG ? entry(jac,a,b) : 0,1e-12);
        }
        // Check curvature against the endpoint-axis expression itself, without
        // normalizing perturbed Euler parameters. Include aliased body roles.
        std::vector<size_t> coordinates;
        for (auto frame : {i,j}) if (frame->has_qX()) for (size_t a=0; a<7; ++a) {
            const size_t index=a<3 ? frame->iqX()+a : frame->iqE()+a-3;
            if (std::find(coordinates.begin(),coordinates.end(),index)==coordinates.end())
                coordinates.push_back(index);
        }
        const double h2=2e-4, center=reference();
        const auto value=[&](FColDsptr q) { f.apply(q); return reference(); };
        for (auto a : coordinates) for (auto b : coordinates) {
            SCOPED_TRACE(::testing::Message()<<a<<","<<b);
            const auto numericalHessian=[&](double step) {
                if (a==b) {
                    auto plus=state->copy(),minus=state->copy(); plus->at(a)+=step; minus->at(a)-=step;
                    return (value(plus)-2*center+value(minus))/(step*step);
                }
                auto pp=state->copy(),pm=state->copy(),mp=state->copy(),mm=state->copy();
                pp->at(a)+=step; pp->at(b)+=step; pm->at(a)+=step; pm->at(b)-=step;
                mp->at(a)-=step; mp->at(b)+=step; mm->at(a)-=step; mm->at(b)-=step;
                return (value(pp)-value(pm)-value(mp)+value(mm))/(4*step*step);
            };
            const double coarse=numericalHessian(h2),fine=numericalHessian(h2/2);
            // Remove the leading O(h^2) truncation error independently of the
            // analytical Hessian; important for the shared-body squared norm.
            const double expected=(4*fine-coarse)/3;
            EXPECT_NEAR(entry(jac,a,b),2.3*expected,8e-6);
        }
        update(state);
        auto staticError=FullColumn<double>::With(n,0),dynError=FullColumn<double>::With(n,0);
        c->fillStaticError(staticError); c->fillDynError(dynError);
        for (size_t a=0; a<n; ++a) {
            EXPECT_NEAR(staticError->at(a),base->at(a),1e-12);
            EXPECT_NEAR(dynError->at(a),base->at(a),1e-12);
        }
        auto velocity=FullColumn<double>::With(n,0.61);
        systemLifecycle(c,&Item::preVelIC); c->fillVelICError(velocity);
        for (size_t a=0; a<n; ++a) EXPECT_DOUBLE_EQ(velocity->at(a),0.61);
        // Independent time difference includes both endpoint rates and accelerations.
        auto rates=FullColumn<double>::With(f.stateSize,0);
        auto accelerations=FullColumn<double>::With(f.stateSize,0);
        for (size_t a=0; a<f.stateSize; ++a) {
            rates->at(a)=0.07+0.013*a; accelerations->at(a)=-0.08+0.009*a;
        }
        // System preparation clears accelerations; assign the independent state afterwards.
        systemLifecycle(c,&Item::preAccIC);
        for (auto part : f.parts) {
            part->setqsudot(rates);
            auto pf=part->partFrame;
            pf->qXddotState=FullColumn<double>::With(3,0);
            pf->qEddotState=FullColumn<double>::With(4,0);
            for (size_t a=0; a<3; ++a) pf->qXddotState->at(a)=accelerations->at(pf->iqX()+a);
            for (size_t a=0; a<4; ++a) pf->qEddotState->at(a)=accelerations->at(pf->iqE()+a);
        }

        c->lam=2.3;
        auto error=FullColumn<double>::With(n,0);
        c->fillAccICIterError(error);
        const double dt=1e-4, v0=reference();
        auto forward=state->copy(),backward=state->copy();
        for (size_t a=0; a<f.stateSize; ++a) {
            forward->at(a)+=dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
            backward->at(a)+=-dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
        }
        f.apply(forward); const double vf=reference();
        f.apply(backward); const double vb=reference();
        EXPECT_NEAR(error->at(c->iG),(vf-2*v0+vb)/(dt*dt),2e-6);
        for (size_t a=0; a<f.stateSize; ++a) EXPECT_NEAR(error->at(a),base->at(a),1e-12);
        update(state);
        // Reaction reporting must add to the caller's existing force/torque.
        auto force=FullColumn<double>::With(3,0.41),torque=FullColumn<double>::With(3,0.71);
        c->addToJointForceI(force); c->addToJointTorqueI(torque);
        if (i->getPartFrame()!=j->getPartFrame()) {
            auto expectedForce=FullColumn<double>::With(3,0),generalized=FullColumn<double>::With(4,0);
            for (size_t a=0;a<3;++a) expectedForce->at(a)=2.3*numericalGradient->at(i->iqX()+a);
            for (size_t a=0;a<4;++a) generalized->at(a)=2.3*numericalGradient->at(i->iqE()+a);
            const auto moment=i->getprOeOpE()->transposeTimesFullColumn(expectedForce);
            const auto expectedTorque=i->aBOp()->timesFullColumn(generalized->minusFullColumn(moment))->times(0.5);
            for (size_t a=0;a<3;++a) {
                EXPECT_NEAR(force->at(a),0.41+expectedForce->at(a),1e-8);
                EXPECT_NEAR(torque->at(a),0.71+expectedTorque->at(a),1e-8);
            }
        }
    }
}

namespace {
    double independentRelativeAngle(EndFrmsptr i,EndFrmsptr j) {
        const auto x=j->aAjOe(0);
        return std::atan2(i->aAjOe(1)->dot(x),i->aAjOe(0)->dot(x));
    }
    double independentOrbit(EndFrmsptr i,EndFrmsptr j,double& initial) {
        const auto r=independentIe(i,j);
        const double principal=std::atan2(r->at(1),r->at(0));
        // Legacy input selects [0,2*pi) for the left half-plane, and the
        // principal branch for the right half-plane. Later values are continuous.
        if (!std::isfinite(initial)) initial=r->at(0)<=0 && principal<0 ? principal+2*std::numbers::pi : principal;
        return initial+std::remainder(principal-initial,2*std::numbers::pi);
    }
    template<class T>
    void checkConsolidatedFamily() {
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto fixed=marker(f.system->asmFrame,"consolidatedFixed")->endFrames->at(0);
        auto same=marker(f.parts[0]->partFrame,"consolidatedShared")->endFrames->at(0);
        auto rotation=EulerParameters<double>::With({0.2,-0.1,0.3,0.9}); rotation->normalizeSelf(); rotation->calcABC();
        same->getMarkerFrame()->aApm=rotation->aA; same->getMarkerFrame()->rpmp=col({1.3,0.5,-0.4});
        fixed->getMarkerFrame()->aApm=rotation->aA;
        fixed->getMarkerFrame()->initializeLocally(); same->getMarkerFrame()->initializeLocally();
        fixed->getMarkerFrame()->initializeGlobally(); same->getMarkerFrame()->initializeGlobally();
        f.apply(f.state());
        std::vector<EndFrmsptr> endpoints={j,same};
        if constexpr (std::is_same_v<T,DistanceConstraintIeJe>) endpoints.push_back(fixed);
        for (auto b : endpoints) {
            SCOPED_TRACE(::testing::Message()<<typeid(T).name()<<":"<<b->has_qX()<<":"<<(b==same));
            auto c=T::With(i,b);
            if constexpr (std::is_same_v<T,GearConstraintIeJe>) {c->radiusI=2; c->radiusJ=3;}
            if constexpr (std::is_same_v<T,RackPinConstraintIeJe>) c->pitchRadius=0.8;
            if constexpr (std::is_same_v<T,ScrewConstraintIeJe>) c->pitch=0.6;
            double orbitIJ=std::numeric_limits<double>::quiet_NaN(),orbitJI=orbitIJ;
            const auto reference=[&]() {
                if constexpr (std::is_same_v<T,DistanceConstraintIeJe>) return b->rOeO->minusFullColumn(i->rOeO)->length()-c->aConstant;
                if constexpr (std::is_same_v<T,DistancexyConstraintIeJe>) {
                    const auto r=independentIe(i,b); return r->at(0)*r->at(0)+r->at(1)*r->at(1)-c->aConstant*c->aConstant;
                }
                if constexpr (std::is_same_v<T,GearConstraintIeJe>) return independentOrbit(b,i,orbitJI)+(2.0/3)*independentOrbit(i,b,orbitIJ)-c->aConstant;
                if constexpr (std::is_same_v<T,RackPinConstraintIeJe>) return independentIe(i,b)->at(0)+0.8*independentRelativeAngle(i,b)-c->aConstant;
                if constexpr (std::is_same_v<T,ScrewConstraintIeJe>) return 2*std::numbers::pi*independentIe(i,b)->at(2)-0.6*independentRelativeAngle(i,b)-c->aConstant;
            };
            checkConsolidatedConstraint(f,c,reference);
        }
    }
}

TEST(ConsolidatedConstraints, DistanceAssemblyAccelerationAndReactions) { checkConsolidatedFamily<DistanceConstraintIeJe>(); }
TEST(ConsolidatedConstraints, DistancexyAssemblyAccelerationAndReactions) { checkConsolidatedFamily<DistancexyConstraintIeJe>(); }
TEST(ConsolidatedConstraints, GearAssemblyAccelerationAndReactions) { checkConsolidatedFamily<GearConstraintIeJe>(); }
TEST(ConsolidatedConstraints, RackPinAssemblyAccelerationAndReactions) { checkConsolidatedFamily<RackPinConstraintIeJe>(); }
TEST(ConsolidatedConstraints, ScrewAssemblyAccelerationAndReactions) { checkConsolidatedFamily<ScrewConstraintIeJe>(); }

TEST(ConsolidatedConstraints, FactoriesAndDirectInitializationRejectUnsupportedEndpoints) {
    DisplacementFixture f;
    auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto fixed=marker(f.system->asmFrame,"consolidatedFactoryFixed")->endFrames->at(0);
    auto qt=EndFrameqt::With("consolidatedQT"); qt->setMarkerFrame(i->getMarkerFrame());
    auto t=EndFramet::With("consolidatedT"); t->setMarkerFrame(fixed->getMarkerFrame());
    const std::vector<EndFrmsptr> frames={nullptr,i,j,fixed,qt,t,f.frames[0]};
    const auto check=[&]<class T>() {
        for (auto a : frames) for (auto b : frames) {
            bool supported=(a==i || a==j) && (b==i || b==j);
            if constexpr (std::is_same_v<T,DistanceConstraintIeJe>)
                supported=supported || ((a==i || a==j) && b==fixed) || (a==qt && (b==i || b==j));
            if (supported) {
                auto c=T::With(a,b); EXPECT_EQ(typeid(*c),typeid(T));
                T direct(a,b); EXPECT_NO_THROW(direct.initialize());
            } else {
                EXPECT_THROW(T::With(a,b),SimulationStoppingError);
                T direct(a,b); EXPECT_THROW(direct.initialize(),SimulationStoppingError);
            }
        }
    };
    check.template operator()<DistanceConstraintIeJe>();
    check.template operator()<DistancexyConstraintIeJe>();
    check.template operator()<GearConstraintIeJe>();
    check.template operator()<RackPinConstraintIeJe>();
    check.template operator()<ScrewConstraintIeJe>();
    EXPECT_THROW(RackPinConstraintIeJe::With(),SimulationStoppingError);
}

TEST(PrescribedDistanceConstraint, IndependentTimeAndMixedDerivativesAndAcceleration) {
    for (bool sameBody : {false,true}) {
        DisplacementFixture f;
        auto i=prescribedTranslationFrame(f,true);
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        if (sameBody) {
            auto support=marker(f.parts[0]->partFrame,"prescribedDistanceShared");
            support->rpmp=col({1.3,0.5,-0.4});
            support->initializeLocally(); support->initializeGlobally();
            j=support->endFrames->at(0);
        }
        auto c=DistanceConstraintIeJe::With(i,j);
        c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally);
        systemLifecycle(c,&Item::postInput); c->iG=24; c->useEquationNumbers(); c->setConstant(0.17);
        auto essentialGroup=std::make_shared<std::vector<std::shared_ptr<Constraint>>>();
        c->fillEssenConstraints(essentialGroup); ASSERT_EQ(essentialGroup->size(),1u);
        EXPECT_EQ(essentialGroup->front(),c);
        const auto state=f.state();
        const auto reference=[&](double time,FColDsptr q) {
            f.system->mbdTimeValue(time); f.apply(q); systemLifecycle(c,&Item::postPosICIteration);
            return j->rOeO->minusFullColumn(i->rOeO)->length()-0.17;
        };
        for (double time : {0.0,0.4,0.9}) {
            SCOPED_TRACE(::testing::Message()<<sameBody<<":"<<time);
            const double center=reference(time,state);
            EXPECT_NEAR(c->aG,center,1e-12); EXPECT_EQ(c->type(),essential);
            auto jacobian=std::make_shared<SparseMatrix<double>>(25,25); c->fillPosKineJacob(jacobian);
            const double hq=1e-6;
            for (size_t a=0;a<f.stateSize;++a) {
                auto plus=state->copy(),minus=state->copy(); plus->at(a)+=hq; minus->at(a)-=hq;
                EXPECT_NEAR(entry(jacobian,24,a),(reference(time,plus)-reference(time,minus))/(2*hq),5e-8);
            }
            reference(time,state); systemLifecycle(c,&Item::preVelIC);
            auto velocity=FullColumn<double>::With(25,0.61); c->fillVelICError(velocity);
            const double ht=1e-5,gt=c->pGpt;
            EXPECT_NEAR(gt,(reference(time+ht,state)-reference(time-ht,state))/(2*ht),4e-8);
            EXPECT_NEAR(velocity->at(24),0.61-gt,1e-12);
            for (size_t a=0;a<24;++a) EXPECT_DOUBLE_EQ(velocity->at(a),0.61);
            reference(time,state); systemLifecycle(c,&Item::preAccIC);
            const std::array<FRowDsptr,4> mixed={c->ppGpXIpt,c->ppGpEIpt,c->ppGpXJpt,c->ppGpEJpt};
            const std::array<size_t,4> offsets={i->iqX(),i->iqE(),j->iqX(),j->iqE()};
            const std::array<size_t,4> widths={3,4,3,4};
            auto combined=FullColumn<double>::With(f.stateSize,0);
            for (size_t block=0;block<4;++block) {
                ASSERT_TRUE(mixed[block]);
                combined->atiplusFullVectortimes(offsets[block],mixed[block],1.0);
            }
            const double hmix=1e-4,htt=2e-4;
            EXPECT_NEAR(c->ppGptpt,(reference(time+htt,state)-2*center+reference(time-htt,state))/(htt*htt),3e-6);
            for (size_t a=0;a<f.stateSize;++a) {
                auto plus=state->copy(),minus=state->copy(); plus->at(a)+=hmix; minus->at(a)-=hmix;
                const double numerical=(reference(time+hmix,plus)-reference(time-hmix,plus)
                    -reference(time+hmix,minus)+reference(time-hmix,minus))/(4*hmix*hmix);
                EXPECT_NEAR(combined->at(a),numerical,3e-6) << "coordinate " << a;
            }
            // All rates together, then each coordinate role separately. The
            // latter cases expose a missing XI/EI/XJ/EJ mixed-time contribution.
            for (size_t mode=0;mode<5;++mode) {
                SCOPED_TRACE(mode);
                auto rates=FullColumn<double>::With(f.stateSize,0),accelerations=FullColumn<double>::With(f.stateSize,0);
                for (size_t a=0;a<21;++a) {
                    accelerations->at(a)=-0.08+0.009*a;
                    if (mode==0) rates->at(a)=0.07+0.013*a;
                }
                if (mode>0) for (size_t a=0;a<widths[mode-1];++a)
                    rates->at(offsets[mode-1]+a)=0.1+0.07*a;
                reference(time,state); systemLifecycle(c,&Item::preAccIC);
                // System preparation resets accelerations; assign them afterwards.
                for (const auto& part : f.parts) {
                    part->setqsudot(rates); auto pf=part->partFrame;
                    for (size_t a=0;a<3;++a) pf->qXddotState->at(a)=accelerations->at(pf->iqX()+a);
                    for (size_t a=0;a<4;++a) pf->qEddotState->at(a)=accelerations->at(pf->iqE()+a);
                }
                reference(time,state); c->lam=2.3;
                auto error=FullColumn<double>::With(25,0.41); c->fillAccICIterError(error);
                auto forward=state->copy(),backward=state->copy(); const double dt=2e-4;
                for (size_t a=0;a<f.stateSize;++a) {
                    forward->at(a)+=dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                    backward->at(a)+=-dt*rates->at(a)+0.5*dt*dt*accelerations->at(a);
                    EXPECT_NEAR(error->at(a),0.41+2.3*entry(jacobian,24,a),1e-12);
                }
                EXPECT_NEAR(error->at(24),0.41+
                    (reference(time+dt,forward)-2*center+reference(time-dt,backward))/(dt*dt),5e-6);
            }
            reference(time,state);
        }
    }
}

TEST(PrescribedDistanceConstraint, AnalyticForcingAtZeroRateAndOrdinaryControl) {
    DisplacementFixture f;
    for (size_t n=0;n<3;++n) {
        f.parts[n]->setqX(col({0,0,0})); f.parts[n]->setqE(col({0,0,0,1}));
        f.frames[n]->getMarkerFrame()->rpmp=col({0,0,0});
        f.frames[n]->getMarkerFrame()->initializeLocally();
    }
    f.parts[1]->setqX(col({3,4,0}));
    auto i=prescribedTranslationFrame(f,true,false);
    auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
    auto c=DistanceConstraintIeJe::With(i,j);
    c->initializeLocally(); systemLifecycle(c,&Item::initializeGlobally); systemLifecycle(c,&Item::postInput);
    c->iG=24; c->useEquationNumbers();
    auto rates=FullColumn<double>::With(f.stateSize,0);
    for (double time : {0.0,0.2,0.7,-0.3}) {
        SCOPED_TRACE(time); f.system->mbdTimeValue(time); systemLifecycle(c,&Item::preVelIC);
        const double x=3-time*time,distance=std::hypot(x,4);
        const double gt=-2*time*x/distance;
        const double gtt=(4*time*time-2*x)/distance-4*time*time*x*x/(distance*distance*distance);
        EXPECT_NEAR(c->pGpt,gt,1e-12); EXPECT_EQ(c->type(),essential);
        auto velocity=FullColumn<double>::With(25,0.61); c->fillVelICError(velocity);
        EXPECT_NEAR(velocity->at(24),0.61-gt,1e-12);
        systemLifecycle(c,&Item::preAccIC);
        for (const auto& part : f.parts) part->setqsudot(rates);
        c->lam=0; auto error=FullColumn<double>::With(25,0); c->fillAccICIterError(error);
        EXPECT_NEAR(c->ppGptpt,gtt,1e-12); EXPECT_NEAR(error->at(24),gtt,1e-12);
        if (time==0) { EXPECT_DOUBLE_EQ(c->pGpt,0); EXPECT_NEAR(error->at(24),-1.2,1e-12); }
    }
    auto ordinary=DistanceConstraintIeJe::With(f.frames[0]->getMarkerFrame()->endFrames->at(0),j);
    ordinary->initializeLocally(); systemLifecycle(ordinary,&Item::initializeGlobally); systemLifecycle(ordinary,&Item::postInput);
    ordinary->iG=24; ordinary->useEquationNumbers(); systemLifecycle(ordinary,&Item::preVelIC);
    EXPECT_EQ(ordinary->type(),displacement); EXPECT_DOUBLE_EQ(ordinary->pGpt,0);
    auto velocity=FullColumn<double>::With(25,0.61); ordinary->fillVelICError(velocity);
    EXPECT_DOUBLE_EQ(velocity->at(24),0.61);
    systemLifecycle(ordinary,&Item::preAccIC); ordinary->lam=0;
    EXPECT_DOUBLE_EQ(ordinary->ppGptpt,0); EXPECT_FALSE(ordinary->ppGpXIpt); EXPECT_FALSE(ordinary->ppGpEIpt);
    EXPECT_FALSE(ordinary->ppGpXJpt); EXPECT_FALSE(ordinary->ppGpEJpt);
    for (const auto& part : f.parts) part->setqsudot(rates);
    auto error=FullColumn<double>::With(25,0); ordinary->fillAccICIterError(error);
    EXPECT_DOUBLE_EQ(error->maxMagnitude(),0);
}

TEST(PrescribedDistanceConstraint, BothTraversalsConsumeScheduledDerivativesExactlyOnce) {
    class CountedDistance : public DistIeJe {
    public:
        CountedDistance(EndFrmsptr i,EndFrmsptr j) : DistIeJe(i,j) {}
        void initializeGlobally() override { ++initializations; DistIeJe::initializeGlobally(); }
        void simUpdateAll() override { ++updates; DistIeJe::simUpdateAll(); }
        size_t initializations=0,updates=0;
    };
    for (bool withForces : {false,true}) {
        DisplacementFixture f; auto i=prescribedTranslationFrame(f,true);
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqtJeqO>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        auto c=DistanceConstraintIeJe::With(i,j);
        auto distance=std::make_shared<CountedDistance>(i,j); distance->initialize(); distance->owner=c.get(); c->distIeJe=distance;
        auto joint=JointIJ::With(); f.system->addJoint(joint); joint->addConstraint(c);
        c->initializeLocally(); f.system->initializeGlobally();
        EXPECT_EQ(c->dispIeJeO,world); EXPECT_EQ(distance->dispIeJeO,world);
        EXPECT_EQ(world->owner,f.system.get()); EXPECT_EQ(distance->owner,c.get());
        EXPECT_EQ(world->initializations,1u); EXPECT_EQ(distance->initializations,1u);
        const std::array<void(Item::*)(),9> phases={&Item::postInput,&Item::postPosICIteration,
            &Item::preVelIC,&Item::preAccIC,&Item::preStatic,&Item::postStaticIteration,
            &Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for (size_t n=0;n<phases.size();++n) {
            SCOPED_TRACE(::testing::Message()<<withForces<<":"<<n);
            f.system->mbdTimeValue(0.1+0.07*n); f.parts[1]->setqX(col({2+0.1*n,1,3}));
            world->updates=world->calculations=distance->updates=0; bool reached=false;
            const auto visit=[&](auto item) {
                (item.get()->*phases[n])();
                if (item==joint) {
                    reached=true;
                    EXPECT_NEAR(c->aG,j->rOeO->minusFullColumn(i->rOeO)->length(),1e-12);
                    EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u); EXPECT_EQ(distance->updates,1u);
                    if (phases[n]==&Item::preVelIC) EXPECT_NEAR(c->pGpt,distance->pvaluept(),1e-12);
                    if (phases[n]==&Item::preAccIC) {
                        EXPECT_NEAR(c->ppGptpt,distance->ppvalueptpt(),1e-12);
                        ASSERT_TRUE(c->ppGpXIpt); ASSERT_TRUE(c->ppGpEIpt); ASSERT_TRUE(c->ppGpXJpt); ASSERT_TRUE(c->ppGpEJpt);
                    }
                }
            };
            if (withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(visit);
            else f.system->partsJointsMotionsLimitsDo(visit);
            EXPECT_TRUE(reached);
        }
    }
}

TEST(ConsolidatedConstraints, ActualJointsConsumeScheduledCachesInBothTraversals) {
    const auto check=[&]<class Joint,class ConstraintClass>(bool withForces) {
        DisplacementFixture f;
        auto i=f.frames[0]->getMarkerFrame()->endFrames->at(0);
        auto j=f.frames[1]->getMarkerFrame()->endFrames->at(0);
        auto joint=Joint::With(); f.system->addJoint(joint); joint->connectsItoJ(i,j);
        i=joint->eFrmI; j=joint->eFrmJ;
        if constexpr (std::is_same_v<Joint,GearJoint>) { joint->radiusI=2; joint->radiusJ=3; }
        if constexpr (std::is_same_v<Joint,RackPinJoint>) joint->pitchRadius=0.8;
        if constexpr (std::is_same_v<Joint,ScrewJoint>) joint->pitch=0.6;
        auto world=std::make_shared<CountedWorldDisplacement<DispIeqJeqO>>(i,j);
        world->initialize(); world->owner=f.system.get(); f.system->dispIeJeOs->push_back(world);
        std::shared_ptr<CountedWorldDisplacement<DispIeqJeqO>> reverseWorld;
        std::shared_ptr<CountedWorldDisplacement<DispIeqJeqIeq>> local,reverseLocal;
        if constexpr (!std::is_same_v<ConstraintClass,DistanceConstraintIeJe>) {
            local=std::make_shared<CountedWorldDisplacement<DispIeqJeqIeq>>(i,j);
            local->initialize(); f.system->useUniqueDispIeJeIe(local);
        }
        if constexpr (std::is_same_v<ConstraintClass,GearConstraintIeJe>) {
            reverseWorld=std::make_shared<CountedWorldDisplacement<DispIeqJeqO>>(j,i);
            reverseWorld->initialize(); reverseWorld->owner=f.system.get(); f.system->dispIeJeOs->push_back(reverseWorld);
            reverseLocal=std::make_shared<CountedWorldDisplacement<DispIeqJeqIeq>>(j,i);
            reverseLocal->initialize(); f.system->useUniqueDispIeJeIe(reverseLocal);
        }
        joint->initializeGlobally();
        std::shared_ptr<ConstraintClass> c;
        for (const auto& candidate : *joint->constraints)
            if (auto found=std::dynamic_pointer_cast<ConstraintClass>(candidate)) c=found;
        ASSERT_TRUE(c); EXPECT_EQ(typeid(*c),typeid(ConstraintClass));
        c->initializeLocally(); f.system->initializeGlobally();
        EXPECT_EQ(c->dispIeJeO,world); EXPECT_EQ(world->initializations,1u); EXPECT_EQ(world->owner,f.system.get());
        if (local) { EXPECT_EQ(local->initializations,1u); EXPECT_EQ(local->owner,f.system.get()); }
        if (reverseWorld) EXPECT_EQ(reverseWorld->initializations,1u);
        if (reverseLocal) EXPECT_EQ(reverseLocal->initializations,1u);
        if constexpr (std::is_same_v<ConstraintClass,DistanceConstraintIeJe>) {
            EXPECT_EQ(c->distIeJe->owner,c.get()); EXPECT_EQ(c->distIeJe->dispIeJeO,world);
        }
        if constexpr (std::is_same_v<ConstraintClass,DistancexyConstraintIeJe>) {
            EXPECT_EQ(c->xIeJeIe->owner,c.get()); EXPECT_EQ(c->yIeJeIe->owner,c.get());
            EXPECT_EQ(c->xIeJeIe->dispIeJeIe,local); EXPECT_EQ(c->yIeJeIe->dispIeJeIe,local);
        }
        if constexpr (std::is_same_v<ConstraintClass,GearConstraintIeJe>) {
            EXPECT_EQ(c->orbitIeJe->owner,c.get()); EXPECT_EQ(c->orbitJeIe->owner,c.get());
            EXPECT_EQ(c->orbitIeJe->xIeJeIe->dispIeJeIe,local);
            EXPECT_EQ(c->orbitJeIe->xIeJeIe->dispIeJeIe,reverseLocal);
        }
        if constexpr (std::is_same_v<ConstraintClass,RackPinConstraintIeJe>) {
            EXPECT_EQ(c->xIeJeIe->owner,c.get()); EXPECT_EQ(c->thezIeJe->owner,c.get()); EXPECT_EQ(c->xIeJeIe->dispIeJeIe,local);
        }
        if constexpr (std::is_same_v<ConstraintClass,ScrewConstraintIeJe>) {
            EXPECT_EQ(c->zIeJeIe->owner,c.get()); EXPECT_EQ(c->thezIeJe->owner,c.get()); EXPECT_EQ(c->zIeJeIe->dispIeJeIe,local);
        }
        double orbitIJ=std::numeric_limits<double>::quiet_NaN(),orbitJI=orbitIJ;
        const auto reference=[&]() {
            if constexpr (std::is_same_v<ConstraintClass,DistanceConstraintIeJe>) return j->rOeO->minusFullColumn(i->rOeO)->length()-c->aConstant;
            if constexpr (std::is_same_v<ConstraintClass,DistancexyConstraintIeJe>) {
                const auto r=independentIe(i,j); return r->at(0)*r->at(0)+r->at(1)*r->at(1)-c->aConstant*c->aConstant;
            }
            if constexpr (std::is_same_v<ConstraintClass,GearConstraintIeJe>) return independentOrbit(j,i,orbitJI)+(2.0/3)*independentOrbit(i,j,orbitIJ)-c->aConstant;
            if constexpr (std::is_same_v<ConstraintClass,RackPinConstraintIeJe>) return independentIe(i,j)->at(0)+0.8*independentRelativeAngle(i,j)-c->aConstant;
            if constexpr (std::is_same_v<ConstraintClass,ScrewConstraintIeJe>) return 2*std::numbers::pi*independentIe(i,j)->at(2)-0.6*independentRelativeAngle(i,j)-c->aConstant;
        };
        const std::array<void(Item::*)(),9> phases={&Item::postInput,&Item::postPosICIteration,
            &Item::preVelIC,&Item::preAccIC,&Item::preStatic,&Item::postStaticIteration,
            &Item::postDynPredictor,&Item::postDynCorrectorIteration,&Item::preDynOutput};
        for (size_t n=0;n<phases.size();++n) {
            SCOPED_TRACE(::testing::Message()<<typeid(ConstraintClass).name()<<":"<<withForces<<":"<<n);
            auto q=col({0.11+0.01*n,-0.07,0.19-0.005*n,0.97}); q->normalizeSelf(); f.parts[0]->setqE(q);
            f.parts[1]->setqX(col({1.6+0.07*n,0.8,-0.4}));
            world->updates=world->calculations=0;
            if (local) local->updates=local->calculations=0;
            if (reverseWorld) reverseWorld->updates=reverseWorld->calculations=0;
            if (reverseLocal) reverseLocal->updates=reverseLocal->calculations=0;
            bool reached=false;
            const auto visit=[&](auto item) {
                (item.get()->*phases[n])();
                if (item==joint) {
                    reached=true; EXPECT_NEAR(c->aG,reference(),1e-12);
                    EXPECT_EQ(world->updates,1u); EXPECT_EQ(world->calculations,1u);
                    if (local) { EXPECT_EQ(local->updates,1u); EXPECT_EQ(local->calculations,1u); }
                    if (reverseWorld) { EXPECT_EQ(reverseWorld->updates,1u); EXPECT_EQ(reverseWorld->calculations,1u); }
                    if (reverseLocal) { EXPECT_EQ(reverseLocal->updates,1u); EXPECT_EQ(reverseLocal->calculations,1u); }
                }
            };
            if (withForces) f.system->partsJointsMotionsLimitsForcesTorquesDo(visit);
            else f.system->partsJointsMotionsLimitsDo(visit);
            EXPECT_TRUE(reached);
        }
    };
    for (bool withForces : {false,true}) {
        check.template operator()<SphSphJoint,DistanceConstraintIeJe>(withForces);
        check.template operator()<RevRevJoint,DistancexyConstraintIeJe>(withForces);
        check.template operator()<GearJoint,GearConstraintIeJe>(withForces);
        check.template operator()<RackPinJoint,RackPinConstraintIeJe>(withForces);
        check.template operator()<ScrewJoint,ScrewConstraintIeJe>(withForces);
    }
}
