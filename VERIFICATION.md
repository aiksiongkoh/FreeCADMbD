# Correctness, Verification, and Validation

This document expands the correctness guidance in the neighboring `AGENTS.md`. Read it when implementing behavior, planning tests, debugging numerical results, or claiming correctness.

## 1. Three distinct responsibilities

**Correctness by construction:** Design interfaces and object states to prevent whole classes of errors where practical.

**Verification:** Establish that an implementation conforms to its specification and contracts.

**Validation:** Establish that the specification/model is appropriate for its intended real-world use.

None substitutes for the others. Passing tests provides evidence, not mathematical certainty in general.

## 2. Contracts and invariants

Before implementing a behavior, identify:

- object invariants that must hold after construction and every successful public operation;
- preconditions, postconditions, and allowable state transitions;
- units, coordinate systems, frames of reference, and numerical ranges;
- ownership, object lifetime, and aliasing assumptions;
- error handling, exceptions, and rollback/partial-update behavior.

Enforce these through encapsulation, explicit types, initialization checks, well-defined APIs, and defensive validation where appropriate. Avoid invalid or half-initialized states. Derived classes must honor inherited contracts.

## 3. Verification strategy

Choose the strongest practical combination of:

1. Unit tests for individual object contracts and edge cases.
2. Integration tests for object collaboration, persistence, polymorphism, and interfaces.
3. Regression tests for previously identified bugs.
4. Property-based or metamorphic tests for invariants and transformations.
5. Independently calculated reference results, including exact or analytical solutions.
6. Numerical convergence tests as time steps, tolerances, or mesh sizes change.
7. Conservation laws and mathematical identities, with suitable caveats for modeled sources, dissipation, and numerical error.
8. Comparison with independently implemented solvers and trusted benchmarks.

Independent C++ and Rust implementations that agree are useful cross-checks but can share the same conceptual mistake. Ground tests in mathematical/physical requirements, not merely in either implementation's output.

## 4. Numerical and engineering standards

For numerical work, document and test:

- units, precision, sign conventions, coordinate frames, and initial/boundary conditions;
- accepted absolute/relative tolerances and why they are appropriate;
- stability, conditioning, convergence order, and singular/degenerate cases when relevant;
- deterministic inputs and repeatable test environments as far as practical;
- expected numerical error versus modeling error.

Do not require bit-for-bit agreement across different compilers, architectures, or solvers unless the system specifically promises it. Compare within justified numerical tolerances.

For physical simulation, test basic limiting cases, conservation or balance equations where applicable, and trusted benchmark problems before treating more complex results as validated.

## 5. Model validation

Ask whether the chosen mathematical and physical assumptions describe the actual problem: rigid versus flexible bodies, contact/friction models, linear versus nonlinear response, constraints, material properties, loads, boundary conditions, and ranges of applicability.

Use trusted experimental data or validated benchmarks when available. Document known gaps: a correctly solved wrong model is still the wrong answer.

## 6. Required Codex workflow

For a material change:

1. State or recover the intended behavior and relevant contracts.
2. Inspect the affected objects and relationships as described in `ARCHITECTURE.md`.
3. Identify failure modes and the most informative test cases.
4. Implement the smallest coherent change while preserving invariants.
5. Run targeted checks and wider regression checks in Release first. If tests
   fail, preserve their Release diagnostics and rerun those same tests in Debug
   to help diagnose the failures. Passing Debug tests do not resolve a Release
   failure. A passing Release run does not require a full Debug run unless a
   specific concern warrants additional checks.
6. Report exactly which build/test commands ran and their outcomes.
7. Identify tests that were not run, unresolved assumptions, and remaining risks.

Never invent successful test results or assume that compilation establishes correctness. If a tool, dependency, or environment is unavailable, state the limitation and suggest the next verifiable check.

## 7. Displacement lifecycle regression checks

Verify registered displacements through both System lifecycle traversals, using
shared world/local objects and a downstream consumer. Change body positions,
reference orientation, and contact parameters before dispatch; check independent
analytical world and local values when the consumer is reached. Cover prescribed
motion and the position, velocity, acceleration, correction, and output phases.

A standalone `calcVector()` call with an out-of-date dependency is not evidence
of a displacement defect. Tests of individual calculation messages must first
establish the dependency preconditions documented in `ARCHITECTURE.md`.
Traversal dispatch counts do not prove that nested refreshes have been removed;
an exact-once update claim requires instrumentation inside the displacement.

## 8. Total vector-rate verification

Check Total values against central time differences of the defining displacement
or rotation operator, advancing body coordinates, contact parameters, and explicit
time together. For angular rates, form `Qdot` independently from the perturbed
rotation matrices and then extract `axial(skew(Qdot*Q^T))`. Include an analytical
rotating-K case where stationary endpoints still have changing components, and a
circle/line case with known contact-parameter contributions.

Check coordinate and rate Jacobians separately, including independent, aliased,
and shared-body I/J/K roles, curve/surface parameters, and stationary prescribed
frames. Quaternion perturbations remain unnormalized to verify the actual
off-manifold expression used by the numerical model. These checks verify the
specified expressions; they do not substitute for validating a future consumer's
choice between material rates and total expression rates.

## 9. Distance verification

Check distance against the norm of independently updated endpoint positions.
Use analytical translation cases for signed gradients, unit-direction derivatives,
and same-endpoint and mixed-endpoint Hessians. Check all ten coordinate Hessian
blocks against central second differences of endpoint separation, perturbing Euler
parameters without normalization. Verify body queries with shared I/J roles, absent
ground-coordinate blocks, prescribed moving and ground frames, explicit-time and
mixed derivatives, and failure/recovery at zero separation. Drive both System
traversals with an instrumented shared displacement, then check actual distance
constraint and inline-force consumers through position, velocity, acceleration,
correction, and output phases. These checks verify the norm expression and its
collaboration contracts; they do not validate a particular physical force model.

## 10. I-frame displacement and planar-distance verification

Verify the independent Ie hierarchy against `A_OI^T*(r_OJ-r_OI)` evaluated from
endpoint caches, with no Ke result as the numerical reference. Check all ten I/J
Hessian blocks and first derivatives by central differences of this expression,
including unnormalized quaternion perturbations, rotated stationary I, and shared
physical bodies. Use a 1e-6 first-difference step (3e-8 absolute tolerance) and a
2e-4 second-difference step (3e-6 tolerance) for the order-one fixtures; the latter
balances cancellation and second-order truncation error. Check prescribed-I
translation and rotation with independent time differences and mixed partials.

Check planar norms against the first two components of the independent endpoint
expression. Include rotating I, nonzero axial separation with zero projection,
failed-update query rejection and recovery, and ordinary missing-coordinate
blocks. Preserve existing parameterized component/translation-constraint tests.
Instrument both the world and Ie objects through both System traversals to verify
initialization and exact-once updates, sharing across component/distance consumers,
System ownership, clearing, and the world -> Ie -> consumer dependency order.
These checks verify the expressions and scheduling contract; no performance gain
or physical-model validation is implied without measurement or benchmark evidence.

## 11. Parameterized I-frame displacement verification

Verify the moving-I and stationary-I subclasses through their approved ancestors
and factory, including moving/ground J, unsupported mixed ordinary/contact pairs,
cross-System frames, and shared I/J supports. Check unit-axis projections against
independent endpoint positions and normalized axes. Check physical body and
parameter gradients/Hessians with unnormalized Euler-parameter perturbations for
curves and two-parameter surfaces, including SI/SJ mixed blocks. Check coordinate
rate/acceleration contractions against simultaneous independent time differences;
explicit-time partials remain zero.

Reuse the contact translation-constraint assembly, reaction, and renumbering
regressions after migrating their displacement collaborators to Ie. Instrument
parameterized world and Ie updates through both System traversals to detect
nested refreshes, test cache sharing across component consumers, and retire and
restore parameter numbers to verify value/derivative behavior. Ie has no K/SK
coordinate block; I's reference contribution is already in its EI/SI blocks.

The stationary-J Ie subtype must derive directly from the moving-I ancestor.
Verify root and direct factory selection for all three parameterized endpoint
combinations and reject moving J in this subtype, or stationary J in the
moving/moving subtype. Check derivatives for a moving curve I and stationary
two-parameter surface J, absent J-body blocks through the parent interface,
contact parameter renumbering/retirement, shared component ownership, and
exactly-once world/Ie updates through both System traversals. The existing
parameterized translation-constraint checks exercise the revised consumer cast.

## 12. Orbit-angle verification

Orbit-angle consolidation checks use independent endpoint projections and
`atan2`, with unnormalized Euler-parameter perturbations, to verify all four
gradients and ten I/J Hessian blocks. The order-one fixtures use the same
1e-6 gradient and 2e-4 Hessian difference steps and tolerances as section 10.
Include rotated stationary I, absent ground-coordinate blocks, analytical
translation derivatives, shared-body role sums, forward/reverse multi-revolution
motion, projected singularity and nonfinite failure/recovery, and unsupported
prescribed/contact frames. Instrument both System traversals at an actual gear
consumer to verify shared world/Ie initialization and exact-once phase updates.

## 13. Translation-constraint body assembly

Check ordinary root-factory objects on all three axes for
moving/moving, moving/ground, ground/moving, and shared-body endpoint roles.
Use A_OI^T*(r_OJ-r_OI) directly, without quaternion normalization during coordinate
perturbations, to check residuals and assembled Jacobians. Check acceleration
residuals against simultaneous independent coordinate time differences and
preserve ordinary reaction reporting. Exercise prescribed frame combinations with
translation and rotation: check velocity forcing with a partial time difference
and acceleration with body coordinates and explicit time advanced together.
Reuse contact assembly, reaction, and retirement/renumbering regressions.

For prescribed translation constraints, check factory-created objects for moving
and stationary prescribed I on all axes at several times. Check the assembled coordinate
rows against independent endpoint expressions and acceleration residuals against
simultaneous coordinate, rate, acceleration, and explicit-time perturbations,
without normalizing perturbed Euler parameters. Check additive velocity forcing,
absent stationary-I mixed blocks, essential-group collection at zero G_t with
nonzero G_tt, and unsupported prescribed endpoint combinations. Instrument world
and Ie displacement updates through both System traversals to verify exactly-once
updates before the constraint consumes prescribed derivatives.

For contact constraints, verify factory-created objects for all three endpoint
combinations against the independent curve/surface assembly and reaction checks.
Preserve rejection of unsupported frame combinations and contact diagnostic strings.
Drive both System traversals with shared instrumented world/Ie displacements,
multiple constraint consumers, and a component consumer. Check exactly-once
updates, additive J reactions, parameter renumbering, value-only retirement,
assembly rejection before output mutation, and recovery after restoring numbers.
Equation numbering assumes current endpoint geometry. If a fixture changes body
coordinates or contact parameters before numbering, first drive a position update
through System so that frame caches satisfy that precondition.

## 14. Angle-Z constraint consolidation

Check root-factory objects for ordinary moving/moving, moving/ground,
ground/moving, and shared-body endpoint roles. Compare residuals and assembled
Jacobians with independent endpoint-axis `atan2` differences, perturbing Euler
parameters without normalization. Check acceleration with simultaneous coordinate
time differences, I reaction torque, and absent ground-coordinate blocks. Reject
null, prescribed, contact, and ground/ground pairs. Drive actual rotation limits
through both System traversals, covering initialization, position, velocity,
acceleration, static, prediction, correction, and output phases, including forward
and reverse multi-revolution history and limit satisfaction.

## 15. At-point constraint consolidation

Check root-factory objects and direct initialization for the previously supported
ordinary, prescribed, and contact endpoint combinations, retaining unsupported-pair
rejection and contact diagnostic strings. Check all three world axes against
independent endpoint separation, assembled residual/Jacobian finite differences,
and simultaneous coordinate time differences for acceleration. Include absent
ground blocks and shared-body role sums, with unnormalized Euler-parameter
perturbations. Check prescribed stationary/moving I at multiple times against
partial time differences and combined body/time acceleration differences, including
essential collection at zero G_t and nonzero G_tt. Preserve additive I/J reactions.

Reuse curve/surface contact assembly and renumbering checks. Instrument the shared
world displacement through both System traversals with multiple constraints and
a component consumer, verifying initialization, ownership, sharing, and exactly
one update in each updating phase (ordinary equation numbering is a no-op).
Respect preStatic's contact-number retirement; restore numbers before derivative
assembly. Test contact retirement rejection before any output mutation and recovery
after renumbering. Global initialization must not assume ordinary displacement
values or variable gradients are available before the first scheduled update.

## 16. Constant-velocity constraint consolidation

Check root-factory and direct construction for moving-I/moving-J and
moving-I/stationary-J endpoints, including shared body roles. Reject null,
stationary-I, prescribed, and contact combinations in Release as well as Debug.
Compare values with independent endpoint-axis dot products A01+A10, and use an
axis-angle Rodrigues case with a closed-form 1-cos(theta) sum. Perturb Euler
parameters without normalization to check assembled gradients and all active
orientation Hessians. Use 1e-6 first differences and 2e-4 second differences;
for the order-one fixtures, use 8e-8 gradient and 8e-6 multiplier-weighted Hessian
tolerances to account for cancellation, truncation, and the 2.3 multiplier.

Check position, kinematic, velocity, acceleration, static and dynamic assembly,
including both mixed blocks when equation indices alias, absent stationary-J
blocks, zero velocity forcing, independent simultaneous coordinate time differences
for acceleration, and additive I reaction torque with zero force. Drive an actual
ConstantVelocityJoint through both System traversals with instrumented owned
cosines and the shared world displacement. Verify initialization and exact-once
updates in updating phases, no refresh during ordinary numbering/output completion,
System ownership of the world cache, and constraint ownership of the cosines.

## 17. Distance and transmission constraint consolidation

Verify factory and direct root construction and the endpoint support documented
in ARCHITECTURE.md. Check the five independent expressions from endpoint positions
and axes: norm(r), x_I^2+y_I^2, orbit_JI+(radiusI/radiusJ)*orbit_IJ,
x_I+pitchRadius*angle_Z, and 2*pi*z_I-pitch*angle_Z. Preserve input constant capture,
classification and diagnostic identifiers. Cover moving/moving and shared physical
body roles for every family, plus moving-I/stationary-J distance.

Use unnormalized Euler-parameter perturbations to verify full assembled gradients,
all active physical-coordinate Hessians, and both shared-body mixed contributions.
Check position, kinematic, velocity, acceleration, static, dynamic and force-Jacobian
assembly. Compare acceleration with simultaneous independent coordinate time
differences, assigning fixture accelerations after System's preAccIC clears them.
Check additive I reactions against independent generalized body gradients and the
endpoint force moment. Use order-one fixtures, first differences at 1e-6 and second
differences at 2e-4, with tolerances that account for truncation, cancellation, and
the constraint's pitch/radius/multiplier scales.

Drive actual spherical-distance, revolute-distance, gear, rack/pinion and screw
joints through both System traversals. Instrument shared world and Ie dependencies
to verify initialization, ownership, sharing and exactly-once updates before the
joint consumes values. Preserve existing orbit and relative-angle history tests.
Prescribed-distance forcing is verified separately against independent time and
mixed coordinate/time differences as described in section 18. These are checks
of the mathematical constraint and its scheduling, not physical-model validation.

The full-Hessian constraint checks use paired 2e-4 and 1e-4 second differences
with Richardson extrapolation to remove leading O(h^2) truncation error. This is
needed for the larger curvature of the shared-body squared planar expression;
the multiplier-weighted absolute tolerance remains 8e-6. Independent gear
references reproduce the documented initial orbit branch and then unwrap raw
endpoint atan2 values continuously, without reading the orbit's cached angle.

## 18. Prescribed-distance Smalltalk port

Verify DistanceConstraintIeJe's prescribed moving-I/moving-J case against the
preparation and assembly responsibilities of MbDDistanceConstraintIqctJqc.
Compare G_t with independent partial time differences, each assembled G_qt row
with mixed coordinate/time differences, and G_tt with second time differences of
norm(r_OJ-r_OI)-constant. Cover several times and both separate and shared body
supports; perturb Euler parameters without normalization. Check full acceleration
against simultaneous body-coordinate and explicit-time differences, using all
rates together and each XI/EI/XJ/EJ rate block separately so omissions cannot
cancel. Preserve body residuals and additive velocity/acceleration forcing.

Use an analytical fixed-body case r=(3-t^2,4,0) to check both time derivatives,
including G_t=0 and G_tt=-1.2 at t=0 while classification remains essential.
Include an ordinary control with zero forcing and cleared time caches. For the
order-one fixtures use 1e-5 partial-time, 1e-4 mixed, and 2e-4 second-time steps;
absolute tolerances are 4e-8, 3e-6, and 5e-6 respectively. The analytical case uses
1e-12. Assign fixture accelerations after System's preAccIC resets them.

Instrument the prescribed world displacement and owned distance scalar through
both System traversals. Check exactly-once updates before the constraint reads
its preparation-phase derivatives, shared System ownership of the world object,
and constraint ownership of the scalar. Keep the existing endpoint restrictions
and nonzero-distance derivative precondition. No endpoint subclasses are restored.
## 19. Direction-cosine constraint consolidation

Check concrete root-factory and direct objects for moving/moving, moving/ground,
ground/moving, and shared-body endpoint roles on all nine axis pairs. Compare
residuals, assembled gradients and Hessians with independent endpoint-axis dot
products, perturbing Euler parameters without normalization. Preserve the contact
quantity's normalized-axis expression and ordinary off-manifold dot product.
Check all solver assembly paths, simultaneous-coordinate acceleration, zero
forces, I torque, and the existing ordinary/contact difference in J reporting.

For prescribed moving-I and stationary-I frames, compare velocity forcing with
partial time differences and acceleration with simultaneous body-coordinate and
time differences at several times. Isolate I and J rates as well as advancing
both, including shared-body roles. Cover G(t)=sin(t^2) at t=0: zero velocity
forcing and G_tt=2 must retain essential classification. Preserve unsupported
frame rejection through both factory and direct initialization.

Reuse contact surface, shared parameter-row, renumbering, retirement and rejection
checks through the concrete root, preserving historical diagnostic identifiers.
Instrument the owned cosine and shared world displacement at actual revolute,
Z-rotation and curve-contact consumers through both System traversals. Check
exactly-once updates in updating phases, initialization/ownership, and no refresh
during non-updating messages. Preserve the AllowZRotation release regression and
piston simulation. These checks verify assembly and lifecycle behavior, not a
new physical model.

For the combined AllowZRotationConstraintIeJe, check initial-angle capture with
both moving and stationary prescribed I, a rotated I marker, positive/negative
Z angles, and both sides of the existing middle-angle branch threshold. Construct
the relative rotation analytically using the existing matrix-to-angle convention;
check the stored constant, unchanged X/Y angle blocks, refreshed I orientation and
the cosine residual after postInput. Reject ordinary/contact I, unsupported J,
invalid axes and missing angle blocks. Retain the owner-release and piston checks.

## 20. Combined prescribed moving frame

Check `EndFrameqt` rotation against independently ordered elementary rotation
matrices for default X-Y-Z, other axis permutations and a repeated-axis order.
Check its first and second explicit-time derivatives against central differences
at zero and nonzero times, with nonlinear angle expressions. Explicitly converted
legacy plain columns must retain default-order behavior and supplied Euler-angle
objects must retain their order. Check translation-only operation and preserve the existing body
and mixed coordinate/time derivative regressions.

Exercise both `PrescribedMotion` and `FullMotion` construction and frame replacement
through both System traversals, including position, velocity, acceleration,
prediction, correction and output. Check analytical translation and quadratic
Z rotation derivatives at the frame with default and selected axis orders for
both motion types. Check zero expression defaults, default X-Y-Z order, shared
frame expression identity, and six constraints only for `FullMotion`.
Retain prescribed displacement, constraint,
angular-velocity and piston regressions after removing `EndFrameqt2`.

Stationary `EndFramet` checks use the same independent ordered-rotation and
central-time-difference references, including a rotated support and repeated-axis
order. Verify the typed derivative chain and its rebuilt observing links after
angle-object replacement and global initialization. Exercise stationary-support
`PrescribedMotion` and `FullMotion` through both System traversals with analytical
quadratic Z rotation and its time derivatives.

Verify the same typed derivative links and their reconstruction for `EndFrameqt`,
while retaining its body-coordinate and mixed coordinate/time derivative checks.
