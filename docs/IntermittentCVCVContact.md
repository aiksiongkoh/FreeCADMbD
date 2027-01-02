# Intermittent curve-curve contact and frictionless collision

## ASMT binding

`ASMTIntermittentCurveCurveContact` derives from `ASMTContact` and creates an
`IntermittentCVCVContact`. It is stored in the assembly's `constraintSets` collection
and serialized under `ConstraintSets / GeneralConstraintSets`, separately from
maintained ASMT joints. The assembly includes it in solver creation, cleanup,
connector lookup, result updates, comparison, and `ContactSeries` output/reload.

Example (indentation is relative to `GeneralConstraintSets`):

```text
IntermittentCurveCurveContact
    Name
        RollerContact
    MarkerI
        /Assembly/Roller/ProfileMarker
    MarkerJ
        /Assembly/Track/ProfileMarker
    InitiallyInContact
        false
    coeffRestitution
        0.5
```

Both markers must be distinct `ASMTCurveMarker` objects on different supporting
bodies. Their reference curves supply the geometry and their `s` values supply
initial parameter seeds. The solver requires dedicated contact end frames.
Existing circle, ellipse, and infinite-line profiles are supported, subject to
the local branch and parallel-plane restrictions described below.

`InitiallyInContact` is `true` or `false`; it selects `With` or `WithSeparated`.
`coeffRestitution` is a finite number in `[0,1]`, or `Unset` for detection-only
operation. Both fields are required in the file. Programmatic defaults are
initially in contact with restitution unset. These are initial settings, not a
restart snapshot of the solver's current intermittent state.

```cpp
auto contact = ASMTIntermittentCurveCurveContact::With();
contact->name = "RollerContact";
contact->owner = assembly.get();
contact->setMarkerI(rollerCurveMarker);
contact->setMarkerJ(trackCurveMarker);
contact->initiallyInContact(false);
contact->coefficientOfRestitution(0.5);
assembly->constraintSets->push_back(contact);
```

## Solver behavior

`IntermittentCVCVContact` derives from `CVCVContact` and owns a polymorphic
`CVCVContactState`. It starts in `CVCVInContactState`, using the base joint's
four constraints. `CVCVSeparatedState` represents released contact. The joint,
its end frames, and its geometric constraints keep their identities through
release; constraints are parked rather than destroyed.

Create a contact with `IntermittentCVCVContact::With(frameI, frameJ)` and add it
to the system with `System::addContact`. Both end frames must be curves, on
different supporting bodies in the same system. Give each intermittent contact
its own end frames. Sharing a supporting body or immutable geometry with other
contacts is supported; sharing the actual contact end frames is rejected.

The initial condition is maintained contact, with the intended normal branch
selected by the input parameters. A compressive reaction keeps contact active.
A reaction below -1e-7 in solver force units releases contact and repeats the
initial-condition solve with the contact equations removed.

For an initially separated configuration use `WithSeparated(frameI, frameJ)`.
It contributes no contact equations and preserves the input body velocities.
Initial penetration is rejected. At zero initial gap, closing motion requires
impact response; near-zero normal speed requires contact admissibility
assessment. Opening motion is allowed.

During dynamics the solver checks the dense normal reaction at the step
boundaries and its interior extrema, in integration order. The reaction is
the first derivative of the integrated multiplier, so both BDF interpolants
give a polynomial of degree at most the integration order minus one.
The solver locates extrema in the normalized coordinate
`s = (time - current) / (current - previous)`, which runs from −1 to 0
in either direction. It confirms tension below −1e-7 in solver force units
using the original interpolant and locates the zero of the reaction.
This can detect a brief tensile interval between compressive endpoints.
The check only resolves features represented in the dense output.

The solver interpolates positions and
velocities to the event, releases all four equations, removes the two curve
parameters from the dynamic unknowns, and recomputes consistent initial
conditions. A fresh integrator discards history for the old equation set and
continues the output schedule. Release does not apply an impulse.

`isInContact()`, `liftOffTime()`, and the inherited compression-positive
`contactForce()` expose the state and reaction. A separated joint reports zero
contact force and contributes no contact constraint equations.

`separation()` returns zero in contact. After release it performs a local
normal-aligned parameter search for profiles with parallel supporting planes.
Its signed gap is `(rJ - rI).normalI`, positive on the separated side of the
chosen opposing-normal branch. The search starts at the stored parameters and
updates them only on successful convergence. It rejects tilted profile planes,
nonunique parameter pairs, and the wrong normal branch. It does not perform a
global profile search or classify solid interiors.

The separated state monitors the signed gap for a crossing toward penetration.
A nonpositive end gap uses the existing endpoint bracket. For a positive
end gap the solver also checks for penetration and return inside the step.
For a moving circle against a fixed line, the normal BDF interpolant can
exclude a whole step. The solver projects the body translation onto the
line normal and subtracts a bound on the marker offset and circle radius
scaled by the squared quaternion norm. On the unit interval, adding only
negative nonconstant polynomial coefficients to the constant gives a lower
bound. Only clearance above the gap threshold plus a roundoff margin skips
the search.

Otherwise, the solver samples the midpoint and uses cubic Hermite fits to
gap and normal velocity on each half to suggest trial times in integration
order. It refines closing-to-opening turns using the actual normal velocity.
An interior impact needs a positive gap followed by measured penetration
deeper than the largest of the separation tolerance, twice the corrector
scale `absTol + relTol*S`, and `64*epsilon*S`. Here `S` is the maximum of
one solver length, endpoint profile radii from their local origins, absolute
gaps and absolute normal speeds times the step duration. This threshold
estimates uncertainty and does not change the integration tolerances.
An unresolved near-zero minimum with closing and opening endpoint speeds
produces a diagnostic and no impulse. A real penetration below this threshold
can be missed. Conversely, accumulated trajectory error can exceed the
threshold and make grazing appear to be a collision. For near-grazing
events, check convergence from the initial state with smaller maximum
steps and tighter integration and corrector tolerances.

The solver bisects the actual gap, recalculating the geometry at each
dense-output trial time. Trials restore the physical state,
time, and caches, including on failure, and do not modify parameter seeds. The
seeds advance at accepted states before the next step starts.

For both lift-off and touchdown, bisection stops when the bracket width is
at most 1e-12 of its original width or there is no representable midpoint.
The returned time is on the nonpositive side in the integration direction.
Changing the time origin no longer multiplies the requested bracket width.
Absolute timestamp resolution and integration error still limit accuracy.

With restitution unset, touchdown stops at the event state with a `SimulationStoppingError`.
`touchdown()` then contains the event time, relative material normal velocity
(J minus I along I's normal), and `impactRequired`. Speeds with magnitude above
1e-6 in solver velocity units require impact response. Near-zero speeds require
an admissibility assessment. The diagnostic identifies which response is needed
and reports the absolute event time in seconds and normal velocity in m/s.
The velocity excludes curve-parameter rates, and no contact equations are
reactivated or body velocities projected at the encounter.

Enable collision response with `joint->coefficientOfRestitution(e)`, where
`0 <= e <= 1`. Finite-speed touchdown then selects `CVCVInCollisionState`.
`SystemSolver` prepares the collision, solves its derivative initial conditions,
and runs a fresh `CollisionIntegrator`, a sibling of `DynIntegrator` under
`DAEIntegrator`. Both use the existing BDF predictor, Newton corrector, error
estimator, and dense output through the common DAE protocol.

During collision, physical time, positions, orientations, and contact parameters
stay fixed. The integrated state consists of body velocities, parameter rates
where retained, and bilateral constraint impulses. Inertia comes from the body
objects and constraint Jacobians come from their velocity-equation messages.
Finite applied forces are excluded from instantaneous impact. Impulse state and
derivatives have separate storage; physical accelerations and force multipliers
are not repurposed. Failed impulse integration restores incoming velocities.

The solver locates maximum compression by bracketing zero material normal
velocity in dense impulse output. It integrates to `(1+e)*Pcompression`, then
interpolates the terminal state. It does not calculate the final velocities
through a direct constant-derivative update. This uses bracketed event location
instead of Smalltalk's scalar Newton iteration. `collision()` reports incoming
and outgoing normal velocities, compression and total impulses, and the number
of accepted impulse steps.

`touchdown()` and `collision()` retain solver units. For SI reporting, ask the
contact for `touchdownSI()` or `collisionSI()` while its system is alive. Each
returns an optional copy of the corresponding record, empty until that event
has been recorded. Time is in seconds, signed normal velocities in m/s and
both impulses in N·s. The impact flag and step count are unchanged. Reading
these copies leaves the stored results and the post-impact velocities in
solver units.

Opening contact returns to the separated state. Near-zero outgoing velocity
reactivates the four contact equations; the normal initial-condition loop checks
the resulting reaction and releases contact again if it would require tension.
Time integration restarts at the unchanged physical event time with fresh history
and the existing output schedule. Zero-speed touchdown uses the same contact
admissibility path when restitution is configured.

Configure the ordinary BDF order and corrector tolerances before enabling
collision integration. `SystemSolver::collisionMaxStep` limits the normal-impulse
step (default 1 in solver impulse units). Collision response currently supports
forward integration and one collision contact at a time. Simultaneous impacts
are rejected. As in Smalltalk, other intermittent contacts release their contact
equations during a collision; ordinary joints retain their impulsive reactions.
General multiple-contact impact and friction laws remain outside this model.

Gap queries alone do not create events. Searches follow a local
normal branch for parallel profile planes. Multiple crossings or tangential
touches entirely within one step are not
guaranteed to be detected. Refine the maximum time step for event convergence.
Static and kinematic contact switching is also outside this dynamic milestone.

Verification in `tests/contact_test.cpp` includes compressive and tensile
initial reactions, parameter removal, release at an analytical load crossing,
free motion under a linearly varying acceleration at two maximum step sizes,
and analytical signed gaps for a circle against a line. Touchdown tests include
a falling spinning circle with analytical event time and material velocity,
two interior passes in either direction, grazing, near misses, opening
motion, zero-speed encounters, and successful and failing trial-query
state restoration. Collision checks cover restitution zero through one at two
maximum impulse steps, normal-impulse values, off-center rotation and energy
loss, two-body momentum and elastic energy, revolute-joint impulse transmission,
and resumed time integration following rebound.

### Prescribed collision scales

The `Collision.Prescribed*` tests prepare fresh SI models before initialization.
The first three scale sets isolate time, mass and length. The last two exercise
combined conversions above and below the identity impulse scale.

| T (s) | M (kg) | L (m) | ML/T (N·s) | ML²/T (N·m·s) |
|---:|---:|---:|---:|---:|
| 0.5 | 1.0 | 1.0 | 2.0 | 2.0 |
| 1.0 | 4.0 | 1.0 | 4.0 | 4.0 |
| 1.0 | 1.0 | 2.0 | 2.0 | 4.0 |
| 0.5 | 4.0 | 2.0 | 16.0 | 32.0 |
| 1.5 | 0.75 | 0.6 | 0.3 | 0.18 |

Each set covers six circle-plane combinations of restitution and impulse step,
an off-center impact, two free circles, a hinged roller, detection with unset
restitution and a falling roller that rebounds. The impulse step stays in
solver units. Analytical references and absolute error limits stay in SI.
The initial impacts use the existing impulse budget of 3.0e-7 N·s. For the
falling roller the incoming speed budget of 2.0e-5 m/s propagates through
the 2.0 kg mass and restitution of 0.5 to 6.0e-5 N·s for total impulse.
The clock starts at 0.25 s. The rebound checks use absolute touchdown time
and the free-flight position and velocity 0.1 s after the analytical impact.

### Automatic collision scales

The six `Collision.Automatic*` tests repeat the same eleven runs with
`System::nondimensionalize()`. They use the same analytical SI references
and acceptance limits as the prescribed tests. The expected dimensions below
are rounded for display. The tests compute them from the SI body data.

| Cases | M (kg) | L (m) | T (s) | Time source |
|---|---:|---:|---:|---|
| Direct, off-center and unset restitution | 2.0 | 0.866025 | 0.288675 | Initial motion |
| Two free circles | 2.449490 | 0.782542 | 0.282436 | Gravity |
| Hinged and falling rollers | 2.0 | 0.866025 | 0.297119 | Gravity |

Each body has three principal inertias of 1.0 kg·m². Its mass distribution
radius is the square root of half the inertia trace divided by mass. The two
free circles use geometric means for mass and radius. Their RMS speed includes
the initially stationary second circle, so gravity sets the shorter time scale.

For both prescribed and automatic scales, the bounce must retain the installed
units and restart exactly once at the recorded touchdown. The next output after
the requested end time stays on the original 0.025 s grid at 0.6 s.
