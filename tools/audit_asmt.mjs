// Read-only formatting audit. Uses writer nesting, rather than the permissive
// whitespace handling of some native readers. This is not a model validator.
import fs from 'node:fs/promises';
import path from 'node:path';
import crypto from 'node:crypto';
import { fileURLToPath } from 'node:url';

const scalarFields = new Set((
  'Notes Name MarkerI MarkerJ MarkerK MotionJoint Limit Type Tol ' +
  'Position3D RotationMatrix Velocity3D Omega3D Mass MomentOfInertias Density ' +
  'tstart tend hmin hmax hout errorTol nframe icurrent istart iend isForward framesPerSecond ' +
  'Angle Position2D xLength yLength zLength Radius Height xRadius yRadius zStart zEnd ' +
  'tension twist FxOnI FyOnI FzOnI TxOnI TyOnI TzOnI ' +
  'RotationZ TranslationZ RotationOrder rIJI1 rIJI2 rIJI3 angIJJ1 angIJJ2 angIJJ3 ' +
  'offset pitch pitchRadius radiusI radiusJ theIzJz distanceIJ coeffRestitution InitiallyInContact Direction3D Point0 Point1 Order s'
).split(/\s+/));
const headers = new Set(['OndselSolver', 'FreeCADMbD',
  'freeCAD: 3D CAD with Motion Simulation  by  askoh.com']);
const numeric = /^[+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?$/;

export function auditText(text) {
  const lines = text.split(/\r?\n/);
  if (lines.at(-1) === '') lines.pop();
  const issues = [], advisories = [];
  let checked = 0, fieldLevel = 1, part = false, refLevel = 2;
  let series = false, tableLevel = null, tableWidth = null, savedWidth = null;
  let rowDepth = null, rowsLeft = 0, valueField = '';
  const add = (line, code, message) => issues.push({ line, code, message });
  const indent = (i, expected, label, value = false) => {
    checked++;
    const actual = lines[i].match(/^\t*/)[0].length;
    const afterTabs = lines[i].slice(actual);
    if (actual !== expected || (!value && /^ /.test(afterTabs)))
      add(i + 1, 'INDENT', `${label}: expected ${expected} leading tabs; found ${actual}${/^ /.test(afterTabs) ? ' followed by spaces' : ''}.`);
  };
  if (!headers.has(lines[0])) add(1, 'HEADER', 'Header is not a supported FreeCADMbD/OndselSolver header.');
  else if (lines[0] !== 'FreeCADMbD') advisories.push('Legacy header; current converted format uses FreeCADMbD.');
  if (lines[1]?.trim() !== 'Assembly') add(2, 'STRUCTURE', 'Expected Assembly immediately after the header.');
  for (let i = 1; i < lines.length; i++) {
    const body = lines[i].trim();
    if (rowsLeft) {
      indent(i, rowDepth, `${valueField} value`, true);
      if (!body && valueField !== 'MotionJoint') add(i + 1, 'EMPTY_VALUE', `Empty ${valueField} value.`);
      if (['Position3D', 'RotationMatrix', 'Velocity3D', 'Omega3D', 'MomentOfInertias', 'ConstantGravity', 'Direction3D', 'Point0', 'Point1'].includes(valueField)) {
        const tokens = body.split(/\s+/);
        if (tokens.length !== 3 || tokens.some(t => !numeric.test(t) || !Number.isFinite(Number(t))))
          add(i + 1, 'NUMERIC_ROW', `${valueField} requires three finite numbers.`);
      }
      rowsLeft--;
      continue;
    }
    if (!body) { add(i + 1, 'BLANK', 'Unexpected blank line.'); continue; }
    if (body === 'TimeSeries' || /^\w+Series\s+\//.test(body)) {
      indent(i, 0, body.split(/\s+/)[0]);
      series = true;
      tableLevel = 0;
      tableWidth = null;
      continue;
    }
    if (series) {
      if (/^run(?:PreDrag|DragStep|PostDrag)$/.test(body)) {
        add(i + 1, 'REVIEW', 'Drag-command formatting is outside this audit schema.');
        series = false;
      } else {
        indent(i, 0, 'Result row');
        const tokens = body.split(/\s+/);
        if (tokens[0] === 'Number') savedWidth = tokens.length;
        if (savedWidth !== null && tokens.length !== savedWidth)
          add(i + 1, 'ROW_WIDTH', `Result row has ${tokens.length} columns; expected ${savedWidth}.`);
        const values = tokens.slice(tokens[0] === 'Number' || tokens[0] === 'Time' ? 2 : 1);
        if (values.some(t => !numeric.test(t) || !Number.isFinite(Number(t))))
          add(i + 1, 'NUMERIC_ROW', 'Result row contains a non-finite or nonnumeric value.');
        if (!/^(Number|Time|[XYZ]|Bryant[xyz]|V[XYZ]|Omega[XYZ]|A[XYZ]|Alpha[XYZ]|[FT][XYZ]onI|sI|sdotI|sddotI|sJ|sdotJ|sddotJ)$/.test(tokens[0]))
          add(i + 1, 'REVIEW', `Unrecognized result row ${tokens[0]}.`);
        continue;
      }
    }
    if (tableLevel !== null && /^(Number|[sxyz])\s+/.test(body)) {
      indent(i, tableLevel, 'Geometry table row');
      const tokens = body.split(/\s+/);
      if (tokens[0] === 'Number') tableWidth = tokens.length;
      else if (tableWidth !== null && tokens.length !== tableWidth)
        add(i + 1, 'ROW_WIDTH', 'Geometry table column count differs from Number row.');
      if (tokens.slice(1).some(t => !numeric.test(t) || !Number.isFinite(Number(t))))
        add(i + 1, 'NUMERIC_ROW', 'Geometry table contains a non-finite or nonnumeric value.');
      continue;
    }
    tableLevel = null;
    let level;
    switch (body) {
      case 'Assembly': level = 0; fieldLevel = 1; break;
      case 'Parts': level = 1; part = false; break;
      case 'Part': level = 2; part = true; fieldLevel = 3; break;
      case 'FeatureOrder': level = 3; break;
      case 'Extrusion': level = 4; fieldLevel = 5; break;
      case 'Sketch': level = 5; fieldLevel = 6; break;
      case 'Graphics': level = 6; break;
      case 'Rectangle': case 'Circle': case 'Ellipse': case 'Polyline':
        level = 7; fieldLevel = 8; break;
      case 'Vertices': level = 8; tableLevel = 8; tableWidth = null; break;
      case 'PrincipalMassMarker': level = 3; fieldLevel = 4; break;
      case 'RefPoints': case 'RefCurves': case 'RefSurfaces':
        level = part ? 3 : 1; fieldLevel = level; refLevel = level + 1; break;
      case 'RefPoint': case 'RefCurve': case 'RefSurface':
        level = refLevel; fieldLevel = level + 1; break;
      case 'Markers': level = refLevel + 1; break;
      case 'Marker': level = refLevel + 2; fieldLevel = level + 1; break;
      case 'GeneralSpline': case 'AnalyticCircle': case 'AnalyticEllipse': case 'AnalyticLine':
        level = refLevel + 1; fieldLevel = level + 1; break;
      case 'DataPoints': level = refLevel + 2; tableLevel = level; tableWidth = null; break;
      case 'CurveMarkers': level = refLevel + 1; break;
      case 'CurveMarker': level = refLevel + 2; fieldLevel = level + 1; break;
      case 'KinematicIJs': case 'ConstraintSets': case 'ForceTorques':
        level = 1; part = false; break;
      case 'Joints': case 'Motions': case 'Limits': case 'GeneralConstraintSets':
        level = 2; break;
      case 'InLineForceTorque': case 'GeneralForceTorque':
        level = 2; fieldLevel = 3; break;
      case 'AllowRotation': level = 3; fieldLevel = 4; break;
      case 'SimulationParameters': case 'AnimationParameters':
        level = 1; fieldLevel = 2; break;
      case 'ConstantGravity': level = 1; rowDepth = 2; rowsLeft = 1; valueField = body; break;
      default:
        if (scalarFields.has(body)) {
          level = fieldLevel;
          rowDepth = fieldLevel + 1;
          // Arrays follow their field one tab deeper, like the other values.
          // ASMTGeneralMotion currently emits RotationOrder one level too shallow;
          // permissive reading does not make that consistent nesting.
          rowsLeft = body === 'RotationMatrix' ? 3 : 1;
          valueField = body;
        } else if (/^(?:\w+Joint|\w+Motion|RotationLimit|TranslationLimit|CurveCurveContact|CVCVContact|IntermittentCurveCurveContact)$/.test(body)) {
          level = 3; fieldLevel = 4;
        } else {
          add(i + 1, 'REVIEW', `Unrecognized content: ${body.slice(0, 100)}`);
          continue;
        }
    }
    indent(i, level, body);
  }
  if (rowsLeft) add(lines.length, 'TRUNCATED', `Missing ${valueField} value rows.`);
  return { status: issues.length ? 'ISSUES' : 'PASS', lines: lines.length, checkedLines: checked, issues, advisories };
}

export async function auditRepository(root, destination) {
  const files = [];
  async function walk(dir) {
    for (const e of await fs.readdir(dir, { withFileTypes: true })) {
      if (e.name === '.git') continue;
      const p = path.join(dir, e.name);
      if (e.isDirectory()) await walk(p);
      else if (/\.asmt$/i.test(e.name)) files.push(p);
    }
  }
  await walk(root);
  const results = [];
  for (const file of files.sort()) {
    const bytes = await fs.readFile(file);
    const relative = path.relative(root, file).replaceAll('\\', '/');
    const result = auditText(bytes.toString('utf8'));
    results.push({ file: relative, scope: /(^|\/)build[^/]*\//.test(relative) ? 'build' : 'repository',
      sha256: crypto.createHash('sha256').update(bytes).digest('hex'), ...result });
  }
  // Check the read-only claim, including files with reported problems.
  for (const r of results) {
    const bytes = await fs.readFile(path.join(root, r.file));
    if (crypto.createHash('sha256').update(bytes).digest('hex') !== r.sha256)
      throw new Error(`File changed during audit: ${r.file}`);
  }
  await fs.mkdir(destination, { recursive: true });
  const report = { date: new Date().toISOString(), scope: 'Every .asmt file beneath the repository root, including build artifacts; .git excluded.',
    limitations: 'Text formatting, known fields and row widths only; no native parsing, simulation or physical validation. REVIEW means syntax not covered by this audit. Expression whitespace is preserved and is not treated as cosmetic.',
    filesUnchanged: true, results };
  await fs.writeFile(path.join(destination, 'report.json'), JSON.stringify(report, null, 2) + '\n');
  const summary = [`ASMT formatting audit - ${report.date}`, report.scope, report.limitations,
    'All ASMT file hashes unchanged during audit.', ''];
  for (const scope of ['repository', 'build']) {
    const group = results.filter(r => r.scope === scope);
    summary.push(`${scope}: ${group.length} files, ${group.filter(r => r.status === 'PASS').length} pass, ${group.filter(r => r.status !== 'PASS').length} with issues.`);
    for (const r of group.filter(r => r.status !== 'PASS')) {
      summary.push(`  ${r.file}: ${r.issues.length} issues`);
      for (const issue of r.issues.slice(0, 6)) summary.push(`    ${issue.line}: ${issue.code}: ${issue.message}`);
      if (r.issues.length > 6) summary.push('    See report.json for remaining issues.');
    }
    summary.push('');
  }
  await fs.writeFile(path.join(destination, 'report.txt'), summary.join('\n') + '\n');
  return report;
}

export function selfTest() {
  const head = ['OndselSolver', 'Assembly'];
  const marker = [...head, '\tParts', '\t\tPart', '\t\t\tRefPoints', '\t\t\t\tRefPoint',
    '\t\t\t\t\tMarkers', '\t\t\t\t\t\tMarker', '\t\t\t\t\t\t\tName', '\t\t\t\t\t\t\t\tM1'];
  const cases = [
    ['correct marker nesting', marker, null],
    ['shallow marker collection', marker.map(l => l.includes('Markers') ? l.slice(1) : l), 'INDENT'],
    ['spaces instead of tabs', [...head, '    Parts'], 'INDENT'],
    ['empty MotionJoint', [...head, '\t\t\tRotationalMotion', '\t\t\t\tMotionJoint', '\t\t\t\t\t'], null],
    ['empty name', [...head, '\tName', '\t\t'], 'EMPTY_VALUE'],
    ['expression whitespace', [...head, '\tForceTorques', '\t\tGeneralForceTorque', '\t\t\tFxOnI', '\t\t\t\t 0.0003 + time \t'], null],
    ['matrix rows', [...head, '\tRotationMatrix', '\t\t1 0 0', '\t\t0 1 0', '\t\t0 0 1'], null],
    ['invalid matrix width', [...head, '\tRotationMatrix', '\t\t1 0', '\t\t0 1 0', '\t\t0 0 1'], 'NUMERIC_ROW'],
    ['missing force results', [...head, 'TimeSeries', 'Number\tInput\t1', 'Time\tInput\t0.0', 'InLineForceTorqueSeries\t/A/F', 'FXonI\t'], 'ROW_WIDTH'],
    ['RotationOrder value nesting', [...head, '\t\t\tGeneralMotion', '\t\t\t\tRotationOrder', '\t\t\t\t\t1 2 3'], null],
    ['analytic ellipse nesting', [...head, '\tRefCurves', '\t\tRefCurve', '\t\t\tAnalyticEllipse',
      '\t\t\t\txRadius', '\t\t\t\t\t1', '\t\t\t\tyRadius', '\t\t\t\t\t0.5'], null],
    ['two-point line', [...head, '\tRefCurves', '\t\tRefCurve', '\t\t\tAnalyticLine',
      '\t\t\t\tPoint0', '\t\t\t\t\t-1.0 0.0 0.0', '\t\t\t\tPoint1', '\t\t\t\t\t1.0 0.0 0.0'], null],
    ['invalid point width', [...head, '\tRefCurves', '\t\tRefCurve', '\t\t\tAnalyticLine',
      '\t\t\t\tPoint0', '\t\t\t\t\t1.0 0.0'], 'NUMERIC_ROW'],
    ['analytic line direction', [...head, '\tRefCurves', '\t\tRefCurve', '\t\t\tAnalyticLine',
      '\t\t\t\tDirection3D', '\t\t\t\t\t1 0 0'], null],
    ['invalid line direction width', [...head, '\tRefCurves', '\t\tRefCurve', '\t\t\tAnalyticLine',
      '\t\t\t\tDirection3D', '\t\t\t\t\t1 0'], 'NUMERIC_ROW'],
    ['intermittent contact settings', [...head, '\tConstraintSets', '\t\tGeneralConstraintSets',
      '\t\t\tIntermittentCurveCurveContact', '\t\t\t\tInitiallyInContact', '\t\t\t\t\ttrue',
      '\t\t\t\tcoeffRestitution', '\t\t\t\t\t0.5'], null],
    ['maintained contact nesting', [...head, '\tConstraintSets', '\t\tJoints', '\t\t\tCVCVContact',
      '\t\t\t\tName', '\t\t\t\t\tContact'], null],
  ];
  for (const [name, lines, code] of cases) {
    const r = auditText(lines.join('\n') + '\n');
    if (code ? !r.issues.some(i => i.code === code) : r.issues.length)
      throw new Error(`Audit self-test failed: ${name}`);
  }
  return `${cases.length} formatting audit self-tests passed.`;
}

if (typeof process !== 'undefined' && process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  console.log(selfTest());
  const root = path.resolve(process.argv[2] || '.');
  const destination = path.resolve(process.argv[3] || 'build-vs/asmt-format-audit');
  await auditRepository(root, destination);
  console.log(`Report: ${path.join(destination, 'report.txt')}`);
}
