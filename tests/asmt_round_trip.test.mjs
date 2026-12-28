import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { inventory, verify } from './asmt_round_trip.mjs';

const baseline = readFileSync(new URL('../docs/ASMT-round-trip.csv', import.meta.url), 'utf8');

test('inventory requires 232 distinct repository paths with complete counts', () => {
  const models = inventory(baseline);
  assert.equal(models.length, 232);
  assert.deepEqual(models.reduce((a, x) => a.map((v, i) => v + x.expected[i]), [0, 0, 0, 0, 0]),
    [722, 722, 180, 2141, 18069]);
  assert.throws(() => inventory(baseline.split('\n').slice(0, 232).join('\n')), /232-model/);
  assert.throws(() => inventory(baseline.replace(models[1].model, models[0].model)), /duplicate/);
  assert.throws(() => inventory(baseline.replace(models[0].model, '../escape.asmt')), /Invalid/);
  assert.throws(() => inventory(baseline.replace('time_samples_preserved', 'unknown')), /inventory/);
});

const part = name => '\t\tPart\n\t\t\tName\n\t\t\t\t' + name + '\n\t\t\tFeatureOrder\n' +
  '\t\t\t\tExtrusion\n\t\t\t\t\tSketch\n\t\t\t\t\t\tName\n\t\t\t\t\t\t\tSketch' + name +
  '\n\t\t\tPrincipalMassMarker\n';
const joint = '\t\t\tPointInPlaneJoint\n\t\t\t\tName\n\t\t\t\t\tJoint1\n\t\t\t\toffset\n\t\t\t\t\t-0.25\n';
const history = 'TimeSeries\nNumber\tInput\t1\nTime\tInput\t0.0\nPartSeries\t/A/P\nX\t0\t1.2500\n';
const source = 'FreeCADMbD\nAssembly\n' + part('P') + part('Q') + joint + history;
const check = (output, again = output, counts = [2, 2, 1, 1, 1]) =>
  verify(Buffer.from(source), Buffer.from(output), Buffer.from(again), counts);

test('matches CAD blocks to their owning parts regardless of order or line endings', () => {
  const saved = source.replace(part('P') + part('Q'), part('Q') + part('P')).replaceAll('\n', '\r\n');
  assert.deepEqual(check(saved), [2, 2, 1, 1, 1]);
  assert.throws(() => check(source.replace('SketchP', 'SketchQ')), /FeatureOrder/);
  assert.throws(() => check(source.replace(part('Q'), '')), /count changed/);
});

test('detects lost precision, missing histories, changed offsets and unstable output', () => {
  assert.throws(() => check(source.replace('1.2500', '1.25')), /history changed/);
  assert.throws(() => check(source.replace(history, '')), /history changed/);
  assert.throws(() => check(source.replace('-0.25', '0.25')), /offset changed/);
  assert.throws(() => check(source, source + '\n'), /Repeated save/);
  assert.throws(() => check(source, source, [2, 2, 1, 1, 2]), /time_samples_preserved/);
});
