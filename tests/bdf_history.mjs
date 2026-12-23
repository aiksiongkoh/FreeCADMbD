// node tests/bdf_history.mjs build-vs/bdf-aligned.log docs/bdf-history.csv
import {readFileSync, writeFileSync} from 'node:fs';

const [, , input, output] = process.argv;
// The harmonic diagnostic also records costs. Only consume the timing test.
const log = readFileSync(input,'utf8').split(/\r?\n/);
const test = 'PendulumDynamics.DISABLED_NumericalHistoryBdfCost';
const start = log.findIndex(s=>s.includes('[ RUN      ] '+test));
const end = log.findIndex(s=>s.includes('[       OK ] '+test));
if (start<0 || end<=start) throw Error('Missing or incomplete timing test');
const lines = log.slice(start,end+1);
const records = tag => lines.filter(s => s.startsWith(tag+','))
    .map(s => s.split(',').slice(1).map(Number));
const trials = records('HIST'), costs = records('COST'), stops = records('STOPMIN');
if (records('NCOR').length || !lines.some(s => s.includes('[       OK ] PendulumDynamics.DISABLED_NumericalHistoryBdfCost')))
    throw Error('Incomplete diagnostic or unconverged correctors. Inspect log.');
const median = values => {
    values.sort((a,b) => a-b);
    const i = Math.floor(values.length/2);
    return values.length%2 ? values[i] : (values[i-1]+values[i])/2;
};
const summary = ['automatic,scenario,order,stop_time_s,trials,taylor_rejected,reference_above_limit,taylor_median_ratio,B_median_ratio,B_within_factor_two,B_missed,B_false_alarm,position_ratio,momentum_ratio,radial_fraction,max_refinement_wrms'];
for (const mode of [0,1]) {
    for (let scenario=1; scenario<=7; ++scenario) {
        const matches = r => r[0]===mode && r[1]===scenario;
        const group = trials.filter(matches);
        const runs = costs.filter(matches);
        const stop = stops.find(matches);
        const k = Math.min(scenario,5);
        if (!group.length || !runs.length || runs.some(r => r[4]!==group.length)
            || group.some(r => r.length!==20 || r[4]!==k || !r.every(Number.isFinite)))
            throw Error('Missing or unexpected trial data');
        const count = f => group.filter(f).length;
        const med = f => median(group.map(f)).toPrecision(6);
        summary.push([mode,scenario,k,stop?.[4]??'',group.length,count(r=>r[7]>1),count(r=>r[9]>1),
            med(r=>r[9]/r[7]),med(r=>r[9]/r[8]),count(r=>r[8]>=0.5*r[9] && r[8]<=2*r[9]),
            count(r=>r[8]<=1 && r[9]>1),count(r=>r[8]>1 && r[9]<=1),
            med(r=>r[11]/r[12]),med(r=>r[13]/r[14]),med(r=>Math.abs(r[16])/r[13]),
            Math.max(...group.map(r=>r[10]))].join(','));
    }
    // Discard the warm-up pair, and pair timings by repeat number.
    const runs = costs.filter(r=>r[0]===mode && r[1]===5 && r[2]>0);
    const on = runs.filter(r=>r[3]===1);
    const off = r => runs.find(b=>b[2]===r[2] && b[3]===0)[5];
    const med = f => median(on.map(f));
    console.log({mode,pairs:on.length,baselineMs:med(off)*1000,observedMs:med(r=>r[5])*1000,
        pairedOverheadPercent:med(r=>r[5]/off(r)-1)*100,
        assemblyUs:med(r=>r[6]/r[4])*1e6,solveUs:med(r=>r[7]/r[4])*1e6,
        estimatorUs:med(r=>r[8]/r[4])*1e6,internalPercent:med(r=>r[8]/off(r))*100});
}
for (const [name,filter] of Object.entries({
    complete:r=>r[1]!==1,default:r=>r[1]===5,rejected:r=>r[7]>1,
    retry:r=>r[3]>1,near:r=>r[9]>=0.5 && r[9]<=2
})) {
    const rows = trials.filter(filter);
    const count = f => rows.filter(f).length;
    console.log(name,{trials:rows.length,above:count(r=>r[9]>1),
        taylorMiss:count(r=>r[7]<=1 && r[9]>1),taylorFalse:count(r=>r[7]>1 && r[9]<=1),
        bMiss:count(r=>r[8]<=1 && r[9]>1),bFalse:count(r=>r[8]>1 && r[9]<=1),
        withinTwo:count(r=>r[9]>=0.5*r[8] && r[9]<=2*r[8]),
        largestMiss:Math.max(...rows.filter(r=>r[8]<=1).map(r=>r[9]))});
}
writeFileSync(output,summary.join('\n')+'\n');
