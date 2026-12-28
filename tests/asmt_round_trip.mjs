import { spawnSync } from 'node:child_process';
import { appendFileSync, mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = fileURLToPath(new URL('../', import.meta.url));
const counts = ['extrusions_preserved', 'sketches_preserved', 'input_time_series_preserved',
  'result_blocks_preserved', 'time_samples_preserved'];

export function inventory(text) {
  // This checked-in inventory uses unquoted, comma-free repository paths.
  const [header, ...rows] = text.trimEnd().split(/\r?\n/);
  const fields = header.split(',');
  if (rows.length !== 232 || fields[0] !== 'model' || !counts.every(k => fields.includes(k)))
    throw new Error('Expected the 232-model ASMT inventory');
  const seen = new Set();
  return rows.map(row => {
    const cells = row.split(',');
    const model = cells[0];
    if (cells.length !== fields.length || !model.endsWith('.asmt') || /[":\\]/.test(model)
        || model.split('/').some(part => !part || part === '.' || part === '..') || seen.has(model))
      throw new Error('Invalid or duplicate inventory row for ' + model);
    seen.add(model);
    const expected = counts.map(k => cells[fields.indexOf(k)]);
    if (!expected.every(x => /^\d+$/.test(x))) throw new Error('Invalid counts for ' + model);
    return { model, expected: expected.map(Number) };
  });
}

function sections(bytes) {
  // Latin-1 maps each byte to one character, including legacy non-UTF8 notes.
  const text = bytes.toString('latin1').replaceAll('\r\n', '\n');
  const index = text.search(/^TimeSeries$/m);
  const model = index < 0 ? text : text.slice(0, index);
  const history = index < 0 ? '' : text.slice(index);
  const features = new Map();
  for (const part of model.split('\n\t\tPart\n').slice(1)) {
    const name = part.match(/^\t{3}Name\n\t{4}([^\n]+)\n/)?.[1].replace(/\s/g, '');
    const block = part.match(/^\t{3}FeatureOrder\n((?:\t{4}.*\n)*)\t{3}PrincipalMassMarker$/m);
    if (!name || !block || features.has(name)) throw new Error('Invalid part or FeatureOrder for ' + name);
    features.set(name, block[1]);
  }
  const offsets = new Map();
  for (const match of model.matchAll(/^\t{3}(PlanarJoint|PointInPlaneJoint|LineInPlaneJoint)\n((?:\t{4}.*\n)+)/gm)) {
    const name = match[2].match(/^\t{4}Name\n\t{5}([^\n]+)/)?.[1].replace(/\s/g, '');
    const value = match[2].match(/^\t{4}offset\n\t{5}([^\n]+)/m)?.[1];
    const offset = value === undefined && match[1] !== 'PointInPlaneJoint' ? 0 : Number(value);
    if (!name || !Number.isFinite(offset)) throw new Error('Invalid offset for ' + name);
    offsets.set(name, offset);
  }
  return { features, offsets, history };
}

function compareMap(label, input, saved) {
  if (input.size !== saved.size) throw new Error(label + ' count changed');
  for (const [name, value] of input)
    if (saved.get(name) !== value) throw new Error(label + ' changed for ' + name);
}

export function verify(input, first, second, expected) {
  if (!first.equals(second)) throw new Error('Repeated save differs from first save');
  const original = sections(input);
  const saved = sections(first);
  compareMap('FeatureOrder', original.features, saved.features);
  compareMap('Joint offset', original.offsets, saved.offsets);
  if (original.history !== saved.history) throw new Error('Imported result history changed');
  const cad = [...saved.features.values()].join('');
  const { history } = saved;
  const actual = [
    [...cad.matchAll(/^\t{4}Extrusion$/gm)].length,
    [...cad.matchAll(/^\t{5}Sketch$/gm)].length,
    Number(Boolean(history)),
    [...history.matchAll(/^\w+Series[ \t]/gm)].length,
    history ? history.split('\n', 3)[2].trim().split('\t').length - 2 : 0
  ];
  for (const [i, value] of actual.entries()) {
    if (value !== expected[i])
      throw new Error(counts[i] + ' expected ' + expected[i] + ', got ' + value);
  }
  return actual;
}

function roundTrip(executable, { model, expected }) {
  const input = join(root, model);
  const cwd = mkdtempSync(join(tmpdir(), 'asmt-round-trip-'));
  try {
    const run = spawnSync(executable, [input], { cwd, encoding: 'utf8', timeout: 60000 });
    if (run.error) throw run.error;
    if (run.status !== 0)
      throw new Error(run.stderr.trim() || 'Probe failed with ' + (run.signal ?? run.status));
    return verify(readFileSync(input), readFileSync(join(cwd, 'first.asmt')),
      readFileSync(join(cwd, 'second.asmt')), expected);
  } finally {
    rmSync(cwd, { recursive: true, force: true });
  }
}

function main(executable, output) {
  if (!executable || !output) throw new Error('Usage: node tests/asmt_round_trip.mjs <probe> <report-directory>');
  const cases = inventory(readFileSync(join(root, 'docs/ASMT-round-trip.csv'), 'utf8'));
  mkdirSync(output, { recursive: true });
  const csv = join(output, 'results.csv');
  writeFileSync(csv, ['model', 'status', ...counts, 'diagnostic'].join(',') + '\n');
  const totals = counts.map(() => 0);
  const failures = [];
  for (const entry of cases) {
    let row;
    try {
      const values = roundTrip(resolve(executable), entry);
      values.forEach((value, i) => { totals[i] += value; });
      row = [entry.model, 'pass', ...values, ''];
    } catch (error) {
      const message = error.message.replace(/[\r\n]+/g, ' ').slice(0, 1500);
      failures.push('- ' + entry.model + ' — ' + message);
      row = [entry.model, 'fail', ...counts.map(() => ''), '"' + message.replaceAll('"', '""') + '"'];
    }
    appendFileSync(csv, row.join(',') + '\n');
  }
  const summary = [
    '## ASMT round trips',
    '',
    (cases.length - failures.length) + '/' + cases.length + ' models passed.',
    '',
    'Passing models preserved ' + totals[0] + ' extrusions, ' + totals[1] + ' sketches and ' +
      totals[2] + ' histories (' + totals[3] + ' object series and ' + totals[4] + ' time samples).',
    '', ...failures
  ].join('\n') + '\n';
  writeFileSync(join(output, 'summary.md'), summary);
  console.log(summary);
  if (failures.length) process.exitCode = 1;
}

if (process.argv[1] && resolve(process.argv[1]) === fileURLToPath(import.meta.url))
  main(process.argv[2], process.argv[3]);
