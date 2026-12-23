// node tests/adaptive_projection.mjs build-vs/adaptive{2,3,4}.log docs/adaptive-projection.csv
import {readFileSync,writeFileSync} from 'node:fs';
import {deepStrictEqual,ok} from 'node:assert/strict';
const [first,second,third,output]=process.argv.slice(2);
const read=file=>{
    const lines=readFileSync(file,'utf8').split(/\r?\n/);
    ok(lines.some(s=>s.includes('[       OK ] PendulumDynamics.DISABLED_AdaptiveProjection')));
    const rows=lines.filter(s=>s.startsWith('ADAPT,')).map(s=>s.split(',').slice(1));
    ok(rows.length===32 && new Set(rows.map(r=>r.slice(0,4).join(','))).size===32);
    return rows;
};
const runs=[first,second,third].map(read);
const stable=rows=>rows.map(r=>r.filter((_,i)=>i!==10));
for(const rows of runs.slice(1)) deepStrictEqual(stable(rows),stable(runs[0]));
const median=a=>{
    a.sort((x,y)=>x-y);
    const n=Math.floor(a.length/2);
    return a.length%2 ? a[n] : (a[n-1]+a[n])/2;
};
const csv=['model,digits,mode,controller,outcome,accepted,rejected,newton_failures,projected_step_proposals,last_accepted_s,median_dynamic_s,position_normalized,velocity_normalized,acceleration_normalized,reference_refinement,target,met_position,met_velocity,met_acceleration'];
const times=runs[0].map((_,i)=>median(runs.map(rows=>Number(rows[i][10]))));
const pairs=[];
for(const [i,r] of runs[0].entries()){
    const [two,digits,auto,projected,status]=r;
    const target=10**(-Number(digits)), finished=status==='ok';
    ok(r.length===(finished?16:12));
    const results=finished?r.slice(12):['','','',''];
    const flags=results.slice(0,3).map(v=>finished?Number(+v<=target):'');
    csv.push([+two?'double':'single',digits,+auto?'automatic':'identity',+projected?'fixed':'Taylor',
        status,...r.slice(5,10),times[i].toFixed(7),...results,target.toExponential(1),...flags].join(','));
    if(+projected && finished && runs[0][i-1][4]==='ok'){
        const base=runs[0][i-1];
        deepStrictEqual(base.slice(0,3),r.slice(0,3));
        pairs.push([+digits,times[i]/times[i-1],r[5]/base[5],...results.slice(0,3).map((v,j)=>base[12+j]/v),
            +base[5],+r[5],+base[6],+r[6],times[i-1],times[i]]);
    }
}
for(const controller of ['0','1']){
    const rows=runs[0].filter(r=>r[3]===controller&&r[4]==='ok');
    console.log({controller,finished:rows.length,met:[12,13,14].map(j=>rows.filter(r=>+r[j]<=10**(-r[1])).length),
        all:rows.filter(r=>r.slice(12,15).every(v=>+v<=10**(-r[1]))).length});
}
for(const d of [0,3,4,5,6]){
    const a=pairs.filter(r=>!d||r[0]===d);
    const med=i=>Number(median(a.map(r=>r[i])).toPrecision(5));
    const sum=i=>Number(a.reduce((s,r)=>s+r[i],0).toFixed(5));
    console.log(d,a.length,'median ratios',[1,2,3,4,5].map(med),'sums',[6,7,8,9,10,11].map(sum));
}
writeFileSync(output,csv.join('\n')+'\n');
