// Reuse the Stage 9.5.5 momentum control and build only in the ignored directory.
import './treepuller_step.mjs';
import fs from 'node:fs';
import assert from 'node:assert/strict';
let src=fs.readFileSync('build-vs/tree955.cpp','utf8');
function patch(anchor,code){
    assert.equal(src.split(anchor).length,2,anchor);
    src=src.replace(anchor,code);
}
patch('bool sweep;', 'bool sweep; int limit;');
patch('control=std::string(argv[4])','limit=std::stoi(argv[3]); control=std::string(argv[4])');
patch('iterMax = daeSystem->iterMax();',String.raw`iterMax = daeSystem->iterMax();
    if(daeSystem->istep==20 && limit)iterMax=std::abs(limit);`);
patch('        //outputSpreadsheet();',String.raw`        if(daeSystem->istep==20){
            logStep("before",iterNo,daeSystem->alp);
            for(size_t i=0;i<x->size();++i){
                logStep("row",i,x->at(i),y->at(i),daeSystem->ydot->at(i),
                    daeSystem->corAbsTol->at(i),daeSystem->corRelTol->at(i));
                for(auto& [j,v]:*pypx->at(i))if(v!=0.0)logStep("J",i,j,v);
            }
        }`);
patch('        if (isConverged()) {',String.raw`        bool ok=isConverged();
        if(daeSystem->istep==20){
            logStep("decision",iterNo,ok);
            for(size_t i=0;i<x->size();++i)
                logStep("after",i,dx->at(i),x->at(i),y->at(i),daeSystem->ydot->at(i));
            if(limit<0)ok=false;
        }
        if(ok){`);
patch('if(sweep)throw Done{};', 'if(istep==20 && limit>0)throw Done{};');
patch('    a->runScheduled(ScheduledAnalysis::Dynamic,std::string(argv[3])=="A"?ScalingMode::Automatic:ScalingMode::Identity);',
    '    try{a->runScheduled(ScheduledAnalysis::Dynamic,ScalingMode::Automatic);}catch(const Done&){return 0;}');
// Limit 4 requests only a last-chance residual check on this single step.
patch('dxNorm < 0.5 * dxNorms->at(iterNo - 1)',
    '(dxNorm < 0.5 * dxNorms->at(iterNo - 1) && !(limit==4 && daeSystem->istep==20 && iterNo==3))');
let dyn=fs.readFileSync('FreeCADMbD/DynIntegrator.cpp','utf8');
assert.equal(dyn.split('con->iG = eqnNo;').length,2);
dyn=dyn.replace('con->iG = eqnNo;','con->iG = eqnNo; logStep("constraint",eqnNo,typeid(*con).name(),con->name);')
       .replace('part->ipX = eqnNo;', 'part->ipX = eqnNo; logStep("part",eqnNo,part->name);');
fs.writeFileSync('build-vs/tree956.cpp',src+'\n'+dyn);
