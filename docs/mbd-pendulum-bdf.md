# One-step BDF estimates for the full MbD pendulum

The node-dependent correction substantially improves the position estimate.
Accounting for the DAE Jacobian improves momentum and the combined error
estimate further. The Jacobian estimate still understates the combined error
by up to 7.71 times and the position error by up to 31.42 times. These data
support further testing before changing step acceptance.

## Results

The [226 records](mbd-pendulum-bdf.csv) come from the [opt-in replay](../tests/characteristic_dimensions_test.cpp)
of pointPendulumRevJt_XY.asmt at three requested digits. The actual error
is the difference between a corrected endpoint starting from analytical
motion and the analytical solution at the same time. All three estimates
use that same corrected endpoint. Ratios above 1.0 indicate underestimation.

| Median actual / estimated error | Taylor | Time nodes | DAE Jacobian |
|---|---:|---:|---:|
| Identity, bob position | 36.20 | 0.809 | 1.000 |
| Automatic, bob position | 36.67 | 0.806 | 1.000 |
| Identity, linear momentum | 149.2 | 3.172 | 1.131 |
| Automatic, linear momentum | 168.9 | 3.596 | 1.087 |
| Identity, quaternion | 107.6 | 2.245 | 1.000 |
| Automatic, quaternion | 109.0 | 2.252 | 1.000 |
| Identity, weighted RMS | 142.7 | 2.928 | 1.079 |
| Automatic, weighted RMS | 166.1 | 3.526 | 1.050 |

The weighted RMS uses the production integration norm with absolute and
relative tolerances of 1.0e-6, referenced to the corrected state. The
algebraic multiplier slots are excluded. The threshold 1.0 applies to this
local norm. The [three-digit trajectory target](pendulum-three-digits.md)
is a separate measurement over the whole swing.

| Weighted RMS comparison, both modes | Taylor | Time nodes | DAE Jacobian |
|---|---:|---:|---:|
| Median actual / estimate | 157.98 | 3.235 | 1.077 |
| Maximum actual / estimate | 529.20 | 10.80 | 7.71 |
| Within a factor of 2.0 | 0 | 64 | 160 |
| Actual > 1.0 and estimate ≤ 1.0 | 211 | 9 | 2 |
| Actual ≤ 1.0 and estimate > 1.0 | 0 | 2 | 3 |

Of 226 replays, 211 had actual weighted RMS above 1.0. This concentration
limits what can be inferred about unnecessary rejection. The two Jacobian
misses occurred in automatic mode at steps 75 and 107. The estimates were
0.934 and 0.982 for actual errors of 2.661 and 3.782. The worst combined
ratio occurred at step 55 near 0.790 s, where both values exceeded 1.0.

The median absolute radial component of velocity error divided by its
magnitude was 0.978 in identity and 0.985 in automatic mode. Meanwhile
the largest relative radius deviation was 2.29e-13 or less. The momentum
and velocity error magnitudes agreed within 3.50e-14 after normalization.
The maximum one-step bob position errors divided by arm length were
1.8564e-4 and 2.1771e-5 respectively. Both are below 1.0e-3 even though
the accumulated position error exceeds that target in both runs.

## How the steps were replayed

1. Run the complete ASMT assembly through initial conditions and dynamic
   integration with its original settings. Record trial histories before
   output interpolation. Both runs produced 102 stored rows including input.
   After five startup steps per run, the recorder saw 103 identity and 123
   automatic normal trials, all distinct step numbers at order 5. There
   were no normal retries. Include the last accepted step spanning 2.0 s
   in each mode. Endpoint times extend slightly beyond the last output.
2. After integration, use the recorded time nodes, order and step size in
   a fresh NormalBasicDAEIntegrator for each replay. Use the actual MbD
   predictor, corrector, part, gravity, revolute joint and quaternion
   constraint equations. No replay participates in step selection.
3. At every history node evaluate ExactPendulum in SI time for a horizontal
   release from rest with length 0.2 m and gravity 9.81 m/s². Set the mass
   centre, continuous z-axis quaternion and mass times tangential velocity
   in solver units. Angular momentum is zero for this point bob with zero
   principal inertias. Constant coordinates retain their solved initial
   values. Use the analytical endpoint only for measuring error.
4. The primary replay retains the recorded constraint primitives mu. Their
   BDF derivatives supply the reactions solved by the corrector. Repeat with
   corrector tolerances of 1.0e-10, first retaining mu and then setting its
   history to zero. Relative to the primary pass, the largest absolute
   changes were below 2.36e-7 in measured weighted RMS and 1.58e-8 in the
   Jacobian estimate. A fourth replay with the original numerical history
   reproduced every original Taylor estimate within 1.0e-7 absolute, a
   small fraction of the 1.0 acceptance threshold.

## Three estimates

Write h for the step, k for its order, and d_j for the positive time
distance to previous node j divided by h. Let P be the product of d_1
through d_k and S the sum of reciprocal distances through d_(k+1).

* **Taylor** uses the production calcTruncError. Its vector before taking
  the norm is B = h^(k+1) times the estimated derivative of order k+1
  divided by (k+1)!.
* **Time nodes** uses B times P/S, the [scalar polynomial factor](bdf-estimator.md).
  The recorded factors ranged from 2.631 to 74.10. Equal steps give 48.98.
* **DAE Jacobian** uses the same derivative difference b = B P/h. At the
  corrected endpoint, assemble the production residual derivatives and solve
  one additional sparse linear system for the change in state.

      (F_y + (S/h) F_ydot) delta = -F_ydot b

  This approximates the difference between order k and order k+1 solutions
  with shared history. The diagnostic checks b against direct subtraction
  of both BDF derivatives within 1.0e-9 in vector norm to allow for floating
  point cancellation. It measures delta without applying it. This requires
  an additional matrix assembly and solve. Runtime cost was not benchmarked.

## Reproduction and data

Run from the repository root in PowerShell.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_ExactHistoryBdfReplay' *> ../mbdf-projected.log
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.*:BdfEstimator.*' *> ../mbdf-repeat.log
./Release/test_run.exe *> ../mbdf-full.log
Pop-Location
Get-Content build-vs/mbdf-projected.log | Select-String '^MBDF,'
```

The two diagnostic runs produced identical records at printed precision.
The CSV contains pass 0 after removing the MBDF prefix. Passes 1 and 2
are the tighter corrector checks. The numerical control uses assertions.
Automatic is 0 for identity and 1 for automatic. Times are seconds.
The step ratio is current interval divided by previous interval.
Original estimate uses numerical history. Multiply each replay Taylor column
by node_factor for the time-node estimate. Position and radius are divided
by solver arm length R, velocity by R per solver time unit, momentum by
solver mass times R per solver time unit. Radial velocity error is signed
along the analytical arm. Quaternion errors use the Euclidean norm of the
two active components. Residual norm is the unweighted solver residual.

## Next experiment

Evaluate the Jacobian estimate on numerical histories near the decision
threshold, including other orders and rejected steps. Compare with a
refined local reference and measure the cost of the extra solve. The
present exact-history results cannot predict accumulated error or the
step sequence a changed controller would select.
