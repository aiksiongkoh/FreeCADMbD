import {parse} from './treepuller_inputs.mjs';
import fs from 'node:fs';
import assert from 'node:assert/strict';
const dir='build-vs/stage959/';
const modelNames=fs.readdirSync('testapp/ASMT').filter(n=>/^TreePuller.*\.asmt$/.test(n)).map(n=>n.slice(0,-5));
assert.equal(modelNames.length,12);
function history(key){
    const {meta,status}=JSON.parse(fs.readFileSync(dir+key+'.json'));
    const map=new Map([['time',[0,1]]]);
    let stride=1;
    for(const [,kind,label] of meta.matchAll(/^(body|load) (\S+)/gm)){
        const width=kind==='body'?24:6;
        assert(!map.has(label));map.set(label,[stride,width]);stride+=width;
    }
    const buf=fs.readFileSync(dir+key+'.bin');
    const rows=Number(meta.match(/^rows (\d+)/m)[1])-1;
    const values=new Float64Array(buf.buffer,buf.byteOffset,buf.length/8);
    assert.equal(values.length,rows*stride);
    return {values,map,stride,rows,status};
}
function pair(a,b){
    const x=history(a),y=history(b);
    assert.equal(x.status,y.status);assert.equal(x.rows,y.rows);assert.equal(x.stride,y.stride);
    const peaks=Array(9).fill(0);
    for(const [label,[off,width]] of x.map){
        const [off2,w]=y.map.get(label);
        assert.equal(width,w);
        for(let r=0;r<x.rows;++r)for(let k=0;k<width;++k){
            const d=Math.abs(x.values[x.stride*r+off+k]-y.values[y.stride*r+off2+k]);
            const group=width===1?0:width===6?7+Math.floor(k/3):k<3?1:k<12?2:3+Math.floor((k-12)/3);
            peaks[group]=Math.max(peaks[group],d);
        }
    }
    assert(peaks.every(Number.isFinite));
    return peaks;
}
let old=0,current=0;
const output=['case,dt_s,dp_m,dR,dv_m_s,domega_rad_s,da_m_s2,dalpha_rad_s2,dF_N,dT_Nm'];
for(const name of modelNames){
    const repaired=['TreePuller','TreePuller2','TreePullerInitialVel','TreePuller1152026'].includes(name);
    for(const mode of ['I','A','M'])for(const policy of ['base','final']){
        const key=name+'-'+mode+'-'+policy;
        const run='Release-original-'+key;
        // Earlier surveys also saved converted histories. Compare those when
        // present, without requiring a second model or a second simulation.
        if(mode!=='M'&&fs.existsSync(dir+'Release-converted-'+key+'.json')){
            const peaks=pair(run,'Release-converted-'+key);
            assert(peaks.every(x=>x===0),key);
            output.push([key,...peaks.map(x=>x.toExponential(9))].join(','));
        }
        if(repaired&&(policy!=='base'||mode==='M'))continue;
        const ref=repaired?'build-vs/tree958/'+run.slice(0,-5):'build-vs/stage957/'+run;
        assert(fs.readFileSync(dir+run+'.bin').equals(fs.readFileSync(ref+'.bin')),run);
        if(repaired)current++;else old++;
    }
}
console.log('Identical binary histories against Stage 9.5.7 and repair controls',old,current);
if(output.length>1)fs.writeFileSync('docs/treepuller-repeat-formats.csv',output.join('\n')+'\n');

// Independently reconstruct the initial spring loads for the repaired TreePuller2.
const model=parse('TreePuller2.asmt').model;
const cross=(a,b)=>[0,1,2].map(i=>a[(i+1)%3]*b[(i+2)%3]-a[(i+2)%3]*b[(i+1)%3]);
const dot=(x,y)=>x.reduce((s,v,i)=>s+v*y[i],0);
const rows=['mode,spring,length_m,speed_m_s,elastic_N,damping_N,observedMagnitude_N'];
for(const mode of ['I','A','M']){
    const {map,values}=history('Release-original-TreePuller2-'+mode+'-base');
    function marker(path){
        const {part,p}=model.markers[path];
        if(!part)return {p,v:[0,0,0]};
        const off=map.get(part)[0];
        const row=k=>values.slice(off+k,off+k+3);
        const r=[3,6,9].map(k=>dot(row(k),p)),spin=cross(row(15),r);
        return {p:r.map((x,i)=>x+row(0)[i]),v:spin.map((x,i)=>x+row(12)[i])};
    }
    for(const [name,{I,J,law}] of Object.entries(model.springs)){
        const a=marker(I),b=marker(J);
        const d=a.p.map((x,i)=>x-b.p[i]),len=Math.hypot(...d);
        const rate=dot(d,a.v.map((x,i)=>x-b.v[i]))/len;
        const [bias,k,negLength,c]=law.match(/-?[\d.]+d/g).map(x=>Number(x.slice(0,-1)));
        assert.equal(bias,0);
        const off=map.get(name)[0],observed=Math.hypot(...values.slice(off,off+3));
        const elastic=k*(len+negLength),damping=c*rate;
        assert(Math.abs(Math.abs(elastic+damping)-observed)<1.0e-8,name);
        rows.push([mode,name,...[len,rate,elastic,damping,observed].map(x=>x.toExponential(12))].join(','));
    }
}
fs.writeFileSync('docs/treepuller-repeat-springs.csv',rows.join('\n')+'\n');
