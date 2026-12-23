# Approach B on accumulated MbD history

Approach B improved agreement with the independently restarted pendulum.
For the original three-digit schedule the observer added about 10–14%
to measured dynamic runtime. The solver followed exactly the same trial
sequence with and without the observer. That timing covers estimation
alone. A controller using the new estimate could take many more steps.

## Decision accuracy

The threshold is 1.0 in the solver's weighted RMS norm. A miss means the
reference exceeded 1.0 while the estimate did not. A false alarm reverses
that comparison. The groups overlap and should not be added together.

| Group | Trials | Reference above limit | Taylor misses | B misses | B false alarms | B within factor 2.0 |
|---|---:|---:|---:|---:|---:|---:|
| Original schedule, both modes | 226 | 215 | 215 | 6 | 0 | 179 |
| All completed simulations | 5305 | 4070 | 3928 | 97 | 24 | 5068 |
| Reference between 0.5 and 2.0, inclusive | 615 | 344 | 343 | 89 | 24 | 536 |
| Trials rejected by the current controller | 151 | 149 | 0 | 0 | 0 | 151 |
| Retry attempts | 149 | 148 | 143 | 0 | 0 | 149 |

All groups except the first two include data from partial order-1 runs.
The first sweep stopped in both Release and Debug at the user minimum
step. After recording this outcome per case, order 1 stopped at 0.151948 s
in identity and 0.069415 s in automatic mode, with and without Approach B.
No limits were relaxed. The other twelve simulations reached 2.0 s.
The diagnostic covers 6133 normal trials with converged correctors. It
excludes startup. The second Release run reproduced every HIST record at
printed precision. The largest change from 32 to 64 RK4 substeps was
2.24e-7 or less in weighted RMS units.

On the original schedule all six misses were in automatic mode. At step
107 the estimate was 0.992 and the reference was 3.566. The near-threshold
results argue against using the estimate directly as an acceptance test.

## Position and momentum

The median reference error divided by the Approach B estimate depends on
the quantity. Cells show identity followed by automatic. Order 5 here uses
the original schedule.

| Order | Weighted RMS | Bob position | Linear momentum |
|---|---:|---:|---:|
| 1 (partial) | 1.004 / 1.006 | 1.500 / 1.500 | 1.004 / 1.006 |
| 2 | 1.004 / 0.998 | 1.839 / 1.829 | 1.003 / 0.999 |
| 3 | 1.006 / 1.001 | 2.120 / 2.100 | 1.004 / 1.001 |
| 4 | 1.199 / 1.115 | 2.280 / 2.294 | 1.204 / 1.117 |
| 5 | 1.392 / 1.284 | 2.447 / 2.454 | 1.390 / 1.264 |

The fifth-order position ratio stayed near 2.45 when the maximum interval
was reduced to 0.01 s and 0.005 s. With exact history the earlier position
ratio was close to 1.0. These experiments use different references.

### Why the position ratio may depend on order

The observed position ratios are close to the harmonic sum H_(k+1).
For a simple example take y(t) = t^(k+1) and prescribe its derivative
on an equal-step grid. Applying the order-k BDF derivative to the exact
polynomial gives a defect of −k! h^k. Adding a linear drift k! h^k t
to the history exactly cancels the defect, since BDF differentiates a
linear function exactly. Restarting the analytical motion from the last
drifting value leaves a one-step difference k! h^(k+1). The higher BDF
derivative sees a discrepancy of k! h^k and the higher endpoint weight
is H_(k+1)/h. Thus the Approach B correction has magnitude
k! h^(k+1)/H_(k+1). The ratio is 2.45 for order 5.

This identity is specific to the scalar example with established linear
drift. The multibody measurements vary with phase and differ for momentum.
The [harmonic-sum experiment](harmonic-history.md) separates tangential
and radial momentum errors and tests a second pendulum with spin inertia.

## What the experiment measures

The [diagnostic](../tests/characteristic_dimensions_test.cpp) reads each
normal trial of the file-backed point pendulum after Newton correction and
before the integrator decides whether to retry. It uses the numerical
history exactly as accumulated, including nonuniform time nodes. Startup
uses a different operator and is included only in the elapsed time.

Both scaling modes use the three-digit settings. Scenarios 1 through 5
set the maximum order to the scenario number. In these runs the normal
steps stayed at that order. Scenario 5 is the original file schedule.
Scenarios 6 and 7 keep order 5 and cap the step at 0.01 s and 0.005 s
respectively. They give more examples close to and below the local limit.
The [summary](bdf-history.csv) uses 0 for identity and 1 for automatic.

The observer computes the derivative difference b directly from the two
existing BDF operators at the corrected state. It assembles fresh residual
derivatives and solves the [Approach B equation](mbd-pendulum-bdf.md)
using the higher operator's endpoint derivative coefficient. The
correction is measured with the existing integration weights. The observer
never applies it or changes a decision. Paired runs compare every normal
trial's step number, attempt, time, step size, order, convergence flag,
Taylor estimate and endpoint vector with the baseline.

## Local reference and interpretation

At the beginning of each trial, extract the numerical bob angle and project
linear momentum onto the circle tangent. Starting from that physical state,
integrate the independent equations for angle from horizontal and angular
velocity with classical RK4 over the proposed interval. Use 64 substeps
and repeat with 32 to check refinement. Reconstruct position, momentum and
the continuous quaternion branch in solver units. The other differential
components are constant for this point bob with zero rotational inertia.
The same production weighted RMS norm measures all three quantities,
using the trial endpoint for relative weights and excluding multiplier slots.

This measures departure from a physically consistent continuation of the
last numerical state. It includes the effect of accumulated history and
radial momentum inconsistency. It does not isolate the formal local
truncation error that assumes exact history. It also cannot predict the
global error of a controller that would choose different steps.

An early reference reconstruction used the principal angle directly. At
the left turning point that angle can wrap and reverse the quaternion
sign. The final diagnostic aligns the reconstructed quaternion with the
starting state and checks that their starting orientations agree. Only
the aligned measurements are reported.

## Computational cost and factorization

| Release run | Baseline ms | With observer ms | Paired increase | Assembly µs/trial | Solve µs/trial | Total µs/trial |
|---|---:|---:|---:|---:|---:|---:|
| Identity | 75.00 | 88.93 | 13.83% | 58.72 | 22.40 | 81.65 |
| Automatic | 84.78 | 91.25 | 11.62% | 53.87 | 20.58 | 74.64 |
| Identity repeat | 75.61 | 83.66 | 10.07% | 54.30 | 21.03 | 75.52 |
| Automatic repeat | 80.63 | 91.36 | 12.98% | 51.74 | 20.25 | 72.14 |

Assembly includes the derivative difference, allocating the sparse
matrices, filling both partial derivatives and forming the linear system.
Together these took about 72% of the internal estimator time. The
remaining cost was mostly sparse elimination and back substitution.

Each default-schedule timing series uses 14 baseline/observer pairs with
alternating execution order. Discard the warm-up pair. Time only the
dynamic run, including startup and output processing, with console writes
discarded in both variants. Assembly loading, initial-condition solves,
reference integration and comparisons are outside that interval. Both
variants record trial states. The paired overhead is the median of
observer time divided by baseline time minus 1.0, which can differ from
the ratio of separately reported medians. The internal timer measures
derivative difference, matrix construction, sparse solve and norm. It
excludes some allocation cleanup and monitor bookkeeping. Timings are
specific to this machine, build and small model.

Direct reuse of the last Newton factorization has two obstacles.
[BasicDAEIntegrator::calcG](../FreeCADMbD/BasicDAEIntegrator.cpp) uses
the order-k derivative coefficient. Approach B needs the order-(k+1)
coefficient at the corrected state. Also,
[GESpMatParPv::forwardEliminateWithPivot](../FreeCADMbD/GESpMatParPv.cpp)
eliminates the right-hand side alongside the matrix and erases eliminated
entries. This path does not preserve a reusable lower factor. Reusing a
Newton solve would require a different approximation or solver interface.

## Reproduction

Run from the repository root in PowerShell.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_NumericalHistoryBdfCost' *> ../bdf-aligned.log
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.*:BdfEstimator.*' *> ../bdf-aligned-repeat.log
./Release/test_run.exe *> ../bdf-aligned-full.log
Pop-Location
node tests/bdf_history.mjs build-vs/bdf-aligned.log docs/bdf-history.csv
node tests/bdf_history.mjs build-vs/bdf-aligned-repeat.log build-vs/bdf-aligned-repeat.csv
```

The [analysis script](../tests/bdf_history.mjs) reads HIST measurements,
COST timings and STOPMIN records. Summary ratios in the CSV use reference
error divided by estimate. Position and momentum ratios use Euclidean
magnitudes. The radial fraction is the absolute radial projection of
momentum error divided by its magnitude. Timing rows are printed separately.
