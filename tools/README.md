# ASMT conversion

Converted files use the `FreeCADMbD` header. The converter continues accepting
`OndselSolver` and the supported legacy askoh.com header as inputs.

Native assembly loading now checks required tab indentation before populating
model objects, in both Debug and Release builds. Incorrect nesting throws a
format error with a line number; it is not silently repaired. Empty `MotionJoint`
values remain valid at their required depth. The CLI prints the error and returns
exit code 1. Legacy supported headers remain accepted. These indentation checks
do not replace the domain readers' numerical and model checks.

For a read-only formatting audit, run `node tools/audit_asmt.mjs` with Node.js.
It checks every ASMT file under the current directory, including build artifacts,
and writes separate repository/build findings to `build-vs/asmt-format-audit/`.
Optional arguments specify the repository root and report directory. The audit
checks tab nesting, known fields, numeric rows and saved-result column counts;
it does not load models or simulate them. Legacy headers are advisory. Unsupported
syntax is reported for review rather than counted as passing. Significant
expression whitespace is not stripped. ASMT SHA256 hashes are rechecked to
confirm the audit left the inputs unchanged.

Build the maintenance target explicitly (it is excluded from ordinary builds):

```powershell
cmake --preset windows-vs
cmake --build build-vs --config Debug --target asmt_convert --parallel 8
build-vs/Debug/asmt_convert.exe --self-test
./tools/Test-AsmtConversion.ps1
```

Use Debug for the helper and library: the legacy parser uses assertions for
format contracts. The helper refuses conversion when compiled with `NDEBUG`.

Convert selected files, or pass a directory to select its immediate `.asmt` files:

```powershell
./tools/Convert-Asmt.ps1 -InputPath testapp/ASMT/anglejoint.asmt,testapp/ASMT/circular.asmt -OutputDirectory testapp/ASMT/converted
./tools/Convert-Asmt.ps1 -InputPath testapp/ASMT -OutputDirectory testapp/ASMT/converted
```

Existing destinations are skipped. Use `-Overwrite` to regenerate them explicitly.
`-Converter` selects a different executable; `-ReportPath` selects a new JSON
report path. Sources and destinations must differ. Directory selection does not
recurse into `converted`. Duplicate destination filenames are rejected.

If local PowerShell script execution is disabled, run
`Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass` in the current shell
before invoking these repository scripts. This applies only to that process.

Each input runs in its own process, so a native parser assertion or crash is
reported individually and the batch continues. A converted file is promoted from
a temporary candidate only after verification. Failures retain existing outputs.
The batch returns failure if any selected input fails. Reports record the source
and converted SHA256 hashes, status, diagnostics, and any requested repairs.

The C++ helper can also be called directly:

```powershell
build-vs/Debug/asmt_convert.exe INPUT.asmt NEW_OUTPUT.asmt
```

Conversion preserves geometry/FeatureOrder text, expressions, names, initial
conditions, limits, notes, animation settings, and saved result rows. It uses
stable, case-sensitive name ordering and tab separators. Shorter original numeric
spellings are preferred when they represent the identical binary64 value.
Floating-point fields keep a decimal point; frame counts and result indices
remain integers. Non-numeric-field text is retained verbatim, including leading,
internal, and trailing whitespace in expressions and notes. Numeric-looking
expressions are also retained as text rather than reformatted as numbers.

Checks include native parsing of both the source model and converted model with
no unconsumed input, object and animation comparison, exact numerical/row-content
preservation, unchanged source hash, written output verification, and stable
repeat conversion. Simulations are not run, and physical models are not validated.

An empty `MotionJoint` value is preserved when indented one tab beneath its
field; limits and motions can then use their explicit marker references.
Unknown headers, other blank lines, unsupported sections, and drag commands require
individual review. No compatibility repairs are applied by default. The known
`CompoundPendulum.asmt` MotionSim export can be converted using
`-RepairCompoundPendulum`; its specific structural repairs and animation defaults
are documented in `testapp/ASMT/converted/CONVERSION.txt`. This switch applies
only to that filename; the helper also checks the expected source header.

The helper's `--self-test` covers shorter numeric spellings, signed zero,
scientific notation, numeric and duplicate names, stable sorting, exact expression
and text whitespace (including numeric-looking expressions),
saved result rows, repeat conversion, and invalid input rejection. Batch checks
and conversion reports complement these checks for actual models.
