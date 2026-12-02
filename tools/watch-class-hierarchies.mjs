import fs from 'node:fs';
import path from 'node:path';
import net from 'node:net';
import { createHash } from 'node:crypto';
import { fileURLToPath } from 'node:url';
import { Worker, isMainThread, parentPort, workerData } from 'node:worker_threads';
import { synchronize } from './class-hierarchies.mjs';

const modulePath = fileURLToPath(import.meta.url);
const repository = path.resolve(path.dirname(modulePath), '..');

export function headerFingerprint(root) {
  const directory = path.join(root, 'FreeCADMbD');
  const hash = createHash('sha256');
  for (const name of fs.readdirSync(directory).filter(name => name.endsWith('.h')).sort()) {
    const content = fs.readFileSync(path.join(directory, name));
    hash.update(`${name.length}:${name}:${content.length}:`);
    hash.update(content);
  }
  return hash.digest('hex');
}

function regenerate(root, clang) {
  return new Promise((resolve, reject) => {
    const worker = new Worker(new URL(import.meta.url), { workerData: { root, clang } });
    let failure;
    worker.on('message', message => { failure = message.error; });
    worker.on('error', reject);
    worker.on('exit', code => failure || code ? reject(new Error(failure || `Generator exited ${code}`)) : resolve());
  });
}

// Poll content rather than relying on filesystem notifications, which can be lost.
// One worker runs at a time; saves during generation queue a subsequent pass.
export function watchHierarchies({ root = repository, clang, intervalMs = 1000, debounceMs = 600,
  run = () => regenerate(root, clang), report = console.log } = {}) {
  let observed, attempted, changedAt = 0, running = false, stopped = false;
  async function tick() {
    if (stopped) return;
    try {
      const fingerprint = headerFingerprint(root);
      if (fingerprint !== observed) {
        observed = fingerprint;
        changedAt = Date.now();
      }
      if (running || observed === attempted || Date.now() - changedAt < debounceMs) return;
      attempted = observed;
      running = true;
      try {
        await run();
        report('Class hierarchy updated; watching library headers.');
      } catch (error) {
        report(`Class hierarchy update failed; existing document retained.\n${error.message}\nWaiting for the next header change.`);
      } finally {
        running = false;
      }
    } catch (error) {
      report(`Cannot read library headers; will retry: ${error.message}`);
    }
  }
  const timer = setInterval(tick, intervalMs);
  tick();
  return () => { stopped = true; clearInterval(timer); };
}

function main() {
  const args = process.argv.slice(2);
  if (args.length && (args.length !== 2 || args[0] !== '--clang')) {
    throw new Error('Usage: node tools/watch-class-hierarchies.mjs [--clang PATH]');
  }
  const localClang = path.join(repository, 'temp', 'llvm20', 'bin', 'clang.exe');
  const clang = args[1] || process.env.CLANGXX || (fs.existsSync(localClang) ? localClang : 'clang++');
  // The OS releases this pipe when the process exits; no stale lock file or PID.
  const key = createHash('sha256').update(fs.realpathSync(repository).toLowerCase()).digest('hex').slice(0, 24);
  const server = net.createServer(socket => socket.end());
  server.on('error', error => {
    if (error.code === 'EADDRINUSE') console.log('Class hierarchy watcher is already running for this workspace.');
    else { console.error(error.message); process.exitCode = 1; }
  });
  server.listen(`\\\\.\\pipe\\freecadmbd-hierarchy-${key}`, () => {
    console.log(`Watching FreeCADMbD/*.h; compiler: ${clang}`);
    const stop = watchHierarchies({ clang });
    for (const signal of ['SIGINT', 'SIGTERM']) process.on(signal, () => { stop(); server.close(); });
  });
}

if (!isMainThread) {
  try { synchronize(workerData.root, workerData.clang, '--write'); }
  catch (error) { parentPort.postMessage({ error: error.message }); }
} else if (process.argv[1] && path.resolve(process.argv[1]) === modulePath) {
  try { main(); } catch (error) { console.error(error.message); process.exitCode = 1; }
}
