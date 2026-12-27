# ASMT round-trip survey

**All 267 exports reloaded and matched their original model definitions.**
The direct writer preserved all 197 imported result histories. It also
preserved 722 extrusions and 722 sketches across 176 files.

The [per-file inventory](ASMT-round-trip.csv) covers all 267 loadable
files among 275 tracked ASMT inputs at `a34b2cc`. Windows Release and
Debug used the same inputs. Original and converted files count separately.
The eight inputs rejected before the round trip were three legacy models
and five incomplete MBDyn debug exports.

## Previously saved simulation results

Before simulation, [ASMTAssembly](../FreeCADMbD/ASMTAssembly.cpp) can
save the imported `TimeSeries` section directly from memory. It keeps
the original rows that the reader successfully consumed, including column
labels, precision and row order. This uses additional memory for the text
alongside the parsed reference data. Saving still works if the original
file has moved or been deleted.

Newly calculated samples take precedence. Calling `clearSimulationResults()`
discards the export copy but retains the parsed reference samples for
numerical comparisons. A subsequent save cannot bring back the old rows.
The writer also skips imported history when the assembly or the set of
part, joint, motion, contact or force paths changes. Reordering the same
objects does not affect the check. Edits that keep those paths, such as
changes to mass or gravity, can leave the original history attached.
Clear the results or rerun the simulation to avoid carrying old results
into an edited model.

The independent file check compared the complete result section with the
input, including the time row, 2,319 object series and 29,744 time samples
across 197 files. The other 70 files remained free of result sections.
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
matched each of the 1,123 parts by name within its assembly and compared
the entire feature block with the input, normalizing only line endings.
The 722 sketches contained 423 rectangles, 268 circles, 13 ellipses and
18 polylines. In the CAD survey the 91 files without features stayed
byte-identical to the previous exports. Removing only the restored feature contents from the
other 176 exports reproduced the previous exports byte for byte.

## Resolved model-definition failures

In the earlier offset and limit survey, the 258 previously passing exports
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
| 24 | Named objects appeared in a different order when comparing the same non-limit, non-sketch objects as in the first survey. |
| 215 | The header changed to `OndselSolver`. |

## Verification method and limits

For each input, load with `assemblyFromFile`, write a separate file with
`outputFile`, reload, save again and call `reportComparisonWith` on the
original and reloaded objects. All 267 first saves were byte-identical
between builds. All 267 files were byte-identical to their second saves
in both builds.

An independent comparison paired named objects by type and normalized name,
matched reference points by their markers, preserved matrix row order and
compared numeric tokens as doubles without adding a tolerance. It checked
the saved text independently of the built-in comparison and found no
further differences in retained geometry, mass properties, motion or force expressions, gravity,
simulation settings or animation settings beyond the changes above.
Whitespace, numeric spelling and line endings were outside that comparison.

This checks the direct model writer before simulation. The separate
simulation-results writer reuses original input text. The survey did not
execute simulations, test that second writer or validate physical behavior.
