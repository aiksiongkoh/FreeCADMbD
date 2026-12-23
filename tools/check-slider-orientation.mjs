// Replay the four orientation equations independently of the MbD matrix
// and Newton implementations. Input is a SpringDamperCorrectorDiagnostics log.
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';

const log = readFileSync(process.argv[2], 'utf8').replaceAll('\0', '');
const run = log.split('SliderCase automatic=1 tolerance=')
    .find(section => Number.parseFloat(section) === 1.0e-12);
assert.ok(run, 'Missing automatic spring-damper run at 1.0e-12');
const rows = run.split(/\r?\n/);
const marker = rows.filter(line => line.startsWith('SliderMarker '))
    .map(line => line.split(' ').slice(2).map(Number));
assert.equal(marker.length, 3);
const states = ['A', 'B'].map(label => {
    const line = rows.find(row => row.startsWith('SliderOrientation ' + label + ' '));
    assert.ok(line, 'Missing captured state ' + label);
    return [...line.matchAll(/ q=(\S+)/g)].map(match => Number(match[1]));
});

function replay(bits) {
    // All quantities here are small enough to convert using a power of two.
    // Fixed point keeps the stored binary64 inputs exact. Round back only
    // after solving the complete orientation block.
    const unit = 1n << BigInt(bits);
    const fixed = value => BigInt(value * Number(unit));
    const binary64 = value => Number(value) / Number(unit);
    const m = marker.map(row => row.map(fixed));
    const initial = states.map(row => row.map(fixed));
    const residual = ([a,b,c,d]) => {
        // Scalar-last quaternion. The ground marker's second and third
        // axes are -Z and +Y. Its three constrained dot products are zero.
        const y = [2n*(a*b+c*d), b*b-a*a+d*d-c*c, 2n*(b*c-a*d)];
        const z = [2n*(a*c-b*d), 2n*(b*c+a*d), c*c+d*d-a*a-b*b];
        const dot = (r,j) => r.reduce((sum,x,i) => sum + x*m[i][j], 0n) / (unit*unit);
        return [(a*a+b*b+c*c+d*d-unit*unit)/unit, -dot(z,0), dot(y,0), dot(y,1)];
    };

    function correction(q) {
        // A centered difference of a quadratic is exact in real arithmetic.
        const matrix = residual(q).map(value => [0n,0n,0n,0n,-value]);
        for (let j = 0; j < 4; ++j) {
            const plus = q.slice(), minus = q.slice();
            plus[j] += unit;
            minus[j] -= unit;
            const low = residual(minus);
            residual(plus).forEach((v,i) => { matrix[i][j] = (v-low[i])/2n; });
        }
        for (let i = 0; i < 4; ++i) {
            let pivot = i;
            for (let k = i+1; k < 4; ++k)
                if (matrix[k][i]**2n > matrix[pivot][i]**2n) pivot = k;
            [matrix[i],matrix[pivot]] = [matrix[pivot],matrix[i]];
            const diagonal = matrix[i][i];
            assert.notEqual(diagonal, 0n);
            matrix[i] = matrix[i].map(x => x*unit/diagonal);
            for (let k = 0; k < 4; ++k) {
                if (k === i) continue;
                const factor = matrix[k][i];
                matrix[k] = matrix[k].map((x,j) => x-factor*matrix[i][j]/unit);
            }
        }
        return matrix.map(row => row[4]);
    }

    const step = q => {
        const delta = correction(q);
        return q.map((v,i) => v + delta[i]);
    };
    const rounded = step(initial[0]).map(binary64);
    assert.deepEqual(step(initial[1]).map(binary64), rounded);
    assert.deepEqual(step(rounded.map(fixed)).map(binary64), rounded);
    let root = initial[0];
    for (let i = 0; i < 4; ++i) root = step(root);
    assert.ok(residual(root).every(v => Math.abs(binary64(v)) < 1.0e-70));
    assert.deepEqual(root.map(binary64), rounded);
    const offsets = correction(rounded.map(fixed)).map((value,i) =>
        binary64(value) / 2 ** (Math.floor(Math.log2(Math.abs(rounded[i]))) - 52));
    assert.ok(offsets.every(value => Math.abs(value) < 0.5));
    return { rounded, offsets, residuals: initial.map(q => residual(q).map(binary64)) };
}

const result = replay(320);
assert.deepEqual(replay(448), result);
console.log('Rounded orientation', result.rounded);
console.log('Next correction in ULPs', result.offsets);
console.log('Orientation residuals for A and B', result.residuals);
