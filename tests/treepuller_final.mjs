// Build a diagnostic object ahead of FreeCADMbD.lib. No edits to solver sources.
import fs from 'node:fs';
import assert from 'node:assert/strict';
fs.mkdirSync('build-vs/stage957',{recursive:true});
let s=['BasicDAEIntegrator','DAECorrector'].map(name=>fs.readFileSync('FreeCADMbD/'+name+'.cpp','utf8').replaceAll('\r\n','\n')).join('\n');
function patch(a,b){assert.equal(s.split(a).length,2,a);s=s.replace(a,b);}
patch('if (iterNo == 0 || !std::isfinite(dxNorm) || dxNorm < 0.5 * dxNorms->at(iterNo - 1)) return false;',String.raw`if (iterNo == 0 || !std::isfinite(dxNorm)) return false;
    const bool declining=dxNorm < 0.5 * dxNorms->at(iterNo - 1);
    if(declining){
        if(iterNo+1!=iterMax)return false;
        std::cout<<"PROBE check "<<daeSystem->istep<<' '<<daeSystem->iTry<<std::endl;
        if(!candidate)return false;
    }`);
patch('return true;\n}\n\nvoid DAECorrector::postRun()',String.raw`if(declining){
        rescued=true;
        std::cout<<"PROBE pass "<<daeSystem->istep<<std::endl;
    }
    return true;
}

void DAECorrector::postRun()`);
patch('iterMax = daeSystem->iterMax();','rescued=false; iterMax = daeSystem->iterMax();');
patch('system->useDAEStepStats(statistics);',String.raw`system->useDAEStepStats(statistics);
    std::cout<<"PROBE accepted "<<istep<<" "<<rescued<<" "<<truncError<<std::endl;`);
patch('integAbsTol = daeSystem->integrationAbsoluteTolerance();',String.raw`integAbsTol = daeSystem->integrationAbsoluteTolerance();
    if(const char* weights=std::getenv("TREE957_WEIGHTS")){
        std::istringstream input(weights);
        double L,T,M;
        if(!(input>>L>>T>>M)||L<=0||T<=0||M<=0)throw std::runtime_error("bad diagnostic scales");
        for(size_t k=0;k<42;++k){
            double scale=M*L/T;
            if(k%7>=3)scale*=L;
            integAbsTol->at(k)/=scale;
        }
    }`);
fs.writeFileSync('build-vs/stage957/check.cpp',String.raw`
#include <cstdlib>
#include <iostream>
#include <sstream>
namespace {
const bool candidate=std::getenv("TREE957_FINAL")!=nullptr;
thread_local bool rescued=false;
}
`+s);
