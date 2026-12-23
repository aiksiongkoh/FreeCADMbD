# TreePuller input repairs

[Per-run SI residuals](treepuller-repaired.csv) · [Before repair](treepuller-inputs.md) · [Fixture checks](../tests/treepuller_repaired_check.mjs)

Eight files were corrected in testapp/ASMT and its converted subdirectory. Each pair has identical parsed model data. The comparison baseline is commit fa3b2813b7187e45877c7b9eb639bd26e157010c. Earlier assembly, redundancy and final-iteration experiments describe those **pre-repair** files. Use that revision of the inputs when reproducing the negative cases.

## Decisions

- **TreePuller** had two reflections. Reverse part 4's local X basis, transform its center of mass, principal basis and marker coordinates with it, and keep the marker frames proper while preserving hinge axes. Reverse the sketch X and Z directions together because the extrusion extends equally in both directions. This preserves the world inertia tensor, joint points and axes. The historical Input column used the earlier forward-X pose with all three attachments at local X = 0.098 m. Shift its recorded origin by 0.196 m along that direction to compensate for the new −0.098 m offset. For the reflected solved samples, the first column reversal changes Bryant Z to atan2(sin Z, −cos Z). Preserve the other recorded output components. Historical results were not regenerated and still contain differences from current solver output, including reaction forces.
- **TreePuller2** now reverses the second principal axis of MassMarker_4, consistent with the separate mass reference marker. This leaves the physical inertia and the input assembly guesses unchanged. The previously measured automatic initial assembly gap of 0.103945 m is now 2.48e-16 m. The raw 0.072 m offset at joint 1090 remains an assembly guess.
- **TreePullerInitialVel** uses the two jaw joint frames 5_8 and 5_10 and six part poses and velocities from TreePuller1152026. That model has identical joint connectivity, drive and initial time. The original four velocity pairs in TreePullerInitialVelocities.docx did not give a consistent complete state. The document was left intact. Part masses, inertias, spring attachment markers, rest lengths and damping are unchanged. The new raw maximum gap is 1.93e-14 m and constrained speed residual is 7.08e-16 m/s. The geometry choice is based on the matching assembly, without independent CAD validation.
- **Both Gaussian models** use the supported power operator with the binary64 value of Euler's number. The analytical reference is 0.557 − 0.5 exp(−(t−1.0)²/0.18) m. The [parser probe](../tests/treepuller_gaussian.cpp) compared displacement and its first two symbolic derivatives with analytical values at 2001 equally spaced times from 0.0 to 2.0 s. Maximum absolute errors were 1.11e-16 m, 3.33e-16 m/s and 1.33e-15 m/s². Release and Debug agreed. The first probe used an unimplemented independent-variable initializer. The corrected probe uses SymTime.

## Verification

The existing production library ran all 16 Release cases without the experimental solver changes. Identity completed 201 scheduled samples per file. Automatic completed both TreePuller copies. Both TreePuller2 copies hit the retry limit, and both copies of each Gaussian model hit the minimum step. These six stops reproduced in Debug after assembly and before the first scheduled output beyond 0.0 s. No tolerance or step settings changed.

The checker evaluates all eight joints and the prescribed motion directly from output body states, including equations removed during assembly. At time zero the position, orientation, speed, axis-rate and drive residuals are below 1.0e-12 in their respective units. The completed trajectories were screened at 1.0e-7 m for joint and drive errors and 1.0e-10 for constrained axis dot products to detect gross loss of closure. The largest observed gap was 4.42e-8 m. These are diagnostic screens, not a guarantee of significant digits or reaction accuracy. The four strict indentation tests passed. The full regression suite was not run.

Commands from the repository root in a Visual Studio x64 developer PowerShell, with the existing libraries and Node 26. The runner isolates simulation working directories. The TreePuller Release pair and strict tests were repeated after adjusting the archived Input column.

~~~powershell
$d='build-vs/tree958'
New-Item -ItemType Directory -Force $d
foreach($c in 'Release','Debug'){
    $flags=if($c -eq 'Release'){'/MD','/O2','/DNDEBUG'}else{'/MDd','/Z7','/Od'}
    $lib="build-vs/FreeCADMbD/$c/FreeCADMbD.lib"
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD tests/asmt_survey.cpp "/Fo$d/survey$c.obj" "/Fe$d/survey$c.exe" $lib
    node tests/treepuller_repaired_run.mjs $c
    $law=if($c -eq 'Release'){'law'}else{'lawDebug'}
    cl /nologo /std:c++20 /EHsc @flags /I FreeCADMbD tests/treepuller_gaussian.cpp "/Fo$d/law.obj" "/Fe$d/$law.exe" $lib
    & "$d/$law.exe"
}
node tests/treepuller_repaired_run.mjs Release TreePuller
Push-Location $d
..\tests\Release\test_run.exe "--gtest_filter=FreeCADMbD.asmtStrictIndentation*"
Pop-Location
node tests/treepuller_inputs.mjs > build-vs/tree958/all.csv
node tests/treepuller_repaired_check.mjs
git diff --check -- testapp/ASMT/*TreePuller*
~~~
