# Stage 9.5.2 — TreePuller2 position assembly

**The automatic run accepted an assembly with open joints.** This happened before velocity assembly or integration. The file contains a left-handed principal frame. Both modes start from the same distorted geometry, then make different constraint removal decisions. Correcting the frame in memory exposed a separate dependence of position assembly on the length scale.

[Assembly attempts](treepuller-attempts.csv) · [Independent joint checks](treepuller-joints.csv) · [Pose comparisons](treepuller-poses.csv)

## Input and conversion

[MassMarker_4](../testapp/ASMT/TreePuller2.asmt#L530) has determinant −1.0. Its largest absolute entry of RᵀR − I is 4.44e-16. An orthogonality check alone would accept this reflection. Among the top-level TreePuller ASMT files the only other negative principal-frame determinant was MassMarker_4 in TreePuller.asmt.

[ASMTPart::qEp](../FreeCADMbD/ASMTPart.cpp#L189) multiplies the part orientation by its principal-frame orientation and converts the product to Euler parameters. A unit quaternion represents a proper rotation with determinant +1.0. [The conversion check](../FreeCADMbD/FullMatrix.h#L1179) checks shape and finite values. It does not establish handedness. Recovering the part frame with the original transposed principal frame yields determinant −1.0 again. The part 4 origin shifts 0.829921 m between the file and the first recovered SI pose. This occurs in both modes.

An independent calculation composed the file's reference points, marker transforms and part poses. Spherical joint 1100 had a gap of 2.29e-13 m in the file and 1.076591 m at solver input. Hinge 1020 went from 1.63e-14 m to 0.927430 m. The raw model also needs legitimate assembly motion. Spherical joint 1090 and driven slider 1110 start about 0.072 m away from their specified geometry. The script uses the prescribed 0.557 m displacement at 0.0 s.

## First divergence

Automatic scales were L = 0.06717794764853058 m, T = 0.6366197723675814 s and M = 0.22647353343102902 kg. The diagnostic traced six parts, 42 generalized coordinates and 43 original constraint equations. It compared SI translations and dimensionless quaternion components. For length constraints it multiplied residuals by L. The Jacobian also divides translation columns by L to express the same physical perturbations.

- The two starting coordinate arrays matched exactly after conversion. Maximum initial constraint and constraint-Jacobian entry differences were 1.11e-16 and 4.44e-16 respectively. The maximum raw diagonal weight difference was 1.16e-10 on weights up to 1.001e6.
- Both modes first removed original equation rows 82 and 83. With 41 active constraints the largest first translation corrections were 40.713054 m and 40.713059 m. The maximum component difference was 4.83e-6 m. The largest raw quaternion correction component exceeded 34.3. These are Newton corrections, not physical angular excursions.
- On the second correction the largest translation component exceeded 2199.8 m in both modes. The maximum translation component difference grew to 0.0321145 m. The next singular solve left 28 active rows in identity and 19 in automatic. The two paths now solved different reduced systems.
- The identity run ended with 40 active equations. Automatic ended with 26. Both reduced systems had maximum length residuals below 2.4e-16 m. The position-only traces reproduced the Stage 9.5.1 initial part positions and matrices exactly in both modes.

[PosICNewtonRaphson](../FreeCADMbD/PosICNewtonRaphson.cpp) removes rows after a singular solve, resets the coordinates and retries. [SystemSolver::needToRedoPosIC](../FreeCADMbD/SystemSolver.cpp#L275) decides whether to reactivate the removed equations and solve again. In automatic mode the last two passes dropped 17 equations each, but the sets differed. The older set included rows 59, 64, 69 and 70. The final set instead included 54, 56, 63 and 65. The equal-count branch stopped further passes. Equal counts do not establish redundancy. Identity ended with the same three removed rows on consecutive passes.

## Full constraint check

After saving each solved pose, the probe reactivated every removed equation and refreshed the residuals without another Newton correction. The independent marker calculation used the stored SI pose directly.

| Maximum absolute residual | Identity | Automatic |
| --- | ---: | ---: |
| Active length component, m | 5.55e-17 | 2.35e-16 |
| All original length components, m | 5.55e-17 | 0.103945 |
| All original dimensionless equations | 5.59e-14 | 0.851057 |

The independent calculation confirmed a 0.103945 m separation at hinge 1020 and a forbidden axis dot product of magnitude 0.851057 at hinge 1040. The reported pose differences of 0.195698 m and 1.306915 rad describe disagreement between the runs. Neither original run can establish a physically correct part 4 orientation because of the reflection. The relative orientation comparison cancels the common reflection.

## Controlled experiments

On the original file, prescribing only the automatic length scale stopped after 101 position iterations. Prescribing only the automatic mass and time scales satisfied all equations but changed the position by up to 0.014103 m relative to identity. Compensating translation weights on the malformed input also stopped after 101 iterations. Applying the reverse weight change in identity reached the solver's "Should not reach here." diagnostic. These tests do not isolate one cause on the malformed model.

For a cleaner comparison the probe reversed each principal axis of MassMarker_4 separately in fresh in-memory copies. Multiplying a column by −1.0 preserves the inertia tensor R diag(J) Rᵀ and leaves the center of mass unchanged. Each choice yielded a proper frame. All 43 equations then satisfied maximum residuals below 1.0e-12 in both modes, including the diagnostic weight variants. The largest first translation correction fell to about 0.144 m.

[Part::fillqsuWeights](../FreeCADMbD/Part.cpp#L351) uses mass and inertia ratios. [AnyPosICNewtonRaphson](../FreeCADMbD/AnyPosICNewtonRaphson.cpp) applies the weights to changes from the starting coordinates. With x* = x/L, the translation term w Δx*² equals (w/L²) Δx². The quaternion term is unchanged by the coordinate scaling. For this model the effective translation weight in SI increases by a factor of 221.588153. With 40 active constraints on 42 coordinates, valid assemblies can differ.

The diagnostic multiplied only the translation diagonal by L² = 0.004512876650268715 in solver coordinates to preserve the identity-mode objective numerically. This is a comparison against the existing SI convention, not a general recommendation for the preferred physical objective.

| Sign reversal | Stock maximum difference, m | Stock maximum difference, rad | Compensated difference, m | Compensated difference, rad |
| --- | ---: | ---: | ---: | ---: |
| First column | 0.003010 | 0.014901 | 2.24e-16 | 8.05e-16 |
| Second column | 0.003258 | 0.016122 | 2.41e-14 | 4.34e-14 |
| Third column | 0.003253 | 0.016095 | 2.41e-14 | 4.33e-14 |

Each comparison uses identity with the same column reversed. The probe did not change velocity weights, tolerances or the integrator. With stock weights, all three corrected identity simulations completed 2.0 s. The three corrected automatic simulations still stopped on their first step. Their initial poses exactly matched the corresponding position-only probes. The weight-compensated variants were tested through position assembly only.

## Recommended sequence

1. Require a valid rotation for a principal frame before quaternion conversion. Report the part and marker. Decide explicitly whether to reject a reflection or provide a documented import repair for principal axes.
2. Require the complete original equation set to be satisfied before accepting position assembly. Checking only the retained rows or comparing the number removed can hide large violations. Test on a valid input as well as this negative fixture.
3. Specify which physical configuration the weighted assembly should select when there is freedom. Verify the metric independently on a small underconstrained mechanism before changing the default.
4. Investigate first-step failures from verified initial states separately. This study does not attribute the other TreePuller failures to a reflected frame.

## Reproduction and verification

The standalone [probe](../tests/treepuller_assembly.cpp) subclasses the existing position solver to record its public lifecycle. The [analysis script](../tests/treepuller_trace.mjs) is specific to this fixture. It reconstructs marker geometry, records SI comparisons and checks the original Stage 9.5.1 histories when available. Rows use the initial zero-based equation numbers within each case. Attempt numbers count solver initializations, including retries after singularity. A zero correction count means the solve stopped before applying a correction. In the CSV, flip0 through flip2 are principal column indices, I denotes identity, A automatic and C compensated automatic.

Commands below use the existing libraries in a Visual Studio x64 developer shell. Solver stops were recorded as experimental outcomes. Release and Debug produced byte-identical copies of all three summary CSVs. The three failed automatic dynamic controls reproduced in Debug. No production sources or ASMT inputs changed. The full GoogleTest suite was not rerun.

```bat
cl /nologo /std:c++20 /EHsc /MD /O2 /DNDEBUG /I FreeCADMbD tests\treepuller_assembly.cpp build-vs\FreeCADMbD\Release\FreeCADMbD.lib /Fobuild-vs\tree952Release.obj /Febuild-vs\tree952Release.exe
build-vs\tree952Release.exe testapp/ASMT/TreePuller2.asmt build-vs/tree952-Release-ic.tsv
build-vs\tree952Release.exe testapp/ASMT/TreePuller2.asmt build-vs/tree952-Release-dyn.tsv dynamic
node tests/treepuller_trace.mjs build-vs/tree952-Release-ic.tsv docs/treepuller build-vs/tree952-Release-dyn.tsv
cl /nologo /std:c++20 /EHsc /MDd /Z7 /Od /I FreeCADMbD tests\treepuller_assembly.cpp build-vs\FreeCADMbD\Debug\FreeCADMbD.lib /Fobuild-vs\tree952Debug.obj /Febuild-vs\tree952Debug.exe
build-vs\tree952Debug.exe testapp/ASMT/TreePuller2.asmt build-vs/tree952-Debug-ic.tsv
build-vs\tree952Debug.exe testapp/ASMT/TreePuller2.asmt build-vs/tree952-Debug-dyn.tsv automatic
node tests/treepuller_trace.mjs build-vs/tree952-Debug-ic.tsv build-vs/debug-treepuller build-vs/tree952-Debug-dyn.tsv
```
