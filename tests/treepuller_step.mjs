// Emit one diagnostic translation unit. Link before the existing static library.
import fs from 'node:fs';
import assert from 'node:assert/strict';
function instrument(name, patches) {
    let s=fs.readFileSync('FreeCADMbD/'+name+'.cpp','utf8').replaceAll('\r\n','\n');
    for(const [anchor,extra] of patches){
        assert.equal(s.split(anchor).length,2,anchor);
        s=s.replace(anchor,extra);
    }
    return s;
}
const dae=instrument('BasicDAEIntegrator',[
    ['integAbsTol = daeSystem->integrationAbsoluteTolerance();',String.raw`integAbsTol = daeSystem->integrationAbsoluteTolerance();
    if(control){
        constexpr double M=0.23136052266430820,L=0.06763843180682387,T=0.63661977236758138;
        for(size_t k=0;k<(control==1?42:84);++k){
            double scale=k<42?M*L/T:1.0;
            if(k<42&&k%7>=3)scale*=L;
            if(k>=42&&k%7<3)scale=L;
            integAbsTol->at(k)/=scale;
        }
    }`],
    ['hnew = std::max(hnew, 1.0e-6);','logStep("start",ydotNorm,hout1000,hydot); hnew = std::max(hnew, 1.0e-6); if(forced>0)hnew=forced;'],
    ['statistics->truncError = truncError;', 'statistics->truncError = truncError; logStep("trial",istep,iTry,order,tnew,h,corOK,truncError); if(sweep)throw Done{};'],
    ['system->useDAEStepStats(statistics);','system->useDAEStepStats(statistics); logStep("accepted",istep,t);'],
    ['if ((hnew > (4.0 * h))', 'logStep("look",hnew); if ((hnew > (4.0 * h))'],
    ['truncError = factor * yndotNorm * hpower;', 'truncError = factor * yndotNorm * hpower; peak("err",yndot,y,integRelTol,integAbsTol,factor*hpower); if(istep==1) for(size_t k=0;k<84;k++)logStep("state",k,ypast->at(0)->at(k),ydotpast->at(0)->at(k),y->at(k),yndot->at(k)*factor*hpower,integRelTol->at(k),integAbsTol->at(k));']
]);
const newton=instrument('DAECorrector',[
    ['calcDXNormImproveRootCalcYNorm();','calcDXNormImproveRootCalcYNorm(); logStep("newton",iterNo,dxNorm,yNorm); peak("dx",dx,x,daeSystem->corRelTol,daeSystem->corAbsTol,1.0);'],
    ['return true;\n}\n\nvoid DAECorrector::postRun()', 'logStep("backward"); return true;\n}\n\nvoid DAECorrector::postRun()'],
    ['epsilon() * scale)) return false;', 'epsilon() * scale)) { logStep("blocked",i,y->at(i),8.0 * std::numeric_limits<double>::epsilon()*scale); return false; }']
]);
const head=String.raw`
#include "ASMTAssembly.h"
#include "BasicDAEIntegrator.h"
#include <fstream>
#include <iomanip>
using namespace MbD;
std::ofstream traceFile;
double forced;
int control;
struct Done{};
bool sweep;
template<class... A> void logStep(const char* tag,A... args){
    traceFile<<tag; ((traceFile<<'\t'<<args),...); traceFile<<'\n';
}
void peak(const char* tag,FColDsptr v,FColDsptr x,FColDsptr r,FColDsptr a,double f){
    size_t k=0,n=0; double top=-1.0,w=0.0,sum=0.0;
    for(size_t i=0;i<v->size();++i){
        if(r->at(i)==std::numeric_limits<double>::min())continue;
        double d=r->at(i)*std::abs(x->at(i))+a->at(i),z=std::abs(f*v->at(i))/d;
        ++n;sum+=z*z;
        if(z>top){top=z;k=i;w=d;}
    }
    logStep(tag,k,f*v->at(k),w,top,n,std::sqrt(sum/n));
}
`;
const main=String.raw`
int main(int argc,char** argv){
    if(argc!=5)return 2;
    traceFile.open(argv[2]);traceFile<<std::setprecision(17)<<std::showpoint;
    sweep=std::string(argv[4])=="sweep";
    if(sweep){
        for(double h:{1.0e-6,6.366197723675814e-7,2.0e-7,1.0e-7,5.0e-8,3.554284167757759e-8,2.0e-8,1.0e-8,8.0e-9,6.119e-9,5.0e-9,4.0e-9,3.0e-9,2.0e-9,1.0e-9}){
            bool automatic=std::string(argv[3])=="A";
            forced=automatic?h/0.63661977236758138:h;
            logStep("case",h);
            auto a=ASMTAssembly::assemblyFromFile(argv[1]);
            try{a->runScheduled(ScheduledAnalysis::Dynamic,automatic?ScalingMode::Automatic:ScalingMode::Identity);}
            catch(const Done&){continue;}
            return 3;
        }
        return 0;
    }
    control=std::string(argv[4])=="momentum"?1:std::string(argv[4])=="all"?2:0;
    forced=control?0.0:std::stod(argv[4]);
    auto a=ASMTAssembly::assemblyFromFile(argv[1]);
    a->runScheduled(ScheduledAnalysis::Dynamic,std::string(argv[3])=="A"?ScalingMode::Automatic:ScalingMode::Identity);
    logStep("end",a->simulationSucceeded(),a->times->size(),a->times->back(),a->simulationErrorMessage());
}
`;
fs.writeFileSync('build-vs/tree955.cpp',[head,dae,newton,main].join('\n'));
