#include "NumericalChecks.h"
#include "ConstantGravity.h"
#include "DynIntegrator.h"
#include "Part.h"
#include "System.h"
#include "SystemSolver.h"
#include "NormalBasicDAEIntegrator.h"
#include "StableBackwardDifference.h"
#include "ExactPendulum.h"
#include <gtest/gtest.h>
#include <cmath>
#include <iomanip>
#include <limits>
#include <numbers>
#include <sstream>

namespace {
    using Column = MbD::FullColumn<double>;

    TEST(DAECorrectorRoundoff, OnlyStalledTranslationalBalancesUseForceMagnitudes)
    {
        // One unit mass with equal gravity and momentum rate. Hold the
        // Jacobian fixed to probe the boundary independently of BDF history.
        auto model = MbD::System::With();
        auto body = MbD::Part::With();
        body->m = 1.0;
        body->pXdot = Column::With(3, 0.0);
        body->pXdot->at(2) = -1024.0;
        model->addPart(body);
        struct CountingGravity : MbD::ConstantGravity {
            int calls = 0;
            void fillDynError(MbD::FColDsptr column) override
            {
                ++calls;
                ConstantGravity::fillDynError(column);
            }
        };
        auto gravity = std::make_shared<CountingGravity>();
        gravity->initialize();
        gravity->gXYZ = body->pXdot->copy();
        model->addGravity(gravity);
        auto dynamics = MbD::DynIntegrator::With();
        dynamics->setSystem(model->systemSolver.get());
        dynamics->assignEquationNumbers();
        body->useEquationNumbers();
        auto step = MbD::BasicDAEIntegrator::With();
        step->setSystem(dynamics.get());
        const auto n = dynamics->neqn;
        const auto row = body->iqX() + 2;
        step->corAbsTol = Column::With(n, 1e-12);

        struct FixedJacobian : MbD::DAECorrector {
            void fillPyPx() override {}
        } corrector;
        corrector.setSystem(step.get());
        corrector.x = Column::With(n, 1.0);
        corrector.y = Column::With(n, 0.0);
        corrector.pypx = std::make_shared<MbD::SparseMatrix<double>>(n, n);
        corrector.pypx->atijput(row, row, 1.0);
        corrector.iterNo = 1;
        corrector.dxNorm = 10.0;
        corrector.dxNorms = std::make_shared<std::vector<double>>(2, 10.0);

        constexpr double bound = 8 * std::numeric_limits<double>::epsilon() * 2048;
        corrector.y->at(row) = std::numeric_limits<double>::epsilon();
        EXPECT_TRUE(corrector.isConverged());
        EXPECT_EQ(gravity->calls, 0); // Original Jacobian check suffices.
        corrector.y->at(row) = bound;
        EXPECT_TRUE(corrector.isConverged());
        EXPECT_EQ(gravity->calls, 1);
        EXPECT_EQ(corrector.y->at(row), bound);
        corrector.y->at(row) = std::nextafter(bound, 1.0);
        EXPECT_FALSE(corrector.isConverged());
        corrector.y->at(row) = 1.0;
        EXPECT_FALSE(corrector.isConverged());
        corrector.y->at(row) = std::numeric_limits<double>::quiet_NaN();
        EXPECT_FALSE(corrector.isConverged());
        corrector.y->at(row) = std::numeric_limits<double>::infinity();
        EXPECT_FALSE(corrector.isConverged());

        corrector.y->at(row) = bound;
        corrector.y->at(row + 1) = bound; // Rotational equation.
        EXPECT_FALSE(corrector.isConverged());
        corrector.y->at(row + 1) = 0.0;
        corrector.dxNorms->at(0) = 100.0;
        EXPECT_FALSE(corrector.isConverged());
        corrector.dxNorms->at(0) = 10.0;
        gravity->gXYZ->at(2) = std::numeric_limits<double>::infinity();
        EXPECT_FALSE(corrector.isConverged());
    }

    // Previous intervals are equal. Only the final interval changes.
    template<class History>
    auto prepare(size_t order, double h, double ratio, History history)
    {
        auto step = MbD::NormalBasicDAEIntegrator::With();
        step->setorder(order);
        step->settime(0.0);
        step->h = h;
        for (size_t i = 0; i <= order; ++i) {
            const double t = -h*(1.0 + i/ratio);
            step->tpast->push_back(t);
            step->ypast->push_back(history(t));
        }
        step->calcOperatorMatrix();
        const size_t n = step->ypast->front()->size();
        step->y = Column::With(n, 0.0);
        step->integAbsTol = Column::With(n, 1.0);
        step->integRelTol = Column::With(n, 0.0);
        return step;
    }

    TEST(BdfEstimator, ExactHistory)
    {
        std::ostringstream log;
        log << std::scientific << std::setprecision(12);
        const MbD::ExactPendulum pendulum(std::numbers::pi/2.0, 0.0, 1.0);
        auto state = [&](double t) {
            const auto ref = pendulum.result(1.5+t);
            const double x = std::sin(ref.theta), y = -std::cos(ref.theta);
            auto a = Column::With(5);
            a->at(0) = x;
            a->at(1) = y;
            a->at(2) = -y*ref.omega;
            a->at(3) = x*ref.omega;
            a->at(4) = ref.omega*ref.omega-y;
            return a;
        };
        for (size_t k = 1; k <= 5; ++k) {
            for (double ratio : {0.5, 1.0, 2.0}) {
                for (double h : {0.125, 0.0625, 0.03125}) {
                    SCOPED_TRACE(testing::Message() << k << " " << ratio << " " << h);
                    auto poly = prepare(k,h,ratio,[&](double t) {
                        return Column::With(1,std::pow(t,static_cast<int>(k+1)));
                    });
                    // Solve D_k y = 0 at t = 0 for the prescribed derivative
                    // of t^(k+1). Check against the interpolation remainder.
                    double product = 1.0, slope = 0.0;
                    for (size_t j = 0; j < k; ++j) {
                        const double d = -poly->tpast->at(j);
                        product *= d;
                        slope += 1.0/d;
                    }
                    const double expected = product/slope;
                    poly->y->at(0) = -poly->yDeriv(1)->at(0)/poly->correctorBDF()->pvdotpv();
                    EXPECT_NEAR(poly->y->at(0),expected,1.0e-9*expected);
                    poly->calcTruncError();
                    const double term = std::pow(h,static_cast<int>(k+1));
                    const double predicted = term*(1.0+expected/(product*(-poly->tpast->back())));
                    EXPECT_NEAR(poly->truncError,predicted,1.0e-9*predicted);

                    // D_k y = y, y(0) = 1.0 analytically.
                    auto exp = prepare(k,h,ratio,[](double t) { return Column::With(1,std::exp(t)); });
                    exp->y->at(0) = -exp->yDeriv(1)->at(0)/(exp->correctorBDF()->pvdotpv()-1.0);
                    exp->calcTruncError();
                    const double scalar = std::abs(exp->y->at(0)-1.0);

                    // D_k q = v, D_k v = gravity - lambda*q, q.q = 1.
                    // Write D_k z = a*z + b. Eliminate v and normalize the
                    // resulting vector to solve the implicit equations directly.
                    auto dae = prepare(k,h,ratio,state);
                    dae->integRelTol->at(4) = std::numeric_limits<double>::min();
                    const auto b = dae->yDeriv(1);
                    const double a = dae->correctorBDF()->pvdotpv();
                    const double X = -a*b->at(0)-b->at(2);
                    const double Y = -a*b->at(1)-b->at(3)-1.0;
                    const double norm = std::hypot(X,Y);
                    auto& z = *dae->y;
                    z.at(0) = X/norm;
                    z.at(1) = Y/norm;
                    z.at(2) = a*z.at(0)+b->at(0);
                    z.at(3) = a*z.at(1)+b->at(1);
                    z.at(4) = norm-a*a;
                    const auto dz = dae->yDeriv(1);
                    EXPECT_NEAR(std::hypot(z.at(0),z.at(1)),1.0,1.0e-14);
                    for (size_t i = 0; i < 2; ++i) {
                        EXPECT_NEAR(dz->at(i),z.at(i+2),1.0e-11);
                        EXPECT_NEAR(dz->at(i+2)+z.at(4)*z.at(i),i == 0 ? 0.0 : -1.0,1.0e-10);
                    }
                    dae->calcTruncError();
                    const auto err = dae->y->minusFullColumn(state(0.0));
                    const double actual = dae->integErrorNormFromwrt(err,dae->y);
                    const double pos = std::hypot(err->at(0),err->at(1));
                    const double vel = std::hypot(err->at(2),err->at(3));
                    const double radial = z.at(0)*err->at(2)+z.at(1)*err->at(3);
                    const double tangent = z.at(0)*err->at(3)-z.at(1)*err->at(2);
                    const double residual = z.at(0)*z.at(2)+z.at(1)*z.at(3);
                    EXPECT_NEAR(std::hypot(radial,tangent),vel,1.0e-14);
                    const auto higher = dae->dyOrderPlusOnedt();
                    const double scale = term/std::tgamma(k+2.0);
                    const double posEstimate = scale*std::hypot(higher->at(0),higher->at(1));
                    const double velEstimate = scale*std::hypot(higher->at(2),higher->at(3));
                    EXPECT_NEAR(dae->truncError,0.5*std::hypot(posEstimate,velEstimate),1.0e-14);
                    EXPECT_NEAR(actual,0.5*std::hypot(pos,vel),1.0e-14);
                    ASSERT_PRED2(regression::finiteGreaterThan, poly->truncError, 0.0);
                    ASSERT_PRED2(regression::finiteGreaterThan, exp->truncError, 0.0);
                    ASSERT_PRED2(regression::finiteGreaterThan, dae->truncError, 0.0);
                    log << "BDF," << k << ',' << ratio << ',' << h << ',' << expected << ','
                        << poly->truncError << ',' << scalar << ',' << exp->truncError << ','
                        << actual << ',' << dae->truncError << ',' << pos << ',' << vel << ','
                        << radial << ',' << tangent << ',' << residual << ','
                        << posEstimate << ',' << velEstimate << '\n';
                }
            }
        }
        std::cout << log.str();
    }
}
