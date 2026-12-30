# ASMT simulation investigation

**Startup correction.** Legacy TreePuller2 now completes all 201 scheduled
outputs through 2 s with automatic scaling at its original `1e-8` tolerance.
The [startup checks](#startup-constraint-correction) cover the previously
failing case. In a Windows Release rerun, 229 of 232 models completed with
automatic scaling in each accuracy mode. The two empty assemblies and
`mateproblembobcat` still stopped. For the 231 files other than legacy
TreePuller2, the recorded status and binary histories matched the
corresponding mode at `effce0e`.
The legacy identity-scaling control also remained unchanged.

## Historical survey

**Closed at `8ec464e`.** Of the 232 files in scope, 228 completed their
scheduled analysis with default scaling, including 10 initialization-only
cases. Two empty assemblies were correctly rejected. The remaining two
files have [verified alternatives](#what-to-run). No numerical tolerances
were changed.

These totals combine the original paired survey with targeted follow-up
runs. The entire collection was not rerun after the solver fix.

## Scope and results

The [round-trip inventory](ASMT-round-trip.md) identified 232 loadable
files. Original and converted files count separately. Each pair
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

| File | Original issue | Verified action |
|---|---|---|
| [Assembly1](../testapp/ASMT/Assembly1.asmt) and [converted Assembly1](../testapp/ASMT/converted/Assembly1.asmt) | Both contain zero parts. Scheduled analysis requires a part. | Keep both as rejection tests. Neither has a trajectory to compute. |
| [mateproblembobcat](../testapp/ASMT/mateproblembobcat.asmt) | The fixed planar joint has a 190.5 mm gap and a required offset of zero. | Use the [converted file](../testapp/ASMT/converted/mateproblembobcat.asmt). Both source and reload reached 1 s with 101 outputs. |
| [Legacy TreePuller2](../testapp/legacy/TreePuller2.asmt) | Automatic scaling exhausted 101 startup attempts at time zero. | Automatic and identity scaling both complete at the original `1e-8` tolerance. |

To run the legacy file from C++ with its own settings, use the existing
scheduled analysis entry point from the repository root.

```cpp
auto assembly = MbD::ASMTAssembly::assemblyFromFile("testapp/legacy/TreePuller2.asmt");
assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic,
                                        MbD::ScalingMode::Automatic);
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

## Startup constraint correction

The first BDF derivative contains a factor of `2/h`. At very small steps
this amplifies coordinate roundoff into velocity and then momentum. A
smaller step can therefore increase the estimated local error.

This fallback requires free dynamic coordinates. For undriven systems
the rejected trial must also show a [measured rotational momentum
inconsistency](MbDNondimensionalization.md#rotational-momentum-at-startup).
After a rejected first step, the dynamic integrator estimates the weighted RMS
of momentum roundoff using the BDF derivative coefficient, current mass
blocks and coordinate magnitudes. If the estimate `s` reaches 1, the
corrector uses a weighted combination of the position constraint `G` and
its time derivative `V = Gq qdot + Gt`. The residual is
`(1-b) G + (b/a0) V`, with signed BDF coefficient `a0` and
`b = s²/(1+s²)`. The weight is a heuristic held fixed for each Newton
solve. The Jacobian includes the constraint Hessian applied to the rates
and the mixed coordinate-time derivatives. The position equation regains
weight as the estimated noise decreases.

The solver checks the original position residual independently and uses
the configured integration tolerances without the translational momentum
allowance while the correction is active. Contact models, limits and
systems with unsupported constraints retain the original equations.
The correction resets on a fresh start and works with either setting of
[high-accuracy mode](high-accuracy.md).

The regression test checks the legacy slider against
`0.557 - 0.1 sin(π t/2)` metres and its analytic velocity at every output.
It includes the rotation of the measurement axis. Separate tests check
the signed Jacobian and rejection of excessive position drift even when
the blended residual is zero.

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
