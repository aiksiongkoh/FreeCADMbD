# Splitting BDF corrections with the MbD mass and constraint matrices

For a smooth holonomically constrained model, the mass matrix and constraint
Jacobian suffice to reproduce the [pendulum momentum split](harmonic-history.md)
at a fixed configuration. The numerical test uses the existing MbD equations
and compares the result with the independent pendulum formula before taking
the weighted RMS norm.

## Fixed-configuration projection

Let q contain the translation and quaternion coordinates, p their conjugate
momenta, M the symmetric positive semidefinite mass matrix and G the
Jacobian of the active position constraints g(q,t) with respect to q.
The quaternion normalization rows belong in G. Let d be Approach B's
estimated momentum correction at the corrected endpoint.

Solve the following saddle-point system once per trial.

    [ M   Gᵀ ] [ u ]   [ d ]
    [ G    0 ] [ λ ] = [ 0 ]

Then d = M u + Gᵀ λ. The velocity increment u is admissible because G u = 0.
The reaction part Gᵀ λ does no virtual work on any admissible velocity w,
since wᵀ Gᵀ λ = (G w)ᵀ λ = 0. The auxiliary λ is specific to the split.
It is distinct from the simulation's physical joint reactions.

Momentum is a covector. The constraint-compatible part is M u, and in
general G M u need not vanish. This distinction matters for unequal masses
and quaternion coordinates. If the columns of Z span the null space of G,
substituting u = Z a and multiplying the first row by Zᵀ gives

    (Zᵀ M Z) a = Zᵀ d
    d_motion = M Z a

This provides the same projection without requiring any specific choice
of independent coordinates. In the pendulum, Z is the change in position
and quaternion per radian about the pivot. Its reduced inertia is m R² + J,
exactly the denominator used by the geometry-specific calculation.

With full row rank G and positive definite Zᵀ M Z, the coupled system has
a unique solution. To see this, take a zero right-hand side and multiply
the first row by uᵀ. The second row removes the reaction term, leaving
uᵀ M u = 0, so u = 0 on the admissible subspace. Full row rank then gives
λ = 0. These conditions allow singular M. They exclude a massless free
direction and dependent constraint rows. No regularization was used.

## Relationship to the estimator

The order-(k+1) derivative discrepancy enters Approach B through F_ydot.
The holonomic constraint rows contain no derivatives, so the correction
already satisfies G δq = 0 to solver precision. The test measures this
residual directly. At fixed time this holds even when a prescribed motion
has a nonzero time derivative.

For H = H_(k+1) the observed candidate is

    δq_est = H δq
    δp_est = d + (H − 1) M u

The contribution in the reaction subspace and the excluded multiplier slots
are unchanged. The production weighted RMS norm is then evaluated on the
candidate. The accepted solution, integration weights and controller are
untouched.

## Implementation and checks

The [diagnostic helper](../tests/BdfTangentProbe.h) reads two blocks before
the Newton matrices are scaled or eliminated. In the order used by
[DynIntegrator](../FreeCADMbD/DynIntegrator.cpp), the first n rows are
momentum definitions, followed by n coordinate equations and the constraint
rows. The momentum definition p − M qdot gives −M in the coordinate-rate
columns of F_ydot. The constraint rows of F_y supply G. See
[Part::fillpFpydot](../FreeCADMbD/Part.cpp) and
[EulerConstraint::fillpFpy](../FreeCADMbD/EulerConstraint.cpp).
The probe accepts only the p, q, mu layout. It obtains n from the number of
rigid parts and does not use pendulum dimensions, a pivot axis or joint type.

The [tests](../tests/characteristic_dimensions_test.cpp) use two checks.

1. A separate two-degree-of-freedom example has diagonal mass
   (2.0, 3.0, 4.0, 0.0), constraints q₃ = q₁ + q₂ and q₄ = 0.0, and
   d = (2.0, −1.0, 3.0, 7.0). The reduced matrix has rows (6.0, 4.0) and
   (4.0, 7.0) and the reduced load is (5.0, 2.0). The predicted momentum
   component (54.0, −24.0, 76.0, 0.0) / 26.0 agrees within 1.0e-13.
   Applying the split to each component again checks that pure reactions
   and pure admissible momenta stay separated.
2. Compare the entire scaled correction vector with the independently
   calculated pendulum formula on each trial. Both the point bob and
   finite-inertia bob use the complete MbD DAE. Identity and automatic
   scaling, order caps 1 through 5, step changes and retries are included.
   The partial order-1 records count toward the algebraic checks only.

| Maximum absolute discrepancy | Point bob | Finite inertia |
|---|---:|---:|
| Momentum balance, largest component | 1.09e-19 | 1.80e-19 |
| Norm of G u | 2.17e-19 | 1.12e-19 |
| Norm of G δq | 7.63e-21 | 2.90e-20 |
| Scaled vector difference, Euclidean norm | 1.86e-17 | 8.12e-18 |
| Weighted RMS estimate difference | 4.03e-12 | 1.61e-12 |

These are rounded upper bounds in solver coordinates. The test tolerances
of 1.0e-10 for the algebraic checks and 1.0e-6 for the weighted norm allow
for elimination roundoff and amplification by the integration weights.
The two methods agreed on all 11,553 threshold decisions. Both Release
runs printed identical split records. The [previous summary](harmonic-history.csv)
was reproduced unchanged. For completed simulations, 61 missed excessive
errors and 43 false alarms remain. This establishes equivalence to the
particular estimator, not a bound on physical accuracy.

## Limits and next investigation

The momentum split freezes q. A full perturbation of a consistent state
can also change the mass matrix and the admissible velocity space. For
p = M(q) v and G(q,t) v + g_t(q,t) = 0, differentiation at fixed time gives

    δp = M δv + (D_q M [δq]) v
    G δv = −D_q (G v + g_t) [δq]

The right-hand side in the second equation holds v fixed during the
configuration derivative. Even a circular trajectory changes its velocity
direction when the angle changes. A radial component can therefore arise
from a change in angle. The frozen projection alone cannot identify that
contribution. The [moving double-pendulum experiment](double-projection.md)
compares these two derivative terms with the frozen split using an independent
reduced-coordinate reference. No new acceptance rule is established here.

The test also leaves contact parameter equations, changes of active
constraints, redundant constraints and nonholonomic systems outside its
scope. The extra saddle-point solve is additional to Approach B's Jacobian
solve. Its runtime impact was not benchmarked in this experiment.

## Reproduction

From the repository root in PowerShell run

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_HarmonicHistory:BdfEstimator.DISABLED_CoupledTangentSplit' *> ../split.log
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.*:BdfEstimator.*' *> ../split-repeat.log
./Release/test_run.exe *> ../split-full.log
Pop-Location
node tests/bdf_split.mjs build-vs/split.log build-vs/split-repeat.log
node tests/harmonic_history.mjs build-vs/split.log build-vs/split.csv
Get-FileHash docs/harmonic-history.csv,build-vs/split.csv
```
