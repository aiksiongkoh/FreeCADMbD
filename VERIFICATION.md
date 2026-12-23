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

## Scalar material-rate magnitudes

Verify `vIJ` and `omeIJ` through parsing, ASMT binding in m/s and rad/s, and
force-expression dependency collection. Check analytical speed/spin magnitudes
and first coordinate/rate derivatives by central differences, including marker
offsets, non-normalized quaternion perturbations and shared I/J body supports.
Check the explicit zero-magnitude derivative convention, subnormal component
normalization, nonfinite update rejection and recovery.

Instrument the owned vector at a force-expression consumer. The force-inclusive
System traversal must update it once after endpoint caches. The shorter traversal
excludes forces: refresh frames through that traversal, then dispatch the force
consumer explicitly. Magnitudes must not register additional displacements;
the force itself may already own a registered displacement.

Verify absolute-value primitives at negative, zero and positive coordinates,
including continuity, first derivatives at zero, affine live parameters,
model time in seconds and extended arithmetic intermediates.

## Arctangent integration

Verify ordinary primitive values against independent numerical quadrature of
`atan`, tiny values against its integrated Taylor expansion, and large values
against the limiting linear coefficient. Check first/second derivatives, affine
live parameters and mixed partials, integration constants, model time in seconds,
piecewise boundary rebinding, and scaled arithmetic outside the scalar result
range. Preserve finite argument checks and rejection of nonlinear substitutions.
Check cancellation of the large leading `x*atan(x)` term against the logarithmic
residue at exactly representable power-of-two arguments.

## Arcsine and spline integration

Compare arcsine areas with independent Simpson quadrature away from endpoints,
analytic endpoint limits and the tiny-argument quadratic term. Check the finite
first derivative at both domain endpoints and rejection outside the domain.
For splines, use analytic linear and cubic segment areas with the actual fitted
boundary conditions. Check knot continuity, extrapolation, signed cyclic area,
exact endpoint distances, zero-mean periods, extreme cycle counts, and scaled
coefficients and areas. Verify fit snapshots, affine live parameters, parser
integration, model time in seconds and piecewise boundary copies for both functions.

Check spline values near endpoints against barycentric linear references when
interval widths or ordinate differences require a rounding residue. Include
linear and cubic two-point fits, both signs, derivatives and primitives. Verify
`exp(a)*exp(b)=exp(a+b)` and `b^m/b^(m-2)=b*b` with large cancelling arguments
and exponents, including both signs and simplified expressions. Check that
simplified unit powers still reject nonfinite live bases and retain arithmetic
residues for finite bases.

Verify large-power derivatives using the independent identity
`f^(n)/f = m*(m-1)*...*(m-n+1)/x^n`, including orders whose subtraction from
`m` is not representable in a double. Check spline value and derivative residues
through surrounding arithmetic, including zero-order wrappers and both signs.
Check natural-log derivative domains, recovery and scaled chain factors through
several orders. Direct, wrapped and simplified reciprocals must agree at zero
and preserve valid negative arguments and extended intermediate ranges.

## Array numerical contracts

Exercise all three angle extraction entry points and quaternion extraction with
NaN and infinity in every matrix position, including entries unused by singular
branches. Require `SimulationStoppingError` before any valid-looking output.
Reject invalid quaternion constructor counts (including size_t maximum) before
allocation and invalid lists. Resize all nine Euler representations through the
public vector base and require calculation rejection for shorter/longer storage;
check missing predecessor rejection, parameter conditioning preservation and
recovery after restoring the dimension.

Check dense, diagonal and sparse product dimension mismatches in both directions,
including sparse rows whose only stored entries fit the smaller input. Verify
rectangular products against explicit scalar results and empty dot products against
zero. Reject out-of-range sparse writes and incompatible/corrupt sparse sums while
preserving inputs. Exercise 0-by-N and M-by-0 construction, count, RMS, transpose,
copy, scaling and compatible empty products; zero-row sparse clones retain width.
Check that row and matrix product entry points reject malformed right operands
even for zero output rows. Verify independent output rows for shared inputs
and inspect sparse keys after cancellation and multiplication by zero.

Check tolerant ordering with empty input, NaN in all component positions, invalid
tolerances and finite permitted/rejected reversals. Dense conditioning with a late
NaN must preserve earlier components and matrix rows; invalid tolerance must also
be rejected on empty input. Check negative and nonfinite thresholds on dense
and sparse inputs and verify that values at the threshold survive filtering.
Exercise exact and relative diagonality with nonfinite entries, subnormal
values and adjacent doubles around an exactly representable threshold.
Include a product that rounds upward to the off-diagonal value while its
exact value remains strictly below it.

Verify quaternion angular acceleration with analytic quadratic single-axis motion
and independently differentiated qx(x(t))*qy(y(t)), including its world-frame
moving-axis term. Verify Euler reference/local angular acceleration against an
independent Rx(x(t))*Ry(y(t)) moving-axis formula and elementary inverse rotations.

Verify norm queries and normalization with huge finite values, tiny normal and
subnormal values, zeros and nonfinite inputs. Check RMS against analytic scalar
values across vector, diagonal, dense and sparse storage, including implicit
zeros. Failed normalization must preserve input values.

NaN input must raise `SimulationStoppingError` in magnitude, norm and
sum-of-squares queries across dense vectors, diagonal matrices and sparse
representations, including matrix and vector base views. Check NaN at different
indices and after infinity, and require a diagnostic mentioning NaN. Sparse
conditioning must reject NaN entries/parameters and generated NaN (zero times
infinity), preserving the source. Keep finite filtering/scaling and infinity
behavior unchanged. Exercise the Markowitz, fast Markowitz and precise sparse
solvers with NaN matrix entries, then verify recovery against an analytic diagonal
system without changing the original matrix/RHS during the rejected solve.

Reconstruct independently calculated XYZ and ZXZ rotations from their extracted
angles across general, singular and near-singular cases. Include pure Z rotation
and angles outside canonical ranges. Exercise canonical XYZ initial-angle capture
through both allow-Z frame variants with independent expected components.

Check diagonality beyond dimension three. Reject invalid axis dimensions before
normalization and preserve caller-owned axes. Check sparse default/list dimensions,
matrix-wide inferred columns, malformed indices/pairs and dimension overflow.
Exercise derived destruction through a sparse base owner and direct dense-row by
sparse-matrix products against analytic rectangular results.

Block arithmetic, identity, symmetrization and column writes must reject repeated
destination rows, outside-block aliases and cross-row source overlap before any
mutation. Include dense and sparse assembly, valid self-addition, transposed blocks
and late dimension failures. Generic printing must work for short derived names.

Instantiate range constructors for `Array`, `FullVector`, `FullRow`, and
`FullColumn`, plus the row range factory, using both mutable and const iterators.
Verify copied values, half-open subranges, empty ranges, and independent storage
under source and destination mutation.

Compile-check that general `Array<T>` storage does not advertise numerical
messages and pointer-valued blocks do not advertise scalar scaling/comparison.
Check vector, diagonal, dense and sparse operations against explicit scalar
results, including RMS over logical dimensions. Exercise vector and matrix
branch references to verify norm/zeroing dispatch. Matrix negation and row scaling
must preserve dimensions, row identity and implicit sparse entries. Check explicit
stored zeros and NaN in sparse zero queries, symbolic and nested zero delegation,
and inherited Euler-vector numerical messages. Retain storage-copy behavior and
the existing frame, solver, force and simulation regressions.

Use independent compile-failure probes for `float` and `long double` storage
in Array, dense and sparse vectors, rows, columns, matrices, diagonal matrices
and Euler objects. Require the component diagnostic on instantiation without
calling arithmetic. Compile-check that representations supporting integral
indices expose storage but reject nonvirtual numerical messages,
including derived-class arithmetic, dot products, norms, scaling, comparison,
normalization and tolerant ordering. Include `size_t`, signed integers and `bool`.
Integral, `float` and `long double` Euler instantiations must fail with the component-policy diagnostic.
SparseMatrix instantiation must reject every component type except `double`,
including `float`, `long double`, integral types and symbolic components. Check
the component-policy diagnostic in compile-failure probes and retain the existing
double sparse-matrix construction, arithmetic, solver and simulation regressions.
Sparse vector/row index storage remains supported.
Check virtual numerical rejection through vector and row-matrix base references,
without changing stored values. Storage counts remain available.

Exercise solver-style permutations, range construction, exact ordering, component
copying, cloning, transposition and output with integral rows/columns. Copies must
retain independent component storage. Verify boolean swaps materialize values.
Keep positive double, symbolic and nested-object interface checks and the full
solver/simulation regressions. Integer numerical-algebra probes are deliberately
replaced by rejection tests; they are not supported production operations.

Check copying through concrete and base views: `copyElementsFrom()` must share
pointer elements, while dense `copyValuesFrom()` must preserve destination row
identity and copy scalar values independently of source rows. Verify self-copy,
unchanged destination dimensions and trailing elements, and mutations in both
directions after copying. Check sparse row-reference copying, and compile-check
that the obsolete `copyFrom()` name and unsupported sparse value copy are absent.

Exercise repeated dense and sparse row pointers under whole-matrix scaling and
negation against explicit scalar results: each distinct row changes once, with
row identity, dimensions, and sparse storage preserved. Reject cross-row overlap,
repeated copied destination rows, and copied/trailing row aliases before any write.
Check same-index overlap and repeated source rows with independent destinations.
Late dimension/null-row failures must also leave earlier destination rows intact.

For dense `equalSelfPlus()` and `equalSelfMinus()`, reject swapped and partially
overlapping row sources and repeated destination rows before mutation. Check
self-operations, same-index sharing, independent destinations with repeated
source rows, and ignored source suffixes against explicit scalar results. Late
source dimension/null-row failures must preserve all destination values.

Verify vector cloning through concrete and base references, including rows,
columns, and all nine Euler specializations. Check concrete type, component
values, rotation order, null/partial caches, and independent mutable cache
storage down to matrix rows. Mutating or recalculating a clone must preserve the
source object's own cached values. Check unchanged symbolic expression identity
and upstream shared/observing links; cloning does not evaluate or initialize
these dependencies. Reject unhandled derived types instead of slicing them.
Check explicit component extraction separately, including all three zero-order
backward-difference paths and empty columns. Retain solver and simulation tests.

Reject invalid Euler-angle count/list construction and null or incorrectly sized
column conversion. Include an extreme count to verify rejection before allocation.
Resize angles and angle rates through their public vector base to shorter and
longer lengths, and check differentiation rejection before any component callback
or source mutation. Restore three components and verify recovery and observing
links. Check the valid symbolic chain `(t, t^2, 5)` against analytical first and
second derivatives at negative, zero, and positive times. Retain prescribed-frame
and simulation regressions for the normal three-component paths.

Compile-check that `EulerArray<T>` is abstract, cannot be directly constructed,
and exposes no inherited column factories. Check that implementing only calc or
only clonesptr leaves an Euler subclass abstract, while all nine existing
specializations remain concrete and retain their factories. Exercise calculation
and cloning through an `EulerArray<double>` reference for both angle and parameter
representations, comparing zero-angle and identity-parameter rotations with the
identity matrix. Retain the complete Euler clone and prescribed-frame regressions.

Check prefix and block writes for insufficient ranges, missing sources and extreme
offsets before mutation. Exercise weighted column sums through both vector
orientations and a difference operator, checking concrete result type, scalar
values, independence, incomplete series, unused history and missing columns.
Verify both cross-product orders, transposed products and dense-by-sparse
multiplication against independent rectangular examples. Include zero dimensions,
malformed rows, invalid sparse indices and outer products with zero rows.

Check that omitting any one of the three required row-matrix operations leaves
a subclass abstract. Verify concrete dense and sparse dispatch, including
rejection of missing rows, short and long rows, and out-of-range stored zeros
through base references. Check preservation before failed writes and recovery
after repair against a two-by-two diagonal example with entries 4 and -3.
Check symbolic column constant folding, live variable identity, reevaluation,
missing components, empty columns and independent numerical component copies.

Verify all sixteen quaternion rotation Hessian blocks by polarizing the quadratic
rotation expression for widths 0, 1, 2, 3 and 5. Compare the B and C derivatives
and their transposed contractions with independent world and local cross-product
formulas. Reject wrong-sized operands and check the angular velocity conversion
at the identity. Exercise missing Euler expressions, invalid axis orders, nonfinite
components, damaged cache rows and uninitialized storage. Verify recovery after
restoring valid input or reinitializing caches.

For sums of squares, four components of magnitude 2^-538 must yield exactly
the least positive double, even across separate dense or sparse rows. Use exact
equality because a tolerance of several ULPs would also accept zero. Exercise
double matrix arithmetic and normalization, integral storage and rejection of other floating-point types,
invalid source prefixes, missing nested pointers and invalid map keys through
standalone sparse base references. Check preservation and recovery after repair.
