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

During dynamics, a tensile reaction triggers a bracketed zero search using the
integrator's dense normal-force output. The solver interpolates positions and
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
It brackets the crossing in each accepted integration step and recalculates the
geometry at each dense-output trial time. Trials restore the physical state,
time, and caches, including on failure, and do not modify parameter seeds. The
seeds advance at accepted states before the next step starts.

With restitution unset, touchdown stops at the event state with a `SimulationStoppingError`.
`touchdown()` then contains the event time, relative material normal velocity
(J minus I along I's normal), and `impactRequired`. Speeds with magnitude above
1e-6 in solver velocity units require impact response. Near-zero speeds require
an admissibility assessment. The diagnostic identifies which response is needed.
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
normal branch for parallel profile planes and use step-end gap bracketing;
multiple crossings or tangential touches entirely within one step are not
guaranteed to be detected. Refine the maximum time step for event convergence.
Static and kinematic contact switching is also outside this dynamic milestone.

Verification in `tests/contact_test.cpp` includes compressive and tensile
initial reactions, parameter removal, release at an analytical load crossing,
free motion under a linearly varying acceleration at two maximum step sizes,
and analytical signed gaps for a circle against a line. Touchdown tests include
a falling spinning circle with analytical event time and material velocity,
opening motion, zero-speed encounters, and successful and failing trial-query
state restoration. Collision checks cover restitution zero through one at two
maximum impulse steps, normal-impulse values, off-center rotation and energy
loss, two-body momentum and elastic energy, revolute-joint impulse transmission,
and resumed time integration following rebound.
