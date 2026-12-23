# Adaptive step control with the fixed projection

On the two pendulum benchmarks, the experimental controller improved
position, velocity and acceleration in all 13 pairs that reached the end
with both controllers. It took a median 3.13 times as long and stopped
early in three of the four six-digit cases. Keep this controller experimental.

## Results

The [measurement table](adaptive-projection.csv) includes all 32 runs.
The counts below apply the same normalized target to each quantity as a
diagnostic. They do not change regression limits or establish a guarantee
of significant digits. A stopped simulation earns no accuracy credit.

| Controller | Runs | Completed | Position met | Velocity met | Acceleration met | All three met |
|---|---:|---:|---:|---:|---:|---:|
| Existing Taylor | 16 | 15 | 9 | 7 | 1 | 1 |
| Fixed projection | 16 | 13 | 13 | 13 | 12 | 12 |

All 12 projected runs requesting three through five digits completed. The
only completed miss was three-digit identity scaling on the single pendulum.
Its peak normalized acceleration error was 1.01434e-3 against 1.0e-3.
The automatically scaled three-digit single pendulum improved from
9.7918e-3 to 4.2207e-5 in position, or from 1.9584 mm to 0.00844 mm.

### Work for matched completions

Each cell with two counts gives Taylor followed by fixed projection.
Stopped runs are excluded here to avoid treating an early exit as a speedup.
Each runtime ratio is the median across pairs of the ratio of their median
Release dynamic runtimes. The cost is specific to these mechanisms and host.

| Digits | Pairs | Accepted steps | Rejected trials | Runtime ratio |
|---|---:|---:|---:|---:|
| 3 | 4 | 393 / 987 | 8 / 10 | 2.63 |
| 4 | 4 | 869 / 2320 | 7 / 4 | 3.08 |
| 5 | 4 | 1810 / 5712 | 6 / 6 | 3.74 |
| 6 | 1 | 1298 / 3669 | 11 / 2 | 3.60 |
| All | 13 | 4370 / 12688 | 32 / 22 | 3.13 |

Summing the median dynamic durations for these pairs gave 3.237 s and
11.448 s respectively. The median accepted-step ratio was 2.77. This
experiment includes the change in step sequence and the cost of both
additional sparse solves. The [earlier observer timing](bdf-numerical-history.md)
kept the original steps and measured only the Approach B correction.

## Six-digit stops

| Model and scaling | Controller | Last accepted time (s) | Accepted | Rejected |
|---|---|---:|---:|---:|
| Single automatic | Fixed | 4.2941e-4 | 54 | 21 |
| Double identity | Fixed | 4.9832e-4 | 119 | 18 |
| Double automatic | Fixed | 8.9954e-5 | 25 | 20 |
| Double automatic | Taylor | 2.0828e-3 | 248 | 22 |

Each stopped when the next proposed step fell below 1.0e-12 s. Taylor
completed the first two combinations, so the projected controller
introduced two additional stops. The recorded status means the experiment
ran and measured an incomplete simulation. Debug reproduced all 170
six-digit trial trace and outcome records at printed precision apart
from elapsed time.

The three stopped projected runs had 56 converged normal trials rejected
for error. For every one, the norm of the reaction part of the momentum
correction was at least 0.9998 times the complete weighted norm. The
coordinate contribution was at most 1.77e-6 times that norm. These are
norm ratios, not additive fractions, since the integration weights need
not make the projected parts orthogonal.

On the last two trials of the automatically scaled single pendulum,
reducing the dimensionless step from 7.0932e-11 to 1.7733e-11 increased
the estimated error from 2.3734e4 to 2.4250e4. The reaction component is
left unscaled by the harmonic adjustment. This points to a loss of
reliable error reduction at small steps. These traces alone do not
distinguish roundoff in derivative differences from inconsistent history
or conditioning of the constrained solve. Before changing tolerances,
replay the first failing retries with identical histories and compare the
derivative discrepancy and reaction correction against higher precision.

## Experimental design

The [test-only controller](../tests/ProjectedControllerProbe.h) uses the
same DynIntegrator subclass in both modes. After Newton correction and
before the existing retry check, the experimental mode replaces the
normal-step truncation estimate with the weighted RMS of the
[fixed projected correction](bdf-tangent-split.md). The original order-k
state is retained. The next proposed size uses the observed error E at
order k and the ratio (0.5 / E) raised to 1/(k+1), flooring E at 1.0e-15.
It retains the existing growth dead band, retry clamps, Newton failure
handling and model limits. Production order selection and startup remain
unchanged. This tests one controller design, including the step-size
exponent. It does not isolate the estimator from that design.

The [fixture](../tests/characteristic_dimensions_test.cpp) uses the file-backed
single pendulum for 2.0 s and the [double pendulum](double-projection.md)
for 1.2 s, both with 0.02 s output spacing. Each uses the existing digit
mapping and both identity and automatic scaling. A diagnostic guard at
10,000 trials did not trigger. Counts include startup. An accepted step
can extend past the final scheduled output. Rejected counts are trial
reports minus accepted steps. The timer covers the dynamic run including
scheduled output, with console writes discarded equally. It excludes
model setup, initial conditions and reference evaluation.

At each scheduled output, reconstruct the mass-centre vectors in SI units
from translation, angle, angular rate and acceleration. Measure the largest
Euclidean position, velocity and acceleration errors over time and over
both centres for the double pendulum. The fixed normalizers are 0.2 m,
sqrt(9.81 × 0.2) m/s and 9.81 m/s² for both mechanisms, independent of
the solver units. Compare with 10 raised to the negative requested digit
count. These are scale-relative errors over an output grid.

The single pendulum uses ExactPendulum. The double pendulum reference
starts at release and integrates independently of the numerical trajectory
using RK4 with 128 substeps per output interval. The refinement column
is the largest absolute change in angle or angular rate against 64 substeps,
and zero for the analytical reference. A separate
[canonical momentum check](../tests/adaptive_reference.mjs) with 256
substeps compared against the equivalent angular-rate formulation at 128
substeps. The normalized differences were below 1.55e-13, 3.17e-13 and
1.34e-12 respectively. This checks the reference equations and resolution.

## Reproduction

From the repository root, use PowerShell. Three Release runs gave identical
measurements at printed precision apart from timing. The six-digit trace
runs in reverse controller order. RETRY records give step, attempt, order,
Newton success, solver step size, original and selected errors, then the
momentum, coordinate and reaction norms. These three component fields
are populated only for projected error rejections after Newton convergence.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_Adaptive*' *> ../adaptive2.log
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_AdaptiveProjection' *> ../adaptive3.log
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.*:BdfEstimator.*' *> ../adaptive4.log
./Release/test_run.exe *> ../adaptive-full.log
Pop-Location
node tests/adaptive_projection.mjs build-vs/adaptive2.log build-vs/adaptive3.log build-vs/adaptive4.log docs/adaptive-projection.csv
node tests/adaptive_reference.mjs
$env:_CL_='/Z7 /MP4'
cmake --build build-vs --config Debug --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Debug/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_AdaptiveSixTrace' *> ../adaptive-six-debug.log
Pop-Location
```
