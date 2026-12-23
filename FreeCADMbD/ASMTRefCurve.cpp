/***************************************************************************
 *   Copyright (c) 2023 Ondsel, Inc.                                       *
 *                                                                         *
 *   This file is part of OndselSolver.                                    *
 *                                                                         *
 *   See LICENSE file for details about copyright.                         *
 ***************************************************************************/
 
#include "ASMTRefCurve.h"
#include "ASMTCurveMarker.h"
#include <cmath>

using namespace MbD;

std::shared_ptr<ASMTRefCurve> ASMTRefCurve::With()
{
    auto inst = std::make_shared<ASMTRefCurve>();
    inst->initialize();
    return inst;
}

void ASMTRefCurve::parseASMT(std::vector<std::string>& lines)
{
    readPosition3D(lines);
    readRotationMatrix(lines);
    const auto type = readStringNoSpacesOffTop(lines);
    if (type == "AnalyticCircle" || type == "AnalyticEllipse") {
        profile = type == "AnalyticCircle" ? Profile::Circle : Profile::Ellipse;
        readStringNoSpacesOffTopEqualOrThrow(lines,profile == Profile::Circle ? "Radius" : "xRadius");
        xRadius = readDouble(popOffTop(lines));
        yRadius = xRadius;
        if (profile == Profile::Ellipse) {
            readStringNoSpacesOffTopEqualOrThrow(lines,"yRadius");
            yRadius = readDouble(popOffTop(lines));
        }
    }
    else if (type == "AnalyticLine") {
        const auto readVector = [&]() -> ContactVector {
            auto row = readRowOfDoublesOffTop(lines);
            if (row->size() != 3) throw SimulationStoppingError("AnalyticLine requires three components per vector.");
            return {row->at(0),row->at(1),row->at(2)};
        };
        const auto label = readStringNoSpacesOffTop(lines);
        if (label == "Point0") {
            profile = Profile::TwoPointLine;
            linePoints.first = readVector();
            readStringNoSpacesOffTopEqualOrThrow(lines,"Point1");
            linePoints.second = readVector();
        } else if (label == "Direction3D") {
            profile = Profile::Line;
            direction = readVector();
        } else throw SimulationStoppingError("AnalyticLine requires Point0 and Point1 or legacy Direction3D.");
    }
    else if (type == "GeneralSpline") {
        profile=Profile::Spline;
        readStringNoSpacesOffTopEqualOrThrow(lines,"Order");
        const double degree=readDouble(popOffTop(lines));
        readStringNoSpacesOffTopEqualOrThrow(lines,"DataPoints");
        const auto numbers=readSeriesOf(lines,"Number");
        const auto parameters=readSeriesOf(lines,"s");
        const auto x=readSeriesOf(lines,"x"), y=readSeriesOf(lines,"y"), z=readSeriesOf(lines,"z");
        const auto count=parameters->size();
        if (!std::isfinite(degree) || degree<1 || degree>=count || std::floor(degree)!=degree ||
            numbers->size()!=count || x->size()!=count || y->size()!=count || z->size()!=count)
            throw SimulationStoppingError("GeneralSpline requires a valid degree and equally sized data rows.");
        splineDegree=size_t(degree);
        splineParameters.assign(parameters->begin(),parameters->end());
        splinePoints.clear();
        for (size_t k=0; k<count; ++k) {
            if (numbers->at(k)!=double(k+1))
                throw SimulationStoppingError("GeneralSpline point numbers must be consecutive from one.");
            splinePoints.push_back({x->at(k),y->at(k),z->at(k)});
        }
    }
    else throw SimulationStoppingError("Unsupported reference curve '"+type+"'. Use analytic geometry or GeneralSpline.");
    contactGeometry(1); // Validate geometry before accepting the model.
    readStringNoSpacesOffTopEqualOrThrow(lines,"CurveMarkers");
    markers->clear();
    while (!lines.empty()) {
        std::string label = lines.front();
        label.erase(0,label.find_first_not_of("\t "));
        if (label != "CurveMarker") break;
        lines.erase(lines.begin());
        auto marker = ASMTCurveMarker::With();
        marker->owner = this;
        marker->parseASMT(lines);
        markers->push_back(marker);
    }
}

void ASMTRefCurve::storeOnLevel(std::ofstream& os, size_t level)
{
    storeOnLevelString(os,level,"RefCurve");
    ASMTSpatialItem::storeOnLevel(os,level);
    if (profile == Profile::Circle) {
        storeOnLevelString(os,level+1,"AnalyticCircle");
        storeOnLevelString(os,level+2,"Radius");
        storeOnLevelDouble(os,level+3,xRadius);
    }
    else if (profile == Profile::Ellipse) {
        storeOnLevelString(os,level+1,"AnalyticEllipse");
        storeOnLevelString(os,level+2,"xRadius");
        storeOnLevelDouble(os,level+3,xRadius);
        storeOnLevelString(os,level+2,"yRadius");
        storeOnLevelDouble(os,level+3,yRadius);
    }
    else if (profile == Profile::TwoPointLine) {
        storeOnLevelString(os,level+1,"AnalyticLine");
        storeOnLevelString(os,level+2,"Point0");
        storeOnLevelArray(os,level+3,std::vector<double>(linePoints.first.begin(),linePoints.first.end()));
        storeOnLevelString(os,level+2,"Point1");
        storeOnLevelArray(os,level+3,std::vector<double>(linePoints.second.begin(),linePoints.second.end()));
    }
    else if (profile == Profile::Line) {
        storeOnLevelString(os,level+1,"AnalyticLine");
        storeOnLevelString(os,level+2,"Direction3D");
        storeOnLevelArray(os,level+3,std::vector<double>{direction[0],direction[1],direction[2]});
    }
    if (profile == Profile::Spline) {
        storeOnLevelString(os,level+1,"GeneralSpline");
        storeOnLevelString(os,level+2,"Order");
        storeOnLevelString(os,level+3,std::to_string(splineDegree));
        storeOnLevelString(os,level+2,"DataPoints");
        const auto row = [&](const std::string& label, const auto& value) {
            os << std::string(level+2,'\t') << label;
            for (size_t k=0; k<splineParameters.size(); ++k) os << '\t' << value(k);
            os << '\n';
        };
        row("Number",[](size_t k) { return k+1; });
        row("s",[&](size_t k) { return splineParameters[k]; });
        for (size_t axis=0; axis<3; ++axis)
            row(std::string(1,"xyz"[axis]),[&](size_t k) { return splinePoints[k][axis]; });
    }
    storeOnLevelString(os,level+1,"CurveMarkers");
    for (auto marker : itemsByName(*markers)) marker->storeOnLevel(os,level+2);
}

void ASMTRefCurve::createMbD() { for (auto marker : *markers) marker->createMbD(); }
std::string ASMTRefCurve::fullName(const std::string& partialName) { return owner->fullName(partialName); }
bool ASMTRefCurve::hasLengthParameter() const { return profile == Profile::Line; }

std::shared_ptr<const ContactGeometry> ASMTRefCurve::contactGeometry(double scale) const {
    if (!std::isfinite(scale) || scale <= 0) throw SimulationStoppingError("Reference curve length scale must be positive.");
    if (profile == Profile::Circle) return std::make_shared<CircleContactGeometry>(xRadius*scale);
    if (profile == Profile::Ellipse) return std::make_shared<EllipseContactGeometry>(xRadius*scale,yRadius*scale);
    if (profile == Profile::TwoPointLine) {
        auto points = linePoints;
        for (auto& value : points.first) value *= scale;
        for (auto& value : points.second) value *= scale;
        return std::make_shared<LineContactGeometry>(points);
    }
    if (profile == Profile::Spline) {
        auto points=splinePoints;
        for (auto& point : points) for (auto& value : point) value*=scale;
        return std::make_shared<SplineContactGeometry>(splineDegree,splineParameters,std::move(points));
    }
    return std::make_shared<LineContactGeometry>(ContactVector{0,0,0},direction);
}

std::string ASMTRefCurve::reportComparisonWith(std::shared_ptr<ASMTItem> otherItem) {
    const auto report = ASMTRefItem::reportComparisonWith(otherItem);
    if (!report.empty()) return report;
    auto other = std::dynamic_pointer_cast<ASMTRefCurve>(otherItem);
    if (!other || profile != other->profile)
        return fullName("")+" reference curve geometry differs.\n";
    if ((profile == Profile::Circle && xRadius != other->xRadius)
        || (profile == Profile::Ellipse && (xRadius != other->xRadius || yRadius != other->yRadius))
        || (profile == Profile::Line && direction != other->direction)
        || (profile == Profile::TwoPointLine && (linePoints.first != other->linePoints.first ||
                                                linePoints.second != other->linePoints.second))
        || (profile == Profile::Spline && (splineDegree!=other->splineDegree ||
            splineParameters!=other->splineParameters || splinePoints!=other->splinePoints)))
        return fullName("")+" reference curve geometry differs.\n";
    return "";
}
