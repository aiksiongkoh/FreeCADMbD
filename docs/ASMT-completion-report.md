# ASMT completion report for 19 previously incomplete cases

**Closed at `b9c4803`.** Fifteen of the 19 surveyed paths now run directly.
Four legacy files still stop during loading or setup. Each has a tested
replacement below. No case still requires an integration fix to reach its
scheduled end time. Solver tolerances were unchanged.

The [earlier survey](MbDVerification.md#earlier-independent-checks-and-limits)
completed 208 of 229 file and analysis pairs. The two empty assemblies
[were handled separately](MbDVerification.md#empty-assembly-follow-up).
This investigation followed the remaining 19 dynamic cases, comprising
11 files in `testapp/ASMT` and eight in its `converted` directory. The
full 229-case collection was not rerun.

## Which file to run

### Four legacy inputs with replacements

| Legacy file | Reason it still stops | Working input | End time | Outputs |
| --- | --- | --- | ---: | ---: |
| [00camrocker.asmt](../testapp/ASMT/00camrocker.asmt) | Unsupported `CurveCurveContact` joint | [converted/00camrocker.asmt](../testapp/ASMT/converted/00camrocker.asmt) | 1 s | 101 |
| [camfollower.asmt](../testapp/ASMT/camfollower.asmt) | Unsupported `CurveCurveContact` joint | [camfollower_spline.asmt](../testapp/ASMT/camfollower_spline.asmt) | 4 s | 101 |
| [CompoundPendulum.asmt](../testapp/ASMT/CompoundPendulum.asmt) | MotionSim Workbench preamble fails the ASMT signature check | [converted/CompoundPendulum.asmt](../testapp/ASMT/converted/CompoundPendulum.asmt) | 0.756 s | 2,521 |
| [mateproblembobcat.asmt](../testapp/ASMT/mateproblembobcat.asmt) | Missing offsets leave a 190.5 mm gap at a fixed joint that requires zero | [converted/mateproblembobcat.asmt](../testapp/ASMT/converted/mateproblembobcat.asmt) | 1 s | 101 |

The converted Bobcat also belonged to the original 19. It counts once
among the 15 direct completions. There are **18 distinct working files**
for the 19 cases. Outputs include time zero and exclude the unsolved input row.

### Fifteen direct completions

Each link below is a separate surveyed path. The schedule applies to each
linked file in the row.

| Model | Primary file | Converted file | End time | Outputs |
| --- | --- | --- | ---: | ---: |
| Fourbot | [00fourbot](../testapp/ASMT/00fourbot.asmt) | [converted/00fourbot](../testapp/ASMT/converted/00fourbot.asmt) | 36 s | 361 |
| Fourbot | [00fourbotcpp](../testapp/ASMT/00fourbotcpp.asmt) | [converted/00fourbotcpp](../testapp/ASMT/converted/00fourbotcpp.asmt) | 36 s | 361 |
| Fourbot | [fourbot](../testapp/ASMT/fourbot.asmt) | [converted/fourbot](../testapp/ASMT/converted/fourbot.asmt) | 36 s | 361 |
| Fourbot | [fourbotcpp](../testapp/ASMT/fourbotcpp.asmt) | [converted/fourbotcpp](../testapp/ASMT/converted/fourbotcpp.asmt) | 36 s | 361 |
| Fixed planar joints | [fixplnplnpln](../testapp/ASMT/fixplnplnpln.asmt) | [converted/fixplnplnpln](../testapp/ASMT/converted/fixplnplnpln.asmt) | 1 s | 101 |
| Fixed planar joints | [fixplnplnplnNoOffset](../testapp/ASMT/fixplnplnplnNoOffset.asmt) | [converted/fixplnplnplnNoOffset](../testapp/ASMT/converted/fixplnplnplnNoOffset.asmt) | 1 s | 101 |
| Robot | [robot](../testapp/ASMT/robot.asmt) | [converted/robot](../testapp/ASMT/converted/robot.asmt) | 20 s | 201 |
| Bobcat | See replacement above | [converted/mateproblembobcat](../testapp/ASMT/converted/mateproblembobcat.asmt) | 1 s | 101 |

## Failure causes and fixes

**Fourbot, eight cases.** The integrator reduced its step below the minimum
near a prescribed velocity jump. Earlier runs stopped near 12 s and the
`de6ff4b` rerun stopped just before 24 s. At `5b6140d`, the solver began
[detecting slope changes in linear motion splines](MbDPhysicalTime.md)
and restarting at the event with recalculated initial conditions. All eight
crossed both transitions. The final maximum deburrer position difference
from the prescribed trajectory was 2.58 × 10⁻¹⁴ m.

**Fixed planar joints, four cases.** Initial position assembly stopped when
the full-pivot solve returned while excess constraint rows remained.
At `2bd81d0`, the solver began restoring the original equations and retrying
once using pivoted QR to select independent rows. Verification covered all
16 original equations, including nine removed from the solve. The largest
normalized residual was below 9 × 10⁻¹⁵.

**Robot, two cases.** Quoted comments stopped motion expression parsing.
After parsing alone, the specimen still had a 0.712 mm position error at
4 s. At `87efeea`, the parser learned to handle quoted comments and reject
unterminated ones. Selective position, velocity and acceleration recovery
at scheduled outputs restores the accepted integration state afterward.
The specimen Y error at 4 s fell to 5.55 × 10⁻¹⁷ m.

**Bobcat, two cases.** Both versions originally stopped because the solver
could not construct a translation constraint between two stationary assembly
markers. At `b48bdea`, planar joints began checking the signed gap and both
orientation equations before excluding satisfied fixed pairs. Inconsistent
pairs now identify the joint and residuals. The solver converts offsets
to solver units once. The converted model supplies −0.0508 m for `Mate:10`
and +0.1905 m for `Mate:26`. Maximum tire displacement from its input
position was 3.34 × 10⁻¹⁴ m. The excluded joint reported zero force and torque.

**Compound pendulum, one case.** The existing converted model supplies a
readable assembly and resolved markers. At `e082a96`, tests began checking
the fixed hinge and initial angular acceleration. The reader now rejects
[unresolved marker references](../tests/asmt_file_test.cpp) explicitly.
Changing the original header alone would leave incompatible model data.

**Spline cams, two cases.** The legacy joint belongs under
`GeneralConstraintSets` as `IntermittentCurveCurveContact` in the supported
format. At `b9c4803`, the rocker joined the existing spline follower in
[full-revolution tests](../tests/spline_cam_test.cpp). Both preserve the
original spline tables, initial parameters and restitution (0 for the rocker,
0.5 for the follower). Use the spline follower for this comparison.
`camfollower_contact.asmt` is a separate analytical example.

The legacy rocker plunger acceleration differed from the twice-differentiated
plane geometry by up to 0.109 m/s². The converted run agreed with that
calculation within 3.1 × 10⁻¹¹ m/s² in both scaling modes. The tests use
[geometric acceleration and force balance](cvcv-contact.md) alongside
legacy position and moment checkpoints. Both cams stayed loaded at the
sampled times. These runs do not establish lift-off or impact behavior.

## Diagnosing a model that stops

- For an unsupported item, check its section and type against the converted
  examples above. A legacy contact needs a change of section and contact
  settings as well as a new type name.
- For an unresolved reference, check the full path from the assembly down
  to the named joint or marker. If the error names a result series, check
  whether the target was renamed or deleted after the results were saved.
  Regenerate stale results from the corrected model.
- For an ambiguous reference, check for duplicate full paths within the
  reported object type. Two parts can each have a marker called `Marker1`.
  Two markers on the same part cannot share that name, even on different
  reference points. The principal mass marker also counts. Rename one
  object and update its references. Keep only one saved result series
  per target, even if the series headers have different type prefixes.
- For a fixed planar joint, check the marker orientations and the signed
  offset in metres. An omitted offset means zero.
- When position assembly fails and the final report has violations, start
  with the equation with the largest normalized error. Compare the normalized
  error with the reported tolerance. The residual uses metres, radians or
  dimensionless units according to the equation. A constraint removed as
  redundant still has to agree with the solution. Check the other constraints
  on the same bodies before deciding which input to correct.

## Evidence and repeatable checks

Windows Release reruns used scheduled dynamics, automatic scaling, position
retry and each input's stored schedule and tolerances. Direct completions
progressed from 0 at `de6ff4b` to 8 at `5b6140d`, 12 at `2bd81d0`, 14 at
`62d0340` and 15 at `b48bdea`. At that last rerun, all 3,795 scheduled
outputs had finite exported values. The 14 prior successes retained identical
binary outputs and logged integration steps. Debug reproduced the four
remaining stops before integration. The subsequent cam commit added a
converted input, tests and documentation without changing the solver.

At `b9c4803`, [Windows, Linux and macOS Release jobs](https://github.com/aiksiongkoh/FreeCADMbD/actions/runs/52156905050)
passed. Locally, 922 enabled Release tests passed and 14 remained disabled.
The four spline cam tests also passed in Debug. CI covers selected regressions.
The [Fourbot test](../tests/motion_spline_test.cpp) exercises restart and
output timing over 0.6 s. The eight 36 s results came from the Windows
survey. [Position and motion tests](../tests/position_assembly_report_test.cpp)
cover the other mechanisms. Completion and these numerical checks do not
validate the models against physical experiments.

After building `test_run`, run the focused checks from the repository root
with the [Windows preset](../README.md#build-on-windows-with-the-microsoft-toolchain).

```powershell
ctest --preset windows-vs-release --no-tests=error -R 'FourbotRestarts|FixedPlanarAssembly|RobotMotion|FixedToFixedPlanar|PlanarOffset|CompoundPendulumKeeps|RejectsUnresolvedCompoundPendulum|SplineCam'
```
