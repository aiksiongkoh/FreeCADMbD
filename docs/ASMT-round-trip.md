# ASMT round-trip survey

**All 232 exports reloaded and matched their original model definitions.**
The direct writer preserved all 180 imported result histories. It also
preserved 722 extrusions and 722 sketches across 176 files.

The [per-file inventory](ASMT-round-trip.csv) covers all 232 loadable
files among the 235 retained ASMT inputs. Windows Release and Debug
used the same inputs. Original and converted files count separately.
Three legacy models were rejected before the round trip.

## Simulation settings

The six required fields through `errorTol` keep their original order.
Default settings produce the original layout. Optional fields follow
`errorTol` and precede `AnimationParameters`, with the same indentation as
the required fields. Each may appear once, in any order. Earlier readers
that require `AnimationParameters` immediately after `errorTol` cannot read
files containing these extensions.

The writer emits only values that would otherwise change on reload.

* `errorTolPosKine`, `errorTolAccKine`, `corAbsTol`, `corRelTol`,
  `intAbsTol` and `intRelTol` inherit the file's `errorTol` when omitted.
  Relative tolerances may be zero.
* `translationLimit` and `rotationLimit` are positive movement limits.
* `iterMaxPosKine`, `iterMaxAccKine`, `iterMaxDyn` and `orderMax` are
  positive integers. The maximum supported order is 8.
* `highAccuracy` and `diagnoseRemovedDerivatives` default to false.

Changing a setting after loading a file invalidates its imported history
for export. Run the simulation again to save results for the new settings.

## Replaying a calculated model

For a scheduled simulation the writer saves the assembly and part positions,
rotation matrices, velocities and angular velocities from the selected start
state. The calculated `Input` column can differ slightly because the solver
converts between part and mass frames and reports Bryant angles. Using that
column to reconstruct a model can change which redundant equations are removed
and how joint reactions are distributed.

Saving leaves the displayed state unchanged. If you edit a displayed field,
the writer saves that field and keeps the original inputs for untouched fields.
Changing the resulting model definition suppresses stale results. Clearing
results releases the association with the run's inputs. A new run captures
its own start state, including an explicit restart from the previous input
or initially assembled state.

## Running the survey

Select **Actions → 232-model ASMT round-trip survey → Run workflow**.
The [manual workflow](../.github/workflows/asmt-round-trip.yml) runs
Windows MSVC x64, Linux x64 and macOS arm64 Release jobs independently.
Each platform retains `results.csv` and `summary.md` for 90 days, including
when a model fails. A failure on one platform lets the other jobs finish.

The [runner](../tests/asmt_round_trip.mjs) uses the inventory above as its
fixed list of inputs and expected feature and history counts. It runs the
[C++ probe](../tests/asmt_round_trip.cpp) once per file in a private temporary
directory. The probe loads, saves, reloads, compares model definitions and
imported times, and saves again. It does not run a simulation. The runner
compares CAD blocks by owning part, checks joint offsets, compares imported
result rows including numeric spelling, and requires byte-identical first
and second saves on the same platform. Source comparisons normalize line
endings. Review intentional fixture changes against the inventory before
updating any expected counts.

Each model has a 60-second timeout. A crash, timeout or mismatch records a
failure and the runner continues with the remaining inputs. The job fails
if any model fails. The three jobs do not compare compiler-specific output
formatting against each other.

Run from the repository root with Node.js 22 or newer. On Windows use
the Visual Studio toolchain described in the [README](../README.md).

```powershell
cmake --preset windows-vs
cmake --build --preset windows-vs-release --target asmt_round_trip
node --test tests/asmt_round_trip.test.mjs
node tests/asmt_round_trip.mjs build-vs/Release/asmt_round_trip.exe build-vs/round-trip-results
```

On Linux or macOS, use a C++20 compiler with the elliptic integrals
required by the library. On macOS the workflow falls back to GCC 15 if
Apple Clang lacks these functions.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DFREECADMBD_BUILD_TESTS=OFF -DFREECADMBD_BUILD_EXE=OFF
cmake --build build --target asmt_round_trip --parallel 2
node --test tests/asmt_round_trip.test.mjs
node tests/asmt_round_trip.mjs build/asmt_round_trip build/round-trip-results
```

## Input validation

The reader checks the order of the principal mass marker fields in Release
and Debug builds. The required order is `Name`, `Position3D`, `RotationMatrix`,
`Mass`, `MomentOfInertias`, then `Density`.
An unexpected label produces an error with the part name, line number and
expected field. The marker and the simulation and animation parameter
readers commit their values only after the entire record has parsed.

Use finite decimal numbers with a period as the decimal separator and
optional scientific notation. Separate vector components with whitespace.
Each spatial vector, inertia diagonal and rotation matrix row requires three
components. The reader rejects incomplete numbers, out-of-range conversions,
extra tokens, negative frame indices and Boolean values other than `true`
or `false`. Symbolic motion and force expressions use their own grammar.
See the [parsing regressions](../tests/asmt_file_test.cpp) for examples.

For a general force or torque, `MarkerK` selects the coordinate frame for
the component expressions. Use `I` for marker I, `J` for marker J or `O` for
the global frame. The identifiers are case-sensitive. The reader checks
the field on import and the solver checks it again after in-memory edits.

A prescribed motion makes its `MarkerI` time-dependent. When using
`MotionJoint`, this is the referenced joint's I marker. The solver allows
one motion and its associated joint to use that moving marker on side I.
For two independently driven shafts on the same support, create two
separate ground markers. They may have identical positions and orientations.
Reusing the moving marker for a second drive or joint stops the simulation
before it produces results.

Before building the solver model, [ASMTAssembly](../FreeCADMbD/ASMTAssembly.cpp)
checks the current assembly, parts, principal mass markers, reference frames
and markers. Each rotation must have positive determinant. Every entry of
`R Rᵀ − I` must be within `1e-5` of zero for fixed frames or `1e-4` for part
poses. These bounds accommodate legacy rounding in `circular.asmt` and
restarts from integrated poses in `pistonAllowZRotation.asmt`. The check
leaves accepted matrices unchanged. A file can still be opened for repair
when a frame fails this simulation check.

The three loadable CompoundPendulum files previously had a reflected
principal frame. Reversing the first principal axis preserves the inertia
tensor `R diag(J) Rᵀ`. The hinge markers are specified in part coordinates
and remain unchanged. The [frame tests](../tests/position_assembly_report_test.cpp)
check handedness, body inertia, hinge position and initial gravity torque.

## Previously saved simulation results

A model may omit results entirely. If results are present, the reader
requires a single `TimeSeries` header followed by `Number` and `Time`
rows with an `Input` column. Sample identifiers start at one and increase.
Gaps are allowed because the last two identifiers in `dummy.asmt` are 100
and 102. Each identifier needs a finite time, strictly ordered in the
simulation direction. The input-only backhoe files have no numbered
samples and retain one input value per component.

Every assembly and part needs its 18 position, orientation, velocity and
acceleration rows. Every joint, contact, motion and force or torque needs
its six reaction rows. Each block must occur exactly once for its model
object. Block order is flexible. Each component row must have one input
value plus one finite value per time sample. The reader checks all blocks
before replacing the imported samples. It rejects trailing rows, missing
blocks and histories containing only the time header and schedule.

Before simulation, [ASMTAssembly](../FreeCADMbD/ASMTAssembly.cpp) can
save the imported `TimeSeries` section directly from memory. It keeps
the original rows that the reader successfully consumed, including column
labels, precision and row order. This uses additional memory for the text
alongside the parsed reference data. Saving still works if the original
file has moved or been deleted.

Only a completed simulation can export a newly calculated history.
Saving a model after a failed run omits the entire `TimeSeries` section.
The partial samples and failure message remain available in memory for
diagnosis. A successful rerun can export its results normally.

Calling `clearSimulationResults()`
discards the export copy but retains the parsed reference samples for
numerical comparisons. A subsequent save cannot bring back the old rows.

Direct saves omit the entire `TimeSeries` section when the simulation
definition differs from the one captured on import or at the first
calculated sample. The comparison uses the ASMT writer's field order and
full round-trip precision. It includes mass, gravity, joint offsets,
motion expressions, CAD features and simulation parameters. Notes,
animation settings and reordering parts do not invalidate results.
For calculated histories, the writer uses the input sample for poses and
velocities, so viewing a later frame does not change the saved inputs.

Saving an edited model leaves the in-memory samples intact. Restoring the
original inputs before saving again makes the history eligible for export
again. Rerun the edited model to save fresh results. The check covers
fields written to ASMT and cannot establish whether results already
present in a source file were originally computed for that model.

The independent file check compared the complete result section with the
input, including the time row, 2,141 object series and 18,069 time samples
across 180 files. The other 52 files remained free of result sections.
All model text preceding the results matched the previous CAD survey's
exports byte for byte. The per-file sample count excludes the synthetic
input entry used internally by the reader.

## CAD feature preservation

[ASMTPart](../FreeCADMbD/ASMTPart.cpp) retains the contents of each
`FeatureOrder` section as text on its owning part. Saving the part restores
the original feature order, sketch names, numeric text and vertex tables.
The solver continues to use the part's mass properties and marker geometry.
The [regression tests](../tests/asmt_file_test.cpp) cover empty sections,
multiple extrusions on one part, a sketch named `PrincipalMassMarker`
and a bucket polyline in a reordered backhoe assembly.

The built-in model comparison does not check CAD text. A separate check
matched each of the 981 parts by name within its assembly and compared
the entire feature block with the input, normalizing only line endings.
The 722 sketches contained 423 rectangles, 268 circles, 13 ellipses and
18 polylines. In the CAD survey the 56 files without features stayed
byte-identical to the previous exports. Removing only the restored feature contents from the
other 176 exports reproduced the previous exports byte for byte.

## Resolved model-definition failures

In the earlier offset and limit survey, the 223 previously passing exports
stayed byte-identical. The nine other exports changed only by the addition
of four point-in-plane offsets and twelve limits.

| Files | Previous omission | Outcome before the fix |
| --- | --- | --- |
| `testapp/ASMT/converted/00camrocker.asmt` | Zero offsets for `InPlane1` and `InPlane2` | Reload encountered the next point-in-plane joint while expecting an offset. |
| `testapp/ASMT/wobpump.asmt` and its converted copy | Zero offset for `Joint6` in each file | Reload encountered the next universal joint while expecting an offset. |
| `FreeCADMbD/runDragStep.asmt`, `FreeCADMbD/runPreDrag.asmt`, `testapp/ASMT/runPreDrag.asmt`, `testapp/ASMT/pistonWithLimits.asmt` and the converted copies of the last two | One rotation limit and one translation limit per file, including their bindings, expressions, directions and tolerances | All six reloaded. The first reported difference in each was missing `Limit1`. |

[ASMTPointInPlaneJoint](../FreeCADMbD/ASMTPointInPlaneJoint.cpp) writes
the mandatory offset after the marker pair, including zero.
[ASMTAssembly](../FreeCADMbD/ASMTAssembly.cpp) writes nonempty limits
between motions and general constraint sets in name order without
reordering the in-memory collection. [ASMTLimit](../FreeCADMbD/ASMTLimit.cpp)
writes the name before the marker pair and resolves missing markers from
the referenced joint. The [regression tests](../tests/asmt_file_test.cpp)
cover signed nonzero offsets as well as zero, both limit types, direct
marker bindings and joint references.

## Other information lost or changed

Counts overlap. The inventory records counts of objects or fields per file.
The time-series, empty-section, header and reordering columns use 1 for yes
and 0 for no.

| Files | Observation |
| ---: | --- |
| 6 | Reading removed internal whitespace from 26 names and 18 reference paths in the original and converted versions of `anglejoint`, `engine1` and `mateproblembobcat`. The references still resolved. |
| 99 | The writer made 124 implicit marker pairs explicit. Every pair matched the referenced joint. |
| 1 | Two planar joints in the original `mateproblembobcat.asmt` gained explicit zero offsets matching the reader default. These are distinct from the mandatory point-in-plane offsets above. |
| 10 | Empty limits sections disappeared. |
| 18 | Named objects appeared in a different order when comparing the same non-limit, non-sketch objects as in the first survey. |
| 212 | The header changed to `OndselSolver`. |

## Verification method and limits

For each input, load with `assemblyFromFile`, write a separate file with
`outputFile`, reload, save again and call `reportComparisonWith` on the
original and reloaded objects. All 232 first saves were byte-identical
between builds. All 232 files were byte-identical to their second saves
in both builds.

An independent comparison paired named objects by type and normalized name,
matched reference points by their markers, preserved matrix row order and
compared numeric tokens as doubles without adding a tolerance. It checked
the saved text independently of the built-in comparison and found no
further differences in retained geometry, mass properties, motion or force expressions, gravity,
simulation settings or animation settings beyond the changes above.
Whitespace, numeric spelling and line endings were outside that comparison.

The [simulation investigation](ASMT-simulation-survey.md) separately
compares scheduled runs before and after a save and reload.
This survey checks the direct model writer before simulation. The separate
simulation-results writer reuses original input text. The survey did not
execute simulations, test that second writer or validate physical behavior.
