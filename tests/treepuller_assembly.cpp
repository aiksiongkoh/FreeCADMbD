// Standalone TreePuller2 position-assembly experiment. No time stepping.
#include "ASMTAssembly.h"
#include "ASMTPart.h"
#include "ASMTPrincipalMassMarker.h"
#include "PosVelAccData.h"
#include "ExternalSystem.h"
#include "SystemSolver.h"
#include "PosICNewtonRaphson.h"
#include "Part.h"
#include "Constraint.h"
#include "RedundantConstraint.h"
#include "DiagonalMatrix.h"
#include "Units.h"
#include "SimulationStoppingError.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>
using namespace MbD;

namespace {
// Optional diagnostic policies. Default behavior still uses the library.
enum class Policy { Library, Smalltalk, ExactOnly };
Policy policy=Policy::Library;
std::ofstream logFile;
template<class... Args> void record(const Args&... args) {
    ((logFile << args << '\t'), ...);
    logFile << '\n';
}

class Trace final : public PosICNewtonRaphson {
public:
    double factor=1.0;
    void initializeLocally() override {
        PosICNewtonRaphson::initializeLocally();
        if(policy==Policy::Smalltalk)nDivergence=0;
    }
    void incrementIterNo() override {
        if(policy==Policy::Smalltalk && iterNo!=SIZE_MAX && iterNo+1>=iterMax)
            throw SimulationStoppingError("Smalltalk iteration limit");
        PosICNewtonRaphson::incrementIterNo();
    }
    bool isConverged() override {
        if(policy!=Policy::Smalltalk)return PosICNewtonRaphson::isConverged();
        // xMath.st isConvergedToNumericalLimit, with a zero-based index.
        constexpr double eps=std::numeric_limits<double>::epsilon();
        if(iterNo==0)return dxNorm<=eps;
        const double threshold=eps*std::pow(10.0,double(iterNo)/iterMax*std::log10(1.0e-2/eps));
        const bool large=dxNorm>1.0e-2;
        const bool rapid=dxNorm<0.5*dxNorms->at(iterNo-1);
        if(!rapid && !large)++nDivergence;
        return !large && (dxNorm<=threshold || (!rapid && nDivergence>=3));
    }
    void initializeGlobally() override {
        PosICNewtonRaphson::initializeGlobally();
        record("begin",nqsu,n);
        auto parts=system->parts();
        for (auto& part:*parts)record("part",part->name);
        if(nqsu!=7*parts->size())throw std::runtime_error("Unexpected parameter layout");
        for(size_t i=0;i<nqsu;++i) {
            if(i%7<3) qsuWeights->at(i)*=factor;
            record("q",i,qsuOld->at(i),qsuWeights->at(i));
        }
        auto cs=system->allConstraints();
        for(auto& c:*cs)if(!c->isRedundant())
            record("constraint",c->iG,c->type(),typeid(*c).name(),c->name);
    }
    void fillY() override {
        PosICNewtonRaphson::fillY();
        record("residual",iterNo+1);
        for(size_t i=0;i<n;++i)record("r",i,y->at(i));
    }
    void basicSolveEquations() override {
        if(iterNo==0)
            for(size_t i=nqsu;i<n;++i)
                for(const auto& [j,v]:*pypx->at(i))if(j<nqsu)record("J",i,j,v);
        PosICNewtonRaphson::basicSolveEquations();
        for(size_t i=0;i<nqsu;++i)record("dx",i,dx->at(i));
    }
};

void pose(const std::shared_ptr<ASMTAssembly>& a,const char* tag){
    for(auto& part:*a->parts) {
        auto d=std::dynamic_pointer_cast<PosVelAccData>(part->dataFromMbD());
        logFile<<tag<<'\t'<<part->name;
        for(double v:*d->rFfF)logFile<<'\t'<<v;
        for(auto& row:*d->aAFf)for(double v:*row)logFile<<'\t'<<v;
        logFile<<'\n';
    }
}
void orient(const std::shared_ptr<ASMTAssembly>& a,int axis){
    if(axis<0)return;
    auto part=a->partNamed("/TreeWrench/MbD_ELEMENT_part_4");
    if(!part)throw std::runtime_error("Expected TreePuller2 part 4");
    for(auto& row:*part->principalMassMarker->rotationMatrix)row->at(axis)*=-1.0;
}
void run(const std::string& path,const std::string& mode,double L,double T,double M,double factor,int axis){
    auto a=ASMTAssembly::assemblyFromFile(path);
    orient(a,axis);
    a->storeInputState();
    a->clearSimulationResults();
    auto s=System::With();
    a->mbdSystem=s;
    s->externalSystem->asmtAssembly=a.get();
    s->externalSystem->preMbDrun(s);
    auto solver=s->systemSolver;
    if(mode=="identity" || mode=="reverse" || mode.ends_with("_I")){
        solver->validateSimulationTimes();
        solver->validateStepSizeLimits();
        s->calcCharacteristicDimensions();
    } else if(mode=="automatic" || mode=="compensated" || mode.ends_with("_A") || mode.ends_with("_C"))s->nondimensionalize();
    else s->nondimensionalize(Units(T,M,L,1.0));
    auto u=s->mbdUnits;
    record("case",mode,u->length,u->time,u->mass,factor);
    do {
        s->initializeLocally();
        s->initializeGlobally();
    } while(s->hasChanged);
    s->partsJointsMotionsLimitsForcesTorquesDo([](auto item){item->postInput();});
    s->externalSystem->outputFor(INPUT);
    pose(a,"input");
    solver->initializeLocally();
    solver->initializeGlobally();
    std::vector<std::vector<std::string>> history;
    do {
        record("pass");
        auto trace=std::make_shared<Trace>();
        trace->initialize();
        trace->factor=factor;
        solver->icTypeSolver=trace;
        trace->setSystem(solver.get());
        trace->run();
        auto redundant=solver->allRedundantConstraints();
        for(auto& c:*redundant)record("removed",std::static_pointer_cast<RedundantConstraint>(c)->constraint->name);
        if(policy==Policy::Library){
            if(!solver->needToRedoPosIC())break;
            continue;
        }
        // xMbD.st needToRedoPosIC. ExactOnly isolates the outer stopping rule
        // with the library's Newton iteration, omitting the count shortcut.
        std::vector<std::string> names;
        for(auto& c:*redundant)names.push_back(std::static_pointer_cast<RedundantConstraint>(c)->constraint->name);
        std::sort(names.begin(),names.end());
        if(names.empty()){record("decision","empty");break;}
        if(std::find(history.begin(),history.end(),names)!=history.end()){record("decision","same");break;}
        if(policy==Policy::Smalltalk && history.size()>=2 &&
           std::any_of(history.begin(),history.end(),[&](auto& old){return old.size()==names.size();})){
            record("decision","count");break;
        }
        history.push_back(names);
        if(history.size()>=10)throw SimulationStoppingError("Diagnostic ten-pass limit");
        solver->partsJointsMotionsLimitsDo([](auto item){item->reactivateRedundantConstraints();});
    }while(true);
    pose(a,"assembled");
    // On this disposable model, refresh every original equation without solving again.
    solver->partsJointsMotionsLimitsDo([](auto item){item->reactivateRedundantConstraints();});
    solver->partsJointsMotionsLimitsDo([](auto item){item->postPosICIteration();});
    auto all=solver->allConstraints();
    for(auto& c:*all)record("final",c->name,c->aG);
    logFile.flush();
}
}
int main(int argc,char**argv){
    if(argc<3||argc>4)return 2;
    logFile.open(argv[2]);
    logFile<<std::setprecision(17)<<std::showpoint;
    try{
        auto a=ASMTAssembly::assemblyFromFile(argv[1]);
        auto s=System::With();
        a->mbdSystem=s;
        s->externalSystem->asmtAssembly=a.get();
        s->externalSystem->preMbDrun(s);
        const auto scales=s->candidateDimensions();
        auto L=scales.length(),T=scales.time(),M=scales.mass();
        auto test=[&](std::string mode,double l,double t,double m,double f,int axis=-1){
            try {run(argv[1],mode,l,t,m,f,axis);}
            catch(const SimulationStoppingError& e){record("stop",e.what());}
        };
        if(argc==4){
            const std::string option=argv[3];
            if(option=="smalltalk" || option=="exact"){
                policy=option=="smalltalk"?Policy::Smalltalk:Policy::ExactOnly;
                test("identity",1,1,1,1);
                test("automatic",L,T,M,1);
                test("flip0_I",1,1,1,1,0);
                test("flip0_A",L,T,M,1,0);
                return 0;
            }
            if(option!="dynamic" && option!="automatic")return 2;
            for(int axis=0;axis<3;++axis)for(bool automatic:{false,true}){
                if(option=="automatic" && !automatic)continue;
                auto control=ASMTAssembly::assemblyFromFile(argv[1]);
                orient(control,axis);
                control->runScheduled(ScheduledAnalysis::Dynamic,automatic?ScalingMode::Automatic:ScalingMode::Identity);
                record("dynamic",axis,automatic,control->simulationSucceeded(),control->times->size(),
                    control->times->empty()?0.0:control->times->back(),control->simulationErrorMessage());
                if(control->hasInitiallyAssembledState()){
                    for(auto& part:*control->parts){
                        auto d=std::dynamic_pointer_cast<PosVelAccData>(part->dataSeries->at(1));
                        logFile<<"scheduled\t"<<part->name;
                        for(double v:*d->rFfF)logFile<<'\t'<<v;
                        for(auto& row:*d->aAFf)for(double v:*row)logFile<<'\t'<<v;
                        logFile<<'\n';
                    }
                }
                logFile.flush();
            }
            return 0;
        }
        test("identity",1,1,1,1);
        test("automatic",L,T,M,1);
        test("length",L,1,1,1);
        test("mass_time",1,T,M,1);
        test("compensated",L,T,M,L*L);
        test("reverse",1,1,1,1/(L*L));
        for(int axis=0;axis<3;++axis){
            auto label="flip"+std::to_string(axis);
            test(label+"_I",1,1,1,1,axis);
            test(label+"_A",L,T,M,1,axis);
            test(label+"_C",L,T,M,L*L,axis);
        }
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
