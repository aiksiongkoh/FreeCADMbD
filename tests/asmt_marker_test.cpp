#include "pch.h"
#include "ASMTAssembly.h"
#include "ASMTPart.h"
#include "ASMTSimulationParameters.h"
#include "ASMTMarker.h"
#include "ASMTPrincipalMassMarker.h"
#include "ASMTRefPoint.h"
#include "ASMTRefCurve.h"
#include "ASMTCurveMarker.h"
#include "EndFrame.h"
#include "Part.h"
#include "ConstantGravity.h"
#include <array>
#include <cmath>
#include <numbers>

using namespace MbD;

namespace {
using Vec = std::array<double, 3>;
using Mat = std::array<Vec, 3>;
const Mat identity{{{1,0,0},{0,1,0},{0,0,1}}};
const Mat rx{{{1,0,0},{0,0,-1},{0,1,0}}};
const Mat ry{{{0,0,1},{0,1,0},{-1,0,0}}};
const Mat rz{{{0,-1,0},{1,0,0},{0,0,1}}};

Vec rotateVector(const Mat& a, const Vec& v) {
    Vec result{};
    for (size_t i=0; i<3; ++i)
        for (size_t j=0; j<3; ++j) result[i] += a[i][j]*v[j];
    return result;
}
Vec add(Vec a, const Vec& b) {
    for (size_t i=0; i<3; ++i) a[i] += b[i];
    return a;
}
Mat multiply(const Mat& a, const Mat& b) {
    Mat result{};
    for (size_t i=0; i<3; ++i)
        for (size_t j=0; j<3; ++j)
            for (size_t k=0; k<3; ++k) result[i][j] += a[i][k]*b[k][j];
    return result;
}
void setRotation(const std::shared_ptr<ASMTSpatialItem>& item, const Mat& a) {
    item->setRotationMatrix(a[0][0],a[0][1],a[0][2],a[1][0],a[1][1],a[1][2],a[2][0],a[2][1],a[2][2]);
}
void expectPosition(FColDsptr actual, const Vec& expected) {
    ASSERT_TRUE(actual);
    for (size_t i=0; i<3; ++i) {
        SCOPED_TRACE(i);
        EXPECT_NEAR(actual->at(i),expected[i],1.0e-12);
    }
}
void expectRotation(FMatDsptr actual, const Mat& expected) {
    ASSERT_TRUE(actual);
    for (size_t i=0; i<3; ++i)
        for (size_t j=0; j<3; ++j) {
            SCOPED_TRACE(::testing::Message() << i << "," << j);
            EXPECT_NEAR(actual->at(i)->at(j),expected[i][j],1e-12);
        }
}
std::shared_ptr<ASMTPart> addPart(const std::shared_ptr<ASMTAssembly>& assembly) {
    auto part=ASMTPart::With();
    part->name="Part";
    part->setPosition3D(3,4,5);
    setRotation(part,rz);
    part->principalMassMarker->setPosition3D(0.2,-0.3,0.4);
    setRotation(part->principalMassMarker,rx);
    assembly->addPart(part);
    return part;
}
void start(const std::shared_ptr<ASMTAssembly>& assembly) {
    assembly->mbdSystem=System::With();
    assembly->createMbD();
    do {
        assembly->mbdSystem->initializeLocally();
        assembly->mbdSystem->initializeGlobally();
    } while (assembly->mbdSystem->hasChanged);
    assembly->mbdSystem->partsJointsMotionsLimitsForcesTorquesDo([](auto item) { item->postInput(); });
}
}

TEST(ASMTMarkerVerification, SolverOwnsIndependentSIInputs) {
    auto assembly = ASMTAssembly::With();
    auto part = addPart(assembly);
    auto mass = part->principalMassMarker;
    mass->setMass(2.5);
    mass->setMomentOfInertias(3.0, 4.0, 5.0);
    assembly->constantGravity->setg(0.0, -9.81, 0.0);
    start(assembly);
    auto body = std::static_pointer_cast<Part>(part->mbdObject);
    auto gravity = std::static_pointer_cast<ConstantGravity>(assembly->constantGravity->mbdObject);
    EXPECT_DOUBLE_EQ(2.5, body->m);
    expectPosition(body->qX(), Vec{3.3, 4.2, 5.4});
    mass->momentOfInertias->at(0) = 3.5;
    EXPECT_DOUBLE_EQ(3.0, body->aJ->at(0));
    body->aJ->at(1) = 4.5;
    EXPECT_DOUBLE_EQ(4.0, mass->momentOfInertias->at(1));
    assembly->constantGravity->g->at(1) = -1.0;
    EXPECT_DOUBLE_EQ(-9.81, gravity->gXYZ->at(1));
    gravity->gXYZ->at(0) = 1.0;
    EXPECT_DOUBLE_EQ(0.0, assembly->constantGravity->g->at(0));
}

TEST(ASMTMarkerVerification, OrdinaryWorldPose) {
    for (bool moving : {false,true}) {
        SCOPED_TRACE(moving);
        auto assembly=ASMTAssembly::With();
        auto part=addPart(assembly);
        auto ref=ASMTRefPoint::With();
        ref->setPosition3D(1,2,3);
        setRotation(ref,ry);
        if (moving) part->addRefPoint(ref); else assembly->addRefPoint(ref);
        auto marker=ASMTMarker::With();
        marker->name="Attachment";
        marker->setPosition3D(0.5,-0.25,0.75);
        setRotation(marker,rx);
        ref->addMarker(marker);
        const auto supportR=moving ? rz : identity;
        const Vec supportX=moving ? Vec{3,4,5} : Vec{0,0,0};
        const auto expected=add(supportX,rotateVector(supportR,add(Vec{1,2,3},rotateVector(ry,Vec{0.5,-0.25,0.75}))));
        const auto orientation=multiply(multiply(supportR,ry),rx);
        expectPosition(marker->rOfO(),expected);
        expectRotation(marker->aAOf(),orientation);
        start(assembly);
        auto frame=std::dynamic_pointer_cast<EndFrame>(marker->mbdObject);
        ASSERT_TRUE(frame);
        expectPosition(frame->rOeO,expected);
        expectRotation(frame->aAOe,orientation);
    }
}

TEST(ASMTMarkerVerification, PrincipalMassWorldPose) {
    auto assembly=ASMTAssembly::With();
    auto part=addPart(assembly);
    auto mass=part->principalMassMarker;
    const auto expected=add(Vec{3,4,5},rotateVector(rz,Vec{0.2,-0.3,0.4}));
    const auto orientation=multiply(rz,rx);
    // The principal mass marker coincides with MbDPart's frame p, not ASMTPart's P.
    std::shared_ptr<ASMTMarker> marker=mass;
    expectPosition(marker->rpmp(),Vec{0,0,0});
    expectRotation(marker->aApm(),identity);
    expectPosition(mass->position3D,Vec{0.2,-0.3,0.4});
    expectRotation(mass->rotationMatrix,rx);
    expectPosition(mass->rOfO(),expected);
    expectRotation(mass->aAOf(),orientation);
    start(assembly);
    auto frame=std::dynamic_pointer_cast<EndFrame>(mass->mbdObject);
    ASSERT_TRUE(frame);
    expectRotation(frame->getMarkerFrame()->aApm,identity);
    expectPosition(frame->getMarkerFrame()->rpmp,Vec{0,0,0});
    expectPosition(frame->rOeO,expected);
    expectRotation(frame->aAOe,orientation);
}

TEST(ASMTMarkerVerification, IndexedFixedTransforms) {
    auto assembly=ASMTAssembly::With();
    auto part=addPart(assembly);
    auto ref=ASMTRefPoint::With();
    ref->setPosition3D(1,2,3);
    setRotation(ref,ry);
    part->addRefPoint(ref);
    auto marker=ASMTMarker::With();
    marker->setPosition3D(0.5,-0.25,0.75);
    setRotation(marker,rx);
    ref->addMarker(marker);
    // Two independently specified body history samples: identity, then +90 degrees Z.
    for (size_t sample=0; sample<2; ++sample) {
        part->xs->push_back(3+sample); part->ys->push_back(4); part->zs->push_back(5);
        part->bryxs->push_back(0); part->bryys->push_back(0);
        part->bryzs->push_back(sample*std::acos(-1.0)/2);
        const auto rotation=sample ? rz : identity;
        const Vec origin{3.0+sample,4,5};
        expectPosition(marker->rOfO(sample),add(origin,rotateVector(rotation,add(Vec{1,2,3},rotateVector(ry,Vec{0.5,-0.25,0.75})))));
        expectRotation(marker->aAOf(sample),multiply(multiply(rotation,ry),rx));
        expectPosition(part->principalMassMarker->rOfO(sample),add(origin,rotateVector(rotation,Vec{0.2,-0.3,0.4})));
        expectRotation(part->principalMassMarker->aAOf(sample),multiply(rotation,rx));
    }
}

TEST(ASMTMarkerVerification, MovingReferenceFrameAndTranslationInvariance) {
    auto assembly=ASMTAssembly::With();
    auto part=addPart(assembly);
    setRotation(assembly,rz);
    assembly->setVelocity3D(3,4,5);
    assembly->setOmega3D(0,0,2);
    part->setPosition3D(1,2,3);
    part->setVelocity3D(4,-1,2);
    part->setOmega3D(1,0,0);
    auto ref=ASMTRefPoint::With();
    ref->setPosition3D(1,0,0);
    setRotation(ref,ry);
    part->addRefPoint(ref);
    auto marker=ASMTMarker::With();
    marker->setPosition3D(0,0,2);
    ref->addMarker(marker);

    // Owner rotation sends (1,2,3) to (-2,1,3), producing (-2,-4,0)
    // transport velocity. Relative velocity becomes (1,4,2) in world axes.
    for (double shift : {0.0, 0x1p60, -0x1p60}) {
        assembly->setPosition3D(shift,-shift,shift);
        expectPosition(part->vOfO(0),{2,4,7});
        expectPosition(part->omeOfO(0),{0,1,2});
        // The two fixed offsets sum to (-3,0,0) in world axes.
        expectPosition(marker->vFfF(0),{0,0,0});
        expectPosition(marker->omeFfF(0),{0,0,0});
        expectPosition(marker->vOfO(0),{2,-2,10});
        expectPosition(marker->omeOfO(0),{0,1,2});
    }
    part->vFfF(0)->at(0)=42;
    part->omeFfF(0)->at(0)=42;
    expectPosition(part->velocity3D,{4,-1,2});
    expectPosition(part->omega3D,{1,0,0});
}

TEST(ASMTMarkerVerification, IndexedVelocityUsesMatchingRatesAndOrientation) {
    auto assembly=ASMTAssembly::With();
    auto part=addPart(assembly);
    auto marker=part->principalMassMarker;
    marker->setPosition3D(2,0,0);
    for (size_t i=0; i<2; ++i) {
        part->bryxs->push_back(0); part->bryys->push_back(0);
        part->bryzs->push_back(i*std::numbers::pi/2);
        part->vxs->push_back(1+i); part->vys->push_back(3); part->vzs->push_back(4);
        part->omexs->push_back(0); part->omeys->push_back(0); part->omezs->push_back(5+i);
    }
    part->setVelocity3D(99,99,99);
    part->setOmega3D(99,99,99);
    expectPosition(marker->vOfO(1),{-10,3,4});
    expectPosition(marker->vOfO(0),{1,13,4});
    expectPosition(marker->omeOfO(0),{0,0,5});
    expectPosition(marker->omeOfO(1),{0,0,6});
    EXPECT_THROW(part->vFfF(2),std::out_of_range);
    EXPECT_THROW(part->omeFfF(2),std::out_of_range);
}

TEST(ASMTMarkerVerification, DrivenShaftMarkerMatchesCircularMotion) {
    auto assembly=ASMTAssembly::assemblyFromFile(std::string(TEST_DATA_PATH)+"/ASMT/Gears.asmt");
    auto part=assembly->partNamed("/Gears/Part1");
    ASSERT_TRUE(part);
    auto params=assembly->simulationParameters;
    params->tend=0.5;
    params->hout=0.125;
    assembly->runScheduledWithPositionRetry(ScheduledAnalysis::Dynamic, ScalingMode::Automatic);
    ASSERT_TRUE(assembly->simulationSucceeded()) << assembly->simulationErrorMessage();
    ASSERT_EQ(6u,assembly->times->size());
    auto probe=ASMTRefPoint::With();
    probe->setPosition3D(2,0,0);
    part->addRefPoint(probe);
    constexpr double w=2*std::numbers::pi;
    for (size_t i=1; i<assembly->times->size(); ++i) {
        const double angle=w*assembly->times->at(i);
        auto velocity=probe->vOfO(i);
        EXPECT_NEAR(-2*w*std::sin(angle),velocity->at(0),1e-7);
        EXPECT_NEAR( 2*w*std::cos(angle),velocity->at(1),1e-7);
        EXPECT_NEAR(0,velocity->at(2),1e-7);
        EXPECT_NEAR(w,probe->omeOfO(i)->at(2),1e-7);
    }
}

TEST(ASMTMarkerVerification, CurveEndpointsAgainstAnalyticalGeometry) {
    for (bool moving : {false,true})
        for (auto profile : {ASMTRefCurve::Profile::Circle,ASMTRefCurve::Profile::Ellipse,ASMTRefCurve::Profile::Line}) {
            SCOPED_TRACE(::testing::Message() << moving << "," << int(profile));
            auto assembly=ASMTAssembly::With();
            auto part=addPart(assembly);
            auto curve=ASMTRefCurve::With();
            curve->profile=profile; curve->xRadius=2; curve->yRadius=0.75;
            curve->direction={0.6,0.8,0};
            curve->setPosition3D(1,2,3); setRotation(curve,ry);
            if (moving) { curve->owner=part.get(); part->refCurves->push_back(curve); }
            else { curve->owner=assembly.get(); assembly->refCurves->push_back(curve); }
            for (double s : {-0.7,0.0,1.2}) {
                auto marker=ASMTCurveMarker::With();
                marker->name=std::to_string(s); marker->parameter=s;
                curve->addMarker(marker);
            }
            start(assembly);
            for (auto marker : *curve->markers) {
                const double s=std::static_pointer_cast<ASMTCurveMarker>(marker)->parameter;
                SCOPED_TRACE(s);
                const bool line=profile==ASMTRefCurve::Profile::Line;
                const double b=profile==ASMTRefCurve::Profile::Circle ? 2 : 0.75;
                const Vec local=line ? Vec{0.6*s,0.8*s,0} : Vec{2*std::cos(s),b*std::sin(s),0};
                const Vec derivative=line ? Vec{0.6,0.8,0} : Vec{-2*std::sin(s),b*std::cos(s),0};
                const double speed=std::hypot(derivative[0],derivative[1]);
                // Endpoint axes: tangent, local +Z, tangent cross +Z.
                const Mat axes{{{derivative[0]/speed,0,derivative[1]/speed},
                                {derivative[1]/speed,0,-derivative[0]/speed},{0,1,0}}};
                const auto support=moving ? rz : identity;
                const Vec origin=moving ? Vec{3,4,5} : Vec{0,0,0};
                auto frame=std::dynamic_pointer_cast<EndFrame>(marker->mbdObject);
                ASSERT_TRUE(frame);
                EXPECT_TRUE(frame->has_s());
                expectPosition(frame->rOeO,add(origin,rotateVector(support,add(Vec{1,2,3},rotateVector(ry,local)))));
                expectRotation(frame->aAOe,multiply(multiply(support,ry),axes));
            }
        }
}
