#include "ASMTAssembly.h"
#include "ASMTPart.h"
#include "ASMTLimit.h"
#include "PosVelAccData.h"
#include "ForceTorqueData.h"
#include "FullMatrix.h"
#include "FullColumn.h"
#include "Units.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <windows.h>
#ifdef _DEBUG
#include <crtdbg.h>
#endif

using namespace MbD;

// One process per file, analysis and mode. Progress goes to stdout, metadata to stderr.
int main(int argc, char** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#ifdef _DEBUG
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
    _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif
    if (argc != 5) return 2;
    const std::string analysis = argv[2];
    const auto kind = analysis == "K" ? ScheduledAnalysis::Kinematic :
        analysis == "S" ? ScheduledAnalysis::QuasiStatic : ScheduledAnalysis::Dynamic;
    const auto mode = std::string(argv[3]) == "A" ? ScalingMode::Automatic : ScalingMode::Identity;
    std::cerr << std::setprecision(17) << std::showpoint;
    try {
        auto a = ASMTAssembly::assemblyFromFile(argv[1]);
        auto p = a->simulationParameters;
        std::cerr << "schedule " << p->tstart << ' ' << p->tend << ' ' << p->hout << ' ' << p->errorTol << '\n';
        auto begin = std::chrono::steady_clock::now();
        a->runScheduled(kind, mode);
        std::cerr << "elapsed " << std::chrono::duration<double>(std::chrono::steady_clock::now()-begin).count() << '\n';
        if (a->mbdSystem) {
            auto u = a->mbdSystem->mbdUnits;
            std::cerr << "units " << u->length << ' ' << u->time << ' ' << u->mass << '\n';
        }
        std::cerr << "rows " << a->times->size() << ' ' << (a->times->empty()?0.0:a->times->back()) << '\n';
        const bool stopped = !a->simulationSucceeded();
        if (stopped && a->times->size()<2) {
            std::cerr << "stop " << a->simulationErrorMessage() << '\n';
            return 3;
        }
        auto connectors = a->connectorList();
        connectors->insert(connectors->end(),a->limits->begin(),a->limits->end());
        std::ofstream out;
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out.open(argv[4],std::ios::binary);
        auto put = [&](double v) { out.write(reinterpret_cast<const char*>(&v),sizeof v); };
        auto vector3 = [&](const FColDsptr& v) {
            if (!v || v->size()!=3) throw std::runtime_error("missing vector");
            for (double x : *v) put(x);
        };
        for (auto& part : *a->parts) std::cerr << "body " << part->name << '\n';
        for (auto& item : *connectors) {
            if (item->cFIO && !item->cFIO->empty()) std::cerr << "load " << item->name << '\n';
            else if (!item->dataSeries->empty() && std::dynamic_pointer_cast<ForceTorqueData>(item->dataSeries->back()))
                std::cerr << "load " << item->name << '\n';
            else std::cerr << "skip " << item->name << '\n';
        }
        for (size_t i=1; i<a->times->size(); ++i) {
            put(a->times->at(i));
            for (auto& part : *a->parts) {
                auto d = std::dynamic_pointer_cast<PosVelAccData>(part->dataSeries->at(i));
                if (!d || !d->aAFf) throw std::runtime_error("missing part output");
                vector3(d->rFfF);
                for (size_t j=0;j<3;++j)
                    for (size_t k=0;k<3;++k) put(d->aAFf->atij(j,k));
                vector3(d->vFfF); vector3(d->omeFfF);
                vector3(d->aFfF); vector3(d->alpFfF);
            }
            for (auto& item : *connectors) {
                if (item->cFIO && !item->cFIO->empty()) {
                    vector3(item->cFIO->at(i)); vector3(item->cTIO->at(i));
                } else if (!item->dataSeries->empty()) {
                    auto d = std::dynamic_pointer_cast<ForceTorqueData>(item->dataSeries->at(i));
                    if (d) {vector3(d->aFIO); vector3(d->aTIO);}
                }
            }
        }
        out.close();
        if (stopped) {
            std::cerr << "stop " << a->simulationErrorMessage() << '\n';
            return 3;
        }
        return 0;
    } catch (const std::exception& e) { std::cerr << "exception " << e.what() << '\n'; return 4; }
}
