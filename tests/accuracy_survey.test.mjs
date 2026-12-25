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

function run(t, rows) {
  const cwd = mkdtempSync(join(tmpdir(), 'accuracy-survey-'));
  t.after(() => rmSync(cwd, {recursive:true, force:true}));
  writeFileSync(join(cwd, 'input.log'), rows.join('\r\n'));
  const result = spawnSync(process.execPath, [parser, 'input.log', 'survey.csv', 'summary.md'],
    {cwd, encoding:'utf8'});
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
