# MbD nondimensionalization contract

**Production default.** Scheduled ASMT simulations select scales automatically,
verify initial position assembly and allow one position retry.
See [verification results and known limits](MbDVerification.md).

## Physical invariant

For the same physical model, recovering SI values from a scaled run must give
the same trajectory, reactions and event times within the physical error budget
at common physical times. Internal step sequences may differ. Changing the
output interval must preserve the physical model. Under the implemented selection
rule, changing only the output interval also leaves the selected scales unchanged.

ASMT stores, evaluates and reports coherent SI quantities with angles in radians.
For a quantity with positive SI scale S, the solver coordinate is q* = q / S
and the recovered quantity is q = S q*. Apply each conversion exactly once.
All scales are constant for one run.

## Run lifecycle and responsibilities

### Scheduled simulation

```cpp
assembly->runDYNAMIC();
```

The no-argument `runKINEMATIC()`, `runDYNAMIC()` and `runQUASISTATIC()`
on [ASMTAssembly](../FreeCADMbD/ASMTAssembly.cpp) use
`runScheduledWithPositionRetry` with `ScalingMode::Automatic`.
Pass `ScalingMode::Identity` to that method for an unscaled control with
the same position policy. The explicit `runScheduled` path allows either
mode without enforcing the full initial position report or retrying. Both
paths verify removed equations at accepted states. Direct no-argument
System runs and dragging retain identity scales. Each ASMT request creates a new
System from the selected SI state. To compare modes from identical
initial conditions, use `PreviousInput` on the second run. Scaling mode is
neither saved in the model nor retained for the next run.

Empty assemblies can be loaded and edited. Scheduled simulation requires at
least one part. [System](../FreeCADMbD/System.cpp) checks the constructed
graph before scale preparation and input publication. On failure it releases
the assembly's solver bindings and leaves the output history empty. Position
assembly never starts, so the position retry is ineligible.

Check `simulationSucceeded()` and `simulationErrorMessage()` before consuming
results. Failed automatic preparation detaches the incomplete graph and
reports the failure without retrying in identity mode. A stopped solve may
leave partial SI history. After successful automatic preparation,
`mbdSystem->selectedDimensions()` reports the scales and their sources.
Prescribed dimensions remain available through direct preparation below.

### Initial position acceptance

The [position report](../FreeCADMbD/PositionAssemblyReport.cpp) checks the
original equations, including those removed as redundant. A complete report
requires finite results. Each absolute normalized residual must be at most
`1.0e-10`. Before conversion, System records a geometric reference length
from the original SI model independently of the solver units. For every
length residual the report computes `errorSI = residual * units.length`
and `normalizedError = errorSI / referenceLength`. Angular and dimensionless
residuals retain their values. This threshold is independent of `errorTol`.

[PosICNewtonRaphson](../FreeCADMbD/PosICNewtonRaphson.cpp) bounds every
Newton correction from the first attempt, including explicit `runScheduled`
calls and restarts after removing dependent equations. If any quaternion
increment has norm above 0.25, the solver scales the entire correction by
0.25 divided by the largest such norm. A shortened step cannot establish
convergence. This bound applies to the quaternion increment, not an angle.

Only an initial position iteration limit or excessive residual qualifies
for another attempt. The assembly rebuilds the graph from the same resolved
SI input and retains the scaling mode and correction bound. A deterministic
failure can therefore recur. In `positionAttempts()`, the legacy
`safeguarded` flag identifies the retry. Use `limitedUpdates` to see how
many steps the solver shortened on either attempt.
Preparation, velocity, acceleration and integration failures cannot trigger
this retry. Check the run status even when a history is present.

### Removed equations during simulation

An equation that was dependent at startup can become inconsistent as the
mechanism moves. At initialization, restarts, accepted in-range steps and
recovered scheduled outputs, the solver checks removed equations against
the current frame geometry. It skips inactive sets and deliberate releases
after assembly, including the free rotation in AllowZRotation. The same
normalized position limit of `1.0e-10` applies in both accuracy modes.
A missing, nonfinite or excessive residual stops the run before publication
of that state. The error identifies the owner, zero-based slot, equation
kind, physical time and residuals. Previously accepted results may remain.

To request derivative warnings, set
`assembly->simulationParameters->diagnoseRemovedDerivatives = true` before
running. This runtime option defaults to false and is omitted from ASMT
files. For direction cosine, translation and point coincidence equations
with supported frames, the solver differentiates the geometric expressions
at solved initial conditions, kinematic steps and recovered dynamic outputs.
It logs unavailable derivatives and absolute normalized values above
`1.0e-8`. A warning does not reject a state. Internal dynamic steps use
position alone because differentiated integration history can contain
truncation error and acceleration may still belong to an earlier state.

The first and second derivatives use the position normalization multiplied
by the model characteristic time and its square, respectively. The time
comes from the original SI model even with identity solver units. The
warning threshold is an empirical diagnostic independent of the integration
tolerances. These checks sample solver states and cannot establish continuous
agreement between them. Angular equations use the existing position report's
nearest stored winding. If a removed equation's winding stops updating,
frame geometry alone cannot recover the number of intervening full turns.

### Scheduled output times

Kinematic, dynamic and quasi-static runs start at `tstart`. For sample
`i = 1, 2, ...`, SystemSolver evaluates `tstart + i * direction * hout`
in seconds with a fused multiply-add, then converts the result to solver
time. Dynamic restarts carry the next index across contact and motion
events. A coincident motion knot uses the outgoing solution once.

For kinematic and quasi-static runs, a complete output interval is divided
into equal steps using the original `hout`, `hmin` and `hmax` in seconds.
For example, a 1 s interval with step bounds of 0.2 and 0.3 s takes four
0.25 s steps. Each internal time is computed from the interval origin and
the step index. The last step lands on the scheduled output. This avoids
a tiny extra step caused by repeatedly adding rounded time increments.
The bounds apply to nominal steps, since subtracting two stored timestamps
can introduce additional rounding. A tighter movement limit triggers a new
partition of the remaining time in solver units. If no equal subdivision
satisfies the bounds or time cannot advance, the solver stops.

An off-grid end time leaves the last regular sample inside the requested
interval. For example, with start 0 s, interval 0.1 s and end 0.195 s,
the physical outputs are 0 and 0.1 s. A grid point within a rounding
tolerance of the endpoint uses the endpoint itself. The tolerance is twice
binary64 epsilon times the run duration, capped at a quarter interval.
This includes 0.3 s after three 0.1 s intervals. When the solver reaches
the exact scaled endpoint, ASMT records the requested end time in seconds.
A step that cannot advance either clock stops the run.

### Stage 9.3 progress diagnostics

Trial-step progress reports the recorded start time `t` and signed step `h`
in seconds. System supplies the physical clock's seconds per solver unit.
ExternalSystem converts the two values for display without changing the
statistics, moving the clock or projecting a trial onto the output grid.
Backward steps retain their negative sign. For example, with T = 0.25 s,
solver time 4.0 and step −0.5 appear as `t=1.0 s` and `h=-0.125 s`.

Dynamic progress also reports BDF order, iteration count and dimensionless
truncation error. Kinematic and quasi-static steps omit these fields.
Collision steps advance impulse at fixed physical time and do not emit
time-step progress.

### Stage 9.4.2 previous SI input

Each scheduled ASMT run calls `storeInputState()` before clearing calculated
history or creating MbD. It captures the current configuration, including
user edits. Dragging and direct MbD preparation do not replace that snapshot.
The default start remains the current state. A caller can restore the
input manually or select it as part of the next scheduled request.

```cpp
assembly->runDYNAMIC();
if (assembly->hasInputState()) {
    assembly->updateFromInputState();
    assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic,
                                            MbD::ScalingMode::Identity);
}
```

The snapshot preserves the assembly and part positions, rotation matrices,
linear and angular velocities and accelerations, the current ASMT clock in
seconds, curve marker parameters and initial contact engagement. Copies are
independent in both directions. Restoring the clock preserves its object
identity. The schedule, including `tstart`, remains a separate user setting.
Mass properties, load laws, restitution and other model settings remain
editable. A restored configuration uses their current definitions.

Capture and restore work without a solver or result history. A failed capture
keeps the previous snapshot. Once captured, input remains available after a
solver failure. Clearing calculated results does not clear the snapshot.
Restoration preserves calculated and reference histories, simulation status
and the prior MbD graph. It does not rewind a running integrator.

The assembly checks the participating part, reference, marker and connector
identities and connections before restoring. Sorting parts is safe. Replacing
a part, changing contact endpoints or separately storing a new input on one
part invalidates the assembly snapshot. Missing or incompatible input raises
`SimulationStoppingError` before any state is restored. Snapshots are held in
memory only. Saving a file retains the existing history-based export behavior.

### Stage 9.4.3 initially assembled SI state

Scheduled dynamic and kinematic runs store the first solved configuration
after initial conditions, including any resolved initial impact. Quasi-static
runs store the first equilibrium. Later steps and events leave it unchanged.
The assembly and parts copy the SI output frames, including velocities and
accelerations. The assembly records physical time and settled intermittent
contact engagement. Curve markers take their dimensionless parameters from
the solved end frames.

Use `hasInitiallyAssembledState()` to check availability and
`updateFromInitiallyAssembledState()` to restore. The assembly checks the
same topology as for input restoration. Both snapshots are independent of
each other, the MbD graph and calculated histories. Restoring either leaves
the schedule, histories and simulation status unchanged.

Starting a new scheduled run clears the previous assembled state before
setup. A failure before initial output leaves no assembled state for that
run. A later stop preserves it. Dragging does not capture a new assembled
state.

### Stage 9.4.4 selecting the starting configuration

```cpp
using Start = MbD::ASMTAssembly::StartState;
assembly->runDYNAMIC();
if (assembly->simulationSucceeded()) {
    assembly->runScheduledWithPositionRetry(MbD::ScheduledAnalysis::Dynamic,
                                            MbD::ScalingMode::Identity, Start::PreviousInput);
}
```

| StartState | Configuration used for this run |
| --- | --- |
| `Current` | Current ASMT values, including edits. This is the default for existing calls. |
| `PreviousInput` | The last stored SI input, before initial conditions were solved. |
| `InitiallyAssembled` | The first solved SI configuration of the previous run. |

The choice applies once to a dynamic, kinematic or quasi-static run. ASMT
restores the selected configuration before storing it as the new input.
Starting from equilibrium therefore replaces the earlier displaced input.
Schedule and model settings retain their current values. The new System
solves initial conditions again using the requested scaling mode.

If the requested snapshot is missing or incompatible, the request sets
`simulationFailed()` and reports the reason through `simulationErrorMessage()`.
The current configuration, both stored snapshots, result histories and
previous System remain untouched. Once selection succeeds, the usual
scheduled setup and failure rules apply.

### Preparing a graph without solving

Start with a fresh System and build the complete SI graph, including its
schedule and positive movement limits. For an ASMT run, assign the System
to the assembly, set the external system's ASMT target, and call preMbDrun()
as in the scheduled path. Direct createMbD() also records a weak reference
to the input assembly for load preparation. Keep the assembly alive.

Call exactly one of these messages before local initialization.

- `System::nondimensionalize()` selects scales from the original SI graph.
  `selectedDimensions()` retains the selection and its sources after success.
- `System::nondimensionalize(const Units&)` validates and copies prescribed
  scales for independent verification. There is no automatic selection record.

Both start in `Unprepared`, enter `Preparing` and return in `Prepared`.
Scheduled identity runs use the prescribed overload with `Units()` and
also reach `Prepared`. Direct callers that only finalize the physical clock
with `calcCharacteristicDimensions()` cannot convert the graph afterward.

System validates the SI schedule and registered contact frames. It stages
contact geometry and parameter states after scale selection and before
changing the SI graph. It converts the schedule and movement limits, finalizes the existing
physical clock and sets the converted start time. It then prepares the assembly
markers, parts and their markers, gravity, joints and limits. ExternalSystem
asks ASMT to finalize symbolic inputs before MbD converts the load outputs.
Native MbD loads must already supply SI arguments to their physical laws.
Prescribed motions install their scaled expressions during initialization.

Preparation stops before initialization, solving or output. Repeated local
and global passes reuse the prepared state. Repeating conversion or changing
the selected factors is an error. Keep public collections and units fixed.
Scheduled entry points rebuild the graph from SI and cannot consume a
prepared graph.

A conversion failure marks the System `Failed`, detaches the associated
ASMT bindings and propagates the diagnostic. Initialization, solution and
output are blocked. The failed System can contain partially converted data.
Discard it and construct a fresh System from the original SI input.

### Requirements for a scaled run

1. The external system prepares the SI model. SystemSolver validates the SI
   schedule and step limits before any scaling. Preserve the separate rules for
   initial conditions only and dragging.
2. System obtains characteristic dimensions from the complete, unscaled model.
   Units derives the other scales. Validate the complete candidate before
   publishing it through System. Keep one consistent set for all participants.
3. Prepare solver-owned state once, before the first initializeLocally() call.
   The SI expressions bound during createMbD() must already be available for
   frequency selection. Adapt their arguments and results after selection.
   Preserve SI source data, including data shared by several markers or loads.
   A repeated initializeGlobally() pass must never rescale existing values.
   Objects created during that pass inherit the run's coordinates from their
   owner. For example, a limit creates its constraint from the converted bound.
4. SystemSolver supplies a consistent solver schedule to the integrators.
   Integrators work entirely in solver coordinates. A retry or discontinuity
   restart retains the original scales. Never recompute scales from scaled data.
5. At the output boundary, recover SI times, states, loads and reactions before
   recording history or invoking SI consumers. A fresh run starts from SI even
   after an error. Discard partial solver state on failure and retain the
   diagnostic. No partially converted state may escape as a result.

### Where conversion belongs

| Object | Responsibility |
| --- | --- |
| [ASMTAssembly](../FreeCADMbD/ASMTAssembly.cpp) | Build the complete SI graph through preMbDrun(). Keep model values, expressions, histories and serialized files in SI. |
| [System](../FreeCADMbD/System.cpp) | After SI validation, call candidateDimensions() once. Own the run's selected scales and coordinate preparation. Keep the candidate's source information for diagnostics. |
| [Units](../FreeCADMbD/Units.cpp) | Derive and validate factors and provide both conversion directions. Use the existing constructor order T, M, L, A. Keep factors fixed throughout the run. |
| [Part](../FreeCADMbD/Part.cpp) and its frames | Prepare mass, principal inertias, center-of-mass state and local offsets. Each owner converts its own data once. Markers shared by several connectors retain one offset. |
| [PrescribedMotion](../FreeCADMbD/PrescribedMotion.cpp), fields and loads | Supply SI arguments to each physical law. Convert its result according to the receiving component. Preserve derivatives with respect to solver time. |
| Constraints and limits | Apply row and unknown scales consistently. Convert each bound and its tolerance together. Preserve inequality direction and activation state. |
| [SystemSolver](../FreeCADMbD/SystemSolver.cpp) | Prepare the schedule and error controls. Pass solver values to integrators and keep iteration counts, order and direction unchanged. |
| [ASMTTime](../FreeCADMbD/ASMTTime.cpp), [ASMTPart](../FreeCADMbD/ASMTPart.cpp) and [ASMTConstraintSet](../FreeCADMbD/ASMTConstraintSet.cpp) | Expose SI time, state and reactions. Retain exactly one inverse conversion for outputs that already multiply by Units factors. |

System::runScheduled() calls prepareForSimulation() after preMbDrun() and
before the initialization loop. Identity prescribes unity scales and
automatic mode selects scales from the model. Both use `prepareDimensions()`
to validate the schedule, prepare the graph and finalize the clock. Gravity
fields must supply three SI components at the start time before preparation,
including fields that update during integration. Neither mode reselects units
when initialization repeats or an event restarts integration.

runPreDrag() has a separate path. Keep dragging at identity until its input
and output conversions are verified. In particular, updateMbDFromPosition3D()
currently passes the SI center-of-mass position directly to qX(). A scaled
drag must divide that position by L on every edit and recover SI on readback.
Do not require a scheduled output interval for dragging.

## Characteristic dimensions

Automatic preparation uses the [scale selection rules](MbDScaleSelection.md).
They define the sample sets, priorities, fallbacks and diagnostics. In particular,
a recognized drive takes precedence over gravity for a scheduled run. Keep
A = 1.0 rad. The following table records the **legacy comparison baseline**
used by the original analytical fixture.

| Scale | Legacy calculation from SI inputs |
| --- | --- |
| T | Positive output interval for forward and backward integration. Use 1.0 s for initial conditions alone or dragging without a schedule. |
| M | Root mean square of the masses in System's part list, counting each entry once. |
| L | Root mean square of the two endpoint offset lengths per connector in System's connector list, counting repeated endpoints per occurrence. |
| A | 1.0 rad. Orientation matrices and quaternion components remain dimensionless. |

Use the local offset from the part reference point to the endpoint. For a
fixed endpoint use its offset from the fixed frame origin. The choice of origin
can affect conditioning and must preserve recovered relative motion. Verify
frame conventions against the marker geometry before activating this policy.

For an empty or all-zero sample use 1.0 in the corresponding SI unit. This
fallback supplies a scale only and does not establish model validity. Compute
RMS by dividing samples by their largest magnitude before squaring, then
restoring that magnitude after taking the square root. Reject nonfinite inputs.
Reject invalid masses under the model's physical rules. A required positive
scale or nonzero converted parameter that overflows or underflows to zero must
stop preparation with a diagnostic identifying the quantity. Avoid intermediate
overflow when the final result is representable.

## Conversion factors

[Units::calc()](../FreeCADMbD/Units.cpp) requires positive finite T, M and L
and an angular scale of 1.0 rad. It checks inertia, velocity, angular velocity,
acceleration, angular acceleration, force, torque, linear impulse and angular
impulse before assigning any derived field. The `impulse` scale is mass times
velocity (N·s). The `angularImpulse` scale is inertia divided by time (N·m·s).
A positive representable subnormal factor is valid. Overflow
or underflow to zero stops calculation and identifies the affected quantity.
After failure, caller edits to the base fields remain in place. Correct them
and call calc() again before using the object.

Units::validate() recomputes the expected factors without changing the object
and rejects stale public fields. System checks the complete set before
finalizing the clock and on subsequent local initialization passes. Part and
ForceTorqueIJ also check the set before their isolated conversions.

Divide an SI input by the listed factor. Multiply the solver result by that
same factor. For a quantity with dimensions massᵃ lengthᵇ timeᶜ the factor
is Mᵃ Lᵇ Tᶜ. Radians have numerical scale 1.0. Apply vector and tensor
factors componentwise in the same frame. Coordinate rotation is independent
of unit conversion.

| Quantity | SI scale |
| --- | --- |
| Time, step bounds, output interval, event times | T |
| Position, local offset, radius, gap, translational limit and tolerance | L |
| Angle, rotational limit and tolerance | A |
| Direction cosine, quaternion, friction coefficient, restitution | 1.0 |
| Mass, principal moment of inertia | M, M L² |
| Velocity, acceleration including gravity | L/T, L/T² |
| Angular velocity, angular acceleration | A/T, A/T² |
| Force, torque | M L/T², M L²/T² |
| Linear impulse, angular impulse | M L/T, M L²/T |
| Energy, power | M L²/T², M L²/T³ |
| Linear stiffness, linear viscous damping | M/T², M/T |
| Torsional stiffness, rotational viscous damping per radian | M L²/(T² A), M L²/(T A) |
| Frequency, angular frequency | 1.0/T, A/T |

For a spring law expressed directly in solver coordinates, convert stiffness,
damping and free length separately. For an SI force expression, evaluate the
whole law in SI and divide the resulting force by M L/T² once. Applying both
procedures to the same law would scale it twice.

### Part preparation in isolation

[Part::nondimensionalize](../FreeCADMbD/Part.cpp) converts a fully populated
SI part before local initialization builds its mass matrix. Call it once per
fresh part, after sampling the SI model. It stages mass and the three
principal moments, asks [PartFrame](../FreeCADMbD/PartFrame.cpp) to prepare
its state, then installs the mass properties. A second conversion or a call
after mass matrix construction raises SimulationStoppingError. A failed
conversion can be retried after correcting the input.

The frame divides center-of-mass position, velocity and acceleration by
their respective scales. Orientation stays unchanged. With A = 1.0 rad,
dividing the Euler parameter rates by omega and alpha scales them by T and
T². The frame refreshes the rate matrices when T changes. Converted columns
are separate from shared input columns. Identity conversions keep the
original objects.

The [part tests](../tests/characteristic_dimensions_test.cpp) check a rotated
body with an offset center of mass, kinetic energy of 58.0 J, SI output
recovery and failure before committing the final coordinate.

### Constant gravity

After sampling the SI model and before local initialization, call
[ConstantGravity::nondimensionalize](../FreeCADMbD/ConstantGravity.cpp)
once per field. It divides each SI acceleration component by L/T².
The ASMT vector and any shared input columns retain their SI values.
An identity conversion keeps the original column. Invalid inputs leave
the field available for correction and retry.

With mass and gravity converted, the existing dynamic, static and initial
acceleration residuals all use m* g*. Multiplying this contribution by
the force scale recovers the weight in newtons.

### Marker offsets in isolation

After SI scale selection and before local initialization, call
[SpatialContainerFrame::nondimensionalizeMarkers](../FreeCADMbD/SpatialContainerFrame.cpp)
on the assembly frame and each part frame. This step is separate from part
state conversion. The container visits each distinct marker it owns,
including those absent from connectors. A marker shared by several end frames
contributes one offset. All offsets in a container must pass validation before
any replacement is installed. Failure leaves that container unchanged.

[MarkerFrame](../FreeCADMbD/MarkerFrame.cpp) divides the local offset rpmp
by L and preserves the orientation aApm. With L = 1.0 m it retains the
original column. Otherwise each marker receives a new column so that other
users of the SI column see no changes. For a standalone marker use
MarkerFrame::nondimensionalize instead of container traversal. A marker
rejects a second conversion and conversion after local initialization.
Repeated local initialization can rebuild the geometry from the same offset.

Fixed markers derive their world position directly from rpmp. For moving
markers [MarkerFrameq](../FreeCADMbD/MarkerFrameq.cpp) derives world position,
velocity and position derivatives from the prepared part state and rpmp.
The [marker tests](../tests/characteristic_dimensions_test.cpp) check these
relationships with a rotated body, shared columns and multiple end frames.
System prepares parameterized
end frames separately from marker offsets.

### Stage 8.3 contact geometry and parameter state

The preparation path accepts registered curve-curve contacts,
including initially separated contacts. It walks the markers on ground and
on moving parts to find every parameterized end frame, even when that frame
has no active equations. Each frame contributes one staged state. Conversion
requires unnumbered parameters and preserves the identity of the end frame.
The ordinary initialization passes refresh world positions and body derivatives.

[ContactGeometry](../FreeCADMbD/ContactGeometry.cpp) returns an immutable
solver geometry. Its local position and first, second and third derivatives
with respect to native parameters equal their SI counterparts divided by L.

- Circles and ellipses retain unwrapped radians and scale their radii.
- Two-point lines retain the dimensionless parameter and scale the origin
  and displacement. A legacy normalized direction represents a span of
  1.0 m. The numeric SI distance becomes the parameter in multiples of
  that span, so the solver derivative along the line has magnitude 1.0 m/L.
- Splines retain their knots, degree and periodicity. Scale the interpolation
  points and frozen polynomial coefficients by the same factor.
- Identity preparation can reuse custom geometry. Other scales require
  an explicit conversion implementation preserving parameter count and meaning.

[ContactFrameState](../FreeCADMbD/ContactFrameState.cpp) preserves the
native parameter values, multiplies rates by T and accelerations by T²,
and applies those rules to the accepted snapshot as well. It evaluates
the converted geometry before installation. The original ASMT data and
other users of the original geometry remain unchanged. Local tangent
lengths for error control come from the converted derivatives.

The [isolated checks](../tests/characteristic_dimensions_test.cpp) cover
profile derivatives, open and periodic splines, shared geometry, restoration
of a separated frame, failure before publication, and initialization of
the cam-follower assembly with identity and automatic scales.

### Stage 8.4 maintained contact and normal reaction

The [maintained-contact test](../tests/characteristic_dimensions_test.cpp)
loads a fresh [cam-follower assembly](../testapp/ASMT/camfollower_contact.asmt)
for each run. It prepares identity or automatic scales before initialization,
then solves the initial conditions and dynamics with errorTol = 1.0e-8.
The drive sets T = 2.0/π s under automatic scaling. Each run checks the
initial solution and 100 subsequent SI outputs at 0.04 s intervals.

The flat follower rests at the highest point of the elliptical cam. With
a = 1.0 m, b = 0.5 m, ω = π/2.0 rad/s, s = sin(ωt), c = cos(ωt) and
D = a² − b², the independent predictions are

    y = sqrt(a² s² + b² c²)
    v = D ω s c / y
    acceleration = (D ω² (c² − s²) − v²) / y
    N = (1.0 kg) (9.81 m/s² + acceleration)

Marker I is on the cam, so its vertical reaction is −N. Require positive
compression at every sample. Use the existing cam regression limits of
2.0e-6 m, 2.0e-5 m/s, 2.0e-3 m/s² and 2.0e-3 N for the four quantities
below. Also check cam angular velocity, lateral follower position and both
transverse force components.

Peak absolute errors in the Release verification run were

| Scales | hmax (s) | Height (m) | Velocity (m/s) | Acceleration (m/s²) | Normal force (N) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Identity | 0.01 | 2.48e-10 | 4.77e-8 | 1.29e-5 | 5.25e-6 |
| Automatic | 0.01 | 3.01e-10 | 3.45e-9 | 3.52e-5 | 6.21e-6 |
| Identity | 0.005 | 4.87e-12 | 3.64e-10 | 2.57e-6 | 9.51e-8 |
| Automatic | 0.005 | 4.28e-12 | 1.98e-9 | 3.64e-6 | 1.16e-7 |

All four sampled errors decreased under step refinement in each mode.
This verifies one maintained contact over a complete revolution.

### Stage 8.5 intermittent contact and event times

The [IntermittentScaling tests](../tests/contact_test.cpp) use a 2.0 kg roller
of radius 1.0 m moving horizontally at 2.0 m/s above a fixed line. Each
case starts with a fresh SI model. Both identity and automatic preparation
use the same physical inputs. Event records retain solver coordinates.
The checks multiply times by T, gaps by L, material normal velocities by
L/T and reactions by ML/T². The live physical clock reports seconds directly.

**Lift-off.** The applied vertical acceleration in m/s² is 10.0(t − 0.213)
with t in seconds. The test field reads the physical clock and divides the
applied acceleration by the acceleration scale before residual assembly.
The initial compressive reaction is 4.26 N. At 0.213 s the reaction reaches
zero between scheduled outputs. After release, with u = t − 0.213, the gap
is 10.0u³/6.0 m and the normal opening speed is 5.0u² m/s. At 0.5 s these
are approximately 0.0393998383 m and 0.411845 m/s. Check the inactive
equations, retired parameters, zero reaction and next scheduled output
at 0.55 s. Use maximum steps of 0.025 s and 0.0125 s.

**Touchdown.** Start at 0.1 s with a 0.3 m gap, zero vertical velocity,
3.0 rad/s spin and downward gravity of 9.81 m/s². The fall lasts
sqrt(2.0 × 0.3 / 9.81) s. Absolute touchdown time is approximately
0.3473096834 s and incoming normal velocity is −2.4261079943 m/s.
Compare the event time with the physical clock and the velocity with
the independent free-fall solution. With restitution unset, require the
impact diagnostic, zero gap within 2.0e-8 m, zero reaction and unprojected
motion. Use maximum steps of 0.04 s and 0.02 s. Impulse recovery remains
outside these checks.

Both tests use absolute and relative corrector tolerances of 1.0e-9.
The lift-off test uses integration tolerances of 1.0e-8. In the initial
touchdown trial at those settings, automatic scaling with hmax = 0.04 s
gave a spin error of 2.002605e-6 rad/s in Release and Debug, just above
the 2.0e-6 rad/s limit. The event time and normal speed passed. Spin uses
the interpolated quaternion derivative at touchdown. The final touchdown
test uses integration tolerances of 1.0e-10 for both scaling modes and
retains the original spin limit. Production settings are unchanged.

Maximum absolute Release errors across the two step limits per case were

| Quantity | Identity | Automatic |
| --- | ---: | ---: |
| Lift-off time (s) | 5.57e-11 | 1.70e-11 |
| Gap at 0.5 s (m) | 2.11e-8 | 4.13e-8 |
| Opening speed at 0.5 s (m/s) | 5.13e-8 | 1.02e-7 |
| Absolute touchdown time (s) | 6.75e-11 | 1.34e-10 |
| Incoming normal speed (m/s) | 8.24e-10 | 1.18e-8 |
| Spin at touchdown (rad/s) | 4.10e-9 | 4.85e-8 |

The smaller step limit did not reduce every error. These bounds describe
the sampled runs. The tests recover SI from the solver records explicitly.
The existing touchdown exception still prints solver time and velocity.

### Joint preparation

Before constraint creation, each entry in System's joint collection can
receive `JointIJ::nondimensionalize(units)`. The default implementation
leaves marker offsets to their owning frames. CompoundJoint, GearJoint,
RackPinJoint and ScrewJoint override the message to convert their own
lengths once.

### Compound joint distances

Call [CompoundJoint::nondimensionalize](../FreeCADMbD/CompoundJoint.cpp)
once after sampling the SI model and before global initialization creates
the constraints. The MbD joint divides distanceIJ by L. ASMT retains metres.
The distance must be finite and nonnegative, and the length scale must be
finite and positive. A failed conversion leaves the distance available for
correction and retry. Identity conversion counts as finalization.

SphSphJoint uses the converted distance directly. CylSphJoint, RevCylJoint
and RevRevJoint square it inside the planar constraint. The resulting
residual scales are L and L² respectively. The
[compound joint tests](../tests/characteristic_dimensions_test.cpp) check
both residuals and recover the same SI reaction using prescribed multipliers.

### Transmission joints

After sampling SI parameters, call `nondimensionalize(units)` on each MbD
transmission joint once, before global initialization creates its constraint.
ASMT retains the original signed lengths in metres. The joint converts only
its own parameters. The constraint establishes its reference value from the
prepared geometry during `postInput()`.

| Joint | MbD parameters | Residual scale |
|---|---|---|
| [GearJoint](../FreeCADMbD/GearJoint.cpp) | radiusI / L and radiusJ / L | 1.0 |
| [RackPinJoint](../FreeCADMbD/RackPinJoint.cpp) | pitchRadius / L | L |
| [ScrewJoint](../FreeCADMbD/ScrewJoint.cpp) | pitch / L, measured per turn | L |

The gear validates both radii and their quotient before changing either
radius. Both radii must be set and nonzero. Rack and screw conversions
preserve zero values. The screw equation retains its factor of 2π.
The [transmission tests](../tests/characteristic_dimensions_test.cpp)
exercise changes in orbit angle, relative rotation and translation.

### Translation and rotation limits

After ASMT evaluates its SI expressions, call
[LimitIJ::nondimensionalize](../FreeCADMbD/LimitIJ.cpp) once before global
initialization copies the bound into a constraint. TranslationLimitIJ divides
the bound and tolerance by L. RotationLimitIJ uses the fixed angular scale
of 1.0 rad. Conversion preserves the ASMT expressions, inequality direction
and active state. A failed conversion leaves both values available for retry.

During dragging the upper limit is satisfied when G < tol and the lower when G > −tol.
Equality at the tolerance threshold remains unsatisfied. This includes
equality at the bound when the tolerance is 0.0. The
[limit tests](../tests/characteristic_dimensions_test.cpp) exercise these
comparisons and the effect of activation on the equation count.

For a nonzero scheduled interval the solver independently verifies both
inactive and active limits at solved initial conditions, accepted steps and
reconstructed output states. It recalculates G from the current marker
geometry using the constraint's position residual. Translation is measured
along marker I's Z axis. Rotation uses the existing relative angle branch.
The signed excess is G for an upper bound and −G for a lower bound.
An excess equal to the tolerance is permitted in this check, so an exact
stop is admissible even with zero tolerance. Nonfinite residuals and excesses
above the tolerance stop simulation before the offending state is published.
Diagnostics use seconds, metres and radians.

This check does not locate the exact crossing, detect every excursion between
checked states, or apply an impact or sustained reaction. Initial-condition-only
runs retain their existing behavior so a pre-drag pose can start outside a stop.
Dragging retains identity scales. The solver's
translationLimit and rotationLimit step restrictions are separate parameters.

### Simulation schedule

Call [SystemSolver::nondimensionalizeTimes](../FreeCADMbD/SystemSolver.cpp)
once before local initialization, with the same T used by the physical clock.
For an integration run it divides tstart, tend, hout, hmin and hmax by T.
An explicit zero minimum remains zero. For initial conditions alone only the
equal endpoints are converted. The unused intervals retain their input values.

The solver validates the SI schedule first. It checks the converted endpoints
and intervals before committing any value, so a failed conversion can be
retried. Distinct endpoints must stay ordered in solver time and recovered
seconds. The first scheduled output must advance in both coordinates.
Local initialization calculates direction and toutFirst from the prepared
values. Restart times remain separate.

The [schedule tests](../tests/characteristic_dimensions_test.cpp) cover
both directions and rounding failures in either clock.

### Runtime time advancement

[BasicIntegrator](../FreeCADMbD/BasicIntegrator.cpp) checks a proposed step
from the accepted time before changing integration history. A DAE retry uses
the previous accepted time from the history. The
[integrator interface](../FreeCADMbD/IntegratorInterface.cpp) applies the
same physical progress check before replacing a scheduled output time.
After checking solver progress, compare the two timestamps converted to
seconds individually. A nonzero step in solver coordinates can still
produce identical seconds. Reject repeated seconds, overflow and nonzero
timestamps that underflow to zero. An exact crossing through zero is valid.

The system's physical clock supplies the seconds per solver time unit.
A standalone solver uses the scale saved during schedule conversion, or
1.0 before conversion. These checks do not move the clock. Collision steps
advance normal impulse at fixed physical time, so only the numerical
progress check applies to them.

### Movement per integration step

The default `rotationLimit` is π/6 radians (30 degrees) per body. The ASMT
translation default remains 1e9 m. These are internal step controls. Changing
them does not change the requested output times. The solver keeps explicit
limits and separately caps estimated prescribed relative rotation at π/3.
Two bodies rotating 30 degrees in opposite directions can move 60 degrees
relative to one another. For a simple axial drive the direction-cosine
residual is a signed sine of the angular discrepancy. At 60 degrees its
slope still has magnitude 0.5. At 90 degrees the slope vanishes.

Call [SystemSolver::nondimensionalizeMovementLimits](../FreeCADMbD/SystemSolver.cpp)
once with the same units used for the parts, before local initialization.
This conversion requires positive finite movement limits. It divides
translationLimit by L and rotationLimit by the angular scale of 1.0 rad.
Both converted limits must be representable before the solver installs them.
The linear and angular speed cutoffs are fixed at 1.0e-15 in solver
coordinates. They apply to the already nondimensionalized part rates.

For ordinary steps [PartFrame](../FreeCADMbD/PartFrame.cpp) ignores the
speed contribution below its corresponding dimensionless cutoff.
At a nonzero speed above the cutoff the translation cap in solver time is
(translationLimit / L) / (speed / (L/T)), which recovers the physical
duration after multiplication by T. Angular travel is likewise unchanged
by time scaling. The local rotational estimate includes angular acceleration,
using |ω| h + |α| h² / 2. Startup uses all nonzero initial rates and keeps
the starting movement bound across dynamic retries. Impulse integration
has its own step policy.

[MovementLimits](../FreeCADMbD/MovementLimits.cpp) samples the prepared
Euler rates at the ends, midpoint and quarter points of the proposed
interval. For each component the quadratic interpolant through the ends
and midpoint has Bernstein coefficients v0, 2 vm − (v0 + v1)/2 and v1.
Their largest absolute value bounds the rate for a cubic angle law.
The sum of component bounds allows for arbitrary Euler axis order.
Connected fixed-axis gear ratios increase the estimate when a follower
rotates faster. Quasi-static equilibrium clears body velocities, so the
solver checks the prescribed rates on every step, including translation.
At the beginning of a complete kinematic or quasi-static output interval,
the solver also evaluates the prescribed angles at the scheduled target.
This preserves expression errors at the target, such as division by zero,
before the solver tries to approach it through shrinking internal steps.
The checks restore the model clock before integration resumes.

These estimates cannot certify the winding of an arbitrary motion.
Unobserved oscillations, moving gear carriers and accelerations that change
inside a step can invalidate the estimates. Use a smaller `hmax` when
independent bounds on the motion require finer resolution. The solver
does not relax `hmin` to accommodate an incompatible movement cap.

### Symbolic kinematic inputs

After binding the native MbD quantity and selecting scales, call
[ASMTSymbolicFunctionIJ::nondimensionalize](../FreeCADMbD/ASMTSymbolicFunctionIJ.cpp)
once on each distinct ASMT quantity before constructing solver derivatives.
The native variable `xx` remains in solver coordinates. Its enclosing ASMT
expression returns SI values by multiplying by L for displacement, L/T for
linear speed, 1.0 for radians or 1.0/T for angular speed. Components use
the same scale as the corresponding scalar quantity.

An identity scale preserves the original expression. Finalization prevents
another conversion or a new binding through `createMbD()`. A fresh run needs
fresh wrappers. Formulas simplified before finalization retain the wrappers,
but derivatives computed beforehand must be rebuilt.

For parsed loads, call [ASMTForceTorque::nondimensionalizeInputs](../FreeCADMbD/ASMTForceTorque.cpp)
once per load after scale selection and before global initialization builds
derivatives. One ForceFunctionParser collects weak references across tension
and twist or all six general load components. A successful rebuild replaces
the registrations. A parse failure leaves the previous binding intact.
Finalization skips discarded inputs, prepares each distinct live object
once and publishes the scaled expressions only after all have succeeded.
The original formula strings and the physical clock remain unchanged.

The [load tests](../tests/force_torque_test.cpp) cover both parser paths.
The [isolated tests](../tests/symbolic_power_test.cpp) use fixed native values
to check scale selection independently of geometry and parser support.

### Applied force and torque outputs

After finalizing the SI inputs, call
[ForceTorqueIJ::nondimensionalize](../FreeCADMbD/ForceTorqueIJ.cpp) with
the same units before global initialization. It divides each complete
force law by M L/T² and each torque law by M L²/T². Inline tension and
twist use the same conversion as the components of a general load.
The constant multipliers preserve the live variables and their owners.
Global initialization differentiates the resulting solver expressions.

Output conversion prepares all components before installing any of them.
Scales must be positive and finite with representable reciprocals.
An identity scale preserves the formula object. Even at identity, conversion
finalizes the binding, so use a fresh load to change the formula afterward.
If output preparation fails, correct the output and retry that step only.
Input finalization is a separate operation.

ASMTForceTorque::dataFromMbD restores newtons and newton metres. The
[load tests](../tests/force_torque_test.cpp) check this round trip with
time, separation, radial speed and angular speed in an inline load.

## Time, expressions and equations

The [dependent physical-time proposal](MbDPhysicalTime.md) details the two
clock objects, their binding order and the tests required before adoption.

Use t* = t / T without shifting the origin. Preserve the sign of the integration
direction, zero minimum step and initial-condition-only semantics. Require
finite, strictly advancing scheduled times in both coordinates. Keep the
existing check for representable progress on every proposed step. Scaling
cannot recover two distinct physical times that round to the same SI value.

ASMTTime holds independent SI seconds. The solver's PhysicalTime node
evaluates T t* for bound expressions even when T is 1.0 s. An SI
expression must see all of its arguments in SI, including live kinematic
quantities. Convert its result at the typed consumer, where the dimension is
known. For a prescribed displacement f, the solver receives f(T t*) / L.
Its first and second time derivatives carry factors T/L and T²/L. Preserve
the units of integration constants, piecewise boundaries and spline knots.

### Prescribed displacement implementation

[PrescribedMotion::initMotions()](../FreeCADMbD/PrescribedMotion.cpp) installs
the displacement expressions on EndFramet or EndFrameqt. When L is 1.0 m,
the frame shares the original column. Otherwise the motion constructs a new
column from the original SI components and a symbolic reciprocal of L.
Repeated installation always starts from dispIJIBlks. Frequency selection
continues to inspect the SI expressions. Euler angles remain in radians.

The motion uses the registered system's units or, before registration, the
connected frame's system. Frame initialization differentiates the installed
expressions with respect to SymTime. No further conversion of those
derivatives is required. Direct assignments to frame blocks bypass this
conversion and must already use solver coordinates.

The [frame tests](../tests/physical_time_test.cpp) exercise both frame types
with L = 0.7 m and T = 0.3 s during initialization.

For example, take M = 10.0 kg, L = 0.1 m and T = 0.01 s. The motion
`x(t) = 0.1 sin(20.0 t)` in metres becomes `x*(t*) = sin(0.2 t*)`.
At t* = 0.0 expect solver velocity 0.2 and SI velocity 2.0 m/s.
At t* = π/0.4 expect solver displacement 1.0 and acceleration −0.04,
which recover 0.1 m and −40.0 m/s². PhysicalTime supplies SI seconds to
motion and load expressions. ASMT converts solver time at output.
System binds the physical clock provisionally during creation and finalizes
the same node after SI preparation, before item initialization. Expressions
built before selection follow the final scale. See the
[clock lifecycle](MbDPhysicalTime.md#scale-finalization).

For residual row r with scale R and unknown q with scale S, assemble r* = r/R
and Jacobian entry (S/R) ∂r/∂q. Apply the corresponding rate scales to velocity
and acceleration columns. Recover constraint reactions by virtual work. For
a constraint with scale C, its force-level multiplier scale is (M L²/T²)/C.
This distinguishes length constraints from dimensionless orientation constraints.

## Accuracy and tolerance contract

[ASMTSimulationParameters](../FreeCADMbD/ASMTSimulationParameters.cpp)
copies `errorTol` through `seterrorTol` to `errorTolPosKine`, `errorTolAccKine`,
`corAbsTol`, `corRelTol`, `intAbsTol` and `intRelTol`. These are solver controls.
Preparation leaves their numerical values unchanged. Time bounds in seconds
and physical movement limits undergo their own conversions.

`setAllTolForNDigit(n)` sets `errorTol` to the square of 10 raised to −n
and also sets `hmin` in seconds to the same number. For six digits this
requests `1.0e-12` and `1.0e-12 s` respectively. Setting `errorTol` alone
leaves `hmin` independent. The initial proposal retains its separate
`1.0e-6` solver-time floor, whose physical duration depends on T.

For quantities of order 1.0, `sqrt(errorTol)` is the intended accuracy
scale. A local weighted RMS test cannot guarantee that many significant
digits throughout a trajectory. Check positions, velocities, accelerations,
reactions and event times separately at common SI times. Near zero, use
absolute error budgets. Compare against independent references where available.

### Delayed translational momentum allowance

[BasicDAEIntegrator](../FreeCADMbD/BasicDAEIntegrator.cpp) multiplies the
weighted RMS of the estimated derivative of order k + 1 by
`h^(k+1)/(k+1)!`. The ordinary component denominator is
`w_i = intAbsTol_i + intRelTol_i |y_i|`. On the first successfully corrected
trial with finite estimated error above 1.0,
[DynIntegrator](../FreeCADMbD/DynIntegrator.cpp) activates the allowance
and scores that same derivative once more before deciding whether to reject.
The trial can still fail. No additional Newton solve is needed for rescoring.

For each translational momentum component use `max(w_i, rho_i)`, where
`rho_i = m |a0| u max(1.0, |qXi|)`. Here m and qXi are solver mass and
position, a0 is the current BDF derivative coefficient and u is binary64
unit roundoff (2 raised to −53). Holding history fixed, a position perturbation
propagates to momentum through m times a0. The 1.0 in the estimate represents
one characteristic length. This is a resolution estimate, with no bound on
accumulated error or on the effect of large coordinate offsets.

The integrator retains activation across rejected steps and the transition
from startup to normal integration. A fresh `preRun` resets it. Each evaluation
recomputes the allowance using the current coefficient. A temporary tolerance
vector preserves the configured weights. Rotational momentum, Newton tolerances
and excluded components are unchanged. The shared norm can affect step size
and order. Dynamic runs with identity, prescribed or automatically selected
units use the same rule. Activation requires a usable system with a finalized
physical clock. Identity runs finalize the clock without selecting scales.
Collision integration keeps the ordinary weights.

## Verification checks

### Prepared model checks

The [PreparedModel tests](../tests/characteristic_dimensions_test.cpp) create
ASMT graphs, prepare units, repeat initialization until the graph stabilizes
and call postInput(). They evaluate the following independent reference cases
without solving for initial conditions or taking an integration step.

- A rotating 5.0 kg body moving at 20.0 m/s with principal inertia
  500.0 kg·m² and spin 2.0 rad/s has linear momentum 100.0 kg·m/s,
  angular momentum 1000.0 kg·m²/s about its center and kinetic energy
  2000.0 J. A uniform acceleration field of 40.0 m/s² contributes 200.0 N.
  Check identity, each scale independently and all three together. Verify
  the SI schedule, dimensionless tolerances and recovered ASMT state.
- The horizontal point pendulum has mass 0.2 kg, radius 0.2 m and initial
  angular speed 2.0 rad/s. Its center acceleration is (−0.8, −9.81, 0.0)
  m/s² and its angular acceleration is −49.05 rad/s². Supply the analytical
  accelerations and multipliers, then check the 13 assembled equations,
  selected Jacobian entries, and the 0.16 N reaction on the support.
  An imposed 0.5 m/s² vertical acceleration error must produce a −0.1 N
  force residual and a 0.5 m/s² pivot residual. A separate imposed couple
  checks torque output. Repeat with identity, prescribed and automatic scales.
- The coastharbor2 drive selects T = 1.0/(2.0 π) s. Recover the displacement
  and both time derivatives of the 0.1 m sinusoid at four physical times.

These are checks of the prepared equations and SI boundary. The supplied
accelerations and multipliers are reference inputs. Trajectory accuracy and
the solver's ability to find these values require separate runs.

### Isolated free-body integration

The [FreeBodyDynamics tests](../tests/characteristic_dimensions_test.cpp)
prepare a fresh 5.0 kg body for each run. They record the input row, solve
initial conditions, record that solution, and run the dynamic integrator.
The ASMT input acceleration is a zero initial guess. Check the calculated
acceleration starting at the initial-condition row.

The first case uses an upward x axis and releases the body from 10.0 m
under −9.81 m/s² for 1.0 s. The second applies the constant axial force
defined below from 2.0 s to 2.5 s. Each case exercises identity scales,
T = 0.5 s, M = 5.0 kg and L = 10.0 m separately and together. At the
combined scales, repeat with hout halved from 0.125 s to 0.0625 s and,
in a separate run, tighten errorTol from 1.0e-10 to 1.0e-12.

At every solved output compare the recorded SI trajectory to constant
acceleration kinematics and check work against the change in kinetic energy.
Use a relative tolerance of 1.0e-6 plus absolute allowances of 1.0e-6 m,
1.0e-6 m/s, 1.0e-5 m/s² and 1.0e-3 J respectively. Check the prescribed
output times within 1.0e-12 s. The tests report maximum absolute errors
for each run. Denser sampling can reveal larger interpolation errors.
This test path leaves the scheduled simulation entry points unchanged.

### Isolated point-pendulum integration

The [PendulumDynamics test](../tests/characteristic_dimensions_test.cpp)
uses the horizontal point pendulum with a 0.2 kg bob, a 0.2 m arm, zero
initial speed and gravity of 9.81 m/s². The in-memory assembly carries no
saved results tied to a particular output interval. Repeat the 2.0 s
trajectory with identity scales and automatically selected M = 0.2 kg,
L = 0.2 m and T = sqrt(L/g). Use the same physical step bounds for both.

Compare every solved SI output against the elliptic-function solution in
[ExactPendulum](../FreeCADMbD/ExactPendulum.h). Its angle θ is measured from
downward vertical. The reported body angle is θ − π/2. The pivot is the
body origin. Include its measured position and velocity when reconstructing
the bob's trajectory and mechanical energy. Zero potential is the release
height. The analytical support force is m(Lω² + g cos θ) times the radial
unit vector (sin θ, −cos θ, 0.0). The ideal pivot transmits no couple.
Check the moment about the ground marker against the measured pivot offset
crossed with the force to within 1.0e-10 N·m. At errorTol = 1.0e-12 also
require the total moment magnitude to stay within 1.0e-10 N·m of zero.

At errorTol = 1.0e-12, test output intervals of 0.02 s and 0.01 s. Maximum
absolute error budgets are 1.0e-5 rad, 1.0e-4 rad/s, 1.0e-3 rad/s²,
2.0e-6 m pivot displacement, 4.0e-6 m bob position, 1.0e-4 N support force
and 1.0e-5 J energy drift. At 0.02 s intervals, check improvement from
errorTol = 1.0e-10. For automatic scaling at errorTol = 1.0e-12, also
require each peak error divided by its characteristic scale to be below
1.0e-6 on both grids. Use 1.0 rad, 1.0/T, g/L, L for both positions, mg
and mgL respectively. This measures accuracy relative to fixed scales
even where the instantaneous value crosses zero.

### Comparing saved ASMT results

Saved rows remain attached to their original SI time grid across runs.
Compare input with input independently of the synthetic first timestamp.
Compare the initial condition or static result with the first solved row
at the same time. For dynamic output, search the remaining saved times
in their original forward or backward order. Accept the nearest time only
within 32.0 times double precision machine epsilon times the larger absolute
timestamp, allowing for roundoff in scheduling and conversion to seconds.
Skip missing rows and unmatched times without interpolation. The comparison
does not change the current output grid or the solver's error tolerance.

### Stage 6 file-backed simulations

The [file-backed tests](../tests/characteristic_dimensions_test.cpp) load
fresh assemblies from the primary ASMT collection. Each run selects identity
or automatic scales before graph initialization. The tests use hmin =
1.0e-12 s and preserve the files' saved SI time grids. Production selection
is unchanged.

- **pointPendulumRevJt_XY.asmt** uses gravity to set T. Repeat the horizontal
  release test above at 0.01 s output intervals against the file's 0.02 s
  grid, including the analytical reactions and energy checks.
- **pistonKineXY.asmt** uses the prescribed drive to set T = 1.0/(2.0π) s.
  With crank pin (x, y) = 0.8 (cos(2.0πt), sin(2.0πt)) m, the slider ordinate
  is y + sqrt(1.3² − x²) in meters. Compare with this function and its first
  two derivatives at 0.04 s and 0.02 s intervals over one revolution.
  Check saved rows at shared times too. At errorTol = 1.0e-12 the absolute
  limits are 1.0e-7 m, 1.0e-6 m/s and 1.0e-4 m/s² along the slide, with
  1.0e-8 m allowed transverse X displacement.
- **springdamper.asmt** uses initial speed to set T = L/(3.0 m/s).
  The 2.7553207130286 kg slider has equilibrium height 1.0 − mg/k in meters.
  Solve m u″ + c u′ + k u = 0.0 about that height with k = 100.0 N/m,
  c = 10.0 N·s/m, initial height 0.72970303805189 m and velocity −3.0 m/s.
  Check the underdamped solution and the vertical force on ground
  −m(g + u″) every 0.03 s for 3.0 s. Require all four peak errors to decrease
  under refinement. The following absolute regression limits reflect the
  completed runs and do not establish a general accuracy guarantee.

| errorTol | Scales | Height (m) | Speed component (m/s) | Acceleration (m/s²) | Force (N) |
| --- | --- | ---: | ---: | ---: | ---: |
| 1.0e-6 | Both | 5.0e-4 | 3.0e-3 | 1.0e-1 | 5.0e-2 |
| 1.0e-9 | Both | 3.0e-6 | 3.0e-5 | 2.0e-3 | 5.0e-4 |
| 1.0e-10 | Both | 1.0e-6 | 1.0e-5 | 5.0e-4 | 1.0e-4 |
| 1.0e-12 | Both | 3.0e-8 | 3.0e-7 | 3.0e-6 | 1.0e-5 |

### Rotational momentum at startup

The slider guide holds the orientation fixed. A Newton increment smaller
than half an orientation component's floating-point spacing can leave that
component unchanged while updating its conjugate momentum. The first BDF
coefficient has magnitude 2/h, so shortening the step can amplify this
inconsistency. At `errorTol = 1e-12` the original first trial on Windows
had a rotational contribution of 35.77 (identity) or 102.08 (automatic)
in units of the weighted integration error.

On a corrected first trial rejected for excessive truncation error,
measure the rotational momentum rows of the final residual before
prediction overwrites the trial state. For each included row use
`r = pE - mE qEdot` and `w = atol + rtol abs(pE)`. Divide the Euclidean
norm of these ratios by the square root of the number of **all** active
integration components, as in the full RMS. An undriven system needs
both this measured contribution and the predicted roundoff estimate
to reach one for the [startup constraint correction](ASMT-simulation-survey.md#startup-constraint-correction)
to activate. The measured trigger applies only to the next attempt.
The solver retains the original position checks and integration weights.

The trajectory test checks the four tolerance levels above in both
accuracy modes. These are local solver tolerances. At very tight settings,
roundoff can limit further improvement in individual output peaks.

### Spring-damper convergence diagnostics

From the build's tests directory, run
`./Release/test_run.exe --gtest_filter=PreparedModel.SpringDamperCorrectorDiagnostics`.
The [test](../tests/characteristic_dimensions_test.cpp) installs a
[tracing corrector](../tests/SpringDamperTrace.h) on a disposable graph.
The production corrector makes each convergence decision. After integration
the test replays the captured states and rates, verifies the residuals and
checks the axial stiffness and damping derivatives in solver coordinates.
The diagnostic requires completion at 1.0e-10 and 1.0e-12 in both scaling
modes. It records the original position residuals for replay even when the
corrector blends them with velocity equations. The historical traces below
describe earlier solver versions before the startup correction.

The trace uses zero-based indexing. Columns 3–6 are momenta conjugate to
the Euler parameters in columns 10–13. Rows 10–13 are their generalized
moment balances. The reported ratio divides each absolute residual by
the componentwise backward-error limit in DAECorrector. Values above 1.0
fail that row's check. The trace evaluates these ratios even on iterations
where the production corrector did not need the fallback.

| Scaling | errorTol | Newton updates | Attempts reaching iteration limit | Outcome |
| --- | --- | ---: | ---: | --- |
| Identity | 1.0e-10 | 327 | 9 | Minimum step |
| Identity | 1.0e-12 | 373 | 88 | First-step retries exhausted |
| Automatic | 1.0e-10 | 542 | 10 | Completed |
| Automatic | 1.0e-12 | 363 | 84 | First-step retries exhausted |

In these Release runs all 191 exhausted attempts alternated the first two
Euler parameters by opposite increments of 1.11022302e-16 over the last
three updates. The largest weighted correction was in column 3 or 4.
Row 12 exceeded the limit every time, accompanied by row 13 in 177 cases.
For automatic scaling at 1.0e-12 the first attempt ended with a row 12
residual of 2.53519422e-20, about 1.228 times its limit. This is consistent
with differentiation amplifying rotational roundoff as steps shrink.
The observations do not establish which constraint initiated the alternation.

The numerical Jacobian uses separate centered differences of the residual
with respect to state and rate, combined using the captured BDF coefficient.
Errors are divided by the largest of 1.0 and both derivative magnitudes.
At the first exhausted attempt in each case the maximum combined error
was below 4.15e-7. The test enforces a 1.0e-5 limit at the first update and
first exhaustion. Later comparisons are diagnostic only. Opposing terms
reach 1.5e13 in some retries and can erase the finite difference entirely.
The largest absolute BDF coefficient is checked with two perturbation
sizes to reveal this loss of resolution.

### Does differentiation history explain the backward-error failures?

The [test-only trace](../tests/SpringDamperTrace.h) evaluates alternative
row limits after the solve. Run the filter
`HistorySensitivity.*:PreparedModel.SpringDamperCorrectorDiagnostics:FreeCADMbD.daeCorrectorRoundoffConvergence`.
Each recorded rate is reconstructed from the active difference operator
and compared with the rate actually used by the corrector.

Let F(y,v) be the DAE residual with rate

    v = sum_k beta_k (y_k - y) + gamma v_p
    alpha = -sum_k beta_k
    J = F_y + alpha F_v

The startup operator uses one past derivative v_p at the oldest state
in its stencil. Ordinary steps omit that term. In a Newton iteration the
history is fixed. Perturbing the current state by dy changes the residual
to first order by J dy. The existing fallback therefore uses the scale

    C = |J| max(|y|, a)

where a is the componentwise corrector absolute tolerance. Absolute values
and maxima are elementwise. The row passes when |F_i| <= 8.0 epsilon C_i.
This row test is applied only after the ordinary convergence check fails
and the correction stalls. Passing individual row bounds does not prove
that one common perturbation satisfies the entire system.

For comparison define H and three alternative scales, keeping the same
epsilon multiplier and checking every row.

    H = sum_k |beta_k| |y_k| + |gamma| |v_p|
    stored     = C + |F_v| H
    arithmetic = C + |F_v| (sum_k |beta_k| |y_k - y| + |gamma| |v_p|)
    split      = (|F_y| + |alpha| |F_v|) max(|y|, a)

The stored variant allows independent relative perturbations of old data.
The arithmetic variant measures the magnitude of the terms actually summed.
The split variant probes cancellation between the two current Jacobian
blocks. A fourth variant, floored, substitutes max(|y_k|, a) for |y_k| in H.
No state tolerance is applied to a derivative. These are sensitivity
experiments. They do not account for coefficient errors, correlated errors
in accepted steps, or propagation of earlier integration errors.

**Observed decisions at the final Newton update of each exhausted attempt**

| Scales | errorTol | Exhausted | Stored passes | Arithmetic passes | Split passes | Floored passes |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Identity | 1.0e-10 | 9 | 0 | 0 | 0 | 2 |
| Identity | 1.0e-12 | 88 | 0 | 0 | 0 | 6 |
| Automatic | 1.0e-10 | 10 | 0 | 0 | 0 | 0 |
| Automatic | 1.0e-12 | 84 | 0 | 0 | 0 | 1 |

At the first automatic attempt with errorTol = 1.0e-12, the absolute row 12
residual was 2.5351942230e-20. The current limit was 2.0645528967e-20.
The stored variant increased it to 2.0645792655e-20, while the floored
variant raised it to 4.1291045738e-20. The floor can double a limit even
with exactly zero current and past data, as the injected residual in
`HistorySensitivity.ZeroHistoryAndAlgebraicRows` demonstrates.

Retain the existing criterion. The replay provides no evidence for a
history correction based on these estimates. It also cannot predict
trajectory completion after a different acceptance decision.

### Two-state quaternion cycle in the slider

Run the diagnostic from the repository root in PowerShell. Use a separate
log for each build configuration.

```powershell
./build-vs/tests/Release/test_run.exe '--gtest_filter=PreparedModel.SpringDamperCorrectorDiagnostics' *> build-vs/slider.log
node tools/check-slider-orientation.mjs build-vs/slider.log
```

The [trace](../tests/SpringDamperTrace.h) isolates the four orientation
equations after the live run. Row 14 is normalization. Rows 17, 18 and
19 constrain the direction cosines for axis pairs (1,0), (2,0) and (2,1).
These rows involve only the four Euler parameters. At the first exhausted
attempt of each case, the isolated corrections to the first two components
match the full Newton corrections within 1.0e-26.

With automatic scaling and errorTol = 1.0e-12 the first two components
are 0.70710678118654757 and 0.70710678118654746 in state A, reversed in B.
The third component also changes by six representable spacings. Both
states produce a binary64 normalization residual of 0.0. The independent
evaluation gives approximately −2.02931e-17 for both.

| State | Row 18 in MbD | Row 18 at high precision | MbD correction to first component |
| --- | ---: | ---: | ---: |
| A | −1.80411242e-16 | −1.15375882e-16 | −6.37850061e-17 |
| B | 2.63677968e-16 | 1.98642609e-16 | 9.32242397e-17 |

Each correction exceeds half the local spacing, 5.55111512e-17. Row 18
selects the Y component of the moving marker's X axis. Writing the
scalar-last quaternion as (a,b,c,d), an isolated substitution of
(b−a)(b+a) + (d−c)(d+c) for rotation entry (1,1) reduces the magnitude
of the correction from A to 4.07915344e-17. The large components then
remain fixed, but the small ones still alternate.

The search includes every representable value between the captured
components plus one neighbor on each side. For the observed pair this
is 4 × 4 × 9 × 3 = 432 quaternions. All satisfy the four componentwise
backward-error limits. None gives four exact computed zeros or remains
unchanged after the current orientation Newton update. Factoring the
single diagonal entry keeps the two large components fixed for 27
candidates and all four fixed for none.

The [independent replay](../tools/check-slider-orientation.mjs) reads the
binary64 marker matrix and both observed quaternions from the trace.
It evaluates the quadratic equations and solves the four-variable Newton
system with 320 and 448 fractional bits. Both inputs round after one
update to the same nearby binary64 quaternion

    (0.70710678118654757, 0.70710678118654746,
     -9.8130778667736194e-18, 2.9439233600320878e-17).

The next corrections in local floating-point spacings are approximately
(−0.303, 0.432, −0.403, 0.079). Rounding the updated state leaves all
four components unchanged. This shows that evaluation precision can
determine whether the isolated orientation update cycles. The result
does not establish convergence of the complete DAE or a production fix.

### Accuracy of the complete quaternion rotation matrix

The [opt-in C++ experiment](../tests/quaternion_audit.cpp) uses the actual
EulerParameters caches, the analytical matrix derivatives and the precise
sparse solver on the isolated four-equation orientation block. The
[audit driver](../tools/check-quaternion-matrix.mjs) reads the preceding
slider log and independently evaluates all nine scalar-last matrix
polynomials and the three joint direction cosines with exact integer
products. It scales each input by 2^256, verifies exact representation
and compares with binary64 rounding only after summation. The general
set contains 565 quaternions including slightly non-unit iterates,
coordinate rotations and near cancellation. The local set contains the
432 slider neighbors above. All cases use the same slider marker axes.

Run the following from the repository root after generating the slider log.
The audit target is excluded from default builds.

```powershell
cmake -S . -B build-vs
cmake --build build-vs --config Release --target quaternion_audit --parallel 1 -- /nr:false
node tools/check-quaternion-matrix.mjs build-vs/tests/Release/quaternion_audit.exe build-vs/slider.log
```

Each miss below means a difference from the correctly rounded reference.
The denominators are 8,973 matrix entries and 2,991 direction cosines.
The final column counts starts that reached an unchanged binary64
quaternion within 12 isolated Newton updates under the original
normalization and matrix conditioning. It does not count DAE steps.

| Calculation | Matrix misses | Cosine misses | Settled starts out of 432 |
| --- | ---: | ---: | ---: |
| Existing B times C transpose | 3,779 | 2,025 | 0 |
| Factored diagonals and paired off-diagonal products | 2,577 | 1,708 | 216 |
| Fused multiply-add in the original dot order | 2,932 | 1,986 | 0 |
| Compensated matrix, ordinary marker product | 0 | 1,385 | 216 |
| Ordinary matrix, compensated marker product | 3,779 | 2,039 | 0 |
| Both compensated, rounding between products | 0 | 1,349 | 118 |
| Carry matrix expansions through the marker product | 0 | 0 | 216 |

The compensated calculation keeps the low part of each product using
std::fma and accumulates a floating-point expansion with TwoSum. The
carry variant multiplies the individual expansion terms by the marker
entries before rounding the dot product. The counts are empirical for
these finite inputs. No general correct-rounding or speed claim follows.

**Separate controls.** The driver repeats all seven methods with and
without compensation of the normalization residual and with and without
retaining tiny Jacobian entries. The compensated normalization sums the
four squares together with −1.0 before rounding. On the carry variant,
compensating normalization alone settles all 432 starts at the same
quaternion, one spacing away from the independent reference in component
2 (zero based). Retaining entries alone settles 216 starts at the
reference. Together, all 432 reach the reference. Both captured states
reach it in one update and remain fixed on the next. With the original
matrix evaluation neither control nor their combination settles any start.

The retention control sets the threshold to the smallest positive normal
double only on the disposable 4-by-4 solver. In
[GESpMatParPvPrecise](../FreeCADMbD/GESpMatParPvPrecise.cpp) the same
setting controls both sparse row filtering and singular-pivot rejection.
Keep the production threshold unchanged. Before considering adoption,
test a full spring-damper integration with a diagnostic implementation,
preserve singularity checks, and measure accuracy, retry counts and cost.

### Stage 7 static and quasi-static verification

The [StaticMechanism tests](../tests/characteristic_dimensions_test.cpp)
use fresh assemblies, identity and automatic scales, and errorTol = 1.0e-12.
They follow the quasi-static run sequence after isolated preparation and
check SI output times and preservation of the original saved time grid.

- **Static gravity balance.** The three sliders in springsStatic.asmt start
  in equilibrium. Let W = 2.7553207130286 × 9.81 N and w = 0.61229349178414
  × 9.81 N. The independent spring carries W, the upper spring in the series
  pair carries W + w and the lower carries w. Divide by the respective
  stiffnesses of 100.0, 150.0 and 50.0 N/m for the extensions. Check all
  three heights within 1.0e-9 m and marker I forces within 1.0e-8 N. With
  equal start and end times the selected time scale is 1.0 s.
- **Transverse loading.** Apply (4.0 + 2.0 t) N along X to the independent
  slider with t in seconds. The guide carries the entire transverse load
  while the spring height stays fixed. Check the reaction on ground and
  the height at 0.0, 0.05 and 0.10 s. Gravity sets the automatic time scale.
- **Prescribed motion.** Check the pistonKineXY.asmt slider against the
  Stage 6 crank geometry every 0.02 s over one revolution within 1.0e-7 m.
  This checks prescribed position only. Reactions during imposed motion
  remain unverified.

- **Additional vertical load.** Apply a constant downward 5.0 N to the first
  slider in the transverse loading case. The 100.0 N/m spring must extend
  another 0.05 m. Check the height of 0.679703038051894 m within 1.0e-9 m
  and the vertical force on ground of −(W + 5.0 N) within 1.0e-8 N.
  Check the static solution alone and every solved row through 0.10 s at
  intervals of 0.05 s and 0.025 s, including the initial static solution.

**Static regularization.** [StaticICNewtonRaphson](../FreeCADMbD/StaticICNewtonRaphson.cpp)
initializes every entry of the generalized coordinate diagonal to 1.0e-9,
following [MbDStaticICNewtonRaphson2](../smalltalk/xMbD.st#L32387).
Each static solve captures its starting configuration once. The residual
includes the negative weighted displacement from that configuration and
the Jacobian includes the corresponding negative diagonal. The tests check
the diagonal directly and use physical force balance for expected results.

Previously the static solver reused the position assembly weights from
[Part::fillqsuWeights](../FreeCADMbD/Part.cpp). The first slider received
1.001e6, leaving almost the entire additional 5.0 N unbalanced. For a
translation, the effective SI stiffness of a weight w is w M/T². Even
the restored small weight can matter for very soft mechanisms. The
checks above establish accuracy for these fixtures only.

### Integration readiness

**Identity baseline.** Check candidate dimensions independently while confirming
that the active runtime scales remain 1.0. Exercise empty, zero, repeated and
extreme finite samples, missing endpoints, invalid inputs and repeated runs.
Include forward, backward, initial-condition-only and drag paths. Record any
differences between the documented rules and current behavior as open work.

**Independent analytical fixture.** Use masses 1.0 kg and 7.0 kg, endpoint
offset lengths 2.0 m and 14.0 m, and output interval 0.5 s. The two RMS values
are 5.0 kg and 10.0 m. With those scales, the expected velocity, acceleration,
inertia, force and torque scales are 20.0 m/s, 40.0 m/s², 500.0 kg·m²,
200.0 N and 2000.0 N·m. Use these scales separately on a free 5.0 kg body
with a constant 200.0 N axial force and no other loads.

| Quantity | SI at start | SI after 0.5 s | Solver at start | Solver after 0.5 s |
| --- | ---: | ---: | ---: | ---: |
| Time | 2.0 s | 2.5 s | 4.0 | 5.0 |
| Position | 10.0 m | 25.0 m | 1.0 | 2.5 |
| Velocity | 20.0 m/s | 40.0 m/s | 1.0 | 2.0 |
| Acceleration | 40.0 m/s² | 40.0 m/s² | 1.0 | 1.0 |

Use constant-acceleration kinematics and check that the kinetic energy gain
equals the applied work of 3000.0 J. Repeat the trajectory as a prescribed
SI motion to check the expression and both derivatives. Separately apply
2000.0 N·m about a principal axis with inertia 500.0 kg·m² from rest. Expect
4.0 rad/s², 2.0 rad/s and 0.5 rad displacement after 0.5 s.

**Scaled integration.** Compare identity and nonidentity runs against the
analytical solutions, then check constrained reactions, contact impulses,
event timing, SI output histories and retry recovery. Vary T, M and L
independently. Repeat with different output intervals at common SI times.
Use exact comparisons for the representable fixture conversions. For integrated
results, specify absolute tolerances in each reported SI unit and a relative
tolerance before running, then demonstrate convergence under refinement.
Agreement between two runs alone cannot establish physical correctness.

## Regression checks for future changes

1. **Units arithmetic.** Exercise both directions with independently supplied
   M, L and T. Use the analytical fixture above and vary each factor alone.
   Check invalid factors, representable extreme products and failure without
   partial publication. Round-trip agreement alone can hide a wrong exponent.
2. **State and geometry.** Check SI source preservation, repeated markers,
   frame offsets, mass, inertia and gravity. Repeat initialization and rebuild
   after a failed run. Confirm identical solver inputs on each fresh run.
3. **Clock and physical laws.** Check the sinusoid above, a nonzero start,
   backward time, spline knots, event times and both forms of the spring law.
   Verify the original and converted coastharbor2 models still select
   T = 1.0/(2.0 π) s from their SI drive before conversion.
4. **Equations and controls.** Check Jacobians by independent differentiation,
   reactions by force and moment balance, and limits on both sides of their
   SI tolerances. Exercise step bounds, retries and representable progress.
5. **End-to-end recovery.** Use an isolated scaled run for each supported
   mode. Compare trajectories, events and saved SI histories at common times.
   Record convergence under refinement, iteration counts and rejected steps.
   Claim a conditioning improvement only with a measured comparison using
   the same model, physical error budget and solver settings.

These tests assess numerical equivalence. Physical validation of a mechanism
needs independent physical data.
