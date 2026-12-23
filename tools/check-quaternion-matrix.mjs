// node tools/check-quaternion-matrix.mjs <quaternion_audit executable> <slider trace>
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { spawnSync } from 'node:child_process';

const [, , executable, trace] = process.argv;
const run = readFileSync(trace, 'utf8').replaceAll('\0', '').split('SliderCase automatic=1 tolerance=')
    .find(section => Number.parseFloat(section) === 1.0e-12);
assert.ok(run, 'Missing automatic slider case');
const lines = run.split(/\r?\n/);
const marker = lines.filter(row => row.startsWith('SliderMarker '))
    .map(row => row.split(' ').slice(2).map(Number));
assert.equal(marker.length, 3);
const captured = ['A','B'].map(label => {
    const row = lines.find(line => line.startsWith('SliderOrientation ' + label + ' '));
    const values = key => [...row.matchAll(new RegExp(' ' + key + '=(\\S+)', 'g'))].map(m => Number(m[1]));
    return { q: values('q'), g: [17,18,19].map(i => values('g'+i)[0]) };
});
const methods = ['current','rearranged','fma','compensated','marker','both','carry'];
const trials = ['', '+norm', '+retain', '+norm+retain'].flatMap(suffix => methods.map(m => m+suffix));
function evaluate(batch) {
    const input = [marker.flat().join(' '), ...batch.map(({method,q,step}) =>
        [method.split('+')[0], Number(step), Number(method.includes('+norm')),
            Number(method.includes('+retain')), ...q].join(' '))].join('\n') + '\n';
    const result = spawnSync(executable, [], {input, encoding:'utf8', maxBuffer: 32*1024*1024});
    if (result.error) throw result.error;
    assert.equal(result.status, 0, result.stderr);
    const out = result.stdout.trim().split(/\r?\n/);
    assert.equal(out.length,batch.length);
    return out.map((line,i) => {
        const values = line.trim().split(/\s+/).map(Number);
        assert.equal(values.length,batch[i].step ? 16 : 12);
        assert.ok(values.every(Number.isFinite));
        return { matrix: values.slice(0,9), g: values.slice(9,12), next: values.slice(12) };
    });
}

// Dyadic products are exact for these inputs. Keep all integer bits up to
// the final comparison, including the marker multiplication.
const unit = 1n << 256n;
const fixed = x => {
    const n = BigInt(x * Number(unit));
    assert.equal(Number(n) / Number(unit), x === 0 ? 0 : x);
    return n;
};
const M = marker.map(r => r.map(fixed));
function exact(q) {
    const [a,b,c,d] = q.map(fixed);
    const A = [
        a*a-b*b-c*c+d*d, 2n*(a*b-c*d), 2n*(a*c+b*d),
        2n*(a*b+c*d), b*b-a*a-c*c+d*d, 2n*(b*c-a*d),
        2n*(a*c-b*d), 2n*(b*c+a*d), c*c-a*a-b*b+d*d
    ];
    const dot = (r,j) => M.reduce((s,row,k) => s + A[3*r+k]*row[j],0n);
    return { A, G: [-dot(2,0),dot(1,0),dot(1,1)] };
}

// Walk one binary64 spacing beyond each end of the captured interval.
const bits = new BigUint64Array(1);
const floats = new Float64Array(bits.buffer);
const encoding = x => { floats[0] = x; return bits[0]; };
const neighbors = captured[0].q.map((x,i) => {
    const y = captured[1].q[i];
    assert.ok(x*y > 0);
    const [lo,hi] = [encoding(x),encoding(y)].sort((a,b) => Number(a-b));
    assert.ok(hi-lo <= 7n);
    return Array.from({length: Number(hi-lo)+3}, (_,k) => {
        bits[0] = lo-1n+BigInt(k);
        return floats[0];
    });
});
const grid = neighbors.reduce((qs,values) => qs.flatMap(q => values.map(x => [...q,x])), [[]]);
const general = [[0,0,0,1], [1,0,0,0], [0,1,0,0], [0,0,1,0], [0.5,0.5,0.5,0.5]];
let seed = 1234567;
function random() {
    seed = (Math.imul(seed,1664525)+1013904223) >>> 0;
    return seed/2147483648-1;
}
for (let k=0; k<512; ++k) {
    const q = [random(), random(), random(), random()];
    const scale = (k%2 ? 1.0 : 1.0 + 1.0e-6) / Math.hypot(...q);
    general.push(q.map(x => x*scale));
}
// Move cancellation between different diagonal and off-diagonal entries.
for (let i=0; i<4; ++i) for (let j=0; j<4; ++j) if (i!==j) {
    for (const sign of [-1,1]) {
        const q = [0,0,0,0];
        q[i] = Math.SQRT1_2;
        q[j] = sign*(Math.SQRT1_2 - Number.EPSILON/2);
        general.push(q);
        const p = [0.5,0.5,0.5,0.5];
        p[i] += Number.EPSILON/2;
        p[j] *= sign;
        general.push(p);
    }
}
function measure(actual, expected, scale, stats) {
    actual.forEach((x,i) => {
        const err = Number(BigInt(x*Number(scale))-expected[i])/Number(scale);
        stats.peak = Math.max(stats.peak,Math.abs(err));
        stats.misses += Number(x !== Number(expected[i])/Number(scale));
        stats.total++;
    });
}
const same = (a,b) => a.every((x,i) => x === b[i]);
for (const [group,qs] of [['general',general],['slider',grid]]) {
    console.log(group, qs.length, 'quaternions');
    const references = qs.map(exact);
    for (const method of methods) {
        const step = group === 'slider';
        const results = evaluate(qs.map(q => ({method,q,step})));
        const matrix = { peak:0, misses:0, total:0 }, cosine = {...matrix};
        let fixedCount = 0, fixedPair = 0;
        results.forEach(({matrix:A,g,next},i) => {
            measure(A,references[i].A,unit**2n,matrix);
            measure(g,references[i].G,unit**3n,cosine);
            if (step) {
                fixedCount += Number(same(next,qs[i]));
                fixedPair += Number(same(next.slice(0,2),qs[i]));
            }
        });
        assert.ok(matrix.peak < 2.0e-15 && cosine.peak < 2.0e-15);
        if (method === 'carry') {
            assert.equal(matrix.misses,0);
            assert.equal(cosine.misses,0);
        }
        if (step && method === 'current') {
            captured.forEach(({q,g},k) => {
                const result = results[qs.findIndex(candidate => same(candidate,q))];
                assert.deepEqual(result.g,g);
                assert.deepEqual(result.next,captured[1-k].q);
            });
        }
        console.log(method, JSON.stringify({matrix,cosine,...(step ? {fixedCount,fixedPair} : {})}));
    }
}

// Cache shared iterates so the entire neighborhood can be followed.
const key = (method,q) => method+' '+q.join(' ');
const cache = new Map();
const paths = trials.flatMap(method => grid.map(q => ({method,history:[q]})));
for (let iteration = 1; iteration <= 12; ++iteration) {
    const active = paths.filter(p => !p.period);
    if (!active.length) break;
    const pending = new Map();
    for (const p of active) {
        const q = p.history.at(-1), id = key(p.method,q);
        if (!cache.has(id)) pending.set(id,{method:p.method,q,step:true});
    }
    const batch = [...pending.values()];
    if (batch.length) evaluate(batch).forEach(({next},i) => cache.set(key(batch[i].method,batch[i].q),next));
    for (const p of active) {
        const next = cache.get(key(p.method,p.history.at(-1)));
        const previous = p.history.findIndex(q => same(q,next));
        if (previous >= 0) p.period = iteration-previous;
        p.history.push(next);
    }
}
// Independently established by tools/check-slider-orientation.mjs.
const reference = [0.70710678118654757,0.70710678118654746,-9.8130778667736194e-18,2.9439233600320878e-17];
for (const method of trials) {
    const runs = paths.filter(p => p.method === method);
    const stable = runs.filter(p => p.period === 1);
    const roots = new Set(stable.map(p => p.history.at(-1).join(' ')));
    if (method === 'carry+norm+retain') {
        assert.equal(stable.length,grid.length);
        assert.ok(stable.every(p => same(p.history.at(-1),reference)));
    }
    console.log(method,'settled',stable.length,'roots',roots.size,
        'reference',stable.filter(p => same(p.history.at(-1),reference)).length,
        'cycling',runs.filter(p => p.period > 1).length,'unresolved',runs.filter(p => !p.period).length);
    for (const [i,{q}] of captured.entries()) {
        const p = runs.find(p => same(p.history[0],q));
        console.log(method,'AB'[i],'period',p.period ?? 'unknown','updates',p.history.length-1,p.history.at(-1).join(' '));
    }
}
