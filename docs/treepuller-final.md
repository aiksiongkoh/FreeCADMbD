# Stage 9.5.7 — Final-iteration backward-error check

[TreePuller pairs](treepuller-final.csv) · [Trajectory checks](treepuller-final-geometry.csv) · [Standard benchmark pairs](treepuller-final-digits.csv) · [Two-correction stress test](treepuller-final-stress.csv)

**Keep this experimental.** With existing weights the extra check recovered no complete TreePuller run. Under the separate momentum-weight control it enabled one promising completion and one physically invalid completion. The standard analytical cases never invoked the extra check.

## Paired experiment

[DAECorrector](../FreeCADMbD/DAECorrector.cpp#L140) normally skips the componentwise residual test when successive weighted corrections decrease by more than half. In the candidate only, allow that test on the last permitted correction in this situation. Keep the ordinary convergence test, first-iteration and finiteness guards, refreshed Jacobian, per-row bound, step retries, integration error and look-ahead tests. The baseline counts the same opportunities without applying the extra test. Both use one executable per configuration. No solver or fixture source changed.

| 13 original inputs | Baseline completions | Candidate completions | Extra checks | Passed bound | Accepted steps via extra check |
|---|---:|---:|---:|---:|---:|
| I, identity | 10 | 10 | 3 | 3 | 3 |
| A, automatic | 1 | 1 | 102 | 74 | 31 |
| M, automatic with diagnostic momentum weights | 8 | 10 | 62 | 62 | 62 |

Two files per row stop parsing exp before integration. The converted copies matched the original I and A outcomes, accepted step counts and probe counts. The 65 pairs comprise 130 Release runs. Every already-completing I and A pair had byte-identical output histories. No completed run became a stop. A passing residual check can still lead to a rejected trial. For example, 14 additional passes in automatic TreePullerToDebugXXX yielded zero accepted steps. TreePuller-Handle advanced from 21 to 266 accepted steps but still stopped at the step minimum.

M divides only the first 42 absolute integration tolerances by ML/T for linear momentum or ML²/T for quaternion conjugate momentum, using each fixture's Stage 9.5.1 scales. These fixed indices are specific to the six-body models. The M comparison does not establish that this weighting is desirable.

- **TreePullerToDebug** stopped after 19 accepted M steps without the change. With the change it accepted 325 steps, 25 via the extra check. The first was step 5, so the history at step 20 differs from the [isolated replay](treepuller-newton.md). All 196 scheduled samples through 1.95 s were checked. Peak joint gap was 9.62e-8 m and peak drive displacement error was 1.80e-8 m. Maximum part-origin position and connector force differences from identity were 1.79e-7 m and 0.236 N. Identity is a comparison run, not ground truth.
- **TreePuller2** completed 6613 M steps but failed geometric verification. At 0.0 s the joint gap was already 0.103945 m, matching the [known assembly problem](treepuller-assembly.md). The first extra check was at step 23. The maximum gap reached 2.343405 m at 0.72 s. Reject this trajectory. The initial defect predates the policy change.
- **TreePullerToDebugX** completed in both M runs. The change reduced accepted steps from 96 to 80. Both runs differ from identity by up to 2.09e-4 m and 48.33 m/s² despite small joint residuals. The difference from identity was already present in the baseline.

The [geometry checker](../tests/treepuller_inputs.mjs) composes original joint markers with exported SI part poses and rates, evaluates constrained directions and the signed sinusoidal drive at each output time, and includes removed joint equations. Geometry CSV differences are peak Euclidean differences from the same fixture's identity baseline, over bodies or connectors at corresponding times. They do not cover unsampled internal states.

## Analytical evidence

All 72 paired records match the [existing analytical survey](accuracy-survey.csv) at its recorded precision. Across nine benchmarks, two modes and 3–6 requested digits, 57 met the all-quantities screen, 11 missed at least one quantity and four stopped. The stops were spring-damper and cam follower at six digits in both modes. The screen compares each peak absolute SI error divided by its characteristic scale with 10 to the power of minus the requested digits. It is a diagnostic, not a promise of equal digits for all derivatives. Some tests are static or kinematic.

No ordinary analytical run reached the new branch. To exercise it, separately cap the corrector at two iterations in **both** arms for the 16 pendulum and spring-damper cases. This is a stress test only.

- Six-digit automatic pendulum stopped with the reduced cap alone. The extra test enabled ten accepted steps and completion. The peak normalized acceleration error was 1.446e-6, above the 1.0e-6 screen. The ordinary four-correction case gave 8.774e-7. These runs have different iteration budgets, so this comparison cannot attribute the difference solely to the check.
- Five-digit identity spring-damper used the new check once. Its peak normalized error changed from 6.732e-6 to 6.297e-6. The six-digit spring-damper still stopped in both modes.

The next useful experiment is an analytical case that reaches the new branch at the normal iteration limit, using a controlled increase in stiffness or mass ratio. Check physical force and acceleration errors before considering production adoption. Independently require complete joint closure before accepting TreePuller2.

## Reproduction

[Generator](../tests/treepuller_final.mjs) · [Runner](../tests/treepuller_final_run.mjs) · [Checker](../tests/treepuller_final_check.mjs)

Run from the repository root with Node 26 and Visual Studio 18 x64 developer PowerShell. Commands below consolidate the successful compiler and runner calls. They use existing static libraries, current Release test objects and the previous build-vs/stage951 metadata. The initial link needed explicit console and main flags. Older Debug test objects raised an access violation before observations. A fresh compilation of the relevant Debug tests resolved it. Failed logs were retained. The first TreePuller2 M candidate timed out at 120 s and was repeated with an extended limit. All 41 targeted Debug runs matched Release on outcome, step and probe counts, including every stopped original case. Converted copies and the long successful TreePuller2 M candidate were Release only. Debug also reproduced the 18 selected standard analytical records and all 16 stress records for each arm. The independent input checker reproduced its Stage 9.5.4 CSV after adding time-dependent checks. The full regression suite was not run.

~~~powershell
node tests/treepuller_final.mjs
$d='build-vs/stage957'
foreach ($c in 'Release','Debug') {
    $flags=if ($c -eq 'Release') { '/MD','/O2','/DNDEBUG' } else { '/MDd','/Z7','/Od' }
    $lib="build-vs/FreeCADMbD/$c/FreeCADMbD.lib"
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD /c "$d/check.cpp" "/Fo$d/check$c.obj"
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD tests/asmt_survey.cpp "/Fo$d/survey$c.obj" "/Fe$d/tree$c.exe" "$d/check$c.obj" $lib
    $gtest=@("build-vs/lib/$c/gtest_main.lib","build-vs/lib/$c/gtest.lib")
    if ($c -eq 'Release') {
        $fixture="build-vs/tests/test_run.dir/Release/characteristic_dimensions_test.obj"
        link /nologo /subsystem:console /include:main "$d/check$c.obj" build-vs/tests/test_run.dir/Release/contact_test.obj $fixture $lib @gtest "/out:$d/digitsRelease.exe"
        node tests/treepuller_final_run.mjs Release
    } else {
        $root=(Get-Location).Path.Replace('\','/')
        @("#define TEST_DATA_PATH `"$root/testapp`"",'#define _USE_MATH_DEFINES','#include "../../tests/characteristic_dimensions_test.cpp"') | Set-Content "$d/fresh.cpp"
        $fixture="$d/fresh.obj"
        cl /nologo /bigobj /EHsc /std:c++20 @flags /I FreeCADMbD /I tests /I build-vs/_deps/googletest-src/googletest/include /I build-vs/_deps/googletest-src/googlemock/include /c "$d/fresh.cpp" "/Fo$fixture"
        link /nologo /subsystem:console /include:main $fixture "$d/check$c.obj" $lib @gtest "/out:$d/fresh.exe"
        node tests/treepuller_final_run.mjs Debug '^original-(?!TreePuller2-M-final)'
    }
    $stress=if ($c -eq 'Release') {'stress'} else {'stressDebug'}
    (Get-Content "$d/check.cpp" -Raw).Replace('iterMax = daeSystem->iterMax();','iterMax = 2;') | Set-Content "$d/stress.cpp"
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD /c "$d/stress.cpp" "/Fo$d/$stress.obj"
    link /nologo /subsystem:console /include:main "$d/$stress.obj" $fixture $lib @gtest "/out:$d/$stress.exe"
    Push-Location $d
    foreach ($p in 'base','final') {
        if ($p -eq 'final') { $env:TREE957_FINAL='1' } else { $env:TREE957_FINAL=$null }
        if ($c -eq 'Release') {
            .\digitsRelease.exe --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurvey*' > "digitsRelease$p.log"
        } else {
            .\fresh.exe --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurveyOscillators:*DISABLED_DigitSurveyCamSix' > "fresh$p.log"
        }
        & ".\$stress.exe" --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurveyOscillators' > "$stress$p.log"
    }
    $env:TREE957_FINAL=$null
    Pop-Location
}
foreach ($p in 'base','final') { node tests/accuracy_survey.mjs "$d/digitsRelease$p.log" "$d/$p.csv" }
node tests/treepuller_final_check.mjs
~~~
