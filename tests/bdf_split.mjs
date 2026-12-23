// node tests/bdf_split.mjs build-vs/split.log build-vs/split-repeat.log
import {readFileSync} from 'node:fs';
import {deepStrictEqual, ok} from 'node:assert/strict';

function records(file) {
    const lines = readFileSync(file,'utf8').split(/\r?\n/);
    for (const test of ['PendulumDynamics.DISABLED_HarmonicHistory','BdfEstimator.DISABLED_CoupledTangentSplit'])
        ok(lines.some(s=>s.includes('[       OK ] '+test)), test);
    const data = lines.filter(s=>s.startsWith('SPLIT,'));
    const history = lines.filter(s=>s.startsWith('HARM,'));
    ok(data.length>0 && data.length===history.length);
    const keys = new Set();
    for (const [i,s] of data.entries()) {
        const key = s.split(',').slice(1,6).join(',');
        ok(history[i].startsWith('HARM,'+key+',') && !keys.has(key));
        keys.add(key);
    }
    return data;
}
const data = records(process.argv[2]);
deepStrictEqual(data,records(process.argv[3]));
const rows = data.map(line=>line.split(',').slice(1).map(Number));
ok(rows.every(r=>r.length===12 && r.every(Number.isFinite)));
for (const body of [0,1,'both']) {
    const group = rows.filter(r=>body==='both' || r[0]===body);
    const max = i=>Math.max(...group.map(r=>r[i]));
    console.log({body,trials:group.length,balance:max(5),velocityConstraint:max(6),
        positionConstraint:max(7),vectorDifference:max(8),normDifference:max(9),
        decisionsChanged:group.filter(r=>r[10]!==r[11]).length});
}
