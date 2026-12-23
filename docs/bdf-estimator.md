# BDF one-step error from exact history

The production Taylor estimate substantially understates the one-step error
in the fifth-order examples. Its calibration depends on the time nodes.
Position and velocity also behave differently in a constrained system.
The [45 measurement rows](bdf-estimator.csv) each contain three problems.

## Experiment

The [permanent regression test](../tests/bdf_estimator_test.cpp) supplies exact history
to NormalBasicDAEIntegrator and uses its normal-step difference operators,
corrected endpoint, calcTruncError and weighted RMS implementation. The
implicit equations are solved by direct elimination to avoid Newton stopping
error. This isolates normal steps. It omits startup, accumulated history error,
order selection, retries and output interpolation.

All variables and times are dimensionless. Orders range from 1 through 5.
The last interval h is 0.125, 0.0625 or 0.03125. Every earlier interval is
h/r, so r = 0.5 halves the last step and r = 2.0 doubles it. Unit absolute
and zero relative weights make the reported values directly comparable to
unweighted RMS errors. The multiplier is excluded as in DAEIntegrator.

The tables give **actual one-step error divided by reported estimate**.
Above 1.0 the estimate is low. The first table uses equal steps at h = 0.03125.

| Order | Polynomial | Exponential | Pendulum position | Pendulum velocity | Pendulum combined RMS |
|---:|---:|---:|---:|---:|---:|
| 1 | 0.667 | 0.690 | 0.213 | 2.129 | 2.124 |
| 2 | 1.091 | 1.131 | 1.021 | 4.319 | 4.274 |
| 3 | 2.880 | 2.989 | 2.007 | 38.61 | 37.15 |
| 4 | 10.51 | 10.91 | 6.591 | 88.98 | 88.17 |
| 5 | 48.98 | 50.86 | 48.29 | 397.02 | 369.24 |

At order 5 and the same final h, changing only the earlier intervals gives
the following results.

| r | Polynomial | Exponential | Pendulum position | Pendulum velocity |
|---:|---:|---:|---:|---:|
| 0.5 | 503.14 | 535.96 | 532.49 | 811.40 |
| 1.0 | 48.98 | 50.86 | 48.29 | 397.02 |
| 2.0 | 7.063 | 7.236 | 6.697 | 268.68 |

## Independent scalar check

Take the endpoint at zero, order k and positive distances d_j to the j-th
previous node. Define P as the product of the first k distances and A_m as
the sum of their reciprocals through node m. For the exact solution
y(t) = t^(k+1), prescribe y′(t) = (k+1)t^k. The degree-k interpolation
remainder is t times the product of (t+d_j) through node k. Its derivative
at zero is P. The derivative weight on the endpoint is A_k, so the corrected
endpoint error is E = P/A_k. The diagnostic checks the computed endpoint
against E using a relative allowance of 1.0e-9 for floating-point matrix
inversion and cancellation.

The higher divided difference includes the corrected endpoint. Its value is
1.0 + E/(P d_(k+1)). Multiplying by h^(k+1) gives the implemented Taylor
estimate. The resulting exact ratio is

    E / estimate = P / (A_(k+1) h^(k+1)).

For equal steps this reduces to k! divided by the harmonic sum through k+1.
For order 5 it is 48.98. The [earlier value of 52.55](pendulum-three-digits.md)
used the analytical sixth derivative, before including endpoint error.
The second scalar example solves y′ = y with exact trajectory exp(t).
For equal steps at order 5 its ratios approach the polynomial result as
h decreases, from 56.95 to 52.82 to 50.86.

## Constrained pendulum

Use a Cartesian point bob of unit length with unit gravity, released from
horizontal rest. Sample ExactPendulum at time 1.5 and preceding nodes. With
D denoting the computed BDF derivative, solve

    Dq = v
    Dv = (0.0, -1.0) - lambda q
    q · q = 1.0

The diagnostic checks both discrete equations and the length constraint,
then compares with the analytical position and velocity. The component
columns use Euclidean norms. The combined RMS includes four coordinates.
Radial and tangential errors are signed projections onto the computed bob
direction and its positive perpendicular. The q_dot_v column is q · v.

At order 5 with equal steps and h = 0.03125 the position error is 7.6982e-9
and the velocity error is 1.5880e-7. The absolute radial projection divided
by velocity error is 0.99991. The position constraint holds within 1.0e-14
while q · v is 1.6901e-7. Enforcing length at discrete nodes does not ensure
that a backward difference of those positions is tangent to the circle.
The combined ratios for the three decreasing equal steps are 122.41, 18.67
and 369.24. A single scalar multiplier would miss this variation.

## Implications

The scalar ratio is a candidate for comparing estimates on recorded time
nodes. It is exact for the polynomial experiment only. The Cartesian DAE
does not reproduce the full MbD momentum, quaternion and joint formulation.
These ratios cannot be applied directly to the accumulated errors of the
[two-second swing](pendulum-three-digits.md).

The [full MbD pendulum replay](mbd-pendulum-bdf.md) compares the existing
estimate, a node-dependent estimate and a linearized correction on the same
time nodes with analytical history. BasicDAEIntegrator uses Taylor
coefficients in both calcTruncError and selectBasicStepSize, so any later
controller change should address both acceptance and step selection.

## Reproduction

From the repository root in PowerShell, run the Release regression and full
regular suite. Each BDF line has the CSV fields in order after the BDF prefix.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe '--gtest_filter=BdfEstimator.ExactHistory' *> ../bdf-components.log
./Release/test_run.exe > ../bdf-full.log 2>&1
Pop-Location
Get-Content build-vs/bdf-components.log | Select-String '^BDF,'
```
