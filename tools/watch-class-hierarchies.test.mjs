import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { test } from 'node:test';
import { watchHierarchies } from './watch-class-hierarchies.mjs';

async function until(predicate, timeout = 15000) {
  const deadline = Date.now() + timeout;
  while (!predicate()) {
    if (Date.now() >= deadline) throw new Error('Timed out waiting for watcher');
    await new Promise(resolve => setTimeout(resolve, 20));
  }
}

test('header saves during generation are queued; unchanged contents do not regenerate', async () => {
  const root = fs.mkdtempSync(path.join(os.tmpdir(), 'hierarchy-watch-test-'));
  fs.mkdirSync(path.join(root, 'FreeCADMbD'));
  const header = path.join(root, 'FreeCADMbD', 'test.h');
  fs.writeFileSync(header, 'first');
  let count = 0, active = 0, maximum = 0, release;
  const blocked = new Promise(resolve => { release = resolve; });
  const messages = [];
  const stop = watchHierarchies({ root, intervalMs: 20, debounceMs: 30, report: message => messages.push(message),
    run: async () => { ++count; ++active; maximum = Math.max(maximum, active); if (count === 1) await blocked; --active; } });
  try {
    await until(() => count === 1);
    fs.writeFileSync(header, 'second');
    await new Promise(resolve => setTimeout(resolve, 100));
    assert.equal(count, 1);
    release();
    await until(() => count === 2 && messages.length === 2);
    fs.writeFileSync(header, 'second');
    await new Promise(resolve => setTimeout(resolve, 100));
    assert.equal(count, 2);
    assert.equal(maximum, 1);
  } finally { release(); stop(); fs.rmSync(root, { recursive: true, force: true }); }
});

test('live watcher regenerates after save and recovers from invalid headers', async () => {
  const root = fs.mkdtempSync(path.join(os.tmpdir(), 'hierarchy-watch-test-'));
  fs.mkdirSync(path.join(root, 'FreeCADMbD'));
  const header = path.join(root, 'FreeCADMbD', 'test.h');
  const document = path.join(root, 'ClassHierarchies.md');
  fs.writeFileSync(header, 'namespace MbD { class A {}; class B : public A {}; }');
  const messages = [];
  const stop = watchHierarchies({ root, clang: process.env.CLANGXX || 'clang++', intervalMs: 20, debounceMs: 30,
    report: message => messages.push(message) });
  try {
    await until(() => messages.length === 1);
    assert.match(fs.readFileSync(document, 'utf8'), /MbD::A\n`- MbD::B/);
    const original = fs.readFileSync(document, 'utf8');
    fs.writeFileSync(header, 'namespace MbD { class B : public Missing {}; }');
    await until(() => messages.length === 2);
    assert.match(messages[1], /update failed/);
    assert.equal(fs.readFileSync(document, 'utf8'), original);
    fs.writeFileSync(header, 'namespace MbD { class C {}; class B : public C {}; }');
    await until(() => messages.length === 3);
    assert.match(fs.readFileSync(document, 'utf8'), /MbD::C\n`- MbD::B/);
  } finally { stop(); fs.rmSync(root, { recursive: true, force: true }); }
});
