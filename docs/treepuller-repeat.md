# Stage 9.5.9 — TreePuller convergence after input repair

Keep the production Newton criterion unchanged. The additional check recovered no model with standard automatic scaling. The only new completion required experimental momentum tolerances.

## Results

Counts cover 13 originals. Each arrow compares the baseline with the final-iteration experiment. Checks, passes and accepted steps count events across the candidate runs.

| Scaling | Completed | Completed within closure limits | Extra checks | Passed | Steps accepted through check |
|---|---:|---:|---:|---:|---:|
| Identity (I) | 12 → 12 | 10 → 10 | 3 | 3 | 3 |
| Automatic (A) | 1 → 1 | 1 → 1 | 120 | 83 | 40 |
| Automatic with experimental momentum tolerances (M) | 10 → 11 | 9 → 10 | 62 | 61 | 61 |

The [Stage 9.5.7 experiment](treepuller-final.md) allows the existing componentwise backward error test at 8.0 machine epsilons on the last correction even when the correction norm is falling rapidly. Remaining acceptance checks still apply. M divides absolute linear and angular momentum tolerances by ML/T and ML²/T respectively, using each corrected model's automatic baseline scales.

- Only TreePuller finished under A. Six stopped at the minimum step and six exhausted retries under each policy. Both repaired Gaussian inputs, TreePuller1152026 and TreePullerInitialVel, finished under I and M through 2.0 s with the baseline.
- Under M, TreePullerToDebug advanced from 19 accepted steps to 325 and finished at 1.95 s. Of these, 25 steps used the extra check. Peak gap was 9.62e-8 m and peak drive error was 1.80e-8 m. TreePullerToDebugXXX stopped under all three modes.
- Closure requires sampled joint gaps and drive errors below 1.0e-7 m and axis errors below 1.0e-10. These diagnostic limits exclude partial histories. TreePuller20260116 missed under I and M, and TreePullerToDebug missed under I. Closure alone cannot verify reactions. TreePuller20260116c under M met closure but differed from I by about 973.8 N at slider 1050.

## TreePuller2

The repaired model stopped before accepting a step under A. All nine extra checks failed. Under M both policies accepted one step and stopped at the minimum step. Discard the pre-repair M completion with a 2.34 m joint gap.

At the first sample, joint gaps were below 3.0e-16 m in all modes. Part origins nevertheless differed by up to 3.258 mm between I and A. Spring 1060 measured 65.0092 mm under I and 63.0986 mm under A and M. Its load magnitude rose from 13,821.84 N to 15,732.48 N. Reconstructing all three spring loads from marker separation, radial velocity and input parameters reproduced the reported magnitudes within 1.0e-8 N. The initial hinge 1020 reaction differed by 2,182.95 N.

Next isolate initial assembly. Test translation weight compensation by L² on the repaired model, compare physical poses, velocities and preloads, then replay integration from the same physical state. The initial differences alone cannot establish why integration stops.

## Verification and reproduction

[Run outcomes](treepuller-repeat.csv) cover 130 Release histories including converted I and A cases. All 34 selected original Debug runs matched Release termination, step counts and check counts. [Geometry](treepuller-repeat-geometry.csv) uses sampled poses and the corresponding identity baseline for differences where available. [All 52 format comparisons](treepuller-repeat-formats.csv) matched exactly by name, including partial histories. Binary histories matched 90 unchanged controls and 16 repaired controls. [Initial spring calculations](treepuller-repeat-springs.csv) use SI units.

All [72 analytical cases](treepuller-final-digits.csv) reproduced the prior results under each policy. 57 met the all-quantity screen, 11 missed and four stopped. No case used the extra check. The 18-case Debug subset matched per policy. The artificial two-correction stress test and full project suite were outside this repeat.

Use the Stage 9.5.7 diagnostic binaries and retained Stage 9.5.7 and tree958 controls. Start with a fresh build-vs/stage959 directory when inputs change because the runner caches results. From the repository root run the following in PowerShell.

~~~powershell
$root=(Get-Location).Path
$env:TREE_REPEAT='1'
node tests/treepuller_final_run.mjs Release
foreach($mode in 'A','M','I'){
    node tests/treepuller_final_run.mjs Debug "^original-.*-$mode-"
}
foreach($p in 'base','final'){
    if($p -eq 'final'){$env:TREE957_FINAL='1'}else{$env:TREE957_FINAL=$null}
    foreach($kind in 'digits','fresh'){
        $work="build-vs/stage959/$kind-$p"
        New-Item -ItemType Directory -Path $work -Force | Out-Null
        Push-Location $work
        if($kind -eq 'digits'){
            & "$root/build-vs/stage957/digitsRelease.exe" --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurvey*' > "../digits-$p.log"
        }else{
            & "$root/build-vs/stage957/fresh.exe" --gtest_also_run_disabled_tests '--gtest_filter=*DISABLED_DigitSurveyOscillators:*DISABLED_DigitSurveyCamSix' > "../fresh$p.log"
        }
        Pop-Location
    }
    node tests/accuracy_survey.mjs "build-vs/stage959/digits-$p.log" "build-vs/stage959/$p.csv"
}
$env:TREE957_FINAL=$null
node tests/treepuller_final_check.mjs
node tests/treepuller_repeat_formats.mjs
$env:TREE_REPEAT=$null
~~~
