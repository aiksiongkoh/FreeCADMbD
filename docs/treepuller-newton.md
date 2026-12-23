# Stage 9.5.6 — TreePullerToDebug Newton corrections at step 20

[Iteration data](treepuller-newton.csv) · [Prior first-step study](treepuller-startup.md) · [Probe generator](../tests/treepuller_newton.mjs) · [Independent replay](../tests/treepuller_newton_check.mjs)

This is the automatic **momentum-weight diagnostic** from Stage 9.5.5. Standard automatic scaling still fails at startup. The diagnostic changes only absolute integration weights on momentum before step 20. Order is 5, the physical step is 2.91e-9 s and the BDF current-state coefficient is 5.042902001e8 per solver time unit.

## What the corrections mean

[Constraint](../FreeCADMbD/Constraint.cpp#L54) stores the integrated multiplier μ as a state and its derivative λ as the multiplier. Rows 86 and 88 belong to [unit-quaternion constraints](../FreeCADMbD/EulerConstraint.cpp#L39) on parts 4 and 7, confirmed from the corresponding quaternion columns in the Jacobian. The radial generalized term 2λq has zero projection on a unit quaternion's tangent space. A large correction to μ is not itself a physical joint torque. It can still indicate coupling to physical equations.

The fourth correction at index 88 is +6.12368e-6. Solving the captured Newton system with four separate right-hand sides gives the following contributions in solver units.

| Source of residual | Contribution |
|---|---:|
| Momentum definitions | +1.26454e-5 |
| Generalized force balance | −1.50618e-11 |
| Quaternion normalization | +1.76953e-7 |
| Remaining active constraints | −6.69867e-6 |

The force-balance terms contribute very little to this correction. No single residual row explains the full correction.

## Where the residual comes from

For the proposed update Δx, the stored state changes by fl(x + Δx) − x. Multiply the difference between this actual change and Δx by the captured pre-update Jacobian J. This predicts the part of the next residual due solely to rounding the update. In correction four, 19 of 42 coordinate entries with nonzero corrections remain unchanged in binary64. In the momentum-definition and balance blocks, the prediction misses the observed residual by only 1.30e-9 and 3.36e-7 respectively, measured as infinity norm of discrepancy divided by infinity norm of observed residual in solver units. Across 16 corrections both ratios remain below 4.0e-7. The very large BDF derivative coefficient amplifies small storage errors.

| After correction | Weighted correction RMS | Worst backward ratio | Max active length error (m) | Max force component (N) | Max tangent torque norm (N m) |
|---|---:|---:|---:|---:|---:|
| 4 | 56.2223 | 0.0625 | 8.03e-17 | 2.04e-4 | 8.27e-6 |
| 5 | 55.0900 | 0.0625 | 8.99e-17 | 2.44e-3 | 9.89e-5 |

Force and torque are equation imbalances, not errors in individual joint reactions. The torque estimate uses half the tangent norm of each quaternion balance block times ML²/T². The force component scale is ML/T². Only the active constraints are in this dynamic system. Small backward error does not certify forward accuracy.

## Why step 20 stops

[DAECorrector::isConverged](../FreeCADMbD/DAECorrector.cpp#L140) skips the numerical-limit test when the correction norm falls below half its predecessor. Correction four drops from 272.442 to 56.2223 and the [iteration limit](../FreeCADMbD/NewtonRaphson.cpp#L85) then terminates the solve. The proposed retry falls below the minimum. The offline backward ratio divides each absolute residual by the solver's existing 8.0 ε componentwise bound, using the next iteration's unfactored Jacobian at the same state. A ratio at most 1.0 passes. The last forced iteration has no next snapshot.

- With more iterations allowed, correction five passes the existing backward test. The integration error is 0.3785917. Forcing 16 corrections gives fluctuating residuals and no correction RMS below 1.0.
- Checking the existing bound on correction four despite the rapid decline passes all 125 rows. The integration error is 0.3786664. The state and corrections match the original through correction four. The experiment stops after reporting the trial.
- Even correction one satisfies the backward bound offline. Avoid treating that bound alone as proof of a sufficiently accurate solution. A narrower follow-up is to test a final-iteration check against well-resolved and deliberately nonconvergent cases, retaining the independent integration test and monitoring physical residuals and reactions.

## Reproduction

The scripts reuse the earlier diagnostic generator, libraries, and Stage 9.5.5 momentum traces in build-vs. Only generated copies are instrumented. The baseline reproduces all prior Newton norms, trial records and accepted times. The independent partial-pivot solves of the recorded binary64 matrices with 256 and 384 fractional bits agree when converted to binary64 for every split contribution. The largest relative infinity-norm difference from production corrections is 9.05e-12 or less. This checks the linear solves, not a higher-precision nonlinear trajectory.

Run in an x64 Visual Studio developer PowerShell from the repository root. The builds used vcvars64.bat. The cases are baseline, extended limit, forced continuation and final-iteration check. Release ran first, then Debug. Both yielded byte-identical iteration CSVs and matching step 20 trial errors. No full regression suite or simulation past the diagnostic trial in the successful controls.

~~~powershell
node tests/treepuller_newton.mjs
foreach ($c in 'Release','Debug') {
    $flags = if ($c -eq 'Release') { '/MD','/O2','/DNDEBUG' } else { '/MDd','/Z7','/Od' }
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD build-vs\tree956.cpp "build-vs\FreeCADMbD\$c\FreeCADMbD.lib" "/Fobuild-vs\tree956$c.obj" "/Febuild-vs\tree956$c.exe"
    Push-Location build-vs
    foreach ($s in 0,16,-16,4) {
        & ".\tree956$c.exe" ../testapp/ASMT/TreePullerToDebug.asmt "tree956${c}_$s.tsv" $s momentum > "tree956${c}_$s.log"
    }
    Pop-Location
}
node tests/treepuller_newton_check.mjs
node tests/treepuller_newton_check.mjs Debug build-vs/debug-newton.csv
~~~
