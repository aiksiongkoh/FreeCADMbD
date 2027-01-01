/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
#include <algorithm>
#include <fstream>

#include "ASMTAssembly.h"
#include "ASMTSpatialContainer.h"
#include "ASMTFields.h"
#include "ASMTRefPoint.h"
#include "ASMTRefCurve.h"
#include "ASMTRefSurface.h"
#include "ASMTMarker.h"
#include "ASMTCurveMarker.h"
#include "EndFrame.h"
#include "ASMTPrincipalMassMarker.h"
#include "Units.h"
#include "Part.h"
#include "System.h"
#include "PosVelAccData.h"
#include "SimulationStoppingError.h"
#include "EulerAngles.h"

#include <cmath>
#include <map>
#include <set>
#include <sstream>

using namespace MbD;

void ASMTSpatialContainer::initialize()
{
    refPoints = std::make_shared<std::vector<std::shared_ptr<ASMTRefPoint>>>();
    refCurves = std::make_shared<std::vector<std::shared_ptr<ASMTRefCurve>>>();
    refSurfaces = std::make_shared<std::vector<std::shared_ptr<ASMTRefSurface>>>();

    xs = FullRow<double>::With();
    ys = FullRow<double>::With();
    zs = FullRow<double>::With();
    bryxs = FullRow<double>::With();
    bryys = FullRow<double>::With();
    bryzs = FullRow<double>::With();
    vxs = FullRow<double>::With();
    vys = FullRow<double>::With();
    vzs = FullRow<double>::With();
    omexs = FullRow<double>::With();
    omeys = FullRow<double>::With();
    omezs = FullRow<double>::With();
    axs = FullRow<double>::With();
    ays = FullRow<double>::With();
    azs = FullRow<double>::With();
    alpxs = FullRow<double>::With();
    alpys = FullRow<double>::With();
    alpzs = FullRow<double>::With();
}

void ASMTSpatialContainer::clearSimulationResults()
{
    resultInput.reset();
    displayedState.reset();
    dataSeries->clear();
    for (const auto& row : {xs, ys, zs, bryxs, bryys, bryzs,
                            vxs, vys, vzs, omexs, omeys, omezs,
                            axs, ays, azs, alpxs, alpys, alpzs})
        if (row) row->clear();
}

std::string ASMTSpatialContainer::reportComparisonWith(std::shared_ptr<ASMTItem> otherItem)
{
    auto report = ASMTSpatialItem::reportComparisonWith(otherItem);
    if (!report.empty())
    {
        return report;
    }
    auto other = std::dynamic_pointer_cast<ASMTSpatialContainer>(otherItem);
    if (!other)
    {
        return fullName("") + " comparison item is not an ASMTSpatialContainer.\n";
    }
    if (!velocity3D->equaltol(other->velocity3D, 1.0e-9))
    {
        std::ostringstream stream;
        stream << fullName("") << " velocity3D " << *velocity3D << " != " << *other->velocity3D << "\n";
        return stream.str();
    }
    if (!omega3D->equaltol(other->omega3D, 1.0e-9))
    {
        std::ostringstream stream;
        stream << fullName("") << " omega3D " << *omega3D << " != " << *other->omega3D << "\n";
        return stream.str();
    }
    report = ASMTSpatialContainer::itemCollectionComparisonWith("refPoint", refPoints, other->refPoints);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTSpatialContainer::itemCollectionComparisonWith("refCurve", refCurves, other->refCurves);
    if (!report.empty())
    {
        return report;
    }
    report = ASMTSpatialContainer::itemCollectionComparisonWith("refSurface", refSurfaces, other->refSurfaces);
    if (!report.empty())
    {
        return report;
    }
    return std::string{};
}

void ASMTSpatialContainer::readRefPoints(std::vector<std::string> &lines)
{
    readStringNoSpacesOffTopEqualOrThrow(lines, "RefPoints");
    refPoints->clear();
    auto it = std::find_if(lines.begin(), lines.end(), [](const std::string &s)
                           { return s.find("RefCurves") != std::string::npos; });
    std::vector<std::string> refPointsLines(lines.begin(), it);
    while (!refPointsLines.empty())
    {
        readRefPoint(refPointsLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTSpatialContainer::readRefPoint(std::vector<std::string> &lines)
{
    readStringNoSpacesOffTopEqualOrThrow(lines, "RefPoint");
    auto refPoint = ASMTRefPoint::With();
    refPoint->owner = this;
    refPoint->parseASMT(lines);
    refPoints->push_back(refPoint);
}

void ASMTSpatialContainer::readRefCurves(std::vector<std::string> &lines)
{
    readStringNoSpacesOffTopEqualOrThrow(lines, "RefCurves");
    refCurves->clear();
    auto it = std::find_if(lines.begin(), lines.end(), [](const std::string &s)
                           { return s.find("RefSurfaces") != std::string::npos; });
    std::vector<std::string> refCurvesLines(lines.begin(), it);
    while (!refCurvesLines.empty())
    {
        readRefCurve(refCurvesLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTSpatialContainer::readRefCurve(std::vector<std::string> &lines)
{
    readStringNoSpacesOffTopEqualOrThrow(lines,"RefCurve");
    auto curve = ASMTRefCurve::With();
    curve->owner = this;
    curve->parseASMT(lines);
    refCurves->push_back(curve);
}

void ASMTSpatialContainer::readRefSurfaces(std::vector<std::string> &lines)
{
    readStringNoSpacesOffTopEqualOrThrow(lines, "RefSurfaces");
    refSurfaces->clear();
    auto it = std::find_if(lines.begin(), lines.end(), [](const std::string &s)
                           { return s.find("Part") != std::string::npos; });
    std::vector<std::string> refSurfacesLines(lines.begin(), it);
    while (!refSurfacesLines.empty())
    {
        readRefSurface(refSurfacesLines);
    }
    lines.erase(lines.begin(), it);
}

void ASMTSpatialContainer::readRefSurface(std::vector<std::string> &)
{
    throw SimulationStoppingError("Unsupported ASMT RefSurface in '" + fullName("") +
        "'. Surface geometry cannot be loaded from RefSurfaces.");
}

void ASMTSpatialContainer::readXs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "X", inxs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readYs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "Y", inys);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readZs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "Z", inzs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readBryantxs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "Bryantx", inbryxs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readBryantys(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "Bryanty", inbryys);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readBryantzs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "Bryantz", inbryzs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readVXs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "VX", invxs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readVYs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "VY", invys);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readVZs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "VZ", invzs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readOmegaXs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "OmegaX", inomexs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readOmegaYs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "OmegaY", inomeys);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readOmegaZs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "OmegaZ", inomezs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readAXs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "AX", inaxs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readAYs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "AY", inays);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readAZs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "AZ", inazs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readAlphaXs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "AlphaX", inalpxs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readAlphaYs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "AlphaY", inalpys);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::readAlphaZs(std::vector<std::string> &lines)
{
    std::string str = lines[0];
    readDoublesInto(str, "AlphaZ", inalpzs);
    lines.erase(lines.begin());
}

void ASMTSpatialContainer::createMbD()
{
    for (auto refPoint : *refPoints)
    {
        refPoint->createMbD();
    }
    for (auto refCurve : *refCurves)
    {
        refCurve->createMbD();
    }
    for (auto refSurface : *refSurfaces)
    {
        refSurface->createMbD();
    }
}

FColDsptr ASMTSpatialContainer::omeOpO()
{
    throw SimulationStoppingError("To be implemented.");
}

ASMTSpatialContainer *ASMTSpatialContainer::partOrAssembly()
{
    return this;
}

void ASMTSpatialContainer::updateFromMbD()
{
    auto zero = FullColumn<double>::With(3, 0.0);
    auto identityMat = FullMatrix<double>::With(ListListD{
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {0.0, 0.0, 1.0}});
    auto rOcmO = zero;
    auto aAOp = identityMat;
    auto vOcmO = zero;
    auto omeOPO = zero;
    omega3D = omeOPO;
    auto aOcmO = zero;
    auto alpOPO = zero;
    alpha3D = alpOPO;
    auto rPcmP = zero;
    auto aAPp = identityMat;
    auto aAOP = aAOp->timesTransposeFullMatrix(aAPp);
    rotationMatrix = aAOP;
    auto rPcmO = aAOP->timesFullColumn(rPcmP);
    auto rOPO = rOcmO->minusFullColumn(rPcmO);
    position3D = rOPO;
    auto vOPO = vOcmO->minusFullColumn(omeOPO->cross(rPcmO));
    velocity3D = vOPO;
    auto aOPO = aOcmO->minusFullColumn(alpOPO->cross(rPcmO))->minusFullColumn(omeOPO->cross(omeOPO->cross(rPcmO)));
    acceleration3D = aOPO;
    xs->push_back(rOPO->at(0));
    ys->push_back(rOPO->at(1));
    zs->push_back(rOPO->at(2));
    auto bryantAngles = aAOP->bryantAngles();
    bryxs->push_back(bryantAngles->at(0));
    bryys->push_back(bryantAngles->at(1));
    bryzs->push_back(bryantAngles->at(2));
    // std::cout << "bry " << *bryantAngles << std::endl;
    vxs->push_back(vOPO->at(0));
    vys->push_back(vOPO->at(1));
    vzs->push_back(vOPO->at(2));
    omexs->push_back(omeOPO->at(0));
    omeys->push_back(omeOPO->at(1));
    omezs->push_back(omeOPO->at(2));
    axs->push_back(aOPO->at(0));
    ays->push_back(aOPO->at(1));
    azs->push_back(aOPO->at(2));
    alpxs->push_back(alpOPO->at(0));
    alpys->push_back(alpOPO->at(1));
    alpzs->push_back(alpOPO->at(2));
}

void ASMTSpatialContainer::compareResults2(AnalysisType type)
{
    auto dataIn = std::dynamic_pointer_cast<PosVelAccData>(savedResultFor(type));
    if (!dataIn)
        return;
    auto data = std::dynamic_pointer_cast<PosVelAccData>(dataSeries->back());
    if (!data)
        return;
    auto lambda = [&](std::string name, size_t i, FColDsptr col, FColDsptr incol, size_t nSig, double tol)
    {
        auto val = col->at(i);
        auto inval = incol->at(i);
        auto tol2 = tol / 2.0;
        if (name.find("bry") != std::string::npos)
        {
            if (Numeric::anglesEqual(val, inval, tol2))
                return;
            val = std::remainder(val, 2.0 * std::numbers::pi);     // in [-pi, pi]
            inval = std::remainder(inval, 2.0 * std::numbers::pi); // in [-pi, pi]
        }
        if (std::abs(val) < tol2 && std::abs(inval) < tol2)
            return;
        auto hasOutput = hasOutputEqualTol(name, val, inval, nSig, tol);
        if (hasOutput)
        {
            std::cout << std::endl;
        }
    };
    auto mbdUnts = mbdUnits();
    size_t nDigit = ASMTAssembly::resultComparisonDigits;
    auto factor = std::pow(10, -int(nDigit));
    auto lengthTol = mbdUnts->length * factor;
    auto angleTol = mbdUnts->angle * factor;
    auto velocityTol = mbdUnts->velocity * factor;
    auto omegaTol = mbdUnts->omega * factor;
    auto accelerationTol = mbdUnts->acceleration * factor;
    auto alphaTol = mbdUnts->alpha * factor;

    // Pos
    lambda("x", 0, data->rFfF, dataIn->rFfF, nDigit, lengthTol);
    lambda("y", 1, data->rFfF, dataIn->rFfF, nDigit, lengthTol);
    lambda("z", 2, data->rFfF, dataIn->rFfF, nDigit, lengthTol);
    lambda("bryx", 0, data->bryAngFf, dataIn->bryAngFf, nDigit, angleTol);
    lambda("bryy", 1, data->bryAngFf, dataIn->bryAngFf, nDigit, angleTol);
    lambda("bryz", 2, data->bryAngFf, dataIn->bryAngFf, nDigit, angleTol);
    // Vel
    lambda("vx", 0, data->vFfF, dataIn->vFfF, nDigit, velocityTol);
    lambda("vy", 1, data->vFfF, dataIn->vFfF, nDigit, velocityTol);
    lambda("vz", 2, data->vFfF, dataIn->vFfF, nDigit, velocityTol);
    lambda("omex", 0, data->omeFfF, dataIn->omeFfF, nDigit, omegaTol);
    lambda("omey", 1, data->omeFfF, dataIn->omeFfF, nDigit, omegaTol);
    lambda("omez", 2, data->omeFfF, dataIn->omeFfF, nDigit, omegaTol);
    // Acc
    if (type == AnalysisType::INPUT)
        return;
    lambda("ax", 0, data->aFfF, dataIn->aFfF, nDigit, accelerationTol);
    lambda("ay", 1, data->aFfF, dataIn->aFfF, nDigit, accelerationTol);
    lambda("az", 2, data->aFfF, dataIn->aFfF, nDigit, accelerationTol);
    lambda("alpx", 0, data->alpFfF, dataIn->alpFfF, nDigit, alphaTol);
    lambda("alpy", 1, data->alpFfF, dataIn->alpFfF, nDigit, alphaTol);
    lambda("alpz", 2, data->alpFfF, dataIn->alpFfF, nDigit, alphaTol);
}

void ASMTSpatialContainer::outputResults(AnalysisType)
{
    if (inxs != nullptr && !inxs->empty())
        return;
    auto i = xs->size() - 1;
    std::cout << i << " ";
    std::cout << xs->at(i) << ", " << ys->at(i) << ", " << zs->at(i) << ", ";
    std::cout << bryxs->at(i) << ", " << bryys->at(i) << ", " << bryzs->at(i) << std::endl;
}

void ASMTSpatialContainer::addRefPoint(std::shared_ptr<ASMTRefPoint> refPoint)
{
    refPoints->push_back(refPoint);
    refPoint->owner = this;
}

void ASMTSpatialContainer::addMarker(std::shared_ptr<ASMTMarker> marker)
{
    auto refPoint = ASMTRefPoint::With();
    addRefPoint(refPoint);
    refPoint->addMarker(marker);
}

std::string ASMTSpatialContainer::generateUniqueMarkerName() const
{
    auto aItemList = markerList();
    auto markerNames = std::vector<std::string>();
    for (auto mkr : *aItemList)
    {
        markerNames.push_back(mkr->name);
    }
    std::stringstream ss;
    auto count = 0;
    while (true)
    {
        ss.str("");
        ss << "Marker";
        ss << count;
        if (std::find(markerNames.begin(), markerNames.end(), ss.str()) == markerNames.end())
            break;
        count++;
    }
    return ss.str();
}

std::shared_ptr<std::vector<std::shared_ptr<ASMTMarker>>> ASMTSpatialContainer::markerList() const
{
    auto markers = std::make_shared<std::vector<std::shared_ptr<ASMTMarker>>>();
    for (auto refPoint : *refPoints)
    {
        auto refmarkers = refPoint->markers;
        markers->insert(markers->end(), refmarkers->begin(), refmarkers->end());
    }
    for (auto curve : *refCurves)
        markers->insert(markers->end(),curve->markers->begin(),curve->markers->end());
    return markers;
}

void ASMTSpatialContainer::storeOnLevel(std::ofstream &os, size_t level)
{
    storeSpatialInputs(os, level + 1);
    storeOnLevelRefPoints(os, level + 1);
    storeOnLevelRefCurves(os, level + 1);
    storeOnLevelRefSurfaces(os, level + 1);
}

void ASMTSpatialContainer::setVelocity3D(FColDsptr vec)
{
    velocity3D = vec;
}

void ASMTSpatialContainer::setOmega3D(FColDsptr vec)
{
    omega3D = vec;
}

void ASMTSpatialContainer::readVelocity3D(std::vector<std::string> &lines)
{
    detail::asmt::Fields fields(lines);
    velocity3D = fields.column("Velocity3D");
    fields.consume();
}

void ASMTSpatialContainer::readOmega3D(std::vector<std::string> &lines)
{
    detail::asmt::Fields fields(lines);
    omega3D = fields.column("Omega3D");
    fields.consume();
}

void ASMTSpatialContainer::setVelocity3D(double a, double b, double c)
{
    velocity3D = std::make_shared<FullColumn<double>>(ListD{a, b, c});
}

void ASMTSpatialContainer::setOmega3D(double a, double b, double c)
{
    omega3D = std::make_shared<FullColumn<double>>(ListD{a, b, c});
}

void ASMTSpatialContainer::storeOnLevelVelocity(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "Velocity3D");
    if (vxs == nullptr || vxs->empty())
    {
        storeOnLevelArray(os, level + 1, *velocity3D);
    }
    else
    {
        auto array = getVelocity3D(0);
        storeOnLevelArray(os, level + 1, *array);
    }
}

void ASMTSpatialContainer::storeOnLevelOmega(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "Omega3D");
    if (omexs == nullptr || omexs->empty())
    {
        storeOnLevelArray(os, level + 1, *omega3D);
    }
    else
    {
        auto array = getOmega3D(0);
        storeOnLevelArray(os, level + 1, *array);
    }
}

void ASMTSpatialContainer::storeOnLevelRefPoints(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "RefPoints");
    for (auto refPoint : itemsByName(*refPoints))
    {
        refPoint->storeOnLevel(os, level + 1);
    }
}

void ASMTSpatialContainer::storeOnLevelRefCurves(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "RefCurves");
    for (auto refCurve : itemsByName(*refCurves))
    {
        refCurve->storeOnLevel(os, level + 1);
    }
}

void ASMTSpatialContainer::storeOnLevelRefSurfaces(std::ofstream &os, size_t level)
{
    storeOnLevelString(os, level, "RefSurfaces");
    for (auto refSurface : itemsByName(*refSurfaces))
    {
        refSurface->storeOnLevel(os, level);
    }
}

void ASMTSpatialContainer::storeOnTimeSeries(std::ofstream &os)
{
    storeOnArray(os, "X", xs);
    storeOnArray(os, "Y", ys);
    storeOnArray(os, "Z", zs);
    storeOnArray(os, "Bryantx", bryxs);
    storeOnArray(os, "Bryanty", bryys);
    storeOnArray(os, "Bryantz", bryzs);
    storeOnArray(os, "VX", vxs);
    storeOnArray(os, "VY", vys);
    storeOnArray(os, "VZ", vzs);
    storeOnArray(os, "OmegaX", omexs);
    storeOnArray(os, "OmegaY", omeys);
    storeOnArray(os, "OmegaZ", omezs);
    storeOnArray(os, "AX", axs);
    storeOnArray(os, "AY", ays);
    storeOnArray(os, "AZ", azs);
    storeOnArray(os, "AlphaX", alpxs);
    storeOnArray(os, "AlphaY", alpys);
    storeOnArray(os, "AlphaZ", alpzs);
}

// Before the first sample, use the configured rates just as the indexed
// pose accessors use the configured transform. Never alias mutable inputs.
FColDsptr ASMTSpatialContainer::vFfF(size_t i)
{
    if (!xs || (xs->empty() && vxs->empty() && vys->empty() && vzs->empty()))
        return velocity3D->copy();
    return getVelocity3D(i);
}

FColDsptr ASMTSpatialContainer::omeFfF(size_t i)
{
    if (!xs || (xs->empty() && omexs->empty() && omeys->empty() && omezs->empty()))
        return omega3D->copy();
    return getOmega3D(i);
}

FColDsptr ASMTSpatialContainer::getVelocity3D(size_t i) const
{
    auto vec3 = std::make_shared<FullColumn<double>>(3);
    vec3->atiput(0, vxs->at(i));
    vec3->atiput(1, vys->at(i));
    vec3->atiput(2, vzs->at(i));
    return vec3;
}

FColDsptr ASMTSpatialContainer::getOmega3D(size_t i) const
{
    auto vec3 = std::make_shared<FullColumn<double>>(3);
    vec3->atiput(0, omexs->at(i));
    vec3->atiput(1, omeys->at(i));
    vec3->atiput(2, omezs->at(i));
    return vec3;
}

namespace {
    FColDsptr copyStateVector(const FColDsptr& vector)
    {
        if (!vector || vector->size() != 3 ||
            !std::all_of(vector->begin(), vector->end(), [](double x) { return std::isfinite(x); }))
            throw SimulationStoppingError("ASMT input state requires finite three-component vectors.");
        return vector->copy();
    }

    std::shared_ptr<PosVelAccData> copySpatialState(const PosVelAccData& source)
    {
        const auto& matrix = source.aAFf;
        if (!matrix || matrix->size() != 3)
            throw SimulationStoppingError("ASMT input state requires a 3 by 3 rotation matrix.");
        for (const auto& row : *matrix)
            if (!row || row->size() != 3 ||
                !std::all_of(row->begin(), row->end(), [](double x) { return std::isfinite(x); }))
                throw SimulationStoppingError("ASMT input state requires a finite 3 by 3 rotation matrix.");
        auto data = PosVelAccData::With();
        data->aAFf = matrix->copy();
        data->rFfF = copyStateVector(source.rFfF);
        data->vFfF = copyStateVector(source.vFfF);
        data->omeFfF = copyStateVector(source.omeFfF);
        data->aFfF = copyStateVector(source.aFfF);
        data->alpFfF = copyStateVector(source.alpFfF);
        return data;
    }
}

std::shared_ptr<PosVelAccData> ASMTSpatialContainer::dataFromCurrentState() const
{
    PosVelAccData current;
    current.rFfF = position3D;
    current.aAFf = rotationMatrix;
    current.vFfF = velocity3D;
    current.omeFfF = omega3D;
    current.aFfF = acceleration3D;
    current.alpFfF = alpha3D;
    return copySpatialState(current);
}

struct ASMTSpatialContainer::SpatialState {
    std::shared_ptr<PosVelAccData> spatial;
    // Weak identities keep removed geometry out of the snapshot's ownership.
    using Markers = std::map<std::weak_ptr<ASMTMarker>, double, std::owner_less<>>;
    std::map<std::weak_ptr<ASMTRefItem>, Markers, std::owner_less<>> references;
};

void ASMTSpatialContainer::storeSpatialInputs(std::ofstream& os, size_t level)
{
    if (!resultInput || !xs || xs->empty()) {
        storeOnLevelPosition(os, level);
        storeOnLevelRotationMatrix(os, level);
        storeOnLevelVelocity(os, level);
        storeOnLevelOmega(os, level);
        return;
    }

    // Sample zero has passed through mass-frame and Bryant-angle conversions.
    // Use the exact run inputs unless the user edited a displayed field.
    const auto& input = *resultInput->spatial;
    const auto* shown = displayedState.get();
    auto vector = [&](const char* label, const FColDsptr& live, auto member) {
        const auto& value = shown && *live != *(shown->*member) ? live : input.*member;
        storeOnLevelString(os, level, label);
        storeOnLevelArray(os, level + 1, *value);
    };
    vector("Position3D", position3D, &PosVelAccData::rFfF);
    bool edited = false;
    if (shown) {
        for (size_t i = 0; i < 3; ++i)
            if (*rotationMatrix->at(i) != *shown->aAFf->at(i)) edited = true;
    }
    const auto& matrix = edited ? rotationMatrix : input.aAFf;
    storeOnLevelString(os, level, "RotationMatrix");
    for (size_t i = 0; i < 3; ++i)
        storeOnLevelArray(os, level + 1, *matrix->at(i));
    vector("Velocity3D", velocity3D, &PosVelAccData::vFfF);
    vector("Omega3D", omega3D, &PosVelAccData::omeFfF);
}

ASMTSpatialContainer::Snapshot ASMTSpatialContainer::captureState(StateKind kind) const
{
    if (!refPoints || !refCurves || !refSurfaces)
        throw SimulationStoppingError("Initialize the ASMT container before capturing its input state.");
    auto state = std::make_shared<SpatialState>();
    if (kind == StateKind::Input) {
        state->spatial = dataFromCurrentState();
    } else {
        // Initial output has already recovered the SI part frame and fixed assembly frame.
        const auto solved = dataSeries && !dataSeries->empty()
            ? std::dynamic_pointer_cast<PosVelAccData>(dataSeries->back()) : nullptr;
        if (!solved) throw SimulationStoppingError("Missing initially assembled SI output.");
        state->spatial = copySpatialState(*solved);
    }
    const auto capture = [&](const auto& items) {
        for (const auto& item : *items) {
            if (!item || !item->markers)
                throw SimulationStoppingError("Missing reference geometry in ASMT input state.");
            auto [entry, inserted] = state->references.try_emplace(item);
            if (!inserted) throw SimulationStoppingError("Duplicate ASMT reference geometry.");
            for (const auto& marker : *item->markers) {
                auto curve = std::dynamic_pointer_cast<ASMTCurveMarker>(marker);
                double parameter = curve ? curve->parameter : 0.0;
                if (curve && kind == StateKind::InitiallyAssembled) {
                    const auto frame = std::dynamic_pointer_cast<EndFrame>(curve->mbdObject);
                    if (!frame || !frame->has_s() || frame->parameters().size() != 1)
                        throw SimulationStoppingError("Missing initially assembled curve parameter.");
                    parameter = frame->parameters().front(); // Dimensionless in both systems.
                }
                if (!marker || !std::isfinite(parameter) || !entry->second.emplace(marker,parameter).second)
                    throw SimulationStoppingError("Invalid or duplicate marker in ASMT input state.");
            }
        }
    };
    capture(refPoints);
    capture(refCurves);
    capture(refSurfaces);
    return state;
}

void ASMTSpatialContainer::storeInputState()
{
    inputState = captureState(StateKind::Input);
}

bool ASMTSpatialContainer::hasInputState() const
{
    return compatibleState(inputState);
}

bool ASMTSpatialContainer::hasInitiallyAssembledState() const
{
    return compatibleState(initiallyAssembledState);
}

bool ASMTSpatialContainer::compatibleState(const Snapshot& state) const
{
    if (!state || !refPoints || !refCurves || !refSurfaces ||
        state->references.size() != refPoints->size()+refCurves->size()+refSurfaces->size())
        return false;
    std::set<const ASMTRefItem*> seen;
    const auto compatible = [&](const auto& items) {
        for (const auto& item : *items) {
            const auto found = state->references.find(item);
            if (!item || !seen.insert(item.get()).second || !item->markers || found == state->references.end() ||
                found->second.size() != item->markers->size()) return false;
            std::set<const ASMTMarker*> markers;
            for (const auto& marker : *item->markers)
                if (!marker || !markers.insert(marker.get()).second || !found->second.contains(marker)) return false;
        }
        return true;
    };
    return compatible(refPoints) && compatible(refCurves) && compatible(refSurfaces);
}

std::shared_ptr<PosVelAccData> ASMTSpatialContainer::prepareRestore(const Snapshot& state) const
{
    if (!compatibleState(state))
        throw SimulationStoppingError("Missing or incompatible ASMT spatial state.");
    return copySpatialState(*state->spatial);
}

void ASMTSpatialContainer::applyRestore(const Snapshot& state, const PosVelAccData& data) noexcept
{
    // An internal position retry restores the input before calculation finishes.
    if (displayedState) {
        resultInput = state;
        displayedState = state->spatial;
    }
    position3D = data.rFfF;
    rotationMatrix = data.aAFf;
    velocity3D = data.vFfF;
    omega3D = data.omeFfF;
    acceleration3D = data.aFfF;
    alpha3D = data.alpFfF;
    for (const auto& [item, markers] : state->references)
        for (const auto& [marker, parameter] : markers)
            if (auto curve = std::dynamic_pointer_cast<ASMTCurveMarker>(marker.lock()))
                curve->parameter = parameter;
}

void ASMTSpatialContainer::updateFromInputState()
{
    applyRestore(inputState, *prepareRestore(inputState));
}

void ASMTSpatialContainer::updateFromInitiallyAssembledState()
{
    applyRestore(initiallyAssembledState, *prepareRestore(initiallyAssembledState));
}

std::shared_ptr<StateData> ASMTSpatialContainer::dataFromMbD()
{
    //"
    // P := part frame.
    // p := principal frame at cm.
    // rOcmO := rOPO + aAOP*rPcmP.
    // aAOp := aAOP*aAPp.
    // vOcmO := vOPO + aAdotOP*rPcmP
    //:= vOPO + (omeOPO cross: aAOP*rPcmP).
    // omeOpO := omeOPO.
    // aOcmO := aOPO + aAddotOP*rPcmP
    //:= aOPO + (alpOPO cross: aAOP*rPcmP) + (omeOPO cross: (omeOPO cross: aAOP*rPcmP)).
    // alpOpO := alpOPO.
    //
    // Therefore
    // aAOP := aAOp*aAPpT
    // rOPO := rOcmO - aAOP*rPcmP.
    // omeOPO := omeOpO.
    // vOPO    := vOcmO - (omeOPO cross: aAOP*rPcmP).
    // alpOPO := alpOpO.
    // aOPO    := aOcmO - (alpOPO cross: aAOP*rPcmP) - (omeOPO cross: (omeOPO cross:
    // aAOP*rPcmP)).
    //"
    throw SimulationStoppingError("Subclass to implement.");
}

FColDsptr ASMTSpatialContainer::rOPO()
{
    return position3D;
}

FMatDsptr ASMTSpatialContainer::aAOP()
{
    return rotationMatrix;
}

FColDsptr ASMTSpatialContainer::vOPO()
{
    return velocity3D;
}

FColDsptr ASMTSpatialContainer::omeOPO()
{
    return omega3D;
}

FColDsptr ASMTSpatialContainer::aOPO()
{
    return acceleration3D;
}

FColDsptr ASMTSpatialContainer::alpOPO()
{
    return alpha3D;
}
