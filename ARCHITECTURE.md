# Object-Oriented Architecture Philosophy

This document expands the architecture guidance in the neighboring `AGENTS.md`. Apply it when designing or changing object models, classes, relationships, and architecture. Repository-specific constraints and existing framework conventions remain important.

## 1. Human–AI design goal

Architecture must be understandable to both humans and AI. The object-message paradigm is the preferred conceptual model: objects have identity, state, responsibilities, and behavior; clients send messages by invoking methods. AI must learn and navigate this model, rather than pushing a flatter or more procedural architecture for its own convenience.

Favor recognizable domain objects and cohesive behavior. Explain designs in terms of which object is responsible for what, which messages it accepts, and what guarantees it provides.

## 2. Hierarchy and relationships

### Inheritance: is-a

- Prefer **single inheritance** for a genuine substitution relationship: a derived object should satisfy the promises made by its base class.
- Preserve meaningful conceptual hierarchies, including deeper hierarchies when each level expresses a useful concept or contract.
- Hierarchy depth is not by itself a reason to refactor.
- Avoid speculative base classes, misleading is-a relationships, and overrides that violate inherited contracts.
- Prefer explicit overrides and clearly documented invariants and extension points.
- Avoid virtual inheritance unless an approved multiple-inheritance design requires a shared base-class subobject. A single inheritance chain does not need it. Exception classes should normally use `public std::runtime_error`; virtual methods and polymorphic exception catching do not require virtual inheritance.

### Composition: has-a and independent capabilities

- Use **composition** for ownership, containment, delegation, or capabilities not naturally part of a single is-a chain.
- **Avoid multiple inheritance** in new designs, including for implementation reuse or combining independent interfaces. Prefer one principal base class plus composed collaborators when several capabilities are needed.
- Multiple inheritance may be required by existing frameworks or justified by a documented, concrete benefit. Such exceptions must be deliberate and clearly explained.
- Do not create a tangle of tiny collaborators that scatter behavior belonging to one coherent domain object.

Do not confuse *class inheritance* (what an object is) with *object containment* (what an object has). Both may be displayed as trees, but they carry different semantics.

## 3. Required class-analysis workflow

Before a change that affects class behavior:

1. Locate the class declaration and implementation, not just its immediate method.
2. Traverse relevant base classes to identify inherited state, APIs, invariants, and pre/postconditions.
3. Determine virtual dispatch, method hiding, overloads, and override behavior.
4. Inspect relevant derived classes to detect effects on polymorphic callers.
5. Trace ownership and lifetime of referenced objects, including construction and destruction.
6. Examine collaborators and the significant incoming/outgoing call paths.
7. Check serialization, persistence, ABI/API contracts, and framework registration when applicable.
8. Identify existing tests and propose focused tests for the changed contract.

Use compiler indexes, language-server navigation, call hierarchy, and targeted searches when available. Do not assume a symbol's implementation from its name or an incomplete snippet.

## 4. Encapsulation and responsibility

- Keep state changes behind interfaces that maintain object invariants.
- Give each class a cohesive responsibility; avoid both god objects and needless fragmentation.
- Model ownership explicitly. Distinguish owning references from observing references and define lifetimes.
- Keep interfaces expressive; minimize external manipulation of object internals.
- Design failures explicitly: rejected operations should not silently leave objects partly updated.

## 5. Dependencies and extensibility

- Prefer understandable, directed dependencies; minimize cycles.
- Separate **mechanism** (reusable implementation) from **policy** (application decisions) without forcing them into non-object-oriented code.
- Keep domain objects conceptually distinct from numerical solution strategies. Numerical algorithms can themselves be strategy objects with explicit messages and contracts.
- Extend existing framework patterns when they already solve the problem. Do not introduce new architectural patterns without clear benefits.

## 6. Architectural change authority

Codex may suggest redesigns, but must get human approval before substantially changing inheritance trees, object responsibilities, public interfaces, persistence schemas, or fundamental paradigms. A recommendation should state:

- current objects, messages, and relationships;
- proposed objects, messages, and relationships;
- concrete benefits, tradeoffs, compatibility effects, and migration cost;
- alternatives, including retaining the current design.

Routine local changes that preserve the agreed object model do not require separate approval.

## 7. Domain examples (illustrative, not mandatory class definitions)

- `MbDPart` may be a specialized domain object in a meaningful single-inheritance chain.
- `MbDAssembly` *has* parts and joints; these containment relationships are not necessarily class inheritance.
- A flexible-body capability may be modeled through a specialized subtype or a composed model depending on whether it changes the object's identity/contract or adds an independent responsibility.
- A solver algorithm may be a replaceable strategy object while the part/assembly object model remains stable.

The guiding question is: **What organization best expresses the domain's real relationships while preserving contracts and making the behavior easy to trace?**

`AngleZIeJe` owns two `DirectionCosineIeJe` objects selected by that family's
factory, for the (0,0) and (1,0) axis pairs. The angle applies the `atan2` chain
rule to their values, gradients, and Hessians and maintains continuous revolution
history. Endpoint specialization belongs to the direction-cosine hierarchy;
there are no endpoint-specific angle subclasses. Lifecycle messages update the
owned cosines before calculating the angle, with endpoint caches already current.
These collaborators are not registered with System's displacement caches.
Frameless construction defers collaborator creation until local initialization
after endpoint assignment. Support remains limited to ordinary moving/moving,
moving/ground, and ground/moving pairs; prescribed and contact frames are rejected.

`AngleZConstraintIeJe` is a concrete constraint with no endpoint subclasses. It
owns an `AngleZIeJe`, forwards lifecycle messages to it before consuming its
cached value and derivatives, and assembles the existing I/J orientation blocks.
Absent ground-coordinate blocks are skipped, and shared-body roles accumulate
into the same equations, including both mixed-Hessian contributions. Its factory
supports ordinary moving/moving, moving/ground, and ground/moving endpoints;
prescribed, contact, and ground/ground pairs remain unsupported. I reaction
torque uses I's generalized torque when moving, otherwise the opposite J torque.
The inherited world displacement remains System-scheduled.

## 8. System-managed displacement lifecycle

`OrbitAngleZIeJe` owns x/y `DispCompiIeJeIe` components and applies the full
`atan2(y, x)` chain rule to their I/J gradients and Hessians. It has no
endpoint-specific subclasses; endpoint specialization belongs to the shared,
System-scheduled `DispIeJeIe` objects. Registration shares one Ie vector between
the two components. Angle/component lifecycle messages never update, initialize,
or renumber those shared displacement dependencies. The angle maintains
continuous revolution history, and body queries sum I/J roles for shared bodies.
Ordinary moving/moving, moving/ground, and ground/moving endpoints are supported;
prescribed and contact frames are rejected. Zero or nonfinite projected separation
invalidates value and derivative queries until a successful update, preserving
the last revolution history. Frameless initialization defers component creation
until endpoints have been assigned before local initialization.

`System` owns the update schedule for registered `DispIeJeO` and `DispIeJeKe`
objects. Consumers register and share displacements through the existing
`useUniqueDispIeJeO()` and `useUniqueDispIeJeKe()` messages. Shared registered
displacements have `System` as their owner, independently of the client that
created them.

Both System lifecycle traversals preserve this dependency order:

1. Assembly and parts update their endpoint frames.
2. World displacements update values and the derivatives needed by that phase.
3. Local displacements project the world results into their reference frames.
4. Joints, contacts, motions, limits, forces, and fields consume the results.

Displacement calculation messages require current dependencies. In particular,
ordinary `DispIeJeKe::calcVector()` reads its composed world displacement's
cache. Calling it independently after changing endpoint state does not satisfy
the lifecycle contract. Getters read scheduled results; they do not trigger
System updates. Unit tests that exercise an individual calculation must arrange
the same dependency preconditions. Integration tests must drive the System
traversal and check results at a consumer.

Dependents do not reinitialize, renumber, or refresh their shared displacements.
System dispatches those messages to the registered world and local objects in
order, including during equation numbering. Parameterized world and local displacements
initialize their own numbered differential caches when equation numbers are
already available. Local displacements and parameterized at-point/translation
constraints consume the results without updating their dependencies.

If contact reactivation creates new constraints and registers new displacements,
it requests System's ordered global initialization before those consumers run.
Initializing only the contact would bypass the newly registered dependencies.

Regression tests instrument the world object's initialization, update, and value
calculation messages to detect nested refreshes through either traversal. Ordinary
world displacements retain their no-op equation-numbering phase, since their
coordinate blocks do not depend on contact equation numbering.

## 9. Rate and total-derivative names

`KinematicScalarRateIeJe` and `KinematicVectorRateIeJe` name the scalar and
vector branches whose quantities depend on coordinates and coordinate rates.
The legacy `isKinedotIJ()` classification message remains unchanged. `Rate`
does not imply differentiating every dependency of a framed expression.

`VelIeJeO` and `VelIeJeKe` describe relative material-point velocity, expressed
in O and K respectively. `OmeIeJeO` and `OmeIeJeKe` describe relative material
angular velocity in those frames. The K suffix specifies representation; these
objects exclude contact-parameter rates and do not add K-basis transport terms.

`OmeCompiIeJeKe` owns an `OmeIeJeKe` created by its factory and selects one
component from its value and first coordinate/rate derivatives. Endpoint cases
are handled by the vector's composed `OmeIeJeO` hierarchy; the Ke component
wrapper has no endpoint-specific subclasses. Its `simUpdateAll()` updates its
owned vector after frame caches are current. Body derivative messages delegate
to the vector so shared I/J/K roles are accumulated together. This vector is
owned by the component rather than registered with System's displacement caches.

`VelCompiIeJeKe` follows the same scalar-rate composition pattern using an owned
`VelIeJeKe`. It selects one component of relative material-point velocity in K,
without K-basis transport or contact-parameter-rate terms. First coordinate/rate
derivatives delegate to the vector; body queries include all shared I/J/K roles.
K defaults to I, and frame caches must be current before updating the component.

`OmeCompiIeJeO` follows the same ownership and update contract for world-frame
components. It owns the `OmeIeJeO` specialization selected by that factory,
selects a row from its first coordinate/rate derivatives, and delegates body
queries so shared I/J contributions are summed. It has no component subclasses.

`VelCompiIeJeO` follows the same world-frame scalar-rate composition pattern,
owning the `VelIeJeO` specialization selected by its factory. It selects one
component of relative material-point velocity and the corresponding rows of its
first coordinate/rate derivatives. Body queries sum shared I/J roles through the
vector. Its owned vector is updated after endpoint caches are current; contact
parameter rates do not contribute to the material velocity.

`VelRadIeJe` owns the `VelIeJeO` selected by its factory and consumes a shared,
System-scheduled `DispIeJeO`. It projects the material velocity onto the unit
displacement direction and differentiates both quantities analytically. Body
queries sum I/J role contributions. It updates its owned velocity but never
refreshes the shared displacement. Contact parameters and previously unsupported
prescribed-frame combinations remain rejected. Zero separation throws; after a
failed update, value and first coordinate/rate derivative queries throw until a
successful update at nonzero separation. Radial endpoint subclasses are removed.

`VelTotalIeJeO` is `d(r_OJ-r_OI)/dt`. It includes contact-location motion and
coincides with `VelIeJeO` for ordinary markers. `VelTotalIeJeKe` is
`d[A_OK^T*(r_OJ-r_OI)]/dt`, including the derivative of K's basis.

The approved orientation expressions are the relative rotation operators
`Q_O=A_OJ*A_OI^T` and `Q_K=A_OK^T*Q_O*A_OK`. `OmeTotalIeJeO` and
`OmeTotalIeJeKe` return `axial(skew(Qdot*Q^T))` for those expressions. In
particular, for orthonormal frames the world operator rate is
`omega_J-Q_O*omega_I`; it is a different quantity from the physical relative
angular velocity `omega_J-omega_I` returned by `OmeIeJeO`. The Ke operator also
includes K's changing basis. These are angular-velocity quantities, not time
derivatives of angular velocity.

All four Total classes inherit directly from `KinematicVectorRateIeJe` and compose
`TotalVectorRateDifferential`. This helper contracts analytical expression
gradients/Hessians with body rates, contact-parameter rates, and a shared explicit
time direction. Its local derivative columns do not depend on System equation
numbers and never change model state. The frame caches must be current before
updating a Total object, as for the existing material-rate objects. First
coordinate/rate derivatives are supported; higher partial derivatives retain the
inherited unsupported-operation contract. Independent I/J/K role blocks sum when
querying a shared physical body; callers sum S-role blocks when frames alias.

`DistIeJe` remains a `KinematicScalarIeJe` and consumes the shared,
System-scheduled `DispIeJeO` selected by the displacement factory. Endpoint
specialization belongs entirely to that displacement hierarchy; distance has no
endpoint-specific subclasses. Distance applies the norm chain rule to displacement
Jacobians and Hessians, including explicit-time and mixed coordinate/time partials.
Body queries sum I/J role contributions when the endpoints share a physical body.
It never refreshes or reinitializes its registered displacement. Contact parameters
and unsupported displacement frame combinations remain rejected. Zero or nonfinite
separation throws during update, clears public unit-direction caches, and invalidates
value and supported derivative queries until a successful nonzero update.

## 10. Displacement expressed in I

`DispIeJeIe` inherits directly from `KinematicVectorIeJe` and composes a shared,
System-scheduled `DispIeJeO`. Its endpoint hierarchy is independent of Ke:
`DispIeqJeIeq` -> `DispIeqJeqIeq` -> `DispIeqtJeqIeqt`, and
`DispIeJeqIe` -> `DispIetJeqIet`. `DispIeqsJeqsIeqs` derives from
`DispIeqJeqIeq`; `DispIeqsJesIeqs` derives directly from `DispIeqJeIeq`;
`DispIesJeqsIes` derives from `DispIeJeqIe`.
Moving-I calculations differentiate the endpoint
and basis together in `A_OI^T*(r_OJ-r_OI)`; no independent K derivative blocks are
stored or exposed. Euler-parameter calculations preserve the defining expression
off the unit-quaternion manifold. Prescribed-I subclasses include basis, endpoint,
and mixed coordinate/time terms. The Ie factory supports ordinary moving/moving,
moving/ground, ground/moving, prescribed-I/moving-J pairs, and supported pairs of
parameterized contact frames. Mixed ordinary/contact endpoints and unsupported
prescribed-frame combinations are rejected.

System owns the separate `dispIeJeIes` cache and schedules it after world objects
and before consumers in both traversals. `System::useUniqueDispIeJeIe()` registers
its world dependency and shares the Ie object, setting both owners to System.
Existing scalar consumers reach Ie registration through their existing
`useUniqueDispIeJeKe()` lifecycle message. They never refresh, reinitialize, or
renumber their shared Ie/world dependencies.

`DispCompiIeJeIe` selects a component of the Ie vector for ordinary, supported
prescribed, and parameterized frames; its vector pointer uses `DispIeJeIe`.
Contact translation constraints consume the new parameterized Ie subclasses.
There is no Ke fallback and no independent K derivative block in either case.
Generic Ke clients still use their separate cache and derivative-role contract.

`DistxyIeJe` consumes one shared Ie vector and applies the two-dimensional norm
chain rule. It has no endpoint-specific subclasses. Body queries sum I/J roles
when they share a physical body. Zero or nonfinite projected xy separation throws
and invalidates value and derivative queries until a successful update, even if
the endpoints have nonzero axial separation. `DistancexyConstraintIeJe` retains
its existing squared-distance formulation and consumes its component objects.

Parameterized Ie objects compose `DisplacementDifferential` for analytical
physical-coordinate gradients/Hessians. I's unit contact axes are differentiated
together with endpoint separation, so SI and EI include the reference-I terms
once. SI/SJ block queries and full differential components include curve/surface
parameters. `DispIeqsJeqsIeqs` requires moving I and J; `DispIeqsJesIeqs`
requires moving I and stationary J; `DispIesJeqsIes` requires stationary I and
moving J. All require supported parameterized frame types,
different I/J body supports, and one System. Initializing or renumbering these
objects calculates only their own caches after the scheduled world dependency;
unnumbered retired-contact objects retain values and reject numbered derivative
queries. Explicit-time partials are zero because these contact frames have no
prescribed-time dependence; material contact motion is represented in coordinate
rates/accelerations. The planar scalar continues to reject contact parameters
until it has a parameter-derivative interface.

## 11. Translation-constraint body assembly

Ordinary moving/moving, moving/ground, ground/moving, and supported
prescribed-I/moving-J translation constraints are created as
TranslationConstraintIeJe. It consumes DispCompiIeJeIe gradients
and Hessians and assembles active I/J physical body blocks, accumulating roles
when they share equation numbers. TranslationConstraintIeJe has no endpoint
subclasses; callers construct every supported case through its With factory.
The constraint captures G_t during preVelIC and G_qt/G_tt during
preAccIC, adding -G_t to the velocity forcing and 2*G_qt*qdot+G_tt to the
acceleration residual. It reads the shared displacement's scheduled derivatives
without refreshing that dependency. Prescribed EndFrameqt/EndFramet I frames
give essential classification even when G_t is zero; ordinary frames retain
displacement classification. Supported frame combinations remain unchanged.
Supported contact pairs are also created as TranslationConstraintIeJe. It composes
ContactParameterConstraint for parameter residuals, Jacobians, mixed Hessians,
acceleration terms, and numbering validity; body blocks remain in the constraint.
The displacement factory still owns endpoint specialization. The constraint reads
the matching parameterized Ie component without updating its shared dependencies.
Unnumbered contacts retain values while rejecting assembly before modifying output
vectors or matrices. Renumbering refreshes only the constraint's own caches after
System has updated world and Ie dependencies. Contact classification stays essential.
J reactions use the moving-J generalized moment or the stationary-J moment transfer.
The obsolete endpoint class names, constructors, and typed factories have been
removed. Endpoint validation belongs to the root factory/initialization and its
displacement collaborators. Historical contact diagnostic strings returned by
constraintSpec are retained as identifiers, not class names. Ordinary J reaction
reporting remains a no-op.

## 12. At-point constraint assembly

`AtPointConstraintIeJe` is concrete and has no endpoint subclasses. It constrains
one world-axis component of `r_OJ-r_OI`, consuming the shared, System-scheduled
`DispIeJeO` selected by the displacement factory. The constraint assembles active
I/J body blocks and sums roles when they share equation numbers. World separation
is affine in body translations and additive in endpoint roles, so only each
endpoint's own orientation Hessian contributes to body-coordinate curvature.
Ordinary global initialization reads constant derivatives only; value and variable
gradient caches are consumed in subsequent update phases. Consumers never refresh,
initialize, or renumber the registered displacement themselves.

Supported prescribed-I/moving-J pairs retain essential classification, including
zero-rate instants. The constraint captures G_t in preVelIC and G_EI,t/G_tt in
preAccIC, preserving the existing velocity and acceleration forcing. Supported
contact pairs compose ContactParameterConstraint for parameter assembly and
numbering validity. Retired contacts retain values and reject assembly before
mutating output; restored numbering refreshes only consumer caches after System
has updated the world dependency. Historical contact constraintSpec strings and
I/J reaction wrench conventions are preserved. Endpoint subclass names,
constructors, and typed factories have been removed; callers use the root factory.

## 13. Constant-velocity constraint assembly

`ConstVelConstraintIeJe` is concrete and has no endpoint subclasses. It owns two
`DirectionCosineIeJe` objects, created through that family's factory for axis
pairs (0,1) and (1,0), and constrains their sum minus the constant. The constraint
sums the cosine gradients and Hessians and assembles the active I/J orientation
blocks. Both mixed Hessian contributions accumulate when I/J roles share a body.
Lifecycle messages update the owned cosines after endpoint caches are current and
before consuming their derivatives. The cosines have the constraint as owner;
they are not registered in System's displacement caches. The inherited world
displacement remains shared and System-scheduled.

Supported cases preserve the implemented hierarchy's moving-I/moving-J and
moving-I/stationary-J behavior, now reached through the root factory or direct
initialization. Stationary I, prescribed frames, contact parameters, and null
endpoints are rejected before collaborators are constructed; this constraint has
no explicit-time or parameter assembly. Classification remains essential,
constraintSpec remains ConstVelConstraintIeJe, and I reports zero force plus the
existing generalized reaction torque. ConstantVelocityJoint continues using the
root factory. The obsolete endpoint class names and typed factories are removed.

## 14. Distance and transmission constraints without endpoint subclasses

DistanceConstraintIeJe, DistancexyConstraintIeJe, GearConstraintIeJe,
RackPinConstraintIeJe, and ScrewConstraintIeJe are concrete root classes.
Their existing scalar/component collaborators retain responsibility for the
kinematic expressions and endpoint derivatives. The root constraints own those
collaborators, forward lifecycle messages, cache their body derivatives, and
assemble I/J coordinate roles. The upper block Hessian is assembled with its
transpose for each mixed role; shared-body roles accumulate without deduplication.
Acceleration assembly contracts the same gradient and Hessian blocks with body
rates and accelerations. No new common constraint base or solver policy is added.

Distance keeps the norm-minus-constant expression; planar distance keeps its
squared x/y expression. Gear keeps the two continuous orbit angles and radius
ratio, including the reversal of I/J derivative roles. Rack/pinion and screw keep
their component-plus-angle expressions, pitch factors, continuous angle history,
and existing input constant-capture behavior. I reaction forces and generalized
reaction torques are preserved. Shared world/Ie displacement dependencies remain
System-owned and scheduled; constraints never update or initialize them themselves.

The previously complete endpoint implementations are preserved: moving/moving
for all five families, plus moving-I/stationary-J for distance. The removed
prescribed-distance variant is represented in the distance root, retaining its
essential classification. The prescribed-time preparation and assembly port from
Smalltalk MbDDistanceConstraintIqctJqc is complete: preVelIC captures G_t from the
owned DistIeJe, and preAccIC captures all four coordinate/time rows and G_tt.
Velocity forcing subtracts G_t; acceleration adds 2*G_qt*qdot+G_tt to the existing
body-coordinate contraction. Ordinary preparation clears the unused time caches.
These messages consume the System-scheduled world derivatives without refreshing
the shared dependency. Other prescribed combinations, contact parameters, stationary
I and invalid/null endpoint combinations are rejected in initialization. Historical
constraintSpec strings are retained, including GearConstraintIeqJe as a diagnostic
identifier. Obsolete subclass constructors and factories are removed from the API;
callers construct constraints through the root factories.

## 15. Concrete direction-cosine constraint

`DirectionCosineConstraintIeJe` owns one `DirectionCosineIeJe`, selected by the
quantity factory, and enforces its value minus the input constant. The constraint
has no endpoint-specific assembly subclasses. It reads orientation gradients and
Hessians only for moving supports, accumulating both mixed role blocks when I/J
share a body. The quantity hierarchy retains frame specialization and the
contact normalized-axis expression; ordinary cosines retain their unnormalized
Euler-parameter expression during Newton trials.

The root composes `ContactParameterConstraint` for parameter contributions and
validates numbering before assembly modifies output. Retired contacts retain
values without querying numbered derivatives. Prescribed velocity/acceleration
preparation reads G_t, G_EI,t, G_EJ,t and G_tt through the quantity's virtual API;
ordinary time caches are zero. Ordinary classification is perpendicular;
prescribed and contact classification is essential even when G_t is zero.
Existing endpoint restrictions, diagnostic identifiers, zero-force reporting and
ordinary/contact J-torque reporting differences are preserved.

Lifecycle messages update the owned cosine before the constraint reads its
caches. The constraint does not repeat that update in simUpdateAll; contact
renumbering explicitly forwards useEquationNumbers before reading the new
caches. The inherited world displacement remains System-owned and scheduled.
`AllowZRotationConstraintIeJe` derives directly from the concrete root and
captures the initial Z angle for both prescribed I-frame types. It selects the
angle-block storage with checked local dispatch to EndFrameqt or EndFramet;
the frame hierarchy is unchanged. Initialization rejects unsupported endpoints,
and input preparation requires three prescribed angle blocks before mutation.
The existing angle extraction, branch rule and diagnostic identifier are retained.
Its owning AllowZRotation releases it after position initialization by replacing
it with a RedundantConstraint wrapper.

## 16. Combined prescribed moving frame

`EndFrameqt` derives from `EndFrameq` and handles prescribed translation and
rotation relative to its supporting marker. `PrescribedMotion` owns the symbolic
translation column `dispIJIBlks` and Euler-angle object `eulerAngleIJJBlks`,
initialized to zero with default X-Y-Z order. Callers may select another axis
order. `FullMotion` inherits this storage and frame assignment and creates the
six constraints for a complete relative pose. The frame retains the supplied Euler
object and owns its first and second symbolic derivative objects. Their backward
links observe the preceding objects, whose lifetimes are retained by the frame.
Callers explicitly convert legacy plain angle columns to default-order Euler
angles before assigning them to either prescribed frame. Replacing prescribed
expressions requires global initialization to rebuild their derivative caches.

Endpoint geometry, body-coordinate derivatives, explicit-time derivatives and
lifecycle scheduling remain responsibilities of the frame. Euler-angle objects
calculate the relative rotation matrix and its time derivatives. Both `EndFramet`
and `EndFrameqt` retain rotation expressions as `EulerAngles<Symsptr>`, with typed
`EulerAnglesDot` and `EulerAnglesDDot` derivatives. The frame retains the entire chain so the
derivatives' observing backward links remain valid. It delegates rotation and
time derivatives to those objects, preserving the supplied axis order. Callers
with legacy plain columns explicitly use `EulerAngles<Symsptr>::With(column)`
to supply default X-Y-Z order. Replacing the angle object requires global
initialization before derivative evaluation. Translation is unchanged.
The obsolete `EndFrameqt2` class and `initEndFrameqt2()` construction messages
are removed; moving-frame callers
use `EndFrameqt` and `initEndFrameqt()`.

## ASMT model units

ASMT objects store and exchange all physical quantities in coherent SI units,
with angles in radians. This contract includes serialized data, symbolic
expressions and simulation results. ASMT objects provide no configurable unit
system. External applications handle conversion at the model boundary.

The MbD solver owns any numerical nondimensionalization. Its internal scales
must preserve the SI meaning of model inputs and outputs.

Scheduled ASMT simulations select solver scales automatically. The
[MbD nondimensionalization contract](docs/MbDNondimensionalization.md)
describes preparation, SI recovery and explicit identity scaling for comparison.

## Scalar material-rate magnitudes

`KinematicMagnitudeRateIeJe` is a `KinematicScalarRateIeJe` that owns one
`KinematicVectorRateIeJe` through composition. `ASMTvIJ` supplies a `VelIeJeO`
and `ASMTOmegaIJ` supplies an `OmeIeJeO`, selected by their existing vector
factories. These quantities are magnitudes of relative material velocity and
spin, not total derivatives in moving reference frames. ASMT wrappers bind
these live quantities to symbolic expressions in SI units.

The scalar updates its owned vector after endpoint caches are current, then
contracts its unit direction with the vector's first coordinate/rate Jacobians.
Body queries delegate to the vector's body messages, including sums for shared
I/J supports. No new System displacement caches or endpoint subclasses are
introduced. Local/global initialization forwards to the owned vector.

At zero magnitude, first derivative rows are defined as zero, matching the
legacy Smalltalk magnitude convention; this is a numerical convention at a
nondifferentiable point. A failed or nonfinite update invalidates value and
derivative queries until a successful update. Higher partials retain the
inherited incomplete-operation contract. This object design was explicitly
approved before implementation.

## Arctangent primitive

`ArcTan::integrateWRTx()` returns a private unary primitive object with the
original query argument. Its value is the zero-anchored function
`x*atan(x) - log(1+x*x)/2`; its derivative message returns `ArcTan` directly.
Near zero it evaluates a scaled quadratic expression using `log1p`, and for
large arguments it uses `log(hypot(1,x))`. The internal compensated evaluator
retains scaled intermediates and rounding residues through surrounding arithmetic. Existing unary
integration remains responsible for affine substitution and live parameters.

## Arcsine and spline primitives

`ArcSine::integrateWRTx()` supplies a private unary primitive for
`x*asin(x)+sqrt(1-x*x)`. It retains the small area above its value of one at
zero through compensated arithmetic, accepts the closed real domain [-1,1],
and returns `ArcSine` directly when differentiated.

`GeneralSpline::integrateWRTx()` supplies a private unary primitive holding a
snapshot of the fitted spline. The spline integrates its own Taylor coefficients;
the primitive accumulates interval areas, anchored at the first knot. Noncyclic
queries preserve the fitted extrapolation rules. Cyclic queries add the signed
number of completed periods times the period area, so the primitive is continuous
and need not be periodic. Exact binary coordinate reduction retains phase and
extended cycle counts. Derivatives use the same fit snapshot; later reinitializing
the source spline does not alter an existing primitive.

Spline fitting retains interval differences and coefficients as compensated
numbers with extended exponents. The existing sparse elimination equations and
boundary conditions are unchanged; the compensated solve is used for every
nonlinear fit so a scalar solve cannot discard endpoint information first.
The public `derivs` matrix remains a double-valued compatibility view.

Extended power evaluation computes the logarithm of the normalized mantissa
with compensated arithmetic before multiplying by the exponent. Extended
exponential evaluation reduces by a split `ln(2)` using FMA. Both retain the
fractional remainder of large binary exponents. Simplifying `x^1` retains its
Power object and therefore its finite-base check.

Power derivative helpers retain the residue when subtracting derivative order
from a large exponent and apply that residue as a separate power factor. Spline
evaluation exposes its compensated result internally for both values and
derivatives; only scalar callers collapse it to a double. Exact concrete-type
dispatch preserves user-derived value overrides.

The private natural-log derivative object keeps the positive finite argument
domain through repeated derivatives and uses scaled arithmetic to retain chain
factors outside the scalar range. Independent arguments still differentiate to
zero without evaluating an outer singularity. Standalone reciprocals keep their
negative-argument domain and use the same compensated division mechanism as
wrapped expressions, including rejection of a zero denominator.

## Array numerical contracts

`Array<T>` owns ordered storage and element-access, element-copying, construction,
and output messages. It does not promise numerical operations on arbitrary `T`.
Element and matrix value copies accept read-only sources. CSV output is also
available through const references, including base views of row matrices.
Storage and copying do not require a stream insertion operator. Trying to
write a component without one raises `SimulationStoppingError`.

Vector range construction through `Array`, `FullVector`, `FullRow`, and
`FullColumn` accepts mutable and const iterators, copying the half-open range
into independent component storage. The row range factory has the same behavior.
The existing single-inheritance hierarchy is retained. `FullVector<T>` and
`DiagonalMatrix<T>` own their scalar numerical messages; `RowTypeMatrix<RowPtr>`
owns matrix norm/count dispatch and delegates zero queries to its rows. Concrete
full and sparse matrices scale scalar entries through their rows, preserving row
identity. `atitimes(i, factor)` scales a component for vectors/diagonals and a row
for row-based matrices.

`DiagonalMatrix<double>::Identity3by3` and `Identity4by4` are shared constants.
Both the pointers and the matrices are immutable. Sparse assembly reads these
matrices directly. Use `identity->times(1.0)` for an independent writable copy.

Whole-matrix scaling (including negation) sends the scaling message once to each
distinct row object, even when several row positions share it. Row pointers and
external sharing are preserved; explicit single-row scaling still acts on that
row object and is therefore visible through every reference to it.

`RowTypeMatrix<RowPtr>` is abstract. The concrete dense and sparse classes
implement `zeroSelf()`, `sumOfSquares()` and `maxMagnitude()`. The intermediate
class protects its constructors and the inherited array factory. Use
`FullMatrix<T>::With(...)` for dense matrices and the `SparseMatrix<double>`
constructors for sparse matrices.

Whole-matrix numerical operations require populated rows of equal logical width.
Sparse rows also check that the largest stored index is within the logical width,
including when the stored value is zero. Structural failures raise
`SimulationStoppingError` before whole-matrix mutation. Row access and block
assembly check participating storage so other rows may still be under construction.
`ncol()` remains a width query based on the first row or the stored empty width.
Public container edits can still invalidate the matrix between calls.

Dense row and matrix products validate operand shapes and sparse indices at
the public entry point. Private row operations reuse those checks for the
duration of the call. They accumulate terms in the original order and keep
explicit sparse entries even when their contributions cancel. Operations
that produce new dense rows allocate the result's row slots once and fill
each slot independently. A zero-row result retains its logical width.

`FullColumn<T>::simplified()` returns a new plain column. Double values
are copied. For pointer components whose `simplified()` returns a compatible
component, it checks for missing inputs before dispatch and rejects missing
results. Symbolic expressions retain their own simplification and live-variable
sharing rules. Unsupported component protocols raise `SimulationStoppingError`.

### Double-only floating-point storage and algebra

| Representation | Storage | Numerical contract |
| --- | --- | --- |
| `Array<T>` | Ordered storage, access, assignment, ranges, copying, swapping and output | No numerical messages |
| `FullVector<T>`, `FullRow<T>`, `FullColumn<T>` | Component copies, cloning, exact ordering, counts and transposition | Scalar arithmetic requires `double` |
| Dense and diagonal matrices, sparse vectors, rows and columns | Storage access, copying and structural operations remain available | Scalar arithmetic requires `double`, including through row-matrix views |
| `SparseMatrix<T>` | Only `double` can be instantiated | Double precision |
| Euler objects | Other built-in arithmetic types are rejected at instantiation | Double and existing symbolic angle representations |

The only floating-point component type is `double`. Instantiating a container
with `float` or `long double` fails at compile time, even for empty storage or
copying. `Array<T>` and `SparseVector<T>` enforce this through
`detail::StorageComponent`. `FullMatrix<T>` checks its scalar type separately
because its array stores row pointers. Ordinary C++ conversions to a `double`
function argument still apply.

Storage-only arithmetic types include `size_t`, signed and unsigned integers
and `bool`.
Production integral rows/columns carry permutations and equation indices, not
integer linear algebra. `copy()` and `copyComponents()` copy component storage;
pointer components retain their existing sharing semantics. `isIncreasing()`
performs exact storage ordering, while tolerance-based ordering is numerical.

Existing virtual numerical messages cannot have C++20 requires clauses. They
remain callable through the vector/row-matrix interfaces but throw
`SimulationStoppingError` for storage-only components, including empty containers.
`numberOfElements()` is a storage count and remains available. There is no new
inheritance branch or class specialization. Nonvirtual messages use constraints
in both their declarations and definitions; derived messages cannot re-expose
numerical operations hidden in an ancestor.

Scalar scaling and tolerance comparison require `double`. The shared
`detail::AlgebraComponent` concept also admits object components for messages
that support delegation. Symbolic and nested objects retain their existing
per-message protocols and unsupported-operation behavior.

### Numerical boundaries and shared rows

Length, normalization, sum of squares and RMS use a double-precision scaled
sum-of-squares object.
Rows contribute their stored scalar values to the same accumulator, so matrices
do not round intermediate row RMS values. RMS retains logical diagonal/sparse
zeros in its count. Ordinary inputs retain direct sum-of-squares arithmetic and
its established rounding when every nonzero square is normal and the sum is
finite. Extreme inputs use the scaled representation. Normalization checks the
complete input before mutation; its scaled path divides by the scale before the
scaled norm, avoiding an overflowing reciprocal.
For a nonzero row whose squared norm rounds to zero or a subnormal value,
matrix sums of squares accumulate the components across rows before rounding.
This preserves contributions smaller than the least positive double.
NaN components cause `SimulationStoppingError` in magnitude, sum-of-squares and
norm queries. Dense and sparse matrix queries propagate their row errors. Sparse
conditioning rejects NaN entries, NaN scaling/tolerance parameters and NaN scaled
results instead of silently dropping them; the source remains unchanged on failure.
Diagnostics identify the operation and the component index where available.
Infinity still propagates through norm/magnitude queries; normalization rejects
nonfinite or zero vectors. Existing empty-input norm behavior is retained.

`FullMatrix::eulerAngles()` returns canonical XYZ components for
`Rx(x)*Ry(y)*Rz(z)`, sharing the Bryant conversion implementation.
`eulerAngleszxz()` explicitly returns ZXZ components for `Rz(phi)*Rx(theta)*Rz(psi)`
with theta in `[0,pi]`. At XYZ gimbal lock, Z is chosen as zero; at ZXZ singularities,
psi is chosen as zero. These representatives reconstruct the input rotation.
The allow-Z constraint takes the canonical XYZ Z component directly. Conversion
boundaries require populated 3-by-3 matrices and inspect every component for NaN
or infinity before selecting any extraction branch. Rejected conversions throw
`SimulationStoppingError` identifying the row and column. Axis-angle construction requires a
nonnull three-component axis and normalizes a local component copy.

Block writes validate dimensions and row aliases before mutation. Touched rows
must be populated, distinct and unshared with other rows of the same destination.
Dense and sparse block addition reject cross-row source overlap; same-position
self-addition is allowed. Identity assignment, triangular symmetrization and
multi-row column writes use the same destination-row checks. Explicit single-row
messages retain their shared-row visibility. Sparse clone ownership remains the
existing row-reference copy; this change does not establish a deep graph clone.

Sparse default construction has logical dimension zero; list construction infers
one past the largest stored index. Sparse matrix lists use the largest inferred
column count for every row, including implicit zeros. Explicit size construction
retains trailing zero dimensions. Entries require exactly an index and a value;
indices must be nonnegative, integral, finite and leave room for their dimension.
Matrix logical element counts are checked before multiplication can overflow.
SparseVector has a virtual destructor for ownership through its polymorphic base;
dependent binaries must be rebuilt. Dense-row/sparse-matrix multiplication uses
dimension-checked sparse-row accumulation. Generic Array printing uses the full
implementation-provided type name without fixed prefix offsets.

Standalone sparse vectors and rows check stored indices before numerical
operations, conditioning and CSV conversion. Direct map mutation remains
available for construction and repair.

Symbolic and nested full-vector zero queries delegate to their nonnull elements;
sparse zero queries inspect stored values, allowing explicit zeros and treating
missing entries as zero. Matrix messages require populated rows as before.
Dense double components support norms, zeroing, scaling and scalar
arithmetic. In-place row and column addition and subtraction delegate to nested
objects only after checking participating pointers. These shallow checks do
not roll back exceptions raised inside a nested component. RMS
counts logical scalar entries, including implicit diagonal/sparse zeros. Diagonal
scalar-target comparisons continue to compare stored diagonal entries only.
The existing empty-input norm behavior and copy semantics are unchanged.

Clients needing numerical messages must use a numerical branch rather than an
`Array<T>` reference. This changes the public template interface and virtual
tables; dependent code must be rebuilt. No common numerical base or additional
inheritance is introduced.

Array copying uses two distinct messages. `Array<T>::copyElementsFrom()` assigns
stored elements into an existing destination prefix without resizing; pointer
elements are shared. `RowTypeMatrix<RowPtr>::copyValuesFrom()` assigns source row
elements into existing destination rows, preserving destination row identity and
dimensions. Row elements that are themselves pointers are still shared, not
recursively cloned. Both operations require nonnull sources, and sufficient
destination storage; matrix value copying also requires nonnull rows. Destination
elements outside the copied source prefix retain their values.

Matrix value copying checks all copied row dimensions and aliases before writing.
Copied destination rows must be distinct from one another and from trailing
destination rows. A source row may be the corresponding destination row, allowing
self-copy, but cross-row source/destination overlap is rejected with
`SimulationStoppingError`. Disjoint destinations may copy repeated source rows.
Rejected dimensions, null copied rows, or aliases leave destination values intact.

`FullMatrix<T>::equalSelfPlus()` and `equalSelfMinus()` likewise reject repeated
destination rows and cross-row source/destination overlap before writing. They
allow same-index row sharing, including self-addition and self-subtraction, and
repeated source rows when destinations are independent. They retain the existing
destination-sized operation: unused source rows and trailing source components
are ignored. Null matrices/participating rows or insufficient source dimensions
throw `SimulationStoppingError` before changing destination values. These checks
concern row storage; pointer-valued components retain their existing delegated
arithmetic and ownership contracts.

The value-copy message is available only for rows implementing the element-copy
protocol (currently full rows). Sparse matrices support explicit row-reference
copying through `copyElementsFrom()`; sparse value copying is not implemented.
The ambiguous `copyFrom()` name is removed: array/vector callers migrate to
`copyElementsFrom()`, and dense matrix value-copy callers to `copyValuesFrom()`.
These nonvirtual messages have the same meaning through concrete and base views.

`FullVector<T>::clonesptr()` is virtual and returns a common
`shared_ptr<FullVector<T>>` throughout the vector/Euler branch. Overrides preserve
the concrete type and copy the object's current state without initialization,
calculation, or dependency updates. Every concrete vector/Euler type implements
the message. An inherited implementation rejects an unhandled dynamic subtype
instead of slicing it; a new subtype must provide its own override.

Euler clones duplicate rotation order and mutable numerical caches, including
matrix rows and matrices held in columns. Null and partially allocated caches
remain in that state. Symbolic component expressions and upstream Euler
dependencies retain their original identities. Shared predecessor links remain
shared and raw predecessor links remain observing: their existing lifetime and
update preconditions still apply. Cloning one derivative does not clone or rebind
an entire derivative chain. It does not recursively clone pointer-valued vector
components either.

`copyComponents()` deliberately extracts values into a plain full vector, row,
or column according to the receiver's static interface. It duplicates component
storage and shares pointer-valued components, without Euler-specific state.
Zero-order numerical differentiation uses this message. Existing row/column
`copy()` messages also remain component copies. Callers needing a complete
object use `clonesptr()` and cast its common return type when a more specific
interface is required. The new virtual contract requires dependent code to rebuild.

`EulerAngles<T>` explicit count/list construction and column conversion require
exactly three components; null column conversion is rejected. Both
`EulerAngles<T>::differentiateWRT()` and `EulerAnglesDot<T>::differentiateWRT()`
check the current component count before creating derivative output or invoking
any component's differentiation message. Invalid dimensions throw
`SimulationStoppingError` in Release and Debug. Restoring three valid components
allows differentiation again. Public vector mutation remains available, so these
boundary checks do not establish a globally enforced fixed-size invariant.

All nine Euler calculation boundaries reject a current component count other
than three for angles/rates/accelerations or four for parameters/rates/accelerations.
Quaternion count constructors reject invalid dimensions before allocating storage;
list constructors reject invalid list lengths. Parameter conditioning and its
low-level calculations check the four-component dimension as well. Derivative
calculations check that predecessor objects exist and have the required dimension.
Public vector resizing remains available, but calculation cannot silently ignore
additional components. Restoring the required dimension permits calculation again.

Euler calculation checks finite numerical components and the presence of
symbolic components before use. Ordered rotations require three axis indices
in the range 1 through 3 and support repeated axes. Symbolic differentiation
checks for missing terms before calling any component. Direct construction
may leave rotation order or numerical caches uninitialized. Use the concrete
factory or call `initialize()` before calculation. Calculations that write
fixed-size caches check the required matrix dimensions and row pointers.
Cloning remains independent of initialization. ZXZ derivatives still consume
current predecessor rotations and rates without recalculating them.

The quaternion rotation Hessian acts on a three-component vector or a
three-by-N matrix. Its sixteen matrix blocks each have three rows and N
columns, including the zero-width case. Derivatives of B and C contract
with four-component columns and their transposes with three-component columns.

`EulerParametersDDot::alpOpO()` differentiates the existing world-frame angular
velocity expression: `2*(B(q)*q_ddot + B(q_dot)*q_dot)`. Like the low-level
parameter derivative calculations, it requires current predecessor caches and
does not update them. `EulerAnglesDDot::calc()` fills world/reference acceleration
`alpF = axial(skew(A_ddot*A^T))` and local acceleration `alpf = A^T*alpF`, together
with the rotation derivative caches. These formulas assume the existing rotation
and derivative lifecycle contracts.

Dense vector dot products, row/column products, row/matrix and matrix products,
diagonal products and sparse row/matrix column products require matching contracted
dimensions, independently of whether sparse entries happen to be absent. Empty
scalar dot products return zero. Sparse write messages check the logical dimension,
and sparse sums require equal dimensions and valid stored indices. Public map
mutation can still bypass these messages; this is not an encapsulation redesign.

Row-based matrices retain an explicit column count for zero-row shapes constructed
as `0-by-N`. Nonempty matrices continue to derive their width from their rows.
Copies and dense transpose/scaling/arithmetic preserve empty shapes, including
`M-by-0` transpose to `0-by-M`; logical element counts are zero and empty RMS is
NaN, matching the vector empty-RMS convention. The added base state requires
dependent binaries to rebuild. Public vector mutation does not maintain a global
rectangular-storage invariant.

Tolerant ordering accepts empty vectors as ordered, requires finite nonnegative
tolerance and rejects every NaN component before making an ordering decision.
Dense and sparse conditioning require a finite nonnegative tolerance, including
when a vector derives the tolerance from its largest magnitude. Conditioning
retains entries at the threshold. Direct dense conditioning rejects NaN entries
before mutation. Matrix conditioning checks all participating rows before
changing any row.

For square double matrices, exact diagonality uses the same test as relative
diagonality with a zero ratio. A NaN entry raises `SimulationStoppingError` and
an infinite entry makes the test return false. For finite entries, the largest
off-diagonal magnitude must be at most the ratio times the largest magnitude
in the matrix. Comparing normalized fractions with a fused multiply-add avoids
rounding the threshold up to a nearby entry, even for subnormal magnitudes.

`EulerArray<T>` is an abstract intermediate class. Its protected constructors
serve derived Euler types; calculation and complete-object cloning are pure
virtual messages implemented by each concrete specialization. It has no public
factory, and inherited `FullColumn` factories are protected to prevent them
returning a plain column under the abstract class's name. Clients needing only
component storage construct a `FullColumn<T>`; clients needing Euler calculations
construct an appropriate concrete Euler type. The existing hierarchy and cache
copying helpers remain unchanged.

Array prefix copies and subrange reads check both the source and the available
range before assignment. Vector, row, column and diagonal block updates apply
the same checks. An invalid range or missing source raises
`SimulationStoppingError` before the first write. This guarantee covers
storage bounds and does not roll back exceptions from component operations.

Scalar row and column dot products delegate to the vector contract. For a
series of columns, the coefficients select a prefix of the available history.
Participating columns must exist and have equal lengths. The result is a new
`FullColumn<T>` returned through the existing vector interface, as required by
the difference operators. An empty series with no coefficients yields an empty
column. With no coefficients and a nonempty series, the first column supplies
the length of the zero result.

`FullMatrix<double>::timesSparseMatrix()` delegates each dense row product to
`FullRow<double>` and owns the resulting independent sparse rows. The result
retains the sparse operand's width even when there are no output rows.
Column-wise cross products require three rows in either operand order.
