import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { fileURLToPath } from 'node:url';

const parser = fileURLToPath(new URL('./accuracy_survey.mjs', import.meta.url));
const records = [];
for (const name of ['axialForce','camfollower_contact','freeFall','liftOff','pistonKineXY',
  'pointPendulumRevJt_XY','springdamper','springsStatic','touchdown'])
  for (const digits of [3,4,5,6]) for (const mode of ['identity','automatic'])
    records.push(`SURVEY,${name},${digits},${mode},1,2,1,1,0,,,,,,`);

function run(t, rows, baseline) {
  const cwd = mkdtempSync(join(tmpdir(), 'accuracy-survey-'));
  t.after(() => rmSync(cwd, {recursive:true, force:true}));
  writeFileSync(join(cwd, 'input.log'), rows.join('\r\n'));
  const args = [parser, 'input.log', 'survey.csv', 'summary.md'];
  if (baseline !== undefined) {
    writeFileSync(join(cwd, 'baseline.csv'), baseline);
    args.push('baseline.csv', 'comparison.csv');
  }
  const result = spawnSync(process.execPath, args, {cwd, encoding:'utf8'});
  return {result, read: file => readFileSync(join(cwd, file), 'utf8')};
}

test('records target equality, misses and stops without failing baseline collection', t => {
  const rows = records.slice();
  rows[0] = 'SURVEY,axialForce,3,identity,1,2,1,1,0.002,,,,,,';
  rows[1] = 'SURVEY,axialForce,3,automatic,1,2,1,1,0.003,,,,,,';
  rows[2] = 'SURVEY,axialForce,4,identity,0,2,1,1,,,,,,,minimum step';
  const {result, read} = run(t, rows);
  assert.equal(result.status, 0, result.stderr);
  assert.equal(read('survey.csv').trim().split('\n').length, 73);
  assert.match(read('survey.csv'), /,stopped,,minimum step/);
  assert.match(read('summary.md'), /70 met all targets\*\*, 1 missed targets and 1 stopped/);
  assert.match(read('summary.md'), /automatic \| miss \| position/);
});

const stopped = '0,2,1,1,,,,,,,minimum step';
const missed = '1,2,1,1,0.003,,,,,,';
function replaceCase(rows, index, values) {
  rows[index] = rows[index].split(',').slice(0,4).join(',') + ',' + values;
}

test('a recovery cannot mask a new miss in another mode or a new stop', t => {
  const rows = records.slice();
  replaceCase(rows, 0, missed);
  replaceCase(rows, 2, missed);
  const baseline = run(t, rows).read('survey.csv');
  const current = records.slice();
  replaceCase(current, 1, missed);
  replaceCase(current, 2, stopped);
  replaceCase(current, 3, stopped);
  const {result, read} = run(t, current.reverse(), baseline);
  assert.equal(result.status, 1);
  assert.match(result.stderr, /axialForce\/3\/automatic missed/);
  assert.match(result.stderr, /axialForce\/4\/identity stopped/);
  assert.match(result.stderr, /axialForce\/4\/automatic stopped/);
  assert.match(read('summary.md'), /\*\*Failed\*\*/);
  assert.match(read('comparison.csv'), /lower,recovered/);
  assert.match(read('comparison.csv'), /higher,new miss/);
});

test('retains known limitations and reports per-quantity changes without a new case failure', t => {
  const rows = records.slice();
  replaceCase(rows, 0, '1,2,1,1,0.003,0,,,,,');
  replaceCase(rows, 1, stopped);
  replaceCase(rows, 2, stopped);
  const baseline = run(t, rows).read('survey.csv');
  replaceCase(rows, 0, '1,2,1,1,0.002,0.003,,,,,');
  rows[2] = records[2];
  replaceCase(rows, 3, '1,2,1,1,0.0001,,,,,,');
  const {result, read} = run(t, rows.reverse(), baseline);
  assert.equal(result.status, 0, result.stderr);
  assert.match(read('summary.md'), /velocity — new miss/);
  assert.match(read('summary.md'), /position — recovered/);
  assert.match(read('summary.md'), /from \*\*stopped\*\* to \*\*met\*\*/);
  assert.match(read('comparison.csv'), /stopped,stopped,/);
});

test('rejects lost coverage and malformed baselines', t => {
  const rows = records.slice();
  replaceCase(rows, 0, '2,2,1,1,0,0,,,,,');
  const baseline = run(t, rows).read('survey.csv');
  const {result} = run(t, records, baseline);
  assert.equal(result.status, 1);
  assert.match(result.stderr, /lost samples/);
  assert.match(result.stderr, /lost the velocity measurement/);
  for (const invalid of [baseline.replace(',met,', ',miss,'), baseline.split('\n').slice(0,-2).join('\n')]) {
    const bad = run(t, records, invalid);
    assert.equal(bad.result.status, 1);
    assert.match(bad.result.stderr, /Invalid baseline row|Incomplete survey/);
  }
});

test('rejects incomplete, duplicate, substituted and nonfinite measurements', t => {
  const log = records.join('\n');
  for (const input of [records.slice(1), [...records, records[0]],
    [log.replaceAll('axialForce', 'unexpected')], [log.replace(',0,', ',NaN,')],
    [log.replaceAll(',2,1,1,', ',Infinity,1,1,')]]) {
    const {result} = run(t, input);
    assert.equal(result.status, 1);
    assert.match(result.stderr, /Incomplete survey|Inconsistent survey|Missing combination|Invalid error/);
  }
});
