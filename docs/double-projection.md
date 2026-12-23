# Configuration-dependent projection on a double pendulum

The additional terms changed four hypothetical decisions in 2,993 trials.
Two decisions improved and two worsened. The fixed projection was closer
to the reference on 1,685 trials and the moving projection on 1,308.
Retain the fixed projection as the simpler experimental candidate. Neither
result establishes how an adaptive controller using the estimate would
perform. The [isolated adaptive experiment](adaptive-projection.md) tests
the fixed projection with actual step acceptance and step-size feedback.

## Results

There were 2,329 reference errors above the weighted RMS limit of 1.0.
A miss means that the estimate stayed at or below the limit in such a
trial. A false alarm means only the estimate exceeded it. The median
ratios divide reference magnitude by estimate.

| Estimator | Misses | False alarms | Within factor 2.0 | Median ratio | Largest reference error missed |
|---|---:|---:|---:|---:|---:|
| Production Taylor | 2274 | 0 | 5 | 49.204 | 316.146 |
| Approach B | 33 | 10 | 2916 | 1.010 | 2.644 |
| Fixed projection | 21 | 13 | 2947 | 1.006 | 1.616 |
| Moving projection | 20 | 14 | 2937 | 1.005 | 1.616 |

The [summary by order and scaling](double-projection.csv) includes the
301 trials with reference error between 0.5 and 2.0. In this group each
projection had 33 classification errors. Both gave the correct decision
on all 151 trials in the fifth-order case without a tighter step cap.
Fewer misses may be preferable to fewer false alarms, but the difference
here is one trial and the largest missed error was unchanged.

These are all the decisions that changed.

| Scaling | Scenario | Step | Reference | Fixed | Moving | Effect of moving projection |
|---|---:|---:|---:|---:|---:|---|
| Identity | 7 | 86 | 0.87637 | 0.99552 | 1.00477 | New false alarm |
| Identity | 4 | 72 | 1.22921 | 0.99259 | 1.01553 | Corrected miss |
| Identity | 3 | 24 | 1.43585 | 1.05574 | 0.99154 | New miss |
| Automatic | 7 | 78 | 1.11697 | 0.99775 | 1.01512 | Corrected miss |

## Model and reference

The [test model](../tests/DoublePendulumProbe.h) extends the in-memory
horizontal ASMT pendulum with a second revolute joint. Both links start
horizontal along positive x at rest. Gravity is 9.81 m/s² downwards.
The elbow is L = 0.4 m from the fixed pivot. The first link has mass
m = 0.2 kg, centre distance r = 0.2 m and principal moments J = 0.004 kg m².
The second has mass n = 0.15 kg, centre distance s = 0.15 m from the
elbow and principal moments K = 0.002 kg m². These are test parameters.
The existing CAD example and the ASMT files are unchanged.

Use absolute angles a and b from positive x, with angular rates u and v.
For e(a) = (cos a, sin a) the centres are r e(a) and L e(a) + s e(b).
The independent reduced equations follow from kinetic and potential
energy. In consistent units define

    A = m r² + n L² + J
    B = n s² + K
    C = n L s
    D = C cos(a − b)

The angular accelerations satisfy

    [ A  D ] [ u' ]   [ −(m r + n L) g cos a − C sin(a − b) v² ]
    [ D  B ] [ v' ] = [ −n s g cos b         + C sin(a − b) u² ]

The [diagnostic](../tests/characteristic_dimensions_test.cpp) checks both
initial vertical accelerations against MbD. For each normal trial it
recovers the starting angles from the numerical quaternions, projects the
starting momentum onto the two angular rates through this reduced mass
matrix and integrates with classical RK4. It reconstructs the complete
position, quaternion and momentum state for comparison with the corrected
MbD endpoint. The reduced integration does not call the MbD residual,
Jacobian or time integrator.

This measures departure from a consistent restart of the last numerical
state, including the influence of previous history. It differs from an
exact-history truncation error or a trajectory error measured from release.
The reference is independent of the MbD integration algorithm but shares
the test geometry and coordinate conversion with the projection check.

## How the moving projection works

Let θ contain the two angles, w their rates, q the full coordinates,
Z = ∂q/∂θ and M the mass matrix. The consistent momentum is p = M Z w.
At the numerical endpoint use the projected rates for w. Let δq and d be
the position and momentum corrections supplied by Approach B. Recover δθ
from the quaternion tangent and calculate the momentum change at fixed w

    b = Dθ(M Z)[δθ] w = (δM) Z w + M (δZ) w.

This includes the change of quaternion mass and the rotation of the
admissible velocity space. Since G Z = 0, differentiating gives
G (δZ) w = −(δG) Z w. Thus the second term supplies the required
inhomogeneous velocity constraint for these time-independent joints.

For example, the transport of second-link linear momentum is
−n (L u e(a) δa + s v e(b) δb). In the active quaternion coordinates
of link one the momentum is 2 J u (cos(a/2), −sin(a/2)), so its transport
is −J u (sin(a/2), cos(a/2)) δa. The same construction applies to link two.

Let P be the [fixed momentum projection](bdf-tangent-split.md) computed
by solving the sparse mass and constraint system. The moving projection
uses

    d_motion = b + P(d − b) = P d + (I − P) b.

This identity explains why the two estimates can be similar. Only the
part of the transport outside the fixed momentum subspace changes the
result. Both candidates multiply δq by H_(k+1) and use
d + (H_(k+1) − 1) d_motion for momentum. The fixed candidate sets b to zero.
The calculation uses the corrected numerical endpoint. No RK4 reference
values enter the estimates. The transport derivative is specialized to
this planar geometry. A general derivative implementation remains untested.

## Verification and reproduction

Both scaling modes use the three-digit settings for 1.2 s, with scheduled
outputs every 0.02 s. Scenarios 2 through 5 cap the order at the scenario
number. Scenarios 6 and 7 keep order 5 and cap the step at 0.01 s and
0.005 s. Mode 0 means identity and mode 1 automatic. Order 1 was outside
this experiment. The observer includes 55 retries, excludes startup and
does not feed back into the existing controller. The two Release runs
produced identical DP records at printed precision.

* Increasing the RK4 reference from 32 to 64 substeps changed the state
  by at most 2.33e-6 in weighted RMS units. The nearest measured reference
  was 8.75e-3 or more from the threshold.
* Over one reference interval, absolute energy drift divided by
  g (m r + n (L + s)) stayed below 9.79e-13.
* A central difference of the full coordinate and momentum mapping along
  the two-angle correction checked the analytic transport and sparse split.
  The maximum component difference after scaling was below 9.57e-14 in
  solver coordinates. The test allows 1.0e-9 for differencing and roundoff.

Run from the repository root in PowerShell.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_DoublePendulumProjection' *> ../double-projection.log
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.*:BdfEstimator.*' *> ../double-projection-repeat.log
./Release/test_run.exe *> ../double-projection-full.log
Pop-Location
node tests/double_projection.mjs build-vs/double-projection.log build-vs/double-projection-repeat.log docs/double-projection.csv
```
