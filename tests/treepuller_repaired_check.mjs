import fs from 'node:fs';
import assert from 'node:assert/strict';
import {execFileSync} from 'node:child_process';
import {parse,check} from './treepuller_inputs.mjs';
const dir='build-vs/tree958/';
const before='fa3b2813b7187e45877c7b9eb639bd26e157010c';
const fmt=x=>typeof x==='number'?x.toExponential(8):x;
const dot=(a,b)=>a.reduce((s,x,i)=>s+x*b[i],0);
const pos=(a,b)=>a.A.map((r,i)=>a.p[i]+dot(r,b.p));
const axes=(a,b)=>a.A.map(r=>[0,1,2].map(i=>dot(r,b.A.map(t=>t[i]))));
function inertia(m,k){
    const mass=m.masses[k],A=axes(m.bodies[k],mass);
    return A.flatMap(r=>A.map(t=>dot(r.map((x,j)=>x*mass.J[j]),t)));
}
const close=(a,b)=>assert(a.every((x,j)=>Math.abs(x-b[j])<1.0e-13));
const rows=['file,mode,build,result,samples,initialGap_m,initialAxis,initialDrive_m,initialSpeed_m_s,initialRate_per_s,initialDriveSpeed_m_s,peakGap_m,peakAxis,peakDrive_m,peakSpeed_m_s,peakRate_per_s,peakDriveSpeed_m_s'];
for(const name of ['TreePuller','TreePuller2','TreePuller1152026','TreePullerInitialVel']){
    const file=name+'.asmt';
    const {model,bad}=parse(file);
    assert.deepEqual(bad,[]);
    const previous=execFileSync('git',['show',before+':testapp/ASMT/'+file],{encoding:'utf8',maxBuffer:2000000});
    const old=parse(file,previous).model;
    if(name==='TreePuller'){
        const series=s=>{
            const lines=s.split(/\r?\n/),i=lines.findIndex(x=>x.startsWith('PartSeries')&&x.endsWith('part_4'));
            assert(i>0);
            return lines.slice(i+1,i+7).map(x=>x.trim().split(/\s+/).slice(1).map(Number));
        };
        const a=series(previous),b=series(fs.readFileSync('testapp/ASMT/'+file,'utf8'));
        const {sin:s,cos:c}=Math,[x,y,z]=a.slice(3).map(row=>row[0]);
        const X=[c(y)*c(z),c(x)*s(z)+s(x)*s(y)*c(z),s(x)*s(z)-c(x)*s(y)*c(z)];
        close(X.map((v,i)=>a[i][0]+0.196*v),b.slice(0,3).map(row=>row[0]));
        for(let k=0;k<5;++k)assert.deepEqual(a[k].slice(1),b[k].slice(1));
        for(let j=1;j<a[5].length;++j)close([s(b[5][j]),c(b[5][j])],[s(a[5][j]),-c(a[5][j])]);
    }
    for(const key of ['schedule','joints','springs','gravity'])assert.deepEqual(model[key],old[key]);
    if(name==='TreePuller'||name==='TreePuller2'){
        const k='MbD_ELEMENT_part_4';
        close(inertia(old,k),inertia(model,k));
        close(pos(old.bodies[k],old.masses[k]),pos(model.bodies[k],model.masses[k]));
        for(const [path,b] of Object.entries(model.markers))if(b.part===k){
            close(pos(old.bodies[k],old.markers[path]),pos(model.bodies[k],b));
            close(axes(old.bodies[k],old.markers[path]).map(r=>r[2]),axes(model.bodies[k],b).map(r=>r[2]));
        }
    }else{
        assert.deepEqual(old.masses,model.masses);
        for(const {I,J} of Object.values(model.springs))for(const k of [I,J])assert.deepEqual(model.markers[k],old.markers[k]);
        const raw=check(model,model.bodies);
        for(const [key,x] of Object.entries(raw))if(key!=='gaps')assert(x<1.0e-12);
    }
    for(const mode of ['I','A'])for(const cfg of ['Release','Debug']){
        const prefix=dir+cfg+'-original-'+name+'-'+mode;
        if(cfg==='Debug'&&JSON.parse(fs.readFileSync(prefix.replace('Debug-','Release-')+'.json')).code===0)continue;
        const {code,meta}=JSON.parse(fs.readFileSync(prefix+'.json'));
        assert(code===0||code===3);
        const names=[...meta.matchAll(/^body (\S+)/gm)].map(m=>m[1]);
        assert.equal(names.length,6);
        const stride=1+24*names.length+6*[...meta.matchAll(/^load /gm)].length;
        const buf=fs.readFileSync(prefix+'.bin'),v=new Float64Array(buf.buffer,buf.byteOffset,buf.length/8);
        assert(v.every(Number.isFinite));
        const count=v.length/stride;
        assert(count>=1&&count===Number(meta.match(/^rows (\d+)/m)[1])-1);
        if(!code)assert.equal(count,201);
        else assert(mode==='A'&&count===1);
        const peak=Array(6).fill(0);
        let initial;
        for(let i=0;i<count;++i){
            const t=v[i*stride],bodies={'':model.bodies['']};
            assert(Math.abs(t-0.01*i)<1.0e-12);
            names.forEach((key,j)=>{
                const off=i*stride+1+24*j;
                const vec=k=>Array.from(v.slice(off+k,off+k+3));
                bodies[key]={p:vec(0),A:[vec(3),vec(6),vec(9)],v:vec(12),w:vec(15)};
            });
            const g=check(model,bodies,t);
            const values=[g.gap,g.axis,g.drive,g.speed,g.rate,g.driveSpeed];
            if(!i)initial=values;
            values.forEach((x,j)=>peak[j]=Math.max(x,peak[j]));
        }
        assert(initial.every(x=>x<1.0e-12),prefix);
        assert(peak[0]<1.0e-7&&peak[1]<1.0e-10&&peak[2]<1.0e-7,prefix);
        if(cfg==='Debug'){
            const release=JSON.parse(fs.readFileSync(prefix.replace('Debug-','Release-')+'.json'));
            assert.equal(release.code,code);
            assert.equal(meta.match(/^stop .+/m)[0],release.meta.match(/^stop .+/m)[0]);
        }
        rows.push([file,mode,cfg,code===0?'complete':'stop',String(count),...initial,...peak].map(fmt).join(','));
    }
}
fs.writeFileSync('docs/treepuller-repaired.csv',rows.join('\n')+'\n');
