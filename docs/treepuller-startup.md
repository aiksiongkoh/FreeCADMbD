# Stage 9.5.5 — TreePullerToDebug startup

[First-step trials](treepuller-startup.csv) · [Matched physical steps](treepuller-matched.csv) · [Input audit](treepuller-inputs.md)

The identity run accepted trial 2 and completed through 1.95 s. Automatic scaling exhausted 101 trials at 0.0 s. Momentum weights explain the difference in acceptance at the identity step size. At smaller steps the estimated error stops decreasing reliably. An experiment with equivalent physical momentum weights gets past startup but still fails later.

## Actual sequence

[First-step selection](../FreeCADMbD/BasicDAEIntegrator.cpp#L143) uses the larger of 1.0e-6 and the smaller of the output interval divided by 1000.0 and 0.5 divided by the weighted derivative norm. The derivative proposals were 1.29409e-11 and 6.20333e-13 in respective solver times. Both hit the initial floor. The floor does not constrain retries.

| Mode and trial | Physical step (s) | Newton corrections | Weighted integration error |
|---|---:|---:|---:|
| Identity 1 | 1.00000e-6 | 2 | 395.791 |
| Identity 2 | 3.55428e-8 | 2 | 0.522636 |
| Automatic 1 | 6.36620e-7 | 3 | 5412.13 |
| Automatic 2 | 6.11901e-9 | 2 | 10.7044 |
| Automatic 3 | 1.32247e-9 | 2 | 195.061 |

The [corrector](../FreeCADMbD/DAECorrector.cpp#L134) accepted automatic trials 2 and 3 by its componentwise backward-error test. Their last weighted correction norms were 392.174 and 3802.32. The integration error test then rejected both. Trials 4 through 7 hit the Newton iteration limit and quartered the step each time. Trial 8 encountered a singular matrix at 2.61544e-13 s. The [singular recovery](../FreeCADMbD/BasicDAEIntegrator.cpp#L193) sets h to four times a larger proposal, so the subsequent quartering restarts at 1.0e-5 s. Trials 9 through 16 then repeat exactly in step and outcome until the retry limit. Across all trials there were 27 integration error rejections, 62 iteration limits and 12 singularities. Failed correctors have blank errors in the CSV. The first-step path bypasses the [ordinary minimum check](../FreeCADMbD/DynIntegrator.cpp#L344).

## Matched steps and physical weights

The [state layout](../FreeCADMbD/DynIntegrator.cpp#L36) has 42 generalized momenta, 42 coordinates and 41 multipliers. The [integration norm](../FreeCADMbD/DAEIntegrator.cpp#L122) omits the multipliers. For each of the 84 retained components the denominator is 1.0e-8 times (1.0 + absolute state) in solver units. In SI this becomes 1.0e-8 times (component scale + absolute SI state). The relative term is unchanged. The absolute term depends on the chosen reference scale.

For L = 0.06763843180682387 m, T = 0.63661977236758138 s and M = 0.23136052266430820 kg, linear momentum uses ML/T = 0.02458118 kg m/s. Euler-parameter conjugate momentum uses ML²/T = 0.001662632 kg m²/s. Position uses L and quaternion components use 1.0. These are generalized momenta, not velocities.

At 3.55428417e-8 s, independently rescoring the same first-step estimates gives the following weighted RMS values.

| Computed state and estimate | Identity weights | Automatic weights |
|---|---:|---:|
| Identity | 0.522636 | 17.141961 |
| Automatic | 0.512989 | 16.974216 |

Each row changes the decision at 1.0 just by changing weights. The automatic contributions in quadrature are 10.9590 from linear momentum, 12.9625 from quaternion conjugate momentum, 2.49e-4 from position and 7.42e-5 from quaternion components. The CSV uses pX, pE, qX and qE in this order.

Each matched trial uses a fresh assembly and exits after its first trial, before the look-ahead check. The lowest automatic score among 15 sampled sizes was 6.69551 at 1.0e-8 s. At 1.0e-9 s it grew to 150.272. Both modes become sensitive at small steps. The behavior is consistent with amplification of finite precision by differentiation. This experiment does not isolate the source of that noise or rule out every possible acceptable step. Estimated local errors do not measure true solution error.

## Diagnostic controls

In the diagnostic executable only, divide the absolute integration tolerance by the component scale to reproduce identity physical weights. Leave relative tolerances, Newton tests, minimum step and initial step selection algorithm unchanged.

| Automatic control | First accepted error | Accepted steps | Last accepted internal time in seconds |
|---|---:|---:|---:|
| Momentum only | 0.531951 | 19 | 2.16700e-7 |
| All differential variables | 0.524398 | 22 | 2.25983e-7 |

Both stop on the ordinary minimum-step check following Newton iteration exhaustion. In the momentum control, step 20 has correction norms 39238.2, 915.002, 272.442 and 56.2223. The largest weighted corrections are at multiplier indices 86 and 88 (zero based). The proposed retry is 7.27638e-10 s, below 1.0e-9 s. Next inspect these multiplier equations and compare physical residuals and corrections with identity at matched history before considering a change to the accuracy contract. The controls are sensitivity experiments, not proposed production settings.

## Verification and reproduction

The [generator](../tests/treepuller_step.mjs) instruments copies in build-vs and links them ahead of the existing static library. The [checker](../tests/treepuller_step_check.mjs) uses the fixture scales from the previous survey. It checks the first-step quadratic Taylor remainder against y1 minus y0 minus h times the initial derivative, recomputes weighted norms and checks the repeating sequence. The trace uses trial time for physical step size because singular recovery overwrites h. Release and Debug startup and matched CSVs agreed byte for byte, as did the two control traces across configurations. The original baseline and sweep builds preceded addition of the optional control switch. No production or input edits. No full regression run.

Equivalent reproduction commands in an x64 Visual Studio developer PowerShell, using the final generator for all cases. The actual runs used vcvars64.bat, separate tree955ctrl executables for controls and redirected console logs in build-vs.

~~~powershell
node tests/treepuller_step.mjs
foreach ($c in 'Release','Debug') {
    $flags = if ($c -eq 'Release') { '/MD','/O2','/DNDEBUG' } else { '/MDd','/Z7','/Od' }
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD build-vs\tree955.cpp "build-vs\FreeCADMbD\$c\FreeCADMbD.lib" "/Fobuild-vs\tree955$c.obj" "/Febuild-vs\tree955$c.exe"
    Push-Location build-vs
    foreach ($m in 'I','A') {
        foreach ($f in '0','sweep','momentum','all') {
            $ctrl = $f -in 'momentum','all'
            if ($ctrl -and $m -eq 'I') { continue }
            $stem = if ($ctrl) { 'tree955ctrl' } else { 'tree955' }
            & ".\tree955$c.exe" ../testapp/ASMT/TreePullerToDebug.asmt "$stem$c$m$f.tsv" $m $f > "$stem$c$m$f.log"
        }
    }
    Pop-Location
}
node tests/treepuller_step_check.mjs
node tests/treepuller_step_check.mjs Debug build-vs/debug-tree955
~~~
