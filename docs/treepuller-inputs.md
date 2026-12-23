# TreePuller input audit

[Per-file results](treepuller-inputs.csv) · [Diagnostic](../tests/treepuller_inputs.mjs) · [Previous simulation survey](asmt-scaling-survey.csv)

All 13 original files and 13 converted files were read independently. Each converted model exactly matches its original for the parsed physical fields, keyed by object name. This covers body poses and velocities, principal poses, masses and moments, composed marker transforms, joint types and endpoints, drive targets and expressions, spring endpoints and tension expressions, gravity and six simulation settings. File order, notes, graphics, density, and saved histories are outside that comparison.

## Findings

- [TreePuller2](../testapp/ASMT/TreePuller2.asmt#L533) has a reflected principal frame on part 4. Its determinant is −1.0 and the part frame has determinant +1.0. [ASMTPart::qEp](../FreeCADMbD/ASMTPart.cpp#L189) passes their product to quaternion conversion, which cannot represent this reflection. The raw 0.072000 m spherical joint 1090 gap and 0.072007 m drive mismatch are distinct from the later failure. The identity assembly closes the joints. Automatic assembly leaves gaps at 1010, 1020 and 1040, with maximum gap 0.103945 m and maximum joint speed residual 0.101439 m/s. See the [earlier isolation experiment](treepuller-assembly.md).
- [TreePuller](../testapp/ASMT/TreePuller.asmt#L619) has **two** reflections on part 4, the part frame and [principal frame](../testapp/ASMT/TreePuller.asmt#L657). Both determinants are approximately −1.0, so their product is proper. Changing only one would break that property. Check the intended local coordinate system and dependent marker and geometry coordinates together. Both runs close the joints at the initial sample.
- [TreePullerInitialVel](../testapp/ASMT/TreePullerInitialVel.asmt#L435) has a 0.030127 m hinge 1040 gap and a 0.701325 slider 1050 axis dot-product residual. Replacing only jaw markers 5_8 and 5_10 in memory with their TreePullerToDebug counterparts reduces the maximum joint gap to 7.36e-8 m and axis residual to 4.11e-7. This isolates a geometry discrepancy without establishing which CAD revision was intended. The base, connector, handle and jaw velocity pairs match TreePullerInitialVelocities.docx numerically. Parts 7 and 8 start at rest. The joint 1070 speed residual remains 0.024848 m/s and the drive speed mismatch remains 0.021477 m/s. Verify the complete six-part state against the same motion and geometry revision.
- TreePullerInitialVel and TreePuller1152026 use exp. [Smalltalk](../smalltalk/xMath.st#L5081) recognizes it. The [C++ parser](../FreeCADMbD/SymbolicParser.cpp#L399) lacks that entry and both survey modes reject the expression. TreePuller1152026 satisfies the independent Gaussian drive check within 6.67e-15 m and 1.43e-16 m/s.
- TreePuller-Handle and TreePullerToDebugXXX each start about 1.571 m/s away from commanded speed. TreePullerToDebugX and XX start about 0.007854 m and 0.0007854 m away from commanded displacement. TreePuller20260116 and its a variant also require drive adjustment. These can be assembly guesses. Their recorded initial outputs satisfy the drive within 1.0e-9 m and 1.0e-9 m/s.
- **TreePullerToDebug** is the preferred control for the next investigation. It starts with joint and drive position and speed residuals below 1.0e-13 in their respective SI units, uses one sinusoidal drive and has proper frames. TreePuller20260116b also starts consistently but uses two drives. Both complete with identity units and stop with automatic scaling after a consistent initial sample. Trace the first attempted integration step in TreePullerToDebug before changing tolerances or editing fixtures.

## Method and limits

Run from the repository root in PowerShell.

~~~powershell
node tests/treepuller_inputs.mjs | Set-Content docs/treepuller-inputs.csv -Encoding ascii
~~~

The raw audit requires only Node and the fixtures. The I and A columns use existing Stage 9.5.1 identity and automatic Release or partial binary records under build-vs/stage951 at 0.0 s. Missing records give blank fields. No solver rerun was performed. Diagnostics for reflected frames and the jaw experiment go to stderr.

Every input RotationMatrix was screened for row orthogonality and determinant +1.0 with a diagnostic threshold of 1.0e-8. The largest orthogonality deviation was 5.98e-9 in TreePuller20260116c. The only handedness exceptions are listed above and repeated in converted copies. Each file has six positive masses with positive principal moments satisfying the inertia triangle inequalities, eight resolved joints and three springs with distinct bodies, nonzero separation, positive stiffness and rest length and nonnegative damping. Schedule ranges are consistent. These checks cannot establish CAD dimensions, loading intent or physical validity.

Gap is the largest joint translation residual norm, using only constrained transverse components for sliders and cylindrical joints. Axis is the maximum absolute constrained axis dot product. Speed and axis rate differentiate those equations including moving axes. Drive columns separately compare signed axial displacement and its derivative with the analytical law at 0.0 s and report maximum absolute errors. Gap lists show joint suffixes above 1.0e-8 m. These screens do not define solver acceptance tolerances. They do not test accelerations, reaction forces or integration accuracy.
