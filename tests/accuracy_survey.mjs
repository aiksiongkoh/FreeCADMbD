// node tests/accuracy_survey.mjs survey.log survey.csv [summary.md [baseline.csv comparison.csv]]
import { appendFileSync, readFileSync, writeFileSync } from 'node:fs';
import { compareSurvey } from './compare_accuracy.mjs';

const [input, output, summary, baseline, comparison] = process.argv.slice(2);
if (baseline && !comparison) throw new Error('Missing comparison output path');
const benchmarks = ['axialForce','camfollower_contact','freeFall','liftOff','pistonKineXY',
  'pointPendulumRevJt_XY','springdamper','springsStatic','touchdown'];
const modes = ['identity','automatic'];
const totals = {met: 0, miss: 0, stopped: 0};
const exceptions = [];
const quantities = ['position','velocity','acceleration','force','event_time','spin'];
const format = value => value.toExponential(9);
const header = ['benchmark','digits','mode','samples','L_m','T_s','M_kg',
  'position_m','velocity_m_s','acceleration_m_s2','force_N','event_time_s','spin_rad_s',
  ...quantities.map(q => q + '_normalized'), 'target','outcome','misses','stop'];

function measure([name,digits,mode,count,l,t,m,...fields]) {
  const key = [name,digits,mode].join('/');
  if (fields.length !== quantities.length + 1
      || ![l,t,m].every(x => Number.isFinite(Number(x)) && Number(x) > 0)
      || !/^\d+$/.test(count))
    throw new Error('Inconsistent survey record ' + key);
  const stop = fields.pop(), target = 10**(-Number(digits));
  const factors = [Number(l),l/t,l/t/t,m*l/t/t,Number(t),1/t];
  const misses = [];
  const normalized = fields.map((field,i) => {
    if (!field) return '';
    const error = Number(field)/factors[i];
    if (!Number.isFinite(error) || error < 0) throw new Error('Invalid error ' + key);
    if (error > target) misses.push(quantities[i]);
    return format(error);
  });
  if (!stop && (!(Number(count)>0) || !normalized.some(Boolean))) throw new Error('No samples ' + key);
  const outcome = stop ? 'stopped' : misses.length ? 'miss' : 'met';
  const row = [name,digits,mode,count,l,t,m,...fields,...normalized,format(target),outcome,misses.join(' '),stop];
  return {key, units: [l,t,m].join('/'), row, outcome, misses, normalized, samples: Number(count)};
}

// Check the stored derived columns using the same SI values and unrounded target test.
function readSurvey(path, isBaseline = false) {
  const lines = readFileSync(path,'utf8').trimEnd().split(/\r?\n/);
  if (isBaseline && lines.shift() !== header.join(',')) throw new Error('Invalid baseline header');
  const cases = new Map(), scales = new Map();
  for (const line of lines) {
    if (!isBaseline && !line.startsWith('SURVEY,')) continue;
    const fields = line.trim().split(',');
    const record = measure(isBaseline
      ? [...fields.slice(0, header.indexOf('position_normalized')), fields.at(-1)]
      : fields.slice(1));
    const {key, units, row} = record;
    const name = row[0];
    if (isBaseline && row.join(',') !== line.trim()) throw new Error('Invalid baseline row ' + key);
    if (cases.has(key) || (scales.has(name) && scales.get(name) !== units))
      throw new Error('Inconsistent survey record ' + key);
    cases.set(key, record);
    scales.set(name, units);
  }
  if (scales.size !== benchmarks.length || cases.size !== 72) throw new Error('Incomplete survey');
  for (const name of benchmarks) for (const digits of [3,4,5,6]) for (const mode of modes)
    if (!cases.has([name,digits,mode].join('/'))) throw new Error('Missing combination for ' + name);
  return cases;
}

const current = readSurvey(input);
const rows = [header];
for (const {key, row, outcome, misses} of current.values()) {
  const [name,digits,mode] = row;
  rows.push(row);
  ++totals[outcome];
  if (outcome !== 'met') {
    console.log(key, outcome, misses.join(' '));
    exceptions.push(`| ${name} | ${digits} | ${mode} | ${outcome} | ${misses.join(', ') || 'See CSV'} |`);
  }
}
writeFileSync(output, rows.map(row => row.join(',')).join('\n') + '\n');
if (summary) {
  const lines = ['', `Of 72 cases, **${totals.met} met all targets**, ${totals.miss} missed targets and ${totals.stopped} stopped.`];
  if (exceptions.length) lines.push('', '| Benchmark | Digits | Scaling | Outcome | Missed quantities |',
    '| --- | ---: | --- | --- | --- |', ...exceptions);
  appendFileSync(summary, lines.join('\n') + '\n');
}
if (baseline) {
  const result = compareSurvey(readSurvey(baseline, true), current, quantities);
  writeFileSync(comparison, result.csv);
  appendFileSync(summary, result.markdown);
  if (result.failures.length) {
    console.error(result.failures.join('\n'));
    process.exitCode = 1;
  }
}
