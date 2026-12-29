# Markowitz threshold selection

The default is **0.1**. This limits the scaled ratio of an eliminated
entry to the pivot to 10, modulo rounding. On the six simulations below it
cost 8.5% more fill than 0.01. Raising the threshold to 1.0 more than
doubled the fill relative to 0.1.

## Pivot selection

Both Markowitz solvers scan the active column from bottom to top. Let M be the largest absolute scaled magnitude in that column.
A nonzero pivot must reach both the singular pivot tolerance and u times M.
Among eligible rows the largest magnitude divided by two to the power of
the stored row length wins. Comparing binary exponents and fractions keeps
that ordering even when the scores would both round to zero. Ties retain
the first row encountered. Ineligible rows still participate in elimination.

Marko uses separate row scales. MarkoFast scales rows and the right-hand
side during preparation. The ratio bound applies to scaled entries.
Raw Marko elimination multipliers can be larger.

Both Markowitz solvers and Precise divide an equation by its largest
absolute coefficient when that maximum falls outside [2^-300, 2^300].
This leaves room for intermediate products when equations have very
different scales. Such rows, or nonzero right-hand sides with magnitudes
outside the same range, activate separate binary exponents for the
right-hand side through elimination and back substitution. The solver
retains double precision and rejects nonfinite solutions.

## Coefficient retention

Precise, Marko and MarkoFast keep all nonzero coefficients representable
after row scaling. The sparse row copy uses an inclusive magnitude cutoff,
so the smallest positive subnormal double excludes both signs of zero.
The singular pivot tolerance still controls pivot acceptance. Scaling can
still round a coefficient below the representable range to zero.

For example, let x + c y = 0 and y = 1/c. At c = 2^-52, dropping c
changes x from -1 to 0 and leaves a residual of 1 in the original first
equation. Both orderings of these equations and unknowns are covered by
the [sparse regression tests](../tests/array_nan_test.cpp). Additional
entries can change row lengths, pivot choices and adaptive step sequences.
The original threshold measurements below predate this change.

## Known solutions

Build the optional benchmark in a configured Release build tree.

```powershell
cmake --build build-vs/asmt-only --config Release --target markowitz_benchmark
./build-vs/asmt-only/Release/markowitz_benchmark.exe
```

The [standalone benchmark](../tests/markowitz_benchmark.cpp) uses eight
arrowhead matrices of orders 64 and 160. Each has a diagonal block with
coefficient 3/256, 13/256, 39/256 or 103/256, a last row and column of
ones and bottom-right entry -1. Exact binary inputs define the solution
and right-hand side. The table gives the largest absolute component error
and the sum of inserted entries per eight solves. Timing is the median of
nine rounds, each averaging 20 batches. Threshold order rotates each round.
Counting and accuracy checks run separately from timing.

| Threshold | Max error, both solvers | Fill per solver | Marko (ms) | MarkoFast (ms) |
|---:|---:|---:|---:|---:|
| 0.01 | 4.169e-13 | 26 | 1.153 | 1.005 |
| **0.1** | **2.274e-13** | **446** | **1.641** | **1.048** |
| 1.0 | 0 | 880 | 1.237 | 1.070 |

Both solvers also passed the two 60 by 60 cases from the review for all
three thresholds and both right-hand-side preservation modes. Previously
a pivot after cancellation caused a spurious singularity or a component
error of 0.2. The largest observed component error after the fix was
4.44e-16 to three significant figures. The [regression tests](../tests/array_nan_test.cpp)
also exercise the cutoff boundary, wide rows and extreme scales.

## Simulation measurements

Windows x64, MSVC Release. The baseline is commit `92ee005`. Each
variant used the same library with the two Markowitz implementation
objects rebuilt for the specified threshold. The [per-model measurements](markowitz-pivots.csv)
include five dynamic runs and one kinematic run (`pistonKine`) from
`testapp/ASMT`. All used the original schedules, identity scaling and
`runScheduledWithPositionRetry`. All variants completed all six models.

| Threshold | Solves | Fill | Median (s) | Range (s) | Max spring position error (m) |
|---:|---:|---:|---:|---:|---:|
| Baseline | 2,964 | 208,985 | 1.142 | 1.082–1.216 | 6.168e-6 |
| 0.01 | 2,964 | 206,476 | 1.106 | 1.074–1.218 | 6.168e-6 |
| **0.1** | **2,965** | **224,062** | **1.118** | **1.084–1.208** | **6.168e-6** |
| 1.0 | 3,003 | 477,129 | 1.189 | 1.144–1.336 | 3.068e-6 |

The timing ranges overlap. The choice of 0.1 reflects its tighter pivot
bound than 0.01 and lower simulation fill than 1.0. The lower spring
position error at 1.0 came with a different adaptive step sequence.

Each timed round sums the elapsed wall time of six simulation calls,
excluding process startup, file loading and export. Each case ran in a
fresh process. Variant order rotated across models and rounds. The median
and range cover eight rounds. These measurements are workload-specific.

A separate instrumented pass counted new map entries inserted during
`GESpMatParPv::forwardEliminateWithPivot`, including entries that later
cancel. Counts cover all partial-pivot sparse solves on each trajectory,
including retries and fallback. Different adaptive step sequences can
change solve counts.

As an independent physical check, the last column compares all 101 output
positions in `springdamper2` with the vertical damped oscillator solution.
The fixture gives mass m = 2.7553207130285999 kg, stiffness 100 N/m,
damping 10 N s/m, initial y = 0.72970303805188985 m and initial speed
-3 m/s. With equilibrium position 1 - 9.81 m / 100, the displacement z
from equilibrium solves m z'' + 10 z' + 100 z = 0. The other five models
provide workload and completion checks. This experiment does not establish
a universal threshold or an accuracy bound for arbitrary mechanisms.

## Effect of retaining small coefficients

The [paired measurements](sparse-coefficients.csv) repeat the six-model
experiment above on Windows x64 MSVC Release. Both builds use threshold
0.1. The baseline is `ffe6a68`. The run order alternated by model and
round. Counts come from a separate instrumented pass.

| Row preparation | Solves | Fill | Median (s) | Range (s) | Max spring position error (m) |
|---|---:|---:|---:|---:|---:|
| Before | 2,965 | 224,062 | 1.165 | 1.124–1.244 | 6.168e-6 |
| After | 2,966 | 252,836 | 1.194 | 1.164–1.245 | 6.168e-6 |

Fill increased 12.8%. The measured median increased 2.4% with overlapping
timing ranges. All 1,920 ordinary-scale comparisons (320 matrices, three
solvers, both input preservation settings) matched byte for byte.

Separately, automatic scaling on the 232-model ASMT inventory preserved
all scheduled output times, 218 completed trajectories, 10 initialization
cases and four existing stops. Exported data matched byte for byte for 59
models and differed for 173. The largest position component difference
was 19.74 micrometres in McPherson. The largest force component difference
was 5.185 N in Coast Harbor 2.

With the original error tolerances and smaller maximum time steps, the
McPherson position difference fell to 7.77e-10 m at 0.0005 s. The Coast
Harbor 2 force difference varied nonmonotonically with step size and
fell to 1.27e-4 N at 0.00005 s. These are differences between builds.
Neither trajectory supplies an independent exact solution.
