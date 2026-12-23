# MbD candidate dimensions against the ASMT survey

The [per-file results](ASMT-candidate-comparison.csv) cover all 287 tracked
ASMT files. **273 files reached the query. All 273 agreed on mass and length,
and 271 agreed on time.** The two time differences are exports of one drive
that the independent survey missed. No scale was installed and no simulation
was advanced.

## Original survey outcomes

| Outcome | Primary | Converted | Total |
| --- | ---: | ---: | ---: |
| Scales and compared counts agree | 153 | 112 | 265 |
| Scales agree, fewer connector endpoints | 4 | 2 | 6 |
| Different recognized drive and time | 1 | 1 | 2 |
| File parsing failed | 8 | 0 | 8 |
| MbD construction failed | 3 | 3 | 6 |
| Total | 169 | 118 | 287 |

The primary group excludes `testapp/ASMT/converted`. Both groups contain
related examples and snapshots. These counts describe files.

### Six models lost limits during construction

In each affected file the parsed assembly held two limits, while the
constructed MbD system held zero. The survey counted 12 endpoint occurrences
and the system counted eight. Each missing limit accounts for two occurrences.
All six used inertia radii, so the length estimate was independent of the
missing endpoints.

The affected files are `FreeCADMbD/runDragStep.asmt`,
`FreeCADMbD/runPreDrag.asmt`, and both exports of `pistonWithLimits.asmt`
and `runPreDrag.asmt` in the testapp ASMT collection.

[ASMTAssembly::readLimits](../FreeCADMbD/ASMTAssembly.cpp#L1265) stores limits
separately. The original construction loop omitted that collection.

### Follow-up after restoring limit construction

[ASMTAssembly::createMbD](../FreeCADMbD/ASMTAssembly.cpp#L1756) now includes
limits in the connector construction loop. Each [ASMTLimit](../FreeCADMbD/ASMTLimit.cpp)
registers its MbD object after evaluating its bound and tolerance in SI.
The Release survey rerun on these six files found two registered limits
and 12 endpoint occurrences per file. Mass, length and time were unchanged.
The CSV and table above preserve the original measurements.

The [regression tests](../tests/test.cpp) check registration in all six files,
drag correction for a lower rotation bound and an upper translation bound,
and dynamic initialization with inactive limits. These checks do not establish
hard-stop behavior during time integration.

### One drive explains both time differences

Both exports of [coastharbor2](../testapp/ASMT/coastharbor2.asmt#L542) specify
`0 + 0.1*sin(2.0*pi*time - 0)` in the third displacement of a GeneralMotion.
The survey recognized only selected single-axis drive forms and used gravity
time 0.07187239845906 s. The bound expression reports 2.0 π rad/s, so the
candidate 0.159154943091895 s agrees with the analytical reciprocal. Preserve
the survey baseline and the multi-axis recognition rule.

## Files that could not be compared

The same 14 files produced the same failure stage and exception text in
Release and Debug. None failed inside candidateDimensions().

| Files | Stage and observed input |
| --- | --- |
| 2 | Parsing stopped with "To be implemented." on 00camrocker and camfollower. Both contain legacy CurveCurveContact entries under Joints. |
| 1 | CompoundPendulum failed header validation. Its converted counterpart loaded. |
| 5 | MBDyn cosine-half and sine-forever drive snapshots and simplePendulumdebug1 reported "invalid vector subscript". Each GeneralMotion lacks the components expected by the reader. |
| 4 | Both exports of TreePuller1152026 and TreePullerInitialVel failed building expressions containing exp. |
| 2 | Both robot exports failed building a motion containing legacy quoted text. No motions were removed for this survey. |

## Method and limits

A temporary MSVC console harness linked to FreeCADMbD ran each file in its
own process. It called assemblyFromFile, attached a fresh System, called
preMbDrun, validated simulation times and step limits, then queried
candidateDimensions twice. Every successful file returned repeatable scales
and sources. The active Units object, its 11 numeric values and the clock
were unchanged. A second Release pass recorded limit counts and reproduced
the first pass's results.

The comparison used [the dimension survey](ASMT-characteristic-dimensions.csv)
and [the time survey](ASMT-time-scales.csv). Blank mass or length estimates
use the documented 1.0 fallback. Zero-duration schedules use the
initial-conditions source. Agreement requires an absolute difference no
larger than 1.0e-10 times the greater magnitude. The largest relative
difference among matching scale triples was below 4.1e-13. Separate checks
compared body, eligible mass, radius, endpoint and recognized drive counts.
CSV diagnostics retain the first 100 characters of exception text.

Across 97 primary files with both an eligible stored history and a successful
query, the candidate was closer to the [recorded rate time](ASMT-time-scales.md)
than the output interval in 88. Median factors from unity were 1.579 for
candidate time and 5.184 for the output interval. These results describe
motion magnitude. Conditioning, integration accuracy, step acceptance and
performance under nonidentity scaling remain untested.
