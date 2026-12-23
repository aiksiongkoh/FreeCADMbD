// node tests/harmonic_history.mjs build-vs/harmonic.log docs/harmonic-history.csv
import {readFileSync, writeFileSync} from 'node:fs';
const [, , input, output] = process.argv;
const lines = readFileSync(input,'utf8').split(/\r?\n/);
const rows = lines.filter(s=>s.startsWith('HARM,')).map(s=>s.split(',').slice(1).map(Number));
if (!lines.some(s=>s.includes('[       OK ] PendulumDynamics.DISABLED_HarmonicHistory')) ||
    lines.some(s=>s.startsWith('NCOR,')) || rows.some(r=>r.length!==29 || !r.every(Number.isFinite)))
    throw Error('Inspect incomplete run or invalid trial');
const median = values => {
    values.sort((a,b)=>a-b);
    const i = Math.floor(values.length/2);
    return values.length%2 ? values[i] : (values[i-1]+values[i])/2;
};
const estimates = {
    B:r=>r[10], allH:r=>r[6]*r[10], allNodes:r=>r[7]*r[10],
    positionH:r=>r[11], tangentH:r=>r[12]
};
const summary = ['inertia,scaling,scenario,trials,H,position,quaternion,linear_momentum,radial,tangential,spin_generalized,pivot_angular,position_over_H,position_over_nodes,position_within_20pct_B,position_within_20pct_H,position_within_20pct_nodes,reference_above_limit,'+
    Object.keys(estimates).map(k=>k+'_ratio,'+k+'_miss,'+k+'_false,'+k+'_within_two').join(',')];
function report(body,mode,scenario,group) {
    if (!group.length) throw Error('Missing '+[body,mode,scenario]);
    const med = f => Number(median(group.map(f)).toPrecision(6));
    const count = f => group.filter(f).length;
    const ratio = i => med(r=>Math.abs(r[i]/r[i+1]));
    const close = f => count(r=>Math.abs(r[14]*f(r)-r[13])<=0.2*r[13]);
    const result = [body,mode,scenario,group.length,new Set(group.map(r=>r[5])).size===1 ? med(r=>r[6]) : '',
        ...[13,15,17,19,21].map(ratio),body===1 ? ratio(23) : '',ratio(25),
        med(r=>r[13]/r[14]/r[6]),med(r=>r[13]/r[14]/r[7]),
        close(()=>1),close(r=>r[6]),close(r=>r[7]),count(r=>r[9]>1)];
    for (const f of Object.values(estimates)) {
        result.push(med(r=>r[9]/f(r)),count(r=>r[9]>1 && f(r)<=1),
            count(r=>r[9]<=1 && f(r)>1),count(r=>r[9]>=0.5*f(r) && r[9]<=2*f(r)));
    }
    summary.push(result.join(','));
}
for (const body of [0,1,'both']) {
    const data = rows.filter(r=>body==='both' || r[0]===body);
    for (const mode of body==='both' ? ['both'] : [0,1,'both']) {
        for (let s=1; s<=7; ++s)
            report(body,mode,s,data.filter(r=>(mode==='both'||r[1]===mode) && r[2]===s));
    }
    const complete = data.filter(r=>r[2]!==1);
    for (const [label,select] of Object.entries({
        complete:()=>true, equal:r=>r[8]<1e-8, variable:r=>r[8]>=1e-8,
        retry:r=>r[4]>1, near:r=>r[9]>=0.5 && r[9]<=2
    })) {
        const group = complete.filter(select);
        if (group.length) report(body,'both',label,group);
    }
    console.log({body,total:data.length,complete:complete.length,
        maxReferenceChange:Math.max(...data.map(r=>r[27]))});
}
if (summary.some(s=>/NaN|Infinity/.test(s))) throw Error('Undefined ratio');
writeFileSync(output,summary.join('\n')+'\n');
