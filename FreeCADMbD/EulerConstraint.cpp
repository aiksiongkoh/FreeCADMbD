/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "EulerConstraint.h"
#include "ConstraintRate.h"
#include "Item.h"
#include "PartFrame.h"

using namespace MbD;

EulerConstraint::EulerConstraint(const std::string& str) : Constraint(str)
{
    throw SimulationStoppingError("To be implemented.");
}

std::shared_ptr<EulerConstraint> EulerConstraint::With()
{
    auto inst = std::make_shared<EulerConstraint>();
    inst->initialize();
    return inst;
}

std::shared_ptr<EulerConstraint> EulerConstraint::With(const std::string& str)
{
    auto inst = std::make_shared<EulerConstraint>(str);
    inst->initialize();
    return inst;
}

void EulerConstraint::initialize()
{
    Constraint::initialize();
    pGpE = FullRow<double>::With(4);
}

void EulerConstraint::simUpdateAll()
{
    auto qE = static_cast<PartFrame*>(owner)->qEState;
    aG = qE->sumOfSquares() - 1.0;
    for (size_t i = 0; i < 4; i++)
    {
        pGpE->at(i) = 2.0 * qE->at(i);
    }
}

void EulerConstraint::useEquationNumbers()
{
    iqE = static_cast<PartFrame*>(owner)->iqEState;
}

void EulerConstraint::fillPosICError(FColDsptr col)
{
    Constraint::fillPosICError(col);
    col->atiplusFullVectortimes(iqE, pGpE, lam);
}

void EulerConstraint::fillPosICJacob(SpMatDsptr mat)
{
    //"ppGpEpE is a diag(2,2,2,2)."
    mat->atijplusFullRow(iG, iqE, pGpE);
    mat->atijplusFullColumn(iqE, iG, pGpE->transpose());
    auto twolam = 2.0 * lam;
    for (size_t i = 0; i < 4; i++)
    {
        auto ii = iqE + i;
        mat->atijplusNumber(ii, ii, twolam);
    }
}

void EulerConstraint::fillConstraintRate(ConstraintRate& rate) const
{
    for (size_t i = 0; i < 4; ++i)
        rate.add(iqE + i, 2.0 * rate.velocity(iqE + i));
}

void EulerConstraint::fillPosKineJacob(SpMatDsptr mat)
{
    mat->atijplusFullRow(iG, iqE, pGpE);
}

void EulerConstraint::fillVelICJacob(SpMatDsptr mat)
{
    mat->atijplusFullRow(iG, iqE, pGpE);
    mat->atijplusFullColumn(iqE, iG, pGpE->transpose());
}

void EulerConstraint::fillAccICIterError(FColDsptr col)
{
    //"qdotT[ppGpqpq]*qdot."
    //"qdotT[2 2 2 2 diag]*qdot."

    col->atiplusFullVectortimes(iqE, pGpE, lam);
    auto partFrame = static_cast<PartFrame*>(owner);
    double sum = pGpE->timesFullColumn(partFrame->qEddotState);
    sum += 2.0 * partFrame->qEdotState->sumOfSquares();
    col->atiplusNumber(iG, sum);
}

void EulerConstraint::fillpFpy(SpMatDsptr mat)
{
    //"ppGpEpE is a diag(2,2,2,2)."
    mat->atijplusFullRow(iG, iqE, pGpE);
    auto twolam = 2.0 * lam;
    for (size_t i = 0; i < 4; i++)
    {
        auto ii = iqE + i;
        mat->atijplusNumber(ii, ii, twolam);
    }
}

void EulerConstraint::fillpFpydot(SpMatDsptr mat)
{
    mat->atijplusFullColumn(iqE, iG, pGpE->transpose());
}

std::string EulerConstraint::constraintSpec()
{
    return "EulerConstraint";
}
