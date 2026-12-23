import fs from 'node:fs';
import assert from 'node:assert/strict';
import {parse,check} from './treepuller_inputs.mjs';
const repeat=process.env.TREE_REPEAT==='1';
const dir=repeat?'build-vs/stage959/':'build-vs/stage957/';
const report=repeat?'docs/treepuller-repeat':'docs/treepuller-final';
const fmt=x=>typeof x==='number'?x.toExponential(8):x;
const read=f=>fs.readFileSync(dir+f,'utf8');
function load(key){
    const r=JSON.parse(read(key+'.json'));
    const n=Number(r.meta.match(/^rows (\d+)/m)?.[1]??0);
    const why=/Unrecognized symbol/.test(r.meta)?'parser':/specified minimum/.test(r.meta)?'minStep':/too demanding/.test(r.meta)?'retryLimit':r.status;
    return {...r,n,why};
}
function data(key){
    const {meta,n,status}=load(key);
    assert(status==='ok'||(repeat&&status==='stop'));
    const names=kind=>[...meta.matchAll(new RegExp('^'+kind+' (\\S+)','gm'))].map(m=>m[1]);
    const parts=names('body'),loads=names('load'),stride=1+24*parts.length+6*loads.length;
    const buf=fs.readFileSync(dir+key+'.bin'),v=new Float64Array(buf.buffer,buf.byteOffset,buf.length/8);
    assert(v.length===stride*(n-1)&&v.every(Number.isFinite));
    return {parts,loads,rows:Array.from({length:n-1},(_,k)=>v.subarray(k*stride,(k+1)*stride))};
}
const summary=['case,base,final,baseSteps,finalSteps,extraChecks,passes,acceptedViaCheck,sameCompleteHistory,debugBase,debugFinal'];
const geom=['model,run,samples,initialGap_m,peakGapTime_s,gap_m,axis,drive_m,jointSpeed_m_s,axisRate_per_s,driveSpeed_m_s,maxPositionDiff_m,maxVelocityDiff_m_s,maxAccelDiff_m_s2,maxLoadDiff_N,maxTorqueDiff_Nm'];
if(repeat)geom[0]+=',initialPositionDiff_m,initialAccelDiff_m_s2,initialLoadDiff_N,peakLoadTime_s,peakLoadName,closureScreen';
function compare(modelName,key,reference){
    const {model}=parse(modelName+'.asmt');
    const a=data(key),b=data(reference);
    if(repeat){
        const [start,end,,,interval]=model.schedule;
        const expected=Math.round((end-start)/interval)+1;
        if(load(key).status==='ok')assert.equal(a.rows.length,expected,key);
        assert(a.rows.length>0);
        a.rows.forEach((row,i)=>assert(Math.abs(row[0]-(start+i*interval))<1.0e-11,key));
    }
    assert.deepEqual(a.parts,b.parts);assert.deepEqual(a.loads,b.loads);
    assert(a.rows.length<=b.rows.length);
    const peaks=Array(11).fill(0);
    let initialGap,peakTime=0.0,initial,loadTime=0.0,loadName="";
    for(const [i,row] of a.rows.entries()){
        const ref=b.rows[i];
        assert(Math.abs(row[0]-ref[0])<1.0e-11);
        const bodies={'':model.bodies['']};
        for(const [j,name] of a.parts.entries()){
            const tri=k=>Array.from(row.slice(1+24*j+k,4+24*j+k));
            bodies[name]={p:tri(0),A:[tri(3),tri(6),tri(9)],v:tri(12),w:tri(15)};
        }
        const g=check(model,bodies,row[0]);
        if(!i)initialGap=g.gap;
        if(g.gap>peaks[0])peakTime=row[0];
        [g.gap,g.axis,g.drive,g.speed,g.rate,g.driveSpeed].forEach((v,j)=>peaks[j]=Math.max(peaks[j],v));
        for(let j=1;j<row.length;j+=3){
            const index=j-1,body=index<24*a.parts.length;
            const cat=body?[0,-1,-1,-1,1,-1,2,-1][index%24/3]:3+index%6/3;
            if(cat<0)continue;
            const delta=Math.hypot(...[0,1,2].map(k=>row[j+k]-ref[j+k]));
            if(cat===3&&delta>peaks[9]){
                loadName=a.loads[(index-24*a.parts.length)/6];
                loadTime=row[0];
            }
            peaks[6+cat]=Math.max(peaks[6+cat],delta);
        }
        if(!i)initial=[peaks[6],peaks[8],peaks[9]];
    }
    const differences=repeat&&reference===key&&load(key).status!=='ok'?Array(5).fill(''):peaks.slice(6).map(fmt);
    const screen=peaks[0]<1.0e-7&&peaks[1]<1.0e-10&&peaks[2]<1.0e-7;
    const extra=repeat?[...(reference===key?Array(5).fill(''):[...initial.map(fmt),fmt(loadTime),loadName]),load(key).status==='stop'?'partial':screen?'met':'miss']:[];
    geom.push([modelName,key,a.rows.length,fmt(initialGap),fmt(peakTime),...peaks.slice(0,6).map(fmt),...differences,...extra].join(','));
}
// Only check the current models, even when the archive contains retired cases.
const models=fs.readdirSync('testapp/ASMT').filter(x=>/^TreePuller.*\.asmt$/.test(x));
assert.equal(models.length,12);
const files=models.flatMap(file=>['I','A','M'].map(mode=>
    'Release-original-'+file.slice(0,-5)+'-'+mode+'-base.json')).sort();
for(const file of files){
    const name=file.slice(8,-10),key='Release-'+name;
    const [b,f]=['base','final'].map(p=>load(key+'-'+p));
    assert([b.status,f.status].every(s=>s==='ok'||s==='stop'));
    const debug=['base','final'].map((p,i)=>{
        const d='Debug-'+name+'-'+p;
        if(!fs.existsSync(dir+d+'.json')){
            if(repeat)assert.equal([b,f][i].status,'ok','Missing Debug repeat '+d);
            return '';
        }
        const r=load(d),a=[b,f][i];
        return ['why','checks','pass','used','steps'].every(k=>r[k]===a[k])?'match':r.why+'-'+r.steps;
    });
    if(repeat)assert(debug.every(x=>!x||x==='match'),name);
    let same='';
    if(b.status==='ok'&&f.status==='ok'){
        same=fs.readFileSync(dir+key+'-base.bin').equals(fs.readFileSync(dir+key+'-final.bin'));
        if(!f.pass)assert(same);
    }
    if(repeat){
        const id=name.slice(0,-2),model=id.slice(id.indexOf('-')+1);
        const ref='Release-'+id+'-I-base';
        for(const p of ['base','final']){
            const run=key+'-'+p;
            if(name.endsWith('-M')){
                const actual=load(run);
                const units=x=>x.meta.match(/^units (.+)$/m)[1];
                assert.equal(actual.weights,units(actual));
                assert.equal(actual.weights,units(load('Release-'+id+'-A-base')));
            }
            compare(model,run,load(ref).status==='ok'?ref:run);
        }
    }else if(f.status==='ok'&&f.used){
        const model=name.slice(9,-2);
        const ref='Release-original-'+model+'-I-base';
        compare(model,ref,ref);
        if(b.status==='ok')compare(model,key+'-base',ref);
        compare(model,key+'-final',ref);
    }
    summary.push([name,b.why,f.why,b.steps,f.steps,f.checks,f.pass,f.used,same,...debug].join(','));
}
fs.writeFileSync(report+'.csv',summary.join('\n')+'\n');
fs.writeFileSync(report+'-geometry.csv',geom.join('\n')+'\n');
assert.equal(read('base.csv'),read('final.csv'));
assert.equal(read('final.csv').replaceAll('\r',''),fs.readFileSync('docs/accuracy-survey.csv','utf8').replaceAll('\r',''));
function results(label){
    const map=new Map();
    let checks=0,pass=0,used=0;
    for(const s of read(label+'.log').split(/\r?\n/)){
        if(s.startsWith('PROBE check'))checks++;
        if(s.startsWith('PROBE pass'))pass++;
        if(/^PROBE accepted \d+ 1 /.test(s))used++;
        if(s.startsWith('SURVEY,')){
            const [,name,digits,mode,samples,l,t,m,...values]=s.trim().split(',');
            const stop=values.pop();
            const factors=[+l,l/t,l/t/t,m*l/t/t,+t,1/t];
            const max=Math.max(...values.map((v,i)=>Number(v)/factors[i]));
            map.set([name,digits,mode].join(','),{s,checks,pass,used,peak:stop?'stop':fmt(max),samples});
            checks=pass=used=0;
        }
    }
    return map;
}
const logPrefix=repeat?'digits-':'digitsRelease';
const norm=results(logPrefix+'final'),stress=['benchmark,digits,mode,standardPeak,twoBasePeak,twoFinalPeak,checks,pass,acceptedViaCheck'];
assert(norm.size===72&&[...norm.values()].every(x=>!x.checks));
const digits=['benchmark,digits,mode,classification,peakNormalized,extraChecks,acceptedViaCheck,identicalRecord'];
const baseline=results(logPrefix+'base');
for(const [key,r] of norm){
    assert.deepEqual(r,baseline.get(key));
    const classification=r.peak==='stop'?'stop':Number(r.peak)>10**-Number(key.split(',')[1])?'miss':'met';
    digits.push([key,classification,r.peak,r.checks,r.used,true].join(','));
}
for(const p of ['base','final']){
    const debug=results('fresh'+p);
    assert.equal(debug.size,18);
    for(const [k,r] of debug)assert.equal(r.s,norm.get(k).s);
}
if(repeat){
    assert.equal(digits.join('\n')+'\n',fs.readFileSync('docs/treepuller-final-digits.csv','utf8').replaceAll('\r',''));
}else{
fs.writeFileSync(report+'-digits.csv',digits.join('\n')+'\n');
const left=results('stressbase'),right=results('stressfinal');
assert.equal(right.size,16);
for(const p of ['base','final']){
    const debug=results('stressDebug'+p);
    assert.deepEqual(debug,p==='base'?left:right);
}
for(const [k,r] of right)stress.push([k,norm.get(k).peak,left.get(k).peak,r.peak,r.checks,r.pass,r.used].join(','));
fs.writeFileSync('docs/treepuller-final-stress.csv',stress.join('\n')+'\n');
}
