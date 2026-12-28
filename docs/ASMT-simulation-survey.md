# ASMT simulation investigation

**Closed at `8ec464e`.** Of the 232 files in scope, 228 completed their
scheduled analysis with default scaling, including 10 initialization-only
cases. Two empty assemblies were correctly rejected. The remaining two
files have [verified alternatives](#what-to-run). No numerical tolerances
were changed.

These totals combine the original paired survey with targeted follow-up
runs. The entire collection was not rerun after the solver fix.

## Scope and results

The [round-trip inventory](ASMT-round-trip.md) identified 267 loadable
files. This report excludes all 35 paths under `testapp/MBDyn/`. Original
and converted files count separately. Each of the remaining 232 pairs
compares a simulation of the source file with a simulation of its saved
and reloaded copy. The two sides use the same analysis and input settings.

| Outcome | Original paired survey | After follow-up |
|---|---:|---:|
| Completed a nonzero time interval | 216 | 218 |
| Completed initialization only | 10 | 10 |
| Empty assembly rejected | 2 | 2 |
| Inconsistent fixed joint rejected | 1 | 1 |
| Integration stopped | 3 | 1 |
| Total files | 232 | 232 |

**Saving and reloading changed no completion outcome.** All six original
stops reproduced with the same progress and diagnostics. All 27,104 paired
scheduled samples, including partial histories, matched across 4,179,374
finite scalar comparisons. The 198 pairs that logged integration trials
matched across 60,157 records, including retries. In the three
`runPreDragBackhoe` cases, saving reordered joint diagnostics. Restoring
the original joint order reproduced the logs. The numerical outputs
already matched by object name.

The [per-file results](ASMT-simulation-survey.csv) retain the original
survey counts. Only the last column incorporates follow-up findings.
`D`, `K` and `S` denote dynamic, kinematic and quasi-static analysis.
`exact` denotes a completed pair and `same stop` an incomplete pair.
`outputs` excludes the synthetic input row. `trials` includes rejected
attempts. `log_match` compares the diagnostic text after the filename.

## What to run

| File | Why it stops | Verified action |
|---|---|---|
| [Assembly1](../testapp/ASMT/Assembly1.asmt) and [converted Assembly1](../testapp/ASMT/converted/Assembly1.asmt) | Both contain zero parts. Scheduled analysis requires a part. | Keep both as rejection tests. Neither has a trajectory to compute. |
| [mateproblembobcat](../testapp/ASMT/mateproblembobcat.asmt) | The fixed planar joint has a 190.5 mm gap and a required offset of zero. | Use the [converted file](../testapp/ASMT/converted/mateproblembobcat.asmt). Both source and reload reached 1 s with 101 outputs. |
| [Legacy TreePuller2](../testapp/legacy/TreePuller2.asmt) | Automatic scaling exhausted 101 startup attempts at time zero. | Use identity scaling with the original `1e-8` tolerance. This produced 201 finite outputs through 2 s. |

To run the legacy file from C++ with its own settings, use the existing
scheduled analysis entry point from the repository root.

```cpp
auto assembly = MbD::ASMTAssembly::assemblyFromFile("testapp/legacy/TreePuller2.asmt");
assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic,
                                        MbD::ScalingMode::Identity);
```

The separate [canonical TreePuller2](../testapp/ASMT/TreePuller2.asmt)
also produced 201 outputs through 2 s under automatic scaling at its own
`1e-6` tolerance. The legacy identity and automatic runs differed by up to
3.258 mm in initial part origins. Completion does not establish equivalent
trajectories. The [earlier matched-state study](treepuller-match.md)
found that matching the initial pose alone did not recover automatic startup.

## Changes and follow-up checks

- **Saved results.** The writer compares the serialized simulation inputs
  with those associated with imported or newly computed results. After a
  model edit, it omits stale history on save. Recalculate to save fresh
  results. The comparison cannot establish the provenance of history
  already present in an input file.
- **[coastharbor2](../testapp/ASMT/coastharbor2.asmt) and its
  [converted copy](../testapp/ASMT/converted/coastharbor2.asmt).** Both
  originally stopped near 1.938 microseconds. When Newton updates stall
  and a translational balance fails the Jacobian roundoff check,
  [DAECorrector](../FreeCADMbD/DAECorrector.cpp) also checks the magnitudes
  of the individual force terms before cancellation. Every equation must
  still pass. Both files now complete under automatic and identity scaling.
  Under automatic scaling, each saved copy matched its source byte for
  byte across 101 scheduled outputs through 1 s and all 1,154 trial records.
  The [regression test](../tests/physical_time_test.cpp) checks the boat's
  vertical position, velocity and acceleration against its sinusoidal
  motion at every output using the original `1e-8` tolerance.
- **Legacy TreePuller2.** Automatic startup recorded 71 Newton iteration
  limits, 20 error estimate rejections and 10 singular solves. A ten-trial
  cycle repeated after the first singular solve. An isolated experiment
  tested 406 first-step proposals in each of four variants. The baseline
  and variants retaining rounding remainders for quaternion updates,
  translations or both accepted none. Independently evaluating the
  rotational estimator changed its normalized contribution by at most
  `1.70e-9` across the 127 baseline trials where Newton converged. The
  smallest total baseline score was 1.264 against a limit of 1. The
  investigation left the estimator and startup controller unchanged.

## Verification limits

The paired survey used Windows x64 MSVC Release based on `a78cfd7` with
the pending stale-history check. It compared fresh times, positions,
orientations, velocities, accelerations, reactions and applied loads
where exported. Exact agreement establishes reproducibility for those
outputs on that build. It does not verify all physical predictions or
the historical results embedded in the files.

The [C++ regression workflow](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/52218349393)
passed on Windows, Linux and macOS at `8ec464e`. The paired simulations
and TreePuller experiments were local diagnostics. The manual round-trip
workflow checks serialization only. The [earlier 19-case investigation](ASMT-completion-report.md)
covers a different inventory, including legacy files rejected during loading.
