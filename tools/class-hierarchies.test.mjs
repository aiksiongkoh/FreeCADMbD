import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { test } from 'node:test';
import { clangArguments, generate, parseObjects, synchronize } from './class-hierarchies.mjs';

const clang = process.env.CLANGXX || 'clang++';

function fixture(source, run) {
  const root = fs.mkdtempSync(path.join(os.tmpdir(), 'hierarchy-test-'));
  try {
    fs.mkdirSync(path.join(root, 'FreeCADMbD'));
    const header = path.join(root, 'FreeCADMbD', 'example.h');
    fs.writeFileSync(header, source);
    run(root, header);
  } finally {
    fs.rmSync(root, { recursive: true, force: true });
  }
}

test('AST framing rejects truncated or non-JSON output', () => {
  assert.deepEqual(parseObjects('{"value":"brace } and \\\""}\n{}'), [{ value: 'brace } and "' }, {}]);
  assert.throws(() => parseObjects('{"value":'), /Truncated/);
  assert.throws(() => parseObjects('warning\n{}'), /Unexpected/);
});

test('MSVC profile permits the pinned Clang with newer standard-library headers', () => {
  const args = clangArguments('headers.cpp');
  assert.ok(args.includes('-D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH'));
  assert.equal(args.at(-1), 'headers.cpp');
});

test('Clang resolves aliases, namespaces, templates and multiple bases', () => {
  fixture(`namespace MbD {
    class Base {};
    using Alias = Base;
    class Derived : virtual protected Alias {};
    template<class T> class Family {};
    class Concrete : public Family<int>, private Derived {};
    namespace Nested { class Derived : public Base {}; }
  }`, root => {
    const output = generate(root, clang);
    assert.match(output, /MbD::Base\n\|- MbD::Derived \[protected; virtual; base: Alias\]/);
    assert.match(output, /MbD::Nested::Derived\n/);
    assert.match(output, /MbD::Family<T>\n`- MbD::Concrete \[base: Family<int>\]/);
    assert.match(output, /MbD::Derived.*\n\|  `- MbD::Concrete \[private\]/);
    assert.equal((output.match(/MbD::Concrete \[/g) ?? []).length, 2);
    assert.doesNotMatch(output, /\[public(?:;|\])/);
    assert.equal(generate(root, clang), output);
  });
});

test('instance variables include all access levels and exclude static and inherited members', () => {
  fixture(`namespace MbD {
    class Base {
      int privateValue;
    protected:
      double protectedValue;
    public:
      int first, second;
      static int sharedValue;
      void method(int parameter);
    };
    template<class T> class Derived : public Base {
      T value;
      int array[3];
      unsigned flags : 2;
      class Nested { int nestedValue; };
    };
    class Leaf : public Derived<int> {};
  }`, (root, header) => {
    const output = generate(root, clang);
    assert.match(output, /MbD::Base \(privateValue, protectedValue, first, second\)\n/);
    assert.match(output, /MbD::Derived<T> \(value, array, flags\)\n/);
    assert.match(output, /MbD::Leaf \[base: Derived<int>\]/);
    assert.doesNotMatch(output, /sharedValue|parameter|nestedValue/);
    synchronize(root, clang, '--write');
    fs.appendFileSync(header, '\nnamespace MbD { class Added : public Base { int extra; }; }');
    assert.throws(() => synchronize(root, clang, '--check'), /stale/);
    synchronize(root, clang, '--write');
    assert.match(fs.readFileSync(path.join(root, 'ClassHierarchies.md'), 'utf8'),
      /MbD::Added \(extra\)\n/);
  });
});

test('check detects changed parents and newly added headers without modifying the document', () => {
  fixture('namespace MbD { class A {}; class B {}; class C : public A {}; }', (root, header) => {
    synchronize(root, clang, '--write');
    synchronize(root, clang, '--check');
    const document = path.join(root, 'ClassHierarchies.md');
    const original = fs.readFileSync(document, 'utf8');
    fs.writeFileSync(header, 'namespace MbD { class A {}; class B {}; class C : public B {}; }');
    assert.throws(() => synchronize(root, clang, '--check'), /stale/);
    assert.equal(fs.readFileSync(document, 'utf8'), original);
    synchronize(root, clang, '--write');
    const updated = fs.readFileSync(document, 'utf8');
    assert.match(updated, /MbD::B\n`- MbD::C\n/);
    fs.writeFileSync(path.join(root, 'FreeCADMbD', 'new.h'), 'namespace MbD { class D : public C {}; }');
    assert.throws(() => synchronize(root, clang, '--check'), /stale/);
    assert.equal(fs.readFileSync(document, 'utf8'), updated);
  });
});

test('syntax errors and unsupported specializations preserve the existing document', () => {
  fixture('namespace MbD { class A : public Missing {}; }', (root, header) => {
    const document = path.join(root, 'ClassHierarchies.md');
    fs.writeFileSync(document, 'Keep this document.\n');
    assert.throws(() => synchronize(root, clang, '--write'), /Clang parsing failed/);
    assert.equal(fs.readFileSync(document, 'utf8'), 'Keep this document.\n');
    fs.writeFileSync(header, 'namespace MbD { template<class T> class A {}; template<> class A<int> {}; }');
    assert.throws(() => synchronize(root, clang, '--write'), /specialization/i);
    assert.equal(fs.readFileSync(document, 'utf8'), 'Keep this document.\n');
  });
});

test('unsupported local and macro-generated classes are not silently omitted', () => {
  fixture('namespace MbD { inline void f() { class Local {}; } }', (root, header) => {
    assert.throws(() => generate(root, clang), /Local class/);
    fs.writeFileSync(header, '#define DECLARE class Generated {};\nnamespace MbD { DECLARE }\n');
    assert.throws(() => generate(root, clang), /macro-generated/);
  });
});
