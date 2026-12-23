// node tests/double_projection.mjs build-vs/double-projection.log build-vs/double-projection-repeat.log docs/double-projection.csv
import {readFileSync,writeFileSync} from 'node:fs';
import {deepStrictEqual,ok} from 'node:assert/strict';

function read(file) {
    const lines = readFileSync(file,'utf8').split(/\r?\n/);
    ok(lines.some(s=>s.includes('[       OK ] PendulumDynamics.DISABLED_DoublePendulumProjection')));
    ok(!lines.some(s=>s.startsWith('DNC,')),'Inspect unconverged correctors');
    return lines.filter(s=>s.startsWith('DP,'));
}
const [first,second,output] = process.argv.slice(2);
const lines = read(first);
deepStrictEqual(lines,read(second));
const rows = lines.map(line=>line.split(',').slice(1).map(Number));
ok(rows.every(r=>r.length===19 && r.every(Number.isFinite) && r[4]===Math.min(r[1],5)));
ok(new Set(rows.map(r=>r.slice(0,4).join(','))).size===rows.length);
const csv = ['mode,scenario,estimator,trials,above_limit,misses,false_alarms,within_factor_two,median_ratio,largest_miss,median_momentum_ratio'];
function median(a) {
    a.sort((x,y)=>x-y);
    const n=Math.floor(a.length/2);
    return (a.length%2 ? a[n] : (a[n-1]+a[n])/2).toPrecision(7);
}
function summarize(mode,scenario,group) {
    ok(group.length>0);
    const count = f=>group.filter(f).length;
    for (const [i,name] of [[7,'Taylor'],[9,'B'],[10,'fixed'],[11,'moving']]) {
        const missed=group.filter(r=>r[8]>1 && r[i]<=1);
        csv.push([mode,scenario,name,group.length,count(r=>r[8]>1),missed.length,
            count(r=>r[8]<=1 && r[i]>1),count(r=>r[8]>=0.5*r[i] && r[8]<=2*r[i]),
            median(group.map(r=>r[8]/r[i])),missed.length?Math.max(...missed.map(r=>r[8])):'',
            i>=10?median(group.map(r=>r[12]/r[i+3])):''].join(','));
    }
}
for (const mode of [0,1,'both']) {
    const group=rows.filter(r=>mode==='both'||r[0]===mode);
    for (let s=2; s<=7; ++s) summarize(mode,s,group.filter(r=>r[1]===s));
    summarize(mode,'all',group);
    summarize(mode,'near',group.filter(r=>r[8]>=0.5 && r[8]<=2));
}
const changed=rows.filter(r=>(r[10]>1)!==(r[11]>1));
const max=i=>Math.max(...rows.map(r=>r[i]));
console.log({trials:rows.length,retries:rows.filter(r=>r[3]>1).length,
    maxEnergyDrift:max(15),maxRefinement:max(16),maxDerivativeDifference:max(17),
    closestToLimit:Math.min(...rows.map(r=>Math.abs(r[8]-1))),
    fixedCloser:rows.filter(r=>Math.abs(r[8]-r[10])<Math.abs(r[8]-r[11])).length,
    movingCloser:rows.filter(r=>Math.abs(r[8]-r[11])<Math.abs(r[8]-r[10])).length,
    changed:changed.map(r=>[r[0],r[1],r[2],r[8],r[10],r[11]])});
ok(!csv.some(line=>/NaN|Infinity/.test(line)));
writeFileSync(output,csv.join('\n')+'\n');
