# Stage 9.5.3 — Smalltalk redundant constraints and position acceptance

**The equal-count shortcut came from Smalltalk.** It can stop reassembly while omitted equations are violated. Matching the historical stopping logic cannot by itself establish physical validity. The recommended next step is to design a check of the complete required position equations at the returned pose, before velocity initialization.

[Live policy comparisons](treepuller-policies.csv) · [Fixed-history replay](treepuller-replay.csv) · [Prior geometry checks](treepuller-assembly.md)

## Original scheduled path

1. [MbDSystem runDYNAMIC](../smalltalk/xMbD.st#L7478) publishes the input, sends [runAllIC](../smalltalk/xMbD.st#L11987), then publishes initial conditions. The solver starts with a [fresh history](../smalltalk/xMbD.st#L11615) and creates a [new MbDPosICNewtonRaphson2](../smalltalk/xMbD.st#L12115) for each outer position pass. The perturbed alternative is commented out on this path. Other restart paths exist.
2. [The position solver](../smalltalk/xMbD.st#L32627) stores the pass's starting coordinates and diagonal weights. It solves even with a zero residual so that dependent equations can still be detected. [Equation numbering](../smalltalk/xMbD.st#L32742) places part coordinates, contact parameters and auxiliary coordinates before essential, displacement and perpendicular equations. The three cumulative boundaries control the full pivot search.
3. [Singular handling](../smalltalk/xMbD.st#L32802) starts with a full pivot check on the first singularity. On later singularities the fast solver can retry with the precise solver before another full check. [MbDGESpMatFullPvPosIC3](../smalltalk/xMbD.st#L17332) searches the current priority range for the largest pivot magnitude. A pivot below the threshold expands the range. Only after exhaustion does it signal the remaining original row numbers. The [default tolerance](../smalltalk/xMath.st#L19270) is four times double machine epsilon. This tests the current weighted linearization. It does not prove global dependence of nonlinear equations.
4. The [inner restart](../smalltalk/xMbD.st#L32879) asks parts, joints and motions to remove the identified equations, restores qsuOld and retries. [MbDConstraint](../smalltalk/xMbD.st#L12975) clears its equation number and uses Smalltalk's identity exchange to install a wrapper retaining the original constraint. [MbDRedundantConstraint](../smalltalk/xMbD.st#L23492) contributes no position error or Jacobian and skips position iteration updates. Reactivation swaps the original object back. C++ instead replaces and restores owning references in [ConstraintSet](../FreeCADMbD/ConstraintSet.cpp#L433) and [PartFrame](../FreeCADMbD/PartFrame.cpp#L253).
5. After [Newton convergence](../smalltalk/xMbD.st#L32821) and [postPosIC](../smalltalk/xMbD.st#L32529), the outer solver gathers the wrappers. A retry reactivates them and starts another position pass from the assembled pose. This differs from the inner restart, which restores the pre-attempt coordinates. On an outer stop the removed equations stay inactive and runAllIC proceeds to velocity and acceleration. No check of every omitted position residual was found on this path.

## The actual stopping rule

[Smalltalk needToRedoPosIC](../smalltalk/xMbD.st#L11938) compares a sorted collection of original constraint names against the history of completed passes.

| Condition in evaluation order | Action |
| --- | --- |
| No removed constraints | Finish position assembly |
| Same sorted names as any earlier pass | Finish position assembly |
| At least two previous passes and the new count equals any previous count | Finish position assembly |
| Otherwise | Record the names, reactivate, run another position pass |

The third branch can trigger on the third pass even when the repeated count last appeared on the first pass. It is a retry termination criterion. The code contains no independent geometric proof at this point.

The [C++ comparison](../FreeCADMbD/SystemSolver.cpp#L275) checks whether every name from an earlier set occurs in the new set. A strict superset qualifies. For example, after removing A, removing A and B on pass two stops C++ while Smalltalk would request a third pass. C++ also collapses duplicate names. The trace used unique original row identities. This distinction did not affect any of the 33 completed pass decisions replayed here.

## Other differences that affect the path

- [Smalltalk](../smalltalk/xMbD.st#L32824) uses the full pivot solution if the diagnostic solve returns normally and resets the matrix solver. [C++](../FreeCADMbD/PosICNewtonRaphson.cpp#L138) assumes it will throw and stops with "Should not reach here." if it returns. This was reached in the exact-only experiment.
- [Smalltalk initialization](../smalltalk/xMath.st#L6940) sets the divergence count to zero. [C++](../FreeCADMbD/NewtonRaphson.cpp#L30) initializes an unsigned counter to SIZE_MAX. The first counted small divergence wraps to zero. Under otherwise identical conditions Smalltalk can stop at the third counted divergence and C++ at the fourth.
- [Smalltalk's correction test](../smalltalk/xMath.st#L7077) uses a fractional exponent based on the one-based iteration number minus one. [C++](../FreeCADMbD/NewtonRaphson.cpp#L117) uses integer division on the zero-based index minus one. With the default limit its threshold stays at machine epsilon. [Smalltalk](../smalltalk/xMbD.st#L32520) permits 100 corrections. [C++ position initialization](../FreeCADMbD/PosNewtonRaphson.cpp#L31) permits 101. Both use correction norms, which cannot certify absent equations.
- Some equations have a deliberate lifetime. [Smalltalk's AllowZRotation constraint](../smalltalk/xMbD.st#L22923) releases itself after position assembly. [C++ AllowZRotation](../FreeCADMbD/AllowZRotation.cpp#L48) does this through its owner. Contact transitions also explicitly [activate constraints](../smalltalk/xMbD.st#L30177). A validity check must respect these roles.

## Experiments

The [replay](../tests/treepuller_replay.mjs) used the 15 existing TreePuller2 cases, 113 Newton attempts and 1,403 reported correction norms. On fixed C++ histories both outer policies chose 21 reactivations, 10 repeated-name stops and 2 repeated-count stops. Changing the divergence counter alone affected 33 attempt decisions. Changing fractional threshold arithmetic alone affected one. Together with the iteration limit, 33 attempts would have stopped earlier and two would have hit the limit before correction 101. These effects overlap. Empty stop fields in the CSV mean the correction test had not accepted the recorded sequence.

In the original automatic case, the three completed passes removed 25, 17 and 17 equations. Passes two and three shared 13 removed rows. Rows 59, 64, 69 and 70 were replaced by 54, 56, 63 and 65. Both policies would stop on that recorded history. Re-evaluating all 43 equations at the returned pose revealed a 0.103945 m position component and a 0.851057 direction-cosine error.

The [standalone probe](../tests/treepuller_assembly.cpp) also reran the solves so that changed Newton decisions could affect later passes. It used C++ arithmetic, geometry, pivoting and singular handling throughout. No Smalltalk image was executed.

| Original automatic input | Removed counts per completed pass | Result |
| --- | --- | --- |
| Existing C++ | 25, 17, 17 | Returned with open joints |
| C++ Newton with exact names and no count shortcut | 25, 17, 17 | Next pass reached the unexpected full-pivot return |
| Smalltalk correction, iteration limit and outer policy | 25, 18, 19, 27, 23, 13 | Seventh pass reached the iteration limit |

All three policies satisfied the full position equations for identity on the original file and for both scaling modes on the right-handed control. That control reverses the first principal axis of MassMarker_4 in memory. Satisfying the equations does not repair the original reflected input. The 10-pass diagnostic guard never triggered.

## Recommendation

Design final position verification separately from pivot selection. Track the equations required in the current configuration, preserve the reduced solver state and refresh the omitted equations at the candidate pose. Check length and dimensionless residuals in their proper scales. A failed check should identify the offending joint, equation, residual and acceptance limit before velocity initialization. Use bounded retries with a clear failure outcome. A change to the Newton rules, rank detection, input handedness policy or weighting convention merits separate tests.

## Reproduction

Run from a Visual Studio x64 developer shell with the Stage 9.5.2 libraries and [attempt table](treepuller-attempts.csv). The CLI options only affect the standalone test. The library case omits the optional mode. The script also checks synthetic empty, repeated, strict-superset and repeated-count histories. Debug reruns cover the observed stops. No production source or model changes were made.

```bat
cl /nologo /std:c++20 /EHsc /MD /O2 /DNDEBUG /I FreeCADMbD tests\treepuller_assembly.cpp build-vs\FreeCADMbD\Release\FreeCADMbD.lib /Fobuild-vs\tree953Release.obj /Febuild-vs\tree953Release.exe
cl /nologo /std:c++20 /EHsc /MDd /Z7 /Od /I FreeCADMbD tests\treepuller_assembly.cpp build-vs\FreeCADMbD\Debug\FreeCADMbD.lib /Fobuild-vs\tree953Debug.obj /Febuild-vs\tree953Debug.exe
```

For each of Release and Debug, run the following with the corresponding configuration substituted throughout. The Debug CSV destination prefix was build-vs/debug953.

```bat
build-vs\tree953Release.exe testapp/ASMT/TreePuller2.asmt build-vs/tree953-Release-smalltalk.tsv smalltalk > build-vs/tree953-Release-smalltalk.log 2>&1
build-vs\tree953Release.exe testapp/ASMT/TreePuller2.asmt build-vs/tree953-Release-exact.tsv exact > build-vs/tree953-Release-exact.log 2>&1
build-vs\tree953Release.exe testapp/ASMT/TreePuller2.asmt build-vs/tree953-Release-library.tsv > build-vs/tree953-Release-library.log 2>&1
node tests/treepuller_replay.mjs build-vs/tree953-Release-library.log docs/treepuller-replay.csv build-vs/tree953-Release docs/treepuller-policies.csv
```
