# Requested digits and measured accuracy

This historical survey predates the delayed momentum allowance. See the
[current results](MbDVerification.md#analytical-survey) for the repeat run.

Across nine analytical cases, four requested accuracies and two scaling modes,
**57 of 72 runs met every measured target**. Eleven completed with misses and
four stopped. The digit setting is a useful request. It cannot promise that
every recovered output will meet the same accuracy. The [measurement table](accuracy-survey.csv)
contains SI errors, reference dimensions, normalized errors and stop reasons.
The [three-digit pendulum investigation](pendulum-three-digits.md) separates
integration error from output interpolation and constraint drift.

## Results

| Requested digits | Target | Met all | Completed with misses | Stopped |
| --- | ---: | ---: | ---: | ---: |
| 3 | 1.0e-3 | 15 | 3 | 0 |
| 4 | 1.0e-4 | 15 | 3 | 0 |
| 5 | 1.0e-5 | 14 | 4 | 0 |
| 6 | 1.0e-6 | 13 | 1 | 4 |

Each cell gives the ratio of the largest normalized acceleration error to
the requested target, identity followed by automatic. For these three
mechanisms every completed run above 1.0 missed at least one target. Every
completed run below 1.0 met all measured targets.

| Mechanism | 3 digits | 4 digits | 5 digits | 6 digits |
| --- | ---: | ---: | ---: | ---: |
| Pendulum | 41.58 / 39.62 | 24.99 / 8.73 | 9.64 / 3.90 | 2.61 / 0.88 |
| Spring-damper | 0.69 / 2.54 | 0.42 / 1.43 | 1.51 / 0.61 | both stopped |
| Cam-follower | 0.013 / 0.048 | 0.075 / 0.204 | 0.74 / 1.52 | both stopped |

Free fall, constant axial force, loaded static springs, the prescribed
crank-slider, lift-off and touchdown met all measured targets in all eight
runs each. Results count sampled values on the grids below. No estimate
of the continuous maximum error is implied.

| Measurement | Met / completed with this measurement | Misses |
| --- | ---: | --- |
| Position or gap | 64 / 68 | Pendulum |
| Linear velocity | 56 / 60 | Pendulum |
| Linear acceleration | 41 / 52 | Pendulum, spring-damper and cam-follower |
| Force | 38 / 44 | Pendulum |
| Event time | 16 / 16 | None |
| Angular velocity | 12 / 16 | Pendulum |

At four digits the automatically scaled pendulum met the position and
velocity targets. Its peak normalized acceleration error was 8.73e-4
and its force error was 1.79e-4 against a target of 1.0e-4. At six digits
the automatic pendulum met every measured target. The spring-damper
exhausted first-step attempts in both modes at six digits. The cam-follower
requested a step below the minimum in both modes at six digits. Debug
reproduced all four stops. The minimum-step diagnostic does not establish
the cause. The spring-damper force is the spring and damper load on ground.
In the intermittent tests, force is sampled at the initial and final states,
including zero force in free flight.

## Method

For N digits the target is 10^(−N). ASMT uses `setAllTolForNDigit(N)`.
The native roller applies the equivalent `SystemSolver::errorTol` and minimum
step. This sets the six tolerances to 10^(−2N) and hmin to 10^(−2N) seconds.
The sweep measures that combined policy. It cannot separate the effect of
hmin from that of tighter tolerances. Earlier runs that set only integration
tolerances or fixed hmin are separate experiments.

Each run starts with a fresh SI model. Before conversion, the survey reads
the physical candidate dimensions L, T and M. The analyzer checks they are
identical across all eight configurations for each model. The formulas for
the analytical solutions are independent of that selection. Divide peak
absolute SI errors by L, L/T, L/T², ML/T², T and 1.0/T for the six quantities
in the table. Compare each normalized error with 10^(−N), including near
zero crossings. This measures accuracy relative to fixed physical scales.
It does not count correct leading digits at each instant. Blank entries mean
unmeasured or incomplete. A stopped run receives no accuracy score.

| Case | Observations and independent reference |
| --- | --- |
| Free fall and axial force | Constant acceleration −9.81 m/s² for 1.0 s and 40.0 m/s² for 0.5 s. Check axial motion every 0.025 s. |
| Loaded springs | Additional 5.0 N load on the 100.0 N/m spring. Check height and support force at five equilibria through 0.1 s. |
| Prescribed slider | Check slider motion from crank and rod geometry every 0.04 s over 1.0 s. |
| Pendulum | Compare the planar bob position, velocity and acceleration with the exact horizontal release every 0.02 s for 2.0 s. Include pivot translation, angular velocity and angular acceleration in rigid-body reconstruction. Check spin and the planar ground reaction from radial balance. |
| Spring-damper | Closed-form underdamped motion and vertical ground force every 0.03 s for 3.0 s. |
| Maintained cam | Ellipse support height, its derivatives and vertical reaction every 0.04 s for 4.0 s with hmax = 0.01 s. |
| Lift-off | Reaction at start, event at 0.213 s, opening gap, speed and acceleration at 0.5 s. Maximum step 0.025 s. |
| Touchdown | Free fall from a gap of 0.3 m starting at 0.1 s. Check event time, gap, incoming normal speed and spin before impact. Maximum step 0.04 s. |

The [analytical verification notes](MbDNondimensionalization.md) give the
mechanism equations. These are verification cases, with no experimental
validation or general claim about the benefit of either scaling mode.

## Reproduction

Run from the repository root in PowerShell. The opt-in diagnostics report
measurements. Their GoogleTest status checks the measurement procedure.
Use the CSV outcome column for accuracy and completion.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurvey*' *> ../digits-repeat.log
Pop-Location
node tests/accuracy_survey.mjs build-vs/digits-repeat.log docs/accuracy-survey.csv
```

The initial Release sweep and the repeat after splitting the diagnostic
into smaller test groups gave identical measurement records at the printed
precision. These follow-up commands checked the two oscillators and the
six-digit cam in Debug, and the regular regression suite in Release.
All 18 Debug records matched the corresponding Release records.

```powershell
$env:_CL_='/Z7 /MP4'
cmake --build build-vs --config Debug --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Debug/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurveyOscillators' *> ../digits-debug.log
./Debug/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurveyCamSix' *> ../digits-debug-cam.log
./Release/test_run.exe *> ../digits-full.log
Pop-Location
```
