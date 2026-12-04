#!/usr/bin/env node
// Documentation profile: parse every library header together as C++20.
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

export const clangVersion = '20.1.8';
const repository = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const compare = (a, b) => a < b ? -1 : a > b ? 1 : 0;

// Filtered Clang AST dumps contain consecutive JSON objects, not a JSON array.
export function parseObjects(text) {
  const result = [];
  let start = -1, depth = 0, quoted = false, escaped = false;
  for (let i = 0; i < text.length; ++i) {
    const ch = text[i];
    if (start < 0) {
      if (/\s/.test(ch)) continue;
      if (ch !== '{') throw new Error('Unexpected text in Clang AST output');
      start = i;
    }
    if (quoted) {
      if (escaped) escaped = false;
      else if (ch === '\\') escaped = true;
      else if (ch === '"') quoted = false;
    } else if (ch === '"') quoted = true;
    else if (ch === '{') ++depth;
    else if (ch === '}' && --depth === 0) {
      result.push(JSON.parse(text.slice(start, i + 1)));
      start = -1;
    }
  }
  if (start >= 0 || quoted) throw new Error('Truncated Clang AST output');
  return result;
}

export function clangArguments(input) {
  return ['--target=x86_64-pc-windows-msvc', '-x', 'c++', '-std=c++20', '-fsyntax-only',
    '-fdelayed-template-parsing', '-D_USE_MATH_DEFINES', '-D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH',
    '-Wno-inconsistent-missing-override', '-Wno-pragma-once-outside-header', '-Xclang',
    '-ast-dump=json', '-Xclang', '-ast-dump-filter=MbD', input];
}

export function collectClasses(objects, headerDirectory) {
  const classes = new Map();
  let lastFile;
  const inside = file => file && path.dirname(path.resolve(file)) === path.resolve(headerDirectory);
  function visit(node, scope = [], templateParameters = [], local = false) {
    if (node.loc?.file) lastFile = node.loc.file;
    const file = lastFile;
    if (node.kind === 'NamespaceDecl') {
      if (!node.name && inside(file)) throw new Error('Anonymous namespace needs explicit generator support');
      for (const child of node.inner ?? []) visit(child, [...scope, node.name || '(anonymous)'], [], local);
    } else if (node.kind === 'ClassTemplateDecl') {
      const parameters = (node.inner ?? []).filter(child =>
        ['TemplateTypeParmDecl', 'NonTypeTemplateParmDecl', 'TemplateTemplateParmDecl'].includes(child.kind));
      if (inside(file) && parameters.some(parameter => !parameter.name || parameter.isParameterPack)) {
        throw new Error(`Unsupported template parameter in ${node.name}`);
      }
      for (const child of node.inner ?? []) {
        if (child.kind === 'CXXRecordDecl') visit(child, scope, parameters.map(parameter => parameter.name), local);
        // Instantiations emitted inside the template declaration belong to its family.
      }
    } else if (node.kind === 'CXXRecordDecl' && node.completeDefinition && !node.isImplicit) {
      if (!inside(file)) {
        for (const child of node.inner ?? []) visit(child, [...scope, node.name], [], local);
        return;
      }
      if (node.loc?.spellingLoc || node.loc?.expansionLoc || !node.name) {
        throw new Error('Anonymous or macro-generated class needs explicit generator support');
      }
      if (local) throw new Error(`Local class needs explicit generator support: ${node.name}`);
      const id = [...scope, node.name].join('::');
      const label = id + (templateParameters.length ? `<${templateParameters.join(', ')}>` : '');
      const fields = (node.inner ?? [])
        .filter(child => child.kind === 'FieldDecl' && child.name && !child.isImplicit)
        .map(child => child.name);
      const record = { id, label, file, fields, bases: (node.bases ?? []).map(base => ({
        type: base.type.qualType, canonical: base.type.desugaredQualType || base.type.qualType,
        access: base.access, virtual: !!base.isVirtual,
      })) };
      if (classes.has(id)) throw new Error(`Duplicate definition: ${id}`);
      classes.set(id, record);
      for (const child of node.inner ?? []) visit(child, [...scope, node.name], [], local);
    } else if (node.kind?.includes('Specialization') && node.completeDefinition && inside(file)) {
      throw new Error(`Explicit specialization needs generator support: ${node.name}`);
    } else {
      const functionScope = local || ['FunctionDecl', 'CXXMethodDecl', 'CXXConstructorDecl', 'CXXDestructorDecl', 'LambdaExpr'].includes(node.kind);
      for (const child of node.inner ?? []) visit(child, scope, [], functionScope);
    }
  }
  for (const object of objects) {
    if (object.kind !== 'NamespaceDecl' || object.name !== 'MbD') {
      throw new Error('Expected only MbD namespace declarations from the AST filter');
    }
    visit(object);
  }
  if (!classes.size) throw new Error('No class definitions found');
  return classes;
}

export function render(classes, headerCount) {
  const children = new Map(), labels = new Map();
  for (const record of classes.values()) labels.set(record.id, record.label);
  const displayLabel = id => {
    const fields = classes.get(id)?.fields ?? [];
    return labels.get(id) + (fields.length ? ` (${fields.join(', ')})` : '');
  };
  for (const record of classes.values()) {
    for (const base of record.bases) {
      const family = (base.canonical || base.type).replace(/<.*>/, '');
      const scoped = family.includes('::') ? family : record.id.slice(0, record.id.lastIndexOf('::') + 2) + family;
      const parent = classes.has(scoped) ? scoped : base.type;
      if (!labels.has(parent)) labels.set(parent, base.type);
      if (!children.has(parent)) children.set(parent, []);
      const exactBase = classes.has(parent) && base.type !== labels.get(parent) && base.type !== labels.get(parent).replace(/^MbD::/, '');
      const qualifiers = [...(base.access && base.access !== 'public' ? [base.access] : []), ...(base.virtual ? ['virtual'] : []), ...(exactBase ? [`base: ${base.type}`] : [])];
      children.get(parent).push({ id: record.id, suffix: qualifiers.length ? ` [${qualifiers.join('; ')}]` : '' });
    }
  }
  const roots = [...children.keys()].filter(id => !classes.has(id) || !classes.get(id).bases.length).sort(compare);
  const visited = new Set(), lines = [];
  function emit(id, prefix, ancestors) {
    if (ancestors.has(id)) throw new Error(`Inheritance cycle: ${id}`);
    visited.add(id);
    const nextAncestors = new Set([...ancestors, id]);
    const descendants = (children.get(id) ?? []).sort((a, b) => compare(labels.get(a.id), labels.get(b.id)));
    descendants.forEach((child, index) => {
      const last = index === descendants.length - 1;
      lines.push(prefix + (last ? '`- ' : '|- ') + displayLabel(child.id) + child.suffix);
      emit(child.id, prefix + (last ? '   ' : '|  '), nextAncestors);
    });
  }
  for (const root of roots) {
    lines.push(displayLabel(root));
    emit(root, '', new Set());
    lines.push('');
  }
  for (const record of classes.values()) {
    if (record.bases.length && !visited.has(record.id)) throw new Error(`Unreachable class: ${record.id}`);
  }
  return '# Class Hierarchies\n\n' +
    '<!-- Generated by tools/class-hierarchies.mjs. Do not edit manually. -->\n\n' +
    `Scope: inheritance in namespace \`MbD\` (including nested namespaces), from all ${headerCount}\n` +
    `headers in \`FreeCADMbD/*.h\`, parsed together with Clang ${clangVersion},\n` +
    'targeting Windows x64/MSVC, with C++20, `_USE_MATH_DEFINES`, delayed template-body parsing,\n' +
    'and the MSVC STL compiler-version mismatch opt-in.\n' +
    'This is a declaration documentation profile, not a check of template bodies or every build configuration.\n' +
    'Standalone classes without bases or descendants are omitted. External bases are roots.\n' +
    'Template families are grouped; differing base arguments are shown on the edge.\n' +
    'Parentheses list instance variables declared directly in each class, in declaration order; static and inherited members are excluded.\n' +
    'Edges show non-public access and virtual inheritance; public access is omitted. Multiple bases repeat the derived subtree.\n\n' +
    '```text\n' + lines.join('\n').trimEnd() + '\n```\n';
}

export function generate(root, clang) {
  const version = spawnSync(clang, ['--version'], { encoding: 'utf8' });
  if (version.error) throw version.error;
  if (version.status !== 0 || !new RegExp(`clang version ${clangVersion.replaceAll('.', '\\.')}\\s`).test(version.stdout)) {
    throw new Error(`Clang ${clangVersion} is required; use --clang PATH`);
  }
  const directory = path.join(root, 'FreeCADMbD');
  const headers = fs.readdirSync(directory).filter(name => name.endsWith('.h')).sort(compare);
  if (!headers.length) throw new Error('No headers found');
  const temporary = fs.mkdtempSync(path.join(os.tmpdir(), 'freecadmbd-hierarchy-'));
  try {
    const input = path.join(temporary, 'headers.cpp');
    // Standard prelude supplies common types to legacy headers that are not self-contained.
    fs.writeFileSync(input, ['algorithm', 'cmath', 'cstddef', 'limits', 'memory', 'string', 'vector']
      .map(name => `#include <${name}>`).concat(headers.map(name =>
        `#include ${JSON.stringify(path.join(directory, name).replaceAll('\\', '/'))}`)).join('\n') + '\n');
    const result = spawnSync(clang, clangArguments(input),
      { encoding: 'utf8', maxBuffer: 128 * 1024 * 1024 });
    if (result.error) throw result.error;
    if (result.status !== 0) throw new Error(`Clang parsing failed; document unchanged.\n${result.stderr}`);
    return render(collectClasses(parseObjects(result.stdout), directory), headers.length);
  } finally {
    fs.rmSync(temporary, { recursive: true, force: true });
  }
}

export function synchronize(root, clang, mode) {
  if (!['--write', '--check'].includes(mode)) throw new Error('Choose --write or --check');
  const content = generate(root, clang);
  const destination = path.join(root, 'ClassHierarchies.md');
  if (mode === '--check') {
    if (!fs.existsSync(destination) || fs.readFileSync(destination, 'utf8').replaceAll('\r\n', '\n') !== content) {
      throw new Error('ClassHierarchies.md is stale. Run the generator with --write and commit the result.');
    }
  } else {
    if (fs.existsSync(destination) && fs.readFileSync(destination, 'utf8').replaceAll('\r\n', '\n') === content) return;
    const candidate = `${destination}.${process.pid}.tmp`;
    fs.writeFileSync(candidate, content, { flag: 'wx' });
    try { fs.renameSync(candidate, destination); }
    finally { if (fs.existsSync(candidate)) fs.unlinkSync(candidate); }
  }
}

function main() {
  const args = process.argv.slice(2);
  let mode, clang = process.env.CLANGXX || 'clang++';
  for (let index = 0; index < args.length; ++index) {
    if (['--write', '--check'].includes(args[index]) && !mode) mode = args[index];
    else if (args[index] === '--clang' && args[index + 1]) clang = args[++index];
    else throw new Error('Usage: node tools/class-hierarchies.mjs (--write|--check) [--clang PATH]');
  }
  synchronize(repository, clang, mode);
  console.log(mode === '--check' ? 'ClassHierarchies.md matches the Clang declarations.' : 'Generated ClassHierarchies.md.');
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try { main(); } catch (error) { console.error(error.message); process.exitCode = 1; }
}
