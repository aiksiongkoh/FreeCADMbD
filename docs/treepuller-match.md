# Stage 9.5.10 — TreePuller2 at matched initial conditions

**Matching the initial assembly is necessary for a meaningful trajectory comparison. It did not by itself recover automatic integration.** Replaying the identity state with experimental momentum tolerances completed 2.0 s. Replaying the automatic state under identity scaling also completed. The automatic starting configuration is therefore integrable in at least one mode.

[Runs and SI differences](treepuller-match.csv) · [First-trial error contributions](treepuller-match-trial.csv) · [Resultants on each part](treepuller-match-balance.csv)

## Position assembly

[Part::fillqsuWeights](../FreeCADMbD/Part.cpp#L351) uses mass divided by maximum mass for translation and principal inertia divided by maximum inertia for the first three Euler parameters. Both ratios survive a uniform change of units. The fourth parameter receives the minimum weight. [AnyPosICNewtonRaphson](../FreeCADMbD/AnyPosICNewtonRaphson.cpp) multiplies displacement from the initial coordinates by these diagonal weights in the stationarity equations.

For a translation x and solver coordinate x* = x/L, the quadratic contribution w(Δx*)² equals w(Δx)²/L². Preserving the SI assembly objective requires multiplying the translation diagonal by (L / 1.0 m)². Quaternion coordinates are dimensionless. With L = 0.06717794764853058 m, unmodified automatic scaling gives translation about 221.6 times its SI weight relative to rotation. This experiment only tests the position weights on six rigid parts. Velocity assembly has separate mass and inertia weights with a small regularization term. It was left unchanged.

The original 3.258 mm maximum part-origin difference fell to 2.415e-14 m with compensation. The maximum initial rotation matrix entry, linear velocity and angular velocity differences were 4.34e-14, 1.08e-12 m/s and 9.08e-11 rad/s. Spring 1060 returned from 15,732.48 N to 13,821.84 N. Applying the inverse factor in identity mode reproduced the automatic positions within 2.47e-14 m.

## Paired runs

Each row uses the corrected original TreePuller2.asmt with the standard Newton acceptance criterion. M divides the absolute integration tolerances of the two momentum groups by ML/T and ML²/T in SI numerical units. This is an experimental comparison with identity's physical error weights. The solver's internal tolerances are dimensionless. The experiment supplies no general requirement to rescale all tolerances.

| ID | Scaling and assembly | Accepted steps | Outcome |
|---|---|---:|---|
| I | Identity | 1346 | Complete |
| A | Automatic | 0 | Retry limit |
| M | Automatic with momentum control | 1 | Minimum step |
| C | Automatic with L² position compensation | 0 | Retry limit |
| CM | C with momentum control | 1382 | Complete |
| R | Identity with inverse compensation | 1368 | Complete |
| IA | Automatic replay of I | 0 | Retry limit |
| IM | Automatic replay of I with momentum control | 1374 | Complete |
| AI | Identity replay of A | 1396 | Complete |
| CI | C replay of I | 0 | Retry limit |
| AC | A replay of C | 0 | Retry limit |

For replay, the diagnostic exports all 42 generalized coordinates and 42 rates in physical units after velocity assembly. It restores them in the target units, refreshes the kinematics and solves for accelerations and multipliers in the target system. Each target retains its selected constraints. IA reproduced I to 2.80e-17 m in position, 1.39e-17 m/s in velocity and 6.63e-12 N in load. AI reproduced A within 5.69e-11 N in load.

The [geometry checker](../tests/treepuller_match_check.mjs) reconstructed all joint and drive equations at the exported times. All five completions had 201 samples through 2.0 s. The largest completed-run gap was 1.18e-10 m or less. Partial runs supplied only the initial sample. Differences against partial references cover that sample only. Relative to I, the IM peak differences over all samples were 6.97e-8 m, 4.70e-5 m/s, 0.209 m/s² and 0.0479 N. These are comparisons between numerical solutions, not accuracy guarantees.

## What changed during integration

[DAEIntegrator](../FreeCADMbD/DAEIntegrator.cpp) initializes the differential variables with one absolute tolerance. [BasicDAEIntegrator](../FreeCADMbD/BasicDAEIntegrator.cpp#L253) evaluates the weighted RMS norm using relative tolerance times state magnitude plus absolute tolerance. At the same physical state and trial step the automatic runs produced exactly equal corrected state values and estimated local errors before weighting. The [isolated trial probe](../tests/treepuller_match_trial.mjs) verified that equality and recomputed the norm from individual terms.

| Physical trial step (s) | Identity | Automatic | Automatic with momentum control |
|---|---:|---:|---:|
| 1.0e-6 | 5.79723 | 377.489 | 5.80424 |
| 6.36620e-7 | 2.34845 | 144.953 | 2.34835 |
| 2.93754e-7 | 0.49604 | 29.3052 | 0.49886 |
| 3.73897e-8 | 0.33166 | Corrector failed | Corrector failed |

The weighted error limit is 1.0. At 2.93754e-7 s, the automatic linear and quaternion momentum contributions were 18.034 and 23.099 in quadrature. Translation and quaternion contributions were just 0.02454 and 0.00771. In the unforced IA run, the first score of 144.953 reduced the next trial to 3.73897e-8 s where the corrector hit its iteration limit. IM instead reached 2.93754e-7 s and accepted it. M started from a different state and exhausted its minimum step on the second step. The momentum control changes the adaptive path. It does not directly fix corrector convergence at the smaller trial.

## Why individual reactions differ

The final removal logs for I and A identify one direction-cosine equation on hinge 1030 and two on slider 1050. C instead removes one each on hinges 1020 and 1030 and slider 1050. CI and IA use the same automatic units and identical replayed coordinates and rates with these different selections. Individual reaction forces differ by up to 1,074.55 N relative to I even though the preloads agree.

For each connector, the check translates its exported I-marker torque to the world origin by adding rI × F, then assigns the opposite wrench to J. For CI versus IA, the maximum differences in summed joint and drive loads on any part were 5.90e-10 N and 5.11e-10 N·m. This supports redistribution of internal reactions in the redundant loop. It does not validate any individual bearing load.

## Recommendation

Keep the production criterion and tolerances unchanged. Next test the L² position correction independently across the corrected collection. Compare initial poses, spring loads, removed equations and per-part resultant forces and moments before deciding whether to adopt it. Treat the momentum error weights as a separate accuracy-policy decision.

## Reproduction

Use the existing [Stage 9.5.7](treepuller-final.md) survey and check objects and [Stage 9.5.9](treepuller-repeat.md) baseline histories. From a Visual Studio x64 developer PowerShell at the repository root run the following. The generated C++ files are confined to the build directory. The standalone probes assume the TreePuller2 coordinate ordering.

~~~powershell
node tests/treepuller_match.mjs
node tests/treepuller_match_trial.mjs generate
$d='build-vs/stage9510'
$b='build-vs/stage957'
foreach ($c in 'Release','Debug') {
    $flags=if ($c -eq 'Release') { '/MD','/O2','/DNDEBUG' } else { '/MDd','/Z7','/Od' }
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD /c "$d/SystemSolver.cpp" "/Fo$d/system$c.obj"
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD /c "$d/AnyPosICNewtonRaphson.cpp" "/Fo$d/pos$c.obj"
    link /nologo "/out:$d/tree$c.exe" "$d/system$c.obj" "$d/pos$c.obj" "$b/survey$c.obj" "$b/check$c.obj" "build-vs/FreeCADMbD/$c/FreeCADMbD.lib"
    node tests/treepuller_match_run.mjs $c
}
cl /nologo /std:c++20 /EHsc /MD /O2 /DNDEBUG /I FreeCADMbD "$d/trial.cpp" "/Fo$d/trial.obj" "/Fe$d/trial.exe" "$d/systemRelease.obj" "$d/posRelease.obj" "$b/surveyRelease.obj" build-vs/FreeCADMbD/Release/FreeCADMbD.lib
node tests/treepuller_match_trial.mjs
node tests/treepuller_match_check.mjs --debug
~~~

The Release I, A and M histories reproduced the previous binary controls exactly. All nine Debug repeats matched Release termination, accepted step counts and binary output histories. CI, AC and the 12 forced trials were Release only. No production source or input files were edited. The full project suite was outside this investigation.
