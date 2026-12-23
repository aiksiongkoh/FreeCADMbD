import fs from 'node:fs';
import assert from 'node:assert/strict';
import {parse,check} from './treepuller_inputs.mjs';
const dir='build-vs/stage9510/',model=parse('TreePuller2.asmt').model;
function data(id,cfg='Release'){
    const stem=dir+cfg+id+'/';
    const result=JSON.parse(fs.readFileSync(stem+'out.json'));
    const {meta,status}=result;
    const names=kind=>[...meta.matchAll(new RegExp('^'+kind+' (\\S+)','gm'))].map(m=>m[1]);
    const parts=names('body'),loads=names('load'),stride=1+24*parts.length+6*loads.length;
    const buf=fs.readFileSync(stem+'out.bin'),v=new Float64Array(buf.buffer,buf.byteOffset,buf.length/8);
    const n=Number(meta.match(/^rows (\d+)/m)[1])-1;
    assert.equal(n,status==='ok'?201:1);
    assert(v.length===stride*n&&v.every(Number.isFinite));
    const state=fs.readFileSync(stem+'state.txt','utf8').trim().split(/\s+/).map(Number);
    assert(state.length===84&&state.every(Number.isFinite));
    if(cfg==='Release'&&['I','A','M'].includes(id))
        assert(buf.equals(fs.readFileSync('build-vs/stage959/Release-original-TreePuller2-'+id+'-base.bin')));
    return {...result,parts,loads,state,buf,rows:Array.from({length:n},(_,k)=>v.subarray(k*stride,(k+1)*stride))};
}
const csv=['id,reference,status,steps,samples,initialPosition_m,initialRotationEntry,initialVelocity_m_s,initialOmega_rad_s,initialAccel_m_s2,initialAlpha_rad_s2,initialForce_N,initialTorque_Nm,spring1060_N,peakGap_m,peakAxis,peakDrive_m,overlap,peakPositionDiff_m,peakVelocityDiff_m_s,peakAccelDiff_m_s2,peakForceDiff_N,peakTorqueDiff_Nm'];
const fmt=x=>typeof x==='number'?x.toExponential(9):x;
for(const [id,ref] of Object.entries({I:'I',A:'I',M:'A',C:'I',CM:'I',R:'A',IA:'I',IM:'I',AI:'A',CI:'I',AC:'C'})){
    const a=data(id),b=data(ref);
    assert.deepEqual(a.parts,b.parts);assert.deepEqual(a.loads,b.loads);
    if(process.argv.includes('--debug')&&!['CI','AC'].includes(id)){
        const d=data(id,'Debug');
        assert.equal(d.status,a.status);assert.equal(d.steps,a.steps);assert(a.buf.equals(d.buf),id);
    }
    if(a.src)assert(a.state.every((x,i)=>Math.abs(x-b.state[i])<1.0e-14),id);
    let initial,spring;
    const peaks=Array(8).fill(0),closure=[0,0,0];
    for(const [i,row] of a.rows.entries()){
        assert(Math.abs(row[0]-i*0.01)<1.0e-11);
        const bodies={'':model.bodies['']};
        for(const [j,name] of a.parts.entries()){
            const tri=k=>Array.from(row.slice(1+24*j+k,4+24*j+k));
            bodies[name]={p:tri(0),A:[tri(3),tri(6),tri(9)],v:tri(12),w:tri(15)};
        }
        const g=check(model,bodies,row[0]);
        [g.gap,g.axis,g.drive].forEach((v,j)=>closure[j]=Math.max(closure[j],v));
        if(!b.rows[i])continue;
        for(let j=1;j<row.length;j+=3){
            const index=j-1,body=index<24*a.parts.length;
            const cat=body?[0,1,1,1,2,3,4,5][index%24/3]:6+index%6/3;
            const diff=[0,1,2].map(k=>row[j+k]-b.rows[i][j+k]);
            peaks[cat]=Math.max(peaks[cat],cat===1?Math.max(...diff.map(Math.abs)):Math.hypot(...diff));
        }
        if(!i){
            initial=peaks.slice();
            const k=1+24*a.parts.length+6*a.loads.findIndex(s=>s.endsWith('spring_1060'));
            spring=Math.hypot(...row.slice(k,k+3));
        }
    }
    assert(closure[0]<1.0e-7&&closure[1]<1.0e-10&&closure[2]<1.0e-7,id);
    if(id!=='A')assert(initial.slice(0,4).every(x=>x<1.0e-8),id);
    csv.push([id,ref,a.status,a.steps,a.rows.length,...[...initial,spring,...closure].map(fmt),Math.min(a.rows.length,b.rows.length),...[0,2,4,6,7].map(j=>fmt(peaks[j]))].join(','));
}
fs.writeFileSync('docs/treepuller-match.csv',csv.join('\n')+'\n');

// Compare the resultant of joint and drive loads about the world origin.
// Each connector's exported wrench acts at marker I. Its opposite acts on J
// when both moments are taken about the same origin.
function balance(run){
    const row=run.rows[0],entries=Object.fromEntries(run.parts.map(p=>[p,Array(6).fill(0)]));
    for(const [j,name] of run.loads.entries()){
        if(name.includes('spring'))continue;
        const key=name==='Motion_1110'?'MbD_ELEMENT_joint_slider_1110':name;
        const {I,J}=model.joints['/TreeWrench/'+key],m=model.markers[I];
        const k=1+24*run.parts.indexOf(m.part);
        const r=m.part?[0,1,2].map(i=>row[k+i]+m.p.reduce((s,x,l)=>s+x*row[k+3+3*i+l],0)):m.p;
        const off=1+24*run.parts.length+j*6;
        const [x,y,z]=r,[u,v,w]=row.slice(off,off+3);
        const wrench=[u,v,w,row[off+3]+y*w-z*v,row[off+4]+z*u-x*w,row[off+5]+x*v-y*u];
        for(const [part,sign] of [[m.part,1],[model.markers[J].part,-1]])
            if(part)wrench.forEach((value,i)=>entries[part][i]+=sign*value);
    }
    return entries;
}
const forces=['run,reference,part,resultantForceDiff_N,resultantMomentDiff_Nm,maxConnectorForceDiff_N,maxConnectorTorqueDiff_Nm'];
for(const [id,ref] of [['CI','IA'],['AC','C'],['C','I'],['R','A']]){
    const x=data(id),y=data(ref);
    const a=balance(x),b=balance(y);
    if(id==='CI')assert.deepEqual(x.state,y.state);
    function maximum(offset){
        return Math.max(...x.loads.map((_,j)=>{
            const k=1+24*x.parts.length+j*6+offset;
            return Math.hypot(...[0,1,2].map(i=>x.rows[0][k+i]-y.rows[0][k+i]));
        }));
    }
    for(const part in a){
        const d=a[part].map((x,i)=>x-b[part][i]);
        const f=Math.hypot(...d.slice(0,3)),t=Math.hypot(...d.slice(3));
        assert(f<1.0e-8&&t<1.0e-8);
        forces.push([id,ref,part,fmt(f),fmt(t),fmt(maximum(0)),fmt(maximum(3))].join(','));
    }
}
fs.writeFileSync('docs/treepuller-match-balance.csv',forces.join('\n')+'\n');
