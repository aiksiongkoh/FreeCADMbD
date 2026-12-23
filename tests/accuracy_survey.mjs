// node tests/accuracy_survey.mjs build-vs/digits-release.log docs/accuracy-survey.csv
import { readFileSync, writeFileSync } from 'node:fs';

const [input, output] = process.argv.slice(2);
const quantities = ['position','velocity','acceleration','force','event_time','spin'];
const format = value => value.toExponential(9);
const rows = [['benchmark','digits','mode','samples','L_m','T_s','M_kg',
  'position_m','velocity_m_s','acceleration_m_s2','force_N','event_time_s','spin_rad_s',
  ...quantities.map(q => q + '_normalized'), 'target','outcome','misses','stop']];
const seen = new Set(), scales = new Map();
for (const line of readFileSync(input,'utf8').split(/\r?\n/)) {
  if (!line.startsWith('SURVEY,')) continue;
  const [,name,digits,mode,count,l,t,m,...fields] = line.trim().split(',');
  const key = [name,digits,mode].join('/');
  const units = [l,t,m].join('/');
  if (seen.has(key) || fields.length !== 7 || (scales.has(name) && scales.get(name) !== units))
    throw new Error('Inconsistent survey record ' + key);
  seen.add(key);
  scales.set(name,units);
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
  rows.push([name,digits,mode,count,l,t,m,...fields,...normalized,format(target),outcome,misses.join(' '),stop]);
  if (outcome !== 'met') console.log(key, outcome, misses.join(' '));
}
if (scales.size !== 9 || seen.size !== 72) throw new Error('Incomplete survey');
for (const name of scales.keys()) for (const digits of [3,4,5,6]) for (const mode of ['identity','automatic'])
  if (!seen.has([name,digits,mode].join('/'))) throw new Error('Missing combination for ' + name);
writeFileSync(output, rows.map(row => row.join(',')).join('\n') + '\n');
