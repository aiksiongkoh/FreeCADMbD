# Cross-platform regression investigation

The [first three-platform Release run](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51586870278)
at `7b3287b` passed all 883 enabled tests on Windows x64 and Linux x64.
macOS arm64 passed 875 and failed eight. All three builds had 14 disabled
tests. The [run at e472c8b](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51792835253)
passed on all three platforms.

| Original macOS failures | What the investigation established | Outcome on main |
| --- | --- | --- |
| Four CylSph tests and one Schmidt coupling test | Tiny changes in the starting pose or arithmetic changed convergence and equation removal. | `7981d5d` bounded quaternion updates from the first position solve. Tests check geometry and exercise retry with controlled failures. |
| Damped slider | Rounding in the rotation matrix changed assembly, the startup decision and the subsequent trajectory. | `3b2f3f7` factored the three quaternion matrix diagonals. |
| Spring-damper history | The solver and the test rounded the same weighted sum differently. | `3b2f3f7` made the independent replay match the compiled accumulation mode. |
| Piston | The five-digit dynamic run completed on macOS where the test expected a stop. | The regression now checks analytical accuracy on completion and the specific diagnostic on failure. |

The original runners used MSVC, GCC and Homebrew GCC 15 respectively.
Changing platforms also changed compilers, libraries and hardware. The
controlled experiments below distinguish observed arithmetic effects from
claims about particular machine instructions. The fixes retained the
numerical tolerances, BDF estimator and step controller.

## Position assembly

A Windows Release comparison used the same test objects with two library
builds compiled with `/arch:AVX2 /EHsc`. All eight tests passed with
`/fp:precise`. With `/fp:contract`, the four CylSph tests and Schmidt failed.
Contraction can combine a multiplication and addition into one operation
with a single rounding.

### CylSph could fail a test by solving successfully

Four tests depended on the ordinary identity solve for `CylSphJt.asmt`
exhausting its iteration budget. The macOS solve succeeded in one attempt.
An assertion on attempt count stopped the retry test before it checked the
geometry. On Windows, changing the last part's initial X by one binary64
step in either direction also changed the outcome.

| Initial X (m) | Ordinary solve | Peak absolute normalized residual | Peak radius error (m) |
| ---: | --- | ---: | ---: |
| 58.559612274169915 | Accepted | 9.06e-15 | 1.91e-14 |
| 58.559612274169922 | Iteration limit | No report | No solved samples |
| 58.559612274169929 | Accepted | 7.25e-16 | 4.44e-16 |

A separate contraction probe changed exhaustion after 101 iterations to
success after 78. The [current test](../tests/position_retry_test.cpp)
checks first-attempt closure in both scaling modes and independently
reconstructs the 2 m radius at all 11 solved samples. Retry and
[reconstruction](../tests/scheduled_reconstruction_test.cpp) tests can
force exhaustion with a [two-update budget](../tests/PositionIterationBudget.h).

### Schmidt could report success with unsatisfied constraints

On Windows, the original last-part X of -11.81012126055686 m gave 12
removals and a peak normalized residual of 3.48e-14. Increasing X by one
representable value gave 15 removals and four violations among 95 original
equations. The worst residual was -0.1162873 on a removed direction cosine
at slot 3 of `Schmidt_Coupling_Ass_1#GroundedJoint`. The historical
safeguarded retry restored the peak to 3.48e-14. The opposite perturbation
stopped during singular-matrix handling.

With contraction enabled, a separate identity solve reported success after
20 removals. Two original equations failed, with a peak residual of 0.08294.
The retry reduced it to 2.32e-14 with 12 removals. A repeated removal count
alone cannot establish geometric closure.

[PosICNewtonRaphson](../FreeCADMbD/PosICNewtonRaphson.cpp) now scales the
whole correction when the largest quaternion increment norm exceeds 0.25.
Both attempts use the bound. The [position report](../FreeCADMbD/PositionAssemblyReport.cpp)
checks original equations, including removed ones, at a normalized limit
of 1e-10. Since `e472c8b`, all prepared systems divide physical length
errors by the reference measured from the original SI geometry. The
[Schmidt regression](../tests/position_assembly_report_test.cpp) checks
a reference of sqrt(1.5) m even when the solver length unit is 1 m.

## Damped slider startup

The [next CI run](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51615394902)
at `7981d5d` passed Schmidt and CylSph everywhere. The macOS
[slider regression](../tests/characteristic_dimensions_test.cpp) still
missed six analytical checks for `springdamper.asmt` with automatic scaling,
1e-6 tolerance and 0.03 s output spacing over 3 s.

| Quantity | Affected times (s) | Peak error | Limit |
| --- | --- | ---: | ---: |
| Velocity | 0.96 | 0.00301217 m/s | 0.003 m/s |
| Ground force | 1.02, 1.05, 1.08, 1.11, 1.14 | 0.0545614 N at 1.08 s | 0.05 N |

The 1e-9 and 1e-10 runs passed. Differentiating the analytical displacement
and evaluating ground force as `100*(y-1) + 10*v` reproduced the reference
values to within 8e-15 in SI units.

### How a small correction changed the trajectory

1. **Assembly.** Two quaternion components started at adjacent binary64
   values, 0.70710678118654757 and 0.70710678118654746. Nearly cancelling
   rotation matrix diagonals affected the second-to-first Newton correction
   norm ratio. It was 0.714 on x64 and 0.167 on macOS, on opposite sides
   of the [half-norm check](../FreeCADMbD/NewtonRaphson.cpp). The components
   exchanged places on each update. Five updates on x64 and six on macOS
   left opposite component orderings at entry to dynamics.
2. **Dynamic correction.** The first trial lasted 7.137941454e-7 s on
   all platforms. Two rounded updates returned the stored quaternion to
   its starting value while tiny rotational momenta remained. These
   accounted for 99.78% of the first trial's weighted squared error on
   Windows and 99.56% on macOS.
3. **Step selection.** At order one, the [startup rule](../FreeCADMbD/BasicDAEIntegrator.cpp)
   proposes growth by `sqrt(0.5 / E)` for normalized estimate E. It repeats
   a successful trial if growth exceeds four and the proposal is below the
   maximum. On trial two the switch occurs at E = 0.03125.

| Run | Trial 1 estimate | Trial 2 growth | Accepted first step (µs) | Peak force error (N) |
| --- | ---: | ---: | ---: | ---: |
| Windows control | 1.97081e-5 | 4.64025 | 527.566 | 0.030637 |
| macOS | 1.37347e-5 | 3.87375 | 136.191 | 0.054561 |
| Windows marker rotation A | 1.46442e-5 | 3.999954 | 131.894 | 0.063494 |
| Windows marker rotation B | 1.46452e-5 | 4.000094 | 527.570 | 0.030636 |

A and B differed by 6.94e-21 rad about the principal mass marker's Y axis.
In a 97-run sweep, 18 of 61 two-trial runs exceeded 0.05 N. All 36
three-trial runs met the limit. These deterministic samples demonstrate
sensitivity. They do not estimate a failure probability.

### Direct evidence from Newton updates

The [three-runner trace](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51623697631)
recorded the following zero-based solver components. Component 11 moved
oppositely to component 10.

| Runner | Update | Row 18 residual before solve | Requested change to 10 | Stored change | Row 3 momentum residual after update |
| --- | ---: | ---: | ---: | ---: | ---: |
| macOS | 1 | -1.580401e-16 | -5.587561e-17 | -1.110223e-16 | +6.080783e-11 |
| macOS | 2 | +2.210138e-16 | +7.814016e-17 | +1.110223e-16 | -3.625769e-11 |
| Windows and Linux | 1 | +2.636780e-16 | +9.322424e-17 | +1.110223e-16 | -1.962514e-11 |
| Windows and Linux | 2 | -1.804112e-16 | -6.378501e-17 | -1.110223e-16 | +5.208649e-11 |

Exact elimination on the captured 20-by-20 systems reproduced the requested
corrections to within 1.24e-32. Zeroing only row 18 of the right-hand side,
the translational joint's second direction cosine, reduced correction 10
below 3e-49 in magnitude. Applying the momentum Jacobian to the difference
between stored and requested updates predicted -3.625769056371895e-11
on macOS, compared with -3.6257690563718945e-11 measured.

An independent replay of the [startup BDF](../FreeCADMbD/StableStartingBDF.cpp)
remainder `y1 - y0 - h * rate0` used exact products and subtractions on
captured binary64 operands. Across 254 Windows runs the largest relative
difference in the weighted estimate was 4.69e-12. The momentum discrepancy
was already present in the stored state before estimation.

### Replay and refinement

In a Windows diagnostic, setting only the second proposed startup step
to 0.00013619120975251833 s reproduced all 63 macOS trial numbers and
orders, with times and step sizes within 1e-12 s. Proposals of 135 and
137 µs also exceeded the force limit. At 1.08 s the position error
contributed +0.0393921 N and the velocity error +0.0151693 N. The reported
force agreed with the spring law evaluated on the computed motion within
3e-13 N across all 101 samples.

| Internal step cap (s) | Accepted steps | Peak velocity error (m/s) | Peak force error (N) |
| ---: | ---: | ---: | ---: |
| Model default | 62 | 0.00301217 | 0.0545614 |
| 0.060 | 67 | 0.0015916 | 0.034285 |
| 0.050 | 75 | 0.00070176 | 0.014896 |
| 0.030 | 111 | 0.00009768 | 0.002074 |
| 0.020 | 159 | 0.00004867 | 0.0004587 |

At the accepted steps surrounding the peak, force errors were already
+0.04788 and +0.04441 N. Using interpolated momentum divided by mass for
velocity brought the peak to 0.04823 N in this translating slider. Neither
a model-specific step cap nor a velocity substitution was adopted. The
[estimator study](bdf-estimator.md) discusses why local error control
alone cannot guarantee global accuracy at output times.

### Rotation matrix calculation adopted in production

The [48-case study per runner](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51627010864)
varied the arithmetic for two diagonal entries separately during assembly
and dynamics. Separate products and fused multiply-adds gave different
results even when assembly took the same number of updates.

| Assembly | Dynamics | Position updates | Startup trials | Peak velocity error (m/s) | Peak force error (N) |
| --- | --- | ---: | ---: | ---: | ---: |
| Separate | Separate | 5 | 3 | 0.001418 | 0.030637 |
| Separate | Fused | 5 | 3 | 0.001418 | 0.030637 |
| Fused | Separate | 6 | 2 | 0.002313 | 0.046586 |
| Fused | Fused | 6 | 2 | 0.003012 | 0.054561 |
| Factored | Fused | 2 | 2 | 0.002875 | 0.052464 |
| Factored | Factored | 2 | 3 | 0.001418 | 0.030637 |

[`EulerParameters<double>::calcABC()`](../FreeCADMbD/EulerParameters.h)
retains the matrix product for off-diagonal entries. For each diagonal
it pairs the larger opposing squares by magnitude and evaluates
`(a-c)*(a+c) + (b-d)*(b+d)`. This preserves the homogeneous quadratic
formula for non-unit Newton iterates. In the slider, the first correction
stayed below half a unit in the last place and the component swap disappeared.

The [three-diagonal experiment](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51632843688)
compared 4,380 quaternions per runner with exact integer references.
Mean absolute diagonal error fell from 3.50e-17 to 2.23e-17 on x64 and
from 2.74e-17 to 1.91e-17 on macOS. All slider permutations rounded
correctly. Individual entries could worsen. On macOS the maximum absolute
determinant error rose from 2.89e-16 to 3.37e-16. Neither method rounded
the targeted near-zero entry correctly in the 2,048 cancellation cases.
The [quaternion audit](../tests/quaternion_audit.cpp) implements the
pairing used in the experiment.

## Spring-damper BDF history reconstruction

The three-diagonal experiment passed the slider and piston regressions
on all platforms. A separate macOS assertion still failed when comparing
a stored rate with the independently reconstructed history. The
[operand trace](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51650137781)
covered all 20 components at each recorded Newton iteration, including retries.

| Runner | Rates | Solver matched fused | Solver matched separate | History matched separate | Gaps over 4 ULPs |
| --- | ---: | ---: | ---: | ---: | ---: |
| Windows | 30,560 | 19,993 | 30,560 | 30,560 | 0 |
| Linux | 30,560 | 19,993 | 30,560 | 30,560 | 0 |
| macOS | 29,040 | 29,040 | 19,174 | 29,040 | 2,518 |

The two methods often agree. All 9,866 distinguishing macOS rates matched
fused accumulation in the solver and separate rounding in the diagnostic.
The first failed comparison in each macOS case involved integrated constraint
multiplier 15 at Newton iteration zero. At step 2 of the unscaled 1e-10
case, the last two terms were about -2.59e-15 and +2.59e-15.

| Arithmetic | Rate |
| --- | ---: |
| Exact sum of products rounded once | 7.62081123548815e-20 |
| Fused at each addition | 7.6208112354973122e-20 |
| Separate rounding | 7.6208112354545541e-20 |

Cancellation made a gap of 4.276e-31 equal to 35,522 units in the last
place (ULPs) of the result. Exact replay reproduced both paths for all
800 sampled rows. Either path could be closer to the exact sum.

[SpringDamperTrace.h](../tests/SpringDamperTrace.h) now probes the compiled
startup and regular derivative routines separately using synthetic data.
For `d = 2^-27`, the expression `-1 + (1+d)*(1-d)` gives zero with a
separately rounded product and `-2^-54` with fused accumulation. Any other
result fails the probe. The test reconstructs the history using the detected
mode and retains `ASSERT_DOUBLE_EQ`. No slider observation determines the
mode. A regression verifies that corrupting a past rate is still detected.

The [combined diagnostic run](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/51654993573)
passed 891 enabled tests on each runner. Both 1e-10 histories completed.
Both 1e-12 histories reached the permitted demanding-tolerance stop.
The rate comparison verifies arithmetic on recorded inputs. Analytical
trajectory checks remain independent.

## Piston completion and stopping reasons

In the initial [piston regression](../tests/test.cpp), Windows and Linux
stopped at the minimum step near 0.000121194 s at five digits. macOS
recorded all 27 rows. The original five-digit assertion checked row counts
only, so that run's accuracy is unknown. The [current checks](MbDVerification.md#piston-follow-up)
compare every completed run against the analytical connecting rod acceleration.
For stopped runs the first diagnostic line distinguishes a step or retry limit
from a singular matrix, which can also produce advice about demanding tolerances.
