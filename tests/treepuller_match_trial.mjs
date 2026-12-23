// Isolate the first trial at a common physical step. Stop before retry or acceptance.
import fs from 'node:fs';
import path from 'node:path';
import {spawnSync} from 'node:child_process';
import assert from 'node:assert/strict';
const dir=path.resolve('build-vs/stage9510');
if(process.argv[2]==='generate'){
    let s=fs.readFileSync('build-vs/stage957/check.cpp','utf8').replaceAll('\r\n','\n');
    function patch(a,b){assert.equal(s.split(a).length,2);s=s.replace(a,b);}
    patch('hnew = std::max(hnew, 1.0e-6);','hnew = std::stod(std::getenv("TP_H"))/std::stod(std::getenv("TP_T"));');
    patch('correctFirstStep();\n    reportTrialStepStats();',`correctFirstStep();
    std::cout<<std::setprecision(17)<<"TRIAL "<<h<<" "<<corOK<<" "<<truncError<<std::endl;
    std::_Exit(0);`);
    patch('truncError = factor * yndotNorm * hpower;',`truncError = factor * yndotNorm * hpower;
    for(size_t k=0;k<y->size();++k)
        std::cout<<std::setprecision(17)<<"ENTRY "<<k<<" "<<y->at(k)<<" "<<yndot->at(k)*factor*hpower<<" "<<integRelTol->at(k)<<" "<<integAbsTol->at(k)<<std::endl;`);
    fs.writeFileSync(dir+'/trial.cpp','#include <iomanip>\n'+s);
    process.exit(0);
}
const units=JSON.parse(fs.readFileSync(dir+'/ReleaseA/out.json')).meta.match(/^units (.+)$/m)[1];
const [L,T]=units.split(' ').map(Number);
const csv=['h_s,mode,corrected,weightedRMS,linearMomentum,quaternionMomentum,translation,quaternion'];
for(const h of [1.0e-6,T*1.0e-6,2.9375365603342897e-7,3.7389675061140696e-8]){
    let auto;
    for(const mode of ['I','A','M']){
        const cwd=dir+'/trial'+mode;
        fs.mkdirSync(cwd,{recursive:true});
        const env={...process.env,TP_L:String(mode==='I'?1:L),TP_T:String(mode==='I'?1:T),TP_H:String(h),TP_FACTOR:'1',TP_INPUT:dir+'/ReleaseI/state.txt'};
        delete env.TREE957_FINAL;delete env.TREE957_WEIGHTS;
        if(mode==='M')env.TREE957_WEIGHTS=units;
        const p=spawnSync(dir+'/trial.exe',[path.resolve('testapp/ASMT/TreePuller2.asmt'),'D',mode==='I'?'I':'A','unused.bin'],{cwd,env,encoding:'utf8',windowsHide:true});
        assert.equal(p.status,0,p.stderr);
        const [step,ok,score]=p.stdout.match(/^TRIAL (.+)$/m)[1].split(' ').map(Number);
        assert(Math.abs(step*Number(env.TP_T)-h)<1.0e-20);
        const entries=[...p.stdout.matchAll(/^ENTRY (.+)$/gm)].map(m=>m[1].split(' ').map(Number));
        if(mode==='A')auto=entries;
        if(mode==='M')assert.deepEqual(entries.map(r=>r.slice(0,4)),auto.map(r=>r.slice(0,4)));
        if(!ok){csv.push([h.toExponential(12),mode,false,'','','','',''].join(','));continue;}
        const terms=[0,0,0,0];
        let count=0;
        for(const [i,y,e,rel,abs] of entries){
            if(rel===2**-1022)continue;
            assert(i<84);
            terms[(i>=42?2:0)+(i%7>=3?1:0)]+=(e/(rel*Math.abs(y)+abs))**2;
            count++;
        }
        const rms=terms.map(t=>Math.sqrt(t/count));
        assert(Math.abs(Math.hypot(...rms)-score)<1.0e-10*Math.max(1,score));
        csv.push([h.toExponential(12),mode,true,...[score,...rms].map(x=>x.toExponential(9))].join(','));
    }
}
fs.writeFileSync('docs/treepuller-match-trial.csv',csv.join('\n')+'\n');
