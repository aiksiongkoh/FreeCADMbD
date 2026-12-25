// Both surveys have already been checked for the same 72 distinct case keys.
export function compareSurvey(baseline, current, quantities) {
  const rows = [['benchmark','digits','mode','baseline_outcome','current_outcome',
    'quantity','baseline_normalized','current_normalized','change','target_crossing']];
  const failures = [], changes = [];
  let lower = 0, higher = 0;
  for (const [key, before] of baseline) {
    const after = current.get(key);
    const from = before.outcome, to = after.outcome;
    const columns = [...after.row.slice(0, 3), from, to];
    if (from !== to) changes.push(`- ${key} moved from **${from}** to **${to}**.`);
    if (from !== 'stopped' && to === 'stopped') {
      failures.push(`${key} stopped after previously completing`);
    } else if (from === 'met' && to === 'miss') {
      failures.push(`${key} missed a previously met target (${after.misses.join(', ')})`);
    }
    if (from === 'stopped' || to === 'stopped') {
      rows.push([...columns, '', '', '', 'unavailable', '']);
      continue;
    }
    if (after.samples < before.samples)
      failures.push(`${key} lost samples (${before.samples} to ${after.samples})`);
    for (const [i, quantity] of quantities.entries()) {
      const a = before.normalized[i], b = after.normalized[i];
      if (!a && !b) continue;
      let change = 'unchanged', crossing = '';
      if (!b) {
        failures.push(`${key} lost the ${quantity} measurement`);
        change = 'missing';
      } else if (!a) {
        change = 'added';
      } else {
        if (Number(b) < Number(a)) { change = 'lower'; ++lower; }
        if (Number(b) > Number(a)) { change = 'higher'; ++higher; }
        const missed = after.misses.includes(quantity);
        if (missed !== before.misses.includes(quantity)) {
          crossing = missed ? 'new miss' : 'recovered';
          changes.push(`- ${key} / ${quantity} — ${crossing} (${a} to ${b}).`);
        }
      }
      rows.push([...columns, quantity, a, b, change, crossing]);
    }
  }
  const lines = ['', '### Platform baseline comparison', '',
    failures.length ? '**Failed**' : '**Passed**', ...failures.map(f => '- ' + f), '',
    `Normalized errors decreased for ${lower} measurements and increased for ${higher}. See \`comparison.csv\` for individual values.`,
    '', ...changes];
  return {failures, markdown: lines.join('\n') + '\n', csv: rows.map(r => r.join(',')).join('\n') + '\n'};
}
