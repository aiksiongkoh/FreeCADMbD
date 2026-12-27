# Automatic nondimensionalization verification

## Phase closure

**Development closed.** Automatic nondimensionalization remains the
[production default](MbDNondimensionalization.md#scheduled-simulation)
for scheduled ASMT kinematic, dynamic and quasi-static analyses. ASMT
inputs, expressions and results use SI. MbD selects fixed scales before
solving, verifies initial position constraints and permits one
retry for eligible position failures. Identity scaling remains available
for controlled comparisons.

The [cross-platform regression investigation](PlatformRegressionInvestigation.md)
traces the eight original macOS failures through the position assembly,
quaternion arithmetic and BDF history fixes. It also explains the piston
regression's separate checks for completion and failure.

**Windows MSVC Release baseline for commit** — all 880 enabled tests passed
across 168 suites, with zero failures or skips. The 14 disabled tests
were excluded. This includes the newly enabled
[`BdfEstimator.ExactHistory` regression](bdf-estimator.md).
The full run followed the [empty assembly](#empty-assembly-follow-up),
[piston](#piston-follow-up) and [TreePuller parser](#treepuller-parser-follow-up)
changes. Earlier results below document the progression to this baseline.

### Position correction follow-up

The [correction tests](../tests/position_correction_test.cpp) exercise the
0.25 quaternion increment bound through both position solver factories.
The [CylSph regression](../tests/position_retry_test.cpp) requires first-attempt
closure in both scaling modes and independently checks the 2 m radius at
every solved output. The [Schmidt checks](../tests/position_assembly_report_test.cpp)
cover all 95 original equations and the grounded body's orientation for
adjacent representable initial positions.

Recovery tests use a [two-update budget](../tests/PositionIterationBudget.h)
on the first graph or inject an excessive observed residual. Reconstruction
restores the normal iteration budget and equation observations. These tests
verify the scheduler's recovery behavior. Both attempts use the same
correction bound, so a retry can repeat a deterministic failure.

### Limits carried forward

* The [accuracy contract](MbDNondimensionalization.md#accuracy-and-tolerance-contract)
  controls local integration error. In the [analytical survey](#analytical-survey),
  57 of 72 cases met every measured target, 12 completed with misses and
  three stopped. Check global errors and derived quantities separately.
* The [earlier ASMT survey](#earlier-independent-checks-and-limits) completed
  208 of 229 cases. The two empty assemblies now stop cleanly. The
  [19-case follow-up](ASMT-completion-report.md) is closed. Fifteen files
  completed directly and four have working converted equivalents. The full
  collection was not rerun after the follow-ups.
* The piston step cap applies only to the four-digit regression. The
  unrestricted diagnostic retains the observed angular acceleration error.
  No global step restriction or accuracy guarantee follows from that test.

## Historical verification

Stage 9.5.56.7 covers the [production contract](MbDNondimensionalization.md)
with the delayed translational momentum allowance. That baseline had
two failures. Both reproduced with ordinary momentum
weights. The comparison tests the incremental effect of the allowance.
Automatic scaling was already active in the control.

### Stage 9.5.56.7 repository results

| Windows MSVC run | Executed | Passed | Failed |
| --- | ---: | ---: | ---: |
| Release, Stage 9.5.56.7, 165 suites | 876 | 874 | 2 |
| Release, pre-allowance diagnostic control | 873 | 868 | 5 |
| Debug, Stage 9.5.56.7 Release failures only | 2 | 0 | 2 |

CTest listed 890 cases, including 14 disabled experiments. GoogleTest
completed every enabled case without a skip. The control was the retained
Stage 9.5.56.3 diagnostic executable with `ALLOW` unset. It calculated
roundoff ratios while keeping the ordinary RMS weights. It was instrumented
and the registration order differed, so timing comparisons are inappropriate.

Matching XML by suite and case found no new failure among the 873 shared
tests. Three six-digit pendulum tests recovered in `FreeCADMbD`,
`pointPendulumRevJtXYZXEquivalence`, `pointPendulumRevJtXYYXEquivalence`
and `linePendulumRevJtXZRegression`. The three new `SystemPreparation`
tests passed. They cover eligibility, preservation of other weights and
configured tolerances, and activation across startup.

### Baseline failures

1. **`FreeCADMbD.comparePistonKineDynXY`**. At four digits, Part2's
   z angular acceleration differed by `0.010232841522306302 rad/s²`
   at sample 24 (`0.92 s`). The limit is `0.010000 rad/s²`. Kinematic
   and dynamic values were `−22.147200242643912` and `−22.157433084166218`
   rad/s². Release, Debug and the ordinary-weight control reported the same
   difference. A separate four-digit run of both piston files with
   `runScheduledWithPositionRetry` completed with 27 rows per history
   in both modes. Identity peaked at `0.006646905331361808 rad/s²` at
   sample 14. Automatic reproduced the failure. The comparison shows
   sensitivity to scaling. See the [piston follow-up](#piston-follow-up)
   for the independent reference and revised test conditions.
   The five through eight digit branches check row counts and explicitly
   expect a short dynamic history.
2. **`FreeCADMbD.asmtLegacyTreePullerMatchesCanonicalModel`**.
   The [legacy file](../testapp/legacy/TreePuller2.asmt) specifies
   `errorTol = 1.0e-8` and the [canonical file](../testapp/ASMT/TreePuller2.asmt)
   specifies `1.0e-6`. This is the only reported model difference, before
   solving. The diagnostic rounds the smaller value to zero. The
   [parser follow-up](#treepuller-parser-follow-up) preserves both settings.

Stage 9.5.56.7 left the [tests](../tests/test.cpp), fixtures and acceptance
limits unchanged.

## Analytical survey

### Check platform accuracy regressions

In GitHub Actions, select [72-case accuracy survey](../.github/workflows/accuracy-survey.yml)
and choose **Run workflow** on the revision to measure. The workflow runs
only on manual dispatch. It leaves the normal push and pull request
regression jobs unchanged.

Each Windows MSVC x64, Linux x64 and macOS arm64 Release job runs the five
`DISABLED_DigitSurvey*` drivers in one process. The [reporter](../tests/accuracy_survey.mjs)
requires one record for each benchmark, digit setting (3–6) and scaling mode
(identity and automatic). The [comparison](../tests/compare_accuracy.mjs)
matches these keys within the same platform, regardless of CSV row order.

The [baseline run at 17e7b9e](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51848315205)
provided separate [Windows](../tests/accuracy-baselines/windows-msvc-x64.csv),
[Linux](../tests/accuracy-baselines/linux-x64.csv) and
[macOS](../tests/accuracy-baselines/macos-arm64.csv) results. Each had 64 cases
meeting all targets, six pendulum misses and two six-digit spring-damper
stops. The four-digit automatic pendulum met the velocity target only on
macOS. Aggregate counts alone cannot capture this difference.

* A case that met every target must still meet every target. Any previously
  completed case must still complete, including cases with known misses.
  Improvements elsewhere cannot offset a failure.
* A failed test process, invalid survey or baseline, fewer samples in a
  completed case, or loss of a previously measured quantity fails the job.
* Known stops and misses may persist. A previously stopped case that completes
  with misses counts as a recovery of completion. Changes in individual
  errors and target crossings within a case that already missed targets
  are reported for review. They do not introduce new numerical tolerances.

Download the `accuracy-<platform>-<commit>` artifact for each runner. The
workflow requests 90 days of retention for the following files.

| File | Contents |
| --- | --- |
| `survey.csv` | SI and normalized errors, targets, outcomes, missed quantities and stop reasons |
| `comparison.csv` | Previous and current outcomes and normalized errors, direction of change and target crossings |
| `summary.md` | Platform, commit, elapsed survey time, outcome changes and regression failures |
| `survey.xml` | Google Test outcomes and timing for each driver |
| `survey.log` | Raw solver output and survey records |

The workflow retains the available files even on comparison failure. It
never updates the baselines. Replace a platform CSV only after reviewing
the changes and recording the source run. Error directions use the
precision published in the CSV. Target decisions use the unrounded
normalized error calculated from the recorded SI values.

Run the reporting tests and replay a downloaded Linux log locally with

```sh
node --test tests/accuracy_survey.test.mjs
node tests/accuracy_survey.mjs survey.log survey.csv summary.md tests/accuracy-baselines/linux-x64.csv comparison.csv
```

### Historical survey

Five separately enabled survey tests produced [72 measurements](automatic-scaling-accuracy.csv)
across nine benchmarks, three through six requested digits and two modes.
The CSV matched Stage 9.5.56.6 byte for byte on this build.

| Mode | Met every measured target | Completed with misses | Stopped |
| --- | ---: | ---: | ---: |
| Automatic | 28 | 7 | 1 |
| Identity | 29 | 5 | 2 |

The six-digit spring-damper stopped in both modes. The six-digit cam
stopped under identity and missed the acceleration target under automatic
scaling. The survey tests collect measurements. Passing these tests does
not guarantee every output meets the requested digits.

## Earlier independent checks and limits

The following results are from Stage 9.5.56.6. These broader model runs
were not repeated in Stage 9.5.56.7.

* All eight automatic six-digit pendulums completed. Against the independent
  Fourier reference at 101 SI samples per run, worst errors were approximately
  `1.068e-7 rad`, `6.672e-7 rad/s` and `1.911e-5 rad/s²`. Maximum pivot
  displacement was `1.912e-12 m` and normalized energy error was `6.355e-8`.
  Two far-translated line variants still encountered singular matrices.
* The automatic ASMT survey completed 208 of 229 file and analysis pairs,
  including all 12 current TreePuller cases at stored settings. Completion
  alone establishes neither accuracy nor physical validity.
* Sixteen solver or model stops remained, including eight Fourbot minimum-step
  stops. Three cases raised input or unsupported-feature exceptions.
  **Assembly1.asmt and its converted copy caused access violations**.
  All 21 exit codes matched prior noncompletions. The eight Fourbot Debug
  checks exceeded the 45.0 s diagnostic window. The other 13 reproduced
  in Debug. The empty assembly follow-up below addresses the access violations.

## Empty assembly follow-up

Both `Assembly1.asmt` fixtures contain zero parts. Their zero-equation
position solve reached sparse back substitution without a last row.
Scheduled runs now report `Scheduled simulation requires at least one part.`
before publishing input. The [scheduled input tests](../tests/position_retry_test.cpp)
exercise both files, repeated requests, both scaling modes, all three scheduled
analyses and a valid one-part pendulum. Independently, [sparse elimination](../FreeCADMbD/GESpMat.cpp)
rejects matrices with zero rows or columns before solver preparation.
[Solver tests](../tests/array_nan_test.cpp) exercise fresh and reused solvers.

Both fixtures stopped cleanly in 22 isolated Release runs, including
initial-conditions-only requests. The one-part control produced identical
binary histories to the previous build within each scaling mode.
The earlier 229-case survey counts above remain historical.

The follow-up Release suite passed 877 of 879 enabled tests. XML comparison
showed unchanged outcomes for all 876 existing cases. All three new tests
passed in Release and Debug. The two failures above reproduced in Debug.
To rerun the focused checks, use the filter
`--gtest_filter=ScheduledInput.*:SparseElimination.*:ArrayNaNContract.MarkowitzSolversReportNaNAndRecoverWithValidInput`.

## Piston follow-up

The [four-digit regression](../tests/test.cpp) sets only the dynamic
`hmax` to 0.008 s, one fifth of the output interval. It requires both
runs to finish and keeps the existing limits for all 18 comparisons.
The input row precedes the 26 scheduled samples from 0.0 s through 1.0 s.
At each scheduled time the test checks both rod angular accelerations
against the second derivative of the upper-branch angle
`acos(−(0.8 / 1.3) cos(2.0 π t))`.

At five through eight digits the kinematic run must finish. A completed
dynamic run must also provide all 26 scheduled samples. Each solved sample
must match its scheduled time within 1e-13 s and the analytical rod angular
acceleration within `100 * 10^(-digits)` rad/s². The regression permits an
early dynamic stop only at the minimum step at five digits or the retry
limit at six through eight digits. In either case it requires a failed
simulation, the corresponding diagnostic, and only the input and initial
condition rows. It checks the initial condition against the same formula.

With the file's original step limit, differentiating the fifth-degree
interpolant twice reproduced the discrepancy even with exact quaternion
history. The smaller step limits that error for this regression. To observe
the original behavior, run the test executable with
`--gtest_also_run_disabled_tests --gtest_filter=FreeCADMbD.DISABLED_PistonUnrestrictedStepDiagnostic`.
It reports the peak dynamic error against the analytical reference and
the largest difference for each of the 18 series. Exceeding a reported
comparison limit does not fail the diagnostic.

All nine piston tests, including this diagnostic, passed in Release and
Debug. The full Release suite passed 878 of 879 enabled tests. Only the
legacy TreePuller comparison failed. The piston regression was the sole
changed outcome relative to the empty assembly follow-up.

## TreePuller parser follow-up

The [legacy parser fixture](../testapp/legacy/README.md) retains the
historical nondefault tolerance. The parser test independently checks
`errorTol` and all six derived tolerances on each parsed assembly. It
then calls `seterrorTol` on the in-memory legacy parameters and compares
the complete models. No file or production comparison rule changes.

All five focused parser tests passed in Release. The complete Release run
passed all 879 enabled tests across 167 suites. The same 15 tests remained
disabled. XML comparison with the piston follow-up showed only one outcome
change, the legacy TreePuller comparison moved from failing to passing.

## Reproduction

Run from the repository root with a configured `build-vs` tree. Use separate
working directories to isolate generated files. Each GoogleTest command
returns failure when a listed regression reproduces.

```powershell
$d = 'build-vs/stage95567'
New-Item -ItemType Directory -Force "$d/Release","$d/Debug","$d/Analytics" | Out-Null
cmake --build build-vs --config Release --target test_run -- /m:1 /nr:false
ctest --test-dir build-vs -C Release -N
Push-Location "$d/Release"
& ../../tests/Release/test_run.exe --gtest_output=xml:all.xml >all.log 2>&1
Pop-Location

$env:_CL_ = '/Z7'
cmake --build build-vs --config Debug --target test_run -- /m:1 /nr:false
Push-Location "$d/Debug"
& ../../tests/Debug/test_run.exe '--gtest_filter=FreeCADMbD.comparePistonKineDynXY:FreeCADMbD.asmtLegacyTreePullerMatchesCanonicalModel' --gtest_output=xml:failed.xml >failed.log 2>&1
Pop-Location

Push-Location "$d/Analytics"
& ../../tests/Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurvey*' >digits.log 2>&1
node ../../../tests/accuracy_survey.mjs digits.log digits.csv
Pop-Location
```

The historical control requires the archived local binary. From
`build-vs/stage95567/Control` in a separate PowerShell session, clear
`$env:ALLOW` with `$env:ALLOW = $null` and run
`& ../../stage95563/rest.exe --gtest_output=xml:all.xml >all.log 2>&1`.
The control and the auxiliary piston probe are local build artifacts.
The regular Release, Debug and survey commands above require neither.
