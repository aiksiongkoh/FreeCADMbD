# Three-digit horizontal pendulum

The position miss is already present in accepted integration states. The bob
mainly moves ahead of the analytical trajectory near the last bottom crossing.
Both scaling modes show the effect.

The file-backed pointPendulumRevJt_XY starts horizontal at rest. Compare the
SI bob position with ExactPendulum over 2.0 s under gravity of 9.81 m/s².
Divide the Euclidean error by the 0.2 m arm length. The three-digit target
of 1.0e-3 corresponds to 0.2 mm. Scheduled samples are 0.02 s apart, including
the solved initial state. The accepted-step observation reads the mass centre
before interpolation and excludes any endpoint past 2.0 s.

| Baseline measurement | Identity | Automatic |
|---|---:|---:|
| First scheduled miss (s) | 0.24 | 0.52 |
| Scheduled peak time (s) | 1.86 | 1.84 |
| Scheduled peak error / length | 8.4972e-3 | 9.7918e-3 |
| Accepted peak error / length | 8.4714e-3 | 9.7780e-3 |
| Peak accepted radius deviation / length | 2.86e-13 or less | 6.67e-16 or less |
| Peak scheduled pivot displacement / length | 3.9486e-5 | 6.1381e-6 |
| Signed angle error at scheduled peak (rad) | +8.4880e-3 | +9.7875e-3 |
| Analytical angular velocity there (rad/s) | +9.8931 | +9.8628 |
| Peak absolute energy error / (mgL) | 9.8820e-3 | 4.7382e-3 |

The angular errors divided by the analytical rates give local time leads of
about 0.858 ms and 0.992 ms. Energy also varies, so a constant time shift
cannot describe the whole trajectory. The two sampling grids differ. Subtracting
their peak errors would not measure interpolation error.

## Change one setting group at a time

Each cell gives the peak scheduled position error divided by length, followed
by the accepted step count in parentheses. The baseline uses setAllTolForNDigit(3)
and the file's maximum step of 1.0 s. Both members of each tolerance pair change
together. No acceptance limits were adjusted.

| Setting | Identity | Automatic |
|---|---:|---:|
| Baseline | 8.497e-3 (108) | 9.792e-3 (128) |
| Minimum step 1.0e-12 s | 8.497e-3 (108) | 9.792e-3 (128) |
| Position and acceleration kinematic tolerances 1.0e-10 | 8.497e-3 (108) | 9.792e-3 (128) |
| Corrector tolerances 1.0e-9 | 8.497e-3 (108) | 9.792e-3 (128) |
| Integration tolerances 1.0e-7 | 3.291e-3 (154) | 1.136e-3 (199) |
| Integration tolerances 1.0e-8 | 4.142e-4 (239) | 5.087e-5 (288) |
| Integration tolerances 1.0e-9 | 7.558e-5 (342) | 1.952e-5 (396) |
| Maximum step 0.02 s | 2.143e-2 (108) | 9.792e-3 (128) |
| Maximum step 0.01 s | 8.671e-4 (207) | 8.669e-4 (207) |
| Maximum step 0.005 s | 2.823e-5 (405) | 2.823e-5 (406) |
| Maximum step 0.0025 s | 8.811e-7 (803) | 8.810e-7 (804) |

The baseline maximum steps were 0.02409 s and 0.01672 s. The 0.02 s cap only
affected identity and increased its peak error. Below 0.01 s each halving
reduced error by roughly 31–32 times, consistent with fifth-order convergence.
These observations apply to this duration, motion and output grid.

## Estimator question

BasicDAEIntegrator::calcTruncError uses the weighted RMS norm of the first
omitted Taylor term. NormalBasicDAEIntegrator::dyOrderPlusOnedt estimates its
derivative from the higher-order history. This controls a local quantity.
The experiment gives no bound on accumulated position error.

A scalar check illustrates a possible source of miscalibration. Take exact
uniform history for y(t) = t⁶ with unit steps ending at t = 0.0 and solve
y′ = 6.0 t⁵ with BDF5. The exact Taylor term has magnitude 1.0. Applying
the BDF5 coefficients (137, −300, 300, −200, 75, −12) / 60 to exact values
at 0.0 through −5.0 yields −120.0. Solving for the new value instead gives
an error of 7200.0 / 137.0 ≈ 52.55. This calculation uses the exact sixth
derivative. The implemented estimate uses numerical history including the
corrected state. The scalar ratio is **not** a solver correction factor.

The [exact-history investigation](bdf-estimator.md) compares the reported
estimate with actual one-step errors for scalar and constrained equations.

## Reproduction

Run from the repository root in PowerShell.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.*' *> ../pendulum3.log
Pop-Location
Get-Content build-vs/pendulum3.log | Select-String '^PCASE,|^PTR,'
```

PCASE records automatic mode (0 identity, 1 automatic), setting, step count,
largest step, first scheduled miss (−1.0 if absent), scheduled peak time,
scheduled and accepted peak position errors, accepted peak radius deviation,
scheduled peak pivot displacement and peak absolute energy error. PTR records
baseline mode, time, position error, signed angle error, exact angular velocity
and signed energy error. Times are seconds, angles radians, distances divided
by arm length and energies divided by mgL.
