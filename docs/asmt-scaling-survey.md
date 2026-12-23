# Stage 9.5.1 — Comparative ASMT simulation survey

This is the historical activation assessment. The [production contract](MbDNondimensionalization.md)
and [verification results](MbDVerification.md) supersede its recommendation.

**Keep automatic scaling opt-in.** Identity finished 214 of 243 file-and-analysis pairs. Automatic finished 198. Nine TreePuller files completed only with identity, and the same pattern appeared in their nine converted copies. CylSphJt completed only with automatic scaling in both sets.

[Per-case results and diagnostics](asmt-scaling-survey.csv) include scales, original schedule, elapsed times, progress counters, maximum SI differences, normalized differences, the object and time of the largest normalized difference, and Release and Debug outcomes.

## Coverage and outcomes

The survey ran 486 primary Release simulations, two per case. Each process loaded a fresh SI assembly and called `runScheduled` with the original schedule, tolerances and current configuration. Only the scaling mode differed within each pair. The two sets overlap substantially and do not represent 241 independent mechanisms.

| Outcome | Original | Converted | Total |
| --- | ---: | ---: | ---: |
| Both finished within the comparison screen | 41 | 39 | 80 |
| Both finished with at least one discrepancy | 58 | 58 | 116 |
| Identity alone finished | 9 | 9 | 18 |
| Automatic alone finished | 1 | 1 | 2 |
| Both stopped in the solver | 7 | 7 | 14 |
| Unsupported operation or frame combination | 3 | 1 | 4 |
| Header or expression rejected | 4 | 3 | 7 |
| Both processes exited abnormally | 1 | 1 | 2 |
| Total | 124 | 119 | 243 |

The 123 files in `testapp/ASMT` and 118 in `converted` each received one primary analysis. The survey assumed dynamic analysis except for the pistonKine variants and quasikine (kinematic) and springsStatic (quasi-static). It also ran 00backhoe kinematically in both sets, following the existing tests. This gives 221 dynamic, 20 kinematic and 2 quasi-static pairs. The choice is a survey convention where the intended analysis was unclear. Eight successful pairs had zero-duration schedules and tested initialization only. No interactive drag operations were attempted.

## Where the results differ

The 196 pairs that completed in both modes had matching output grids. The following grouping assigns each pair to its first exceeding category in the order shown. The CSV lists all exceeding fields for completed pairs. The order follows physical quantities, independent of time.

Across the survey, 22,606 output rows matched. This includes 980 rows from 28 partial comparisons, excluded from the table below. All 38 stopped-run replays reproduced their earlier diagnostics and progress. The eight fourbot pairs shared 120 rows each through 11.9 s. Identity also reported 12.0 s, which had no automatic counterpart. The other 20 partial comparisons shared only the initial solve.

| First group exceeding the screen | Original | Converted | Total |
| --- | ---: | ---: | ---: |
| Position or orientation | 16 | 17 | 33 |
| Linear or angular velocity | 9 | 9 | 18 |
| Linear or angular acceleration | 27 | 26 | 53 |
| Force or torque only | 6 | 6 | 12 |
| None | 41 | 39 | 80 |

Thus 163 of 196 met the position and orientation screen. A single reaction or acceleration difference can flag an otherwise close trajectory. These are comparisons between numerical solutions. Agreement alone cannot establish physical correctness, and a difference alone cannot establish which solution is better.

### TreePuller regressions

All 18 automatic runs reached the solved start at 0.0 s but stopped before the next scheduled output. Their identity counterparts completed. All 18 automatic stops reproduced in Debug.

| Last progress and diagnostic | Original file stems, also present in converted |
| --- | --- |
| 101 first-step trial reports at 0.0 s, tolerance diagnostic | TreePuller2, TreePuller20260116, TreePuller20260116a, TreePullerToDebug, TreePullerToDebugX |
| Advanced internally, then hit the minimum step | TreePuller-Handle, TreePuller20260116b, TreePuller20260116c, TreePullerToDebugXX |

Start with **TreePuller2**. At the solved start the original file already differs by up to 0.195698 m in position and 1.306915 rad in orientation. The characteristic length is 0.067178 m. Compare the initial constraint residuals, selected constraints and assembled configurations before investigating integration. The survey cannot establish which configuration is intended.

Use **TreePullerToDebug** as a contrasting case. Its original solved start agrees across all measured quantities within a maximum normalized difference of 7.24e-11. Automatic scaling still exhausts first-step attempts. TreePuller20260116b also starts in close agreement, then reaches the minimum step. These cases warrant separate diagnosis.

### Other findings

- **CylSphJt** reached all 11 solved rows with automatic scaling. Identity failed initial assembly after 101 iterations in both sets. This is a completion improvement. The resulting trajectory still needs an independent check.
- **00backhoe, kinematic** had a maximum position difference of 4.55e-12 m or less, yet the X component of the trn3 reaction at 0.62 s was approximately −3355.71 N with identity and +3123.92 N with automatic scaling. Each original run reproduced its binary history byte for byte on a second run. The logs reported redundant constraints. Check the independent constraints and net force and moment balance before interpreting individual reactions.
- **Schmidt_Coupling_Ass_1-2** showed a rotation difference of about 0.345 rad at the initial solve. This warrants checking whether both modes chose the same assembled configuration.
- **Fourbot** variants stopped at the minimum step near 12.0 s on a 36.0 s schedule in both modes. The extended Release runs resolved all first-pass timeouts. Other shared solver stops affected TreePullerToDebugXXX, fixplnplnpln and fixplnplnplnNoOffset.
- **Assembly1** exited with Windows code 3221225477 (0xC0000005) during assembly in both modes and both file sets. Debug reproduced these exits. Treat this as a separate robustness issue. The process boundary kept the survey running.
- The unsupported cases are 00camrocker, camfollower and mateproblembobcat, including the latter's converted copy. Input rejections cover the original CompoundPendulum header and expressions in TreePuller1152026, TreePullerInitialVel and robot in both sets. The converted CompoundPendulum loaded and ran.

## Comparison method

The survey excluded the unsolved input row. It checked matching part and load names and matched physical output times without interpolation. The time window was the smaller of 0.01 times the absolute output interval and 1.0e-10 times the largest of 1.0 s and the two absolute times. Zero intervals used a 1.0 s fallback in the window. Unmatched rows cannot produce a passing full comparison.

For each vector, the dimensionless difference is `norm(xI - xA) / max(S, norm(xI), norm(xA))` using Euclidean norms. The automatic run supplies L, T and M. The scales S for position, linear velocity, angular velocity, linear acceleration, angular acceleration, force and torque are L, L/T, 1/T, L/T², 1/T², ML/T² and ML²/T². For orientation the angle in radians is `2 asin(min(1, norm(RI - RA, Frobenius) / sqrt(8)))`. This avoids Euler-angle wrapping. The comparison screen uses 1.0e-3 for every ratio and 1.0e-3 rad for the angle. This is a triage threshold chosen for this survey. It does not change solver tolerances or imply a uniform significant-digit guarantee across derivatives.

Absolute maxima in the CSV have SI units and may occur at different times. The worst object and time identify the largest normalized difference. Loads use ASMT's reported I-side vectors, including joint reactions and applied loads. Limit1 and Limit2 have no reported histories in pistonWithLimits and runPreDrag in either set. Missing outputs are blank. The CSV preserves a failure classification even when the available partial histories agree.

### Independent checks and cost

For both versions of springdamper, maximum vertical position errors against the analytical damped oscillator were 8.584954e-5 m (identity) and 2.492145e-4 m (automatic), within the existing 5.0e-4 m test limit across 101 solved rows. Both modes of pistonKineXY stayed below 1.45e-15 m against crank geometry over 26 rows, within 1.0e-7 m. These checks verify the sampled position histories for those fixtures only.

The 188 completed nonzero-duration pairs contributed 21,618 paired rows. Identity emitted 36,058 trial reports and automatic emitted 38,756. Summed reported corrector iterations were 71,572 and 76,690 respectively. These counts include retries. Kinematic and quasi-static progress does not include a corrector iteration count. The median automatic-to-identity elapsed time ratio was 1.05. These single runs shared CPU resources with other work. They cannot support a speed ranking.

## Reproduction

Use a Visual Studio x64 developer prompt, CMake build directory `build-vs`, and Node.js 26. Commands below use the final standalone worker, which also exports partial histories. Use a fresh `ASMT_SURVEY_DIR` to avoid reusing cached runs. The worker and scripts live under `tests` and are outside the production build.

```bat
cmake --build build-vs --config Release --target FreeCADMbD -- /m:1 /nr:false
cl /nologo /std:c++20 /EHsc /MD /O2 /DNDEBUG /I FreeCADMbD tests\asmt_survey.cpp build-vs\FreeCADMbD\Release\FreeCADMbD.lib /Fobuild-vs\survey951Release.obj /Febuild-vs\survey951Release.exe
cmake --build build-vs --config Debug --target FreeCADMbD -- /m:1 /nr:false
cl /nologo /std:c++20 /EHsc /MDd /Z7 /Od /I FreeCADMbD tests\asmt_survey.cpp build-vs\FreeCADMbD\Debug\FreeCADMbD.lib /Fobuild-vs\survey951Debug.obj /Febuild-vs\survey951Debug.exe
node tests/asmt_survey.mjs Release 5
node tests/asmt_survey.mjs Extended 8
node tests/asmt_survey.mjs Debug 4
node tests/asmt_survey.mjs DebugRetry 3
node tests/asmt_survey_checks.mjs
node tests/asmt_compare.mjs docs/asmt-scaling-survey.csv
```

### Execution record

The survey used the Stage 9.4.4 Release library. An incremental Release library build confirmed it was up to date. The Debug library was rebuilt. Both standalone configurations compiled with the flags above. The initial Release worker exported only completed histories. A later version also wrote the available solved rows before returning the stop code. The final Release build compiled successfully.

- `node tests/asmt_survey.mjs Release 5` ran every case in both modes with a 90.0 s wall limit per process. `node tests/asmt_survey.mjs Extended 8` reran the 16 fourbot processes with a 1800.0 s limit. No Release timeouts remained. The extended results supersede the first-pass timeouts.
- `node tests/asmt_survey.mjs Debug 3` ran in two batches as Release diagnostics became available. `node tests/asmt_survey.mjs DebugRetry 3` allowed 300.0 s for the nine non-fourbot Debug timeouts. `node tests/asmt_survey.mjs Debug 4` covered the extended fourbot stops. Of 74 non-completing Release processes, 58 reproduced their outcome category in Debug. All 16 fourbot Debug processes exceeded the 45.0 s diagnostic limit. Successful runs with differences under the survey screen were not treated as solver stops.
- For the initial worker's missing partial histories, the updated Release object was linked separately using `link /nologo build-vs\survey951Release.obj build-vs\FreeCADMbD\Release\FreeCADMbD.lib /OUT:build-vs\survey951Partial.exe`. The command `node tests/asmt_survey.mjs Partial 8` replayed stopped cases with at least one solved row. The comparator checks the schedule, units, last reported trial, stop message, row count and final output time against each earlier run. Fresh runs with the final worker already write these histories and need no separate replay.
- `node tests/asmt_survey_checks.mjs` checked the analytical positions and extracted the trn3 force. Two additional Release calls with `00backhoe.asmt K I` and `00backhoe.asmt K A` reproduced the original binary histories. `node tests/asmt_compare.mjs docs/asmt-scaling-survey.csv` produced the table. Raw process logs and binary rows are local to `build-vs/stage951`. The full GoogleTest regression suite was outside this survey.

The CSV uses I for identity and A for automatic. D, K and S denote dynamic, kinematic and quasi-static. Elapsed time covers the scheduled call. Wall time also includes startup, parsing and exporting data. A missing value indicates unavailable information. For a stopped run, the last output can precede the final internal trial. Debug fields are blank for successful Release processes. Only the automatic scales are listed because identity uses 1.0 for each scale.
