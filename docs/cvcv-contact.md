# Maintained curve-curve contact

`CVCVContact` adds frictionless, maintained contact to the C++ API.
Profiles include an infinite line, a circle, an ellipse, and a general spline. Contact is
bilateral: it can transmit tension as well as compression. It does not perform
collision detection, lift-off, impact, friction, or rolling-without-slip enforcement.

## Objects and ownership

- `ContactGeometry` is immutable and may be shared between contacts. Implement
  `dimension()` and `evaluate(parameters)` to supply positions and first through
  third parameter derivatives. Circle and ellipse profiles use unwrapped radians;
  `LineContactGeometry` accepts a pair of reference points for dimensionless
  parameters. The legacy origin and direction constructor uses distance.
- `EndFrames : EndFrame` represents stationary support and
  `EndFrameqs : EndFrameq` represents moving support. Each owns a
  `ContactFrameState` through `EndFrame`; that state contains geometry, parameters,
  rates, accelerations, and accepted state. Geometry evaluation is cached until
  the parameters change. Moving contact frames refresh their body derivative
  caches, including second derivatives, as the contact location changes.
  `EndFrames::With()` returns `EndFrmsptr` and selects the appropriate subtype.
  Contact clients use `has_s()` and the common frame messages instead of casting
  all contact frames to `EndFrames`.
  The same frame infrastructure accepts two-parameter surface geometry, but a
  surface-contact solver is not implemented yet.
- `vOeO()` and `aOeO()` describe the material point at the current contact
  location. `contactVelocity()` also includes parameter migration. Ordinary
  fixed-offset frames include the same rigid-body offset terms. Prescribed-time
  frames additionally include their explicit offset velocity and acceleration.
  Ordinary kinematic factories without parameter derivatives reject contact
  frames explicitly. Converting a contact frame to a prescribed-time or ordinary
  fixed-offset copy is also rejected, because it would discard parameter state.
- The legacy `EndFrameccq` now inherits the q-frame implementation. Following a
  target frame remains unimplemented; `followEndFrame()` and the legacy target
  setters report this explicitly instead of registering a non-following frame.
- A registered supporting marker retains its end frames; each contact retains
  its participating frames. Frames observe their marker through the existing
  backward pointer. The system/support must outlive the contact frames. Create
  separate frames for separate contact locations, even when sharing geometry.
- `System::contactEndFrames()` enumerates registered endpoints uniquely and in collection
  order. Equation numbering clears stale indices, so a registered frame whose
  contact was removed contributes no parameter state. Geometry remains retained
  by its registered frame until that frame or support is released.

## Displacement objects used by constraints

`DispIeqsJeqsO : DispIeqJeqO` owns the world displacement
`xJ(qJ,sJ)-xI(qI,sI)` and its derivatives. `DispIesJeqsO : DispIeJeqO`
provides the stationary-I variant. `DispIeqsJeqsKeqs : DispIeqJeqKeq` and
`DispIesJeqsKes : DispIeJeqKe` each have a world-displacement object and express
its components in the parameterized frame K. The latter requires stationary
I and K and moving J; K defaults to I. The existing `DispIeJeO::With()` and
`DispIeJeKe::With()` factories select these variants from the frame coordinates.
The moving-I variants retain support for absent body blocks for compatibility
with existing moving-I/stationary-J contacts. Parameterized lifecycle and
calculation overrides refresh changing offsets and Hessians rather than using
the ancestors' constant-offset calculations.
Their shared numerical storage, `DisplacementDifferential`, extracts derivative
blocks; the domain displacement objects own the kinematic calculations.

Each curve contact shares one parameterized local displacement with **K=I**
between its translation constraints. The tangent component (axis 0) and normal
component (axis 2) are constrained to zero. The transverse component is axis 1. The
displacement objects participate in the existing `System::dispIeJeOs` and
`System::dispIeJeKes` sharing and lifecycle traversal. Constraints consume the
components and derivatives and assemble the equations; they no longer subtract
the frame positions or differentiate that displacement themselves.

`coordinateIndices()` lists each physical solver coordinate once. `component()`
returns its value, gradient, and Hessian in that order. The named body-coordinate
getters remain available to existing component objects, and `getpVectorpSI()`,
`getpVectorpSJ()`, and (for the K-frame object) `getpVectorpSK()` expose parameter
blocks. `firstDerivative()` and `secondDerivative()` select arbitrary blocks
using `DisplacementCoordinate`, including mixed body/parameter derivatives.
Derivatives are available after equation numbering and a kinematic update.
Missing body-coordinate blocks on ground return null, following the existing
displacement interface convention.

When K=I or K=J, reference-frame rotation and endpoint motion contribute to the
same physical derivative. The corresponding named getters are views of the same
total block and must not be added together. Different markers on the same body
also share the body's coordinates while retaining independent contact parameters.
These rules apply to second derivatives as well as first derivatives. Explicit
time derivatives are zero; parameter rates are separate state variables.

## Setup

Profiles lie in their supporting markers' local XY planes. `CVCVContact` does
not require a fixed world plane and accepts either parallel-normal branch.
Translation along I's transverse axis is free. For a planar mechanism, use
ordinary support joints to impose the intended body motion and ordinary end
frames for those joints.

Given `movingMarker` and `groundMarker` already registered with their respective
part and assembly frames in `system`, the following creates contact between a
unit-radius follower and a horizontal track:

```cpp
#include "ContactGeometry.h"
#include "EndFrames.h"
#include "CVCVContact.h"
#include "System.h"
#include <numbers>

auto follower = MbD::EndFrames::With(
    movingMarker, std::make_shared<MbD::CircleContactGeometry>(1.0),
    {-std::numbers::pi / 2});

auto track = MbD::EndFrames::With(
    groundMarker,
    std::make_shared<MbD::LineContactGeometry>(
        MbD::ContactVector{0, 0, 0}, MbD::ContactVector{-1, 0, 0}),
    {0.0});

auto contact = MbD::CVCVContact::With(follower, track);
contact->name = "follower-track";
system->addContact(contact);
```

The follower center starts near `(0, 1, 0)`. The negative track direction is
intentional: for a curve the frame's normal is `tangent cross local-Z`, so the
track normal points upward and opposes the follower's outward normal. Supply
initial parameters near the desired contact branch. The contact does not select
or reject a normal branch.

Use the existing system initialization and kinematic/dynamic run methods.
`tests/contact_test.cpp` contains complete assembly and integration examples.
The ASMT reader/writer supports analytic reference curves and maintained contact
as described below. CAD face selection and the FreeCAD GUI have not been extended;
legacy `CurveCurveContact` records require migration to the contact bindings.

`GeneralSpline` reference curves retain their `Order` and `DataPoints` rows
(`Number`, `s`, `x`, `y`, `z`). `SplineContactGeometry` uses the existing
`GeneralSpline` interpolation mechanism and freezes its coefficients. A profile
with matching first and last points and more than three points is periodic;
unwrapped parameters work across either end of its interval. Open profiles reject
parameters outside their domain. The spline must lie in the local XY plane.
Lengths scale with model units; its native parameter values remain unchanged.

[`camfollower_spline.asmt`](../testapp/ASMT/camfollower_spline.asmt) is a migrated
copy of the original `camfollower.asmt`, retaining both degree-five spline tables,
their initial parameters, body properties, four-second duration, and restitution
of 0.5. It uses `IntermittentCurveCurveContact` under `GeneralConstraintSets`.
The original model and its stored reference results remain unchanged.

[`converted/00camrocker.asmt`](../testapp/ASMT/converted/00camrocker.asmt)
uses the same intermittent contact binding for the cam and roller. It starts
in contact with zero restitution and retains the original degree-five profiles,
spring, one-second drive and simulation settings. The legacy results remain in
[`00camrocker.asmt`](../testapp/ASMT/00camrocker.asmt).

The [spline cam regressions](../tests/spline_cam_test.cpp) run both files in
identity and automatic scaling. The legacy rocker results give useful position
checkpoints, but their plunger acceleration disagrees with the rocker geometry.
For rocker angle θ, a vertical guide at horizontal distance Δx from the pivot
intersects a plane at local height h at
`y = y_pivot + Δx tan(θ) + h sec(θ)`. The test differentiates this relation
twice in time for both sliders. Vertical force balance on the plunger,
moment balance about the rocker pivot and vertical force balance on the
spring-loaded follower then give the expected cam load. These runs cover
loaded contact over one revolution. They do not exercise rebound.

## ASMT cam-follower example

[`camfollower_contact.asmt`](../testapp/ASMT/camfollower_contact.asmt) contains a
driven elliptical cam and a vertically translating flat follower under gravity.
It runs dynamically for four seconds, one cam revolution, with output every
0.04 seconds. The original legacy `camfollower.asmt` is preserved.

Build the executable, then run it from a separate output directory because the
existing ASMT command-line workflow also writes temporary assembly files there:

```powershell
cmake --build build-vs --config Release --target FreeCADMbDMain --parallel 4
$repo = (Get-Location).Path
New-Item -ItemType Directory -Force build-vs/cam-contact-run | Out-Null
Push-Location build-vs/cam-contact-run
& "$repo/build-vs/FreeCADMbDMain/Release/FreeCADMbDMain.exe" `
  "$repo/testapp/ASMT/camfollower_contact.asmt" `
  "$repo/build-vs/cam-contact-run/camfollower_contact_results.asmt"
Pop-Location
```

Reference curves use the existing `RefCurve` pose and `CurveMarkers` structure.
The geometry item is `AnalyticCircle` with `Radius`, `AnalyticEllipse` with
`xRadius` and `yRadius`, or `AnalyticLine` with two local reference points.
Curve markers store `Name` and `s`. Circle and ellipse parameters are radians.
The follower uses the following line in its reference curve's local XY plane.

```text
AnalyticLine
	Point0
		-1.0 0.0 0.0
	Point1
		1.0 0.0 0.0
```

Both points are distinct, finite positions in meters with zero local Z.
The line is infinite. Its position is P₀ + s(P₁ − P₀), so s = 0.5 locates
the midpoint and values outside [0.0, 1.0] extrapolate. Its derivative is
P₁ − P₀. Only the tangent used to orient the contact frame is normalized.
Scaling both points by 1.0/L preserves s and scales the position and
derivative by 1.0/L. The [opt-in preparation path](MbDNondimensionalization.md#stage-83-contact-geometry-and-parameter-state)
performs this conversion. Scheduled runs still use identity scales.

In C++, select `ASMTRefCurve::Profile::TwoPointLine` and supply
`linePoints`, or construct `LineContactGeometry` with its `Points` type.
Existing `AnalyticLine` files with `Direction3D` retain their original
representation on output. They use the local origin and a normalized
direction with s in meters. The checked-in results file exercises this
legacy format. To migrate a legacy line, choose P₀ at the local origin
and P₁ a positive distance D along the unit direction. Divide every
marker distance by D to obtain its dimensionless parameter.

A `CVCVContact` item under `ConstraintSets/GeneralConstraintSets` stores `Name`,
`MarkerI`, and `MarkerJ`. `ASMTCVCVContact` creates a `CVCVContact` and registers
it through `System::addContact()`. Marker references must identify distinct curve
markers in the same assembly. Contact forces and torques use `ContactSeries`
output and reload. The example files use this format directly; legacy GUI
compatibility is not established.

For semiaxes `a=1`, `b=0.5`, and cam angle `theta=pi*time/2`, the follower's bottom
height is `sqrt(a*a*sin(theta)^2+b*b*cos(theta)^2)`. The ASMT integration test
checks height, its first two time derivatives, and the normal contact force
against that independent expression throughout the revolution. It also checks
that the saved model and all 102 state records reload.

## Equations and state

Two translation equations along I's tangent and normal, and two direction-cosine
equations aligning the contact normals, are solved with two profile parameters.
Contact constraints are classified as `essential`, matching Smalltalk. The
general redundancy solver can deactivate dependent equations in a planar
assembly; connector reaction distribution can depend on which rows remain active.

For the combined coordinates `(q,s)` and geometric equations `Phi(q,s)=0`,
assembly includes the parameter-equilibrium equations `Phi_s^T lambda=0`.
Parameters have zero physical inertia and zero initial-condition projection
weights. There is no artificial contact spring or parameter mass.

Contact constraints assemble analytic first and second derivatives, including
mixed body/parameter and cross-body terms. Differentiating the unit tangent
twice requires the profile's third derivatives. Existing body-only constraint
implementations are unchanged.

Parameters are packed into position, velocity, acceleration, and DAE vectors,
including parameters on ground. They participate in the integrator's history,
prediction, correction, step retry, and dense output through the existing state
traversal. `restoreAcceptedState()` also restores an individual frame's accepted
parameter state and refreshes its geometry.

The DAE truncation estimator excludes algebraic contact parameters. Corrector
parameter tolerances use the local displacement scale `|dx/ds|`, with zero
relative tolerance so accumulated periodic turns do not loosen convergence.
The scale is evaluated when integration tolerances are initialized.

`vOeO()` returns the velocity of body material at the current location.
`contactVelocity()` additionally includes motion over the profile from parameter
rates. Friction calculations must use relative material velocities.

Reaction outputs use world components: `aFIeO()` gives force
on side I in world components; `aTIeO()` gives the couple at the contact location.
For ASMT curve contacts the curve marker follows the contact point, so its
reported couple has no added moment arm to the reference-curve origin. This
matches Smalltalk `GEOCVCVJoint`. Ordinary joint marker outputs retain their
existing moment-arm conversion.
Maintained contact intentionally allows an attractive reaction. Do not interpret
it as a unilateral nonpenetration model.

## Supported cases and diagnostics

The maintained contact supports one-parameter line, circle, ellipse, and spline profiles
on different bodies in the same system, including stationary assembly support.
It rejects singular geometry and nonfinite derivatives. A scale-aware analytical
rank check rejects locally nonunique or numerically singular contact parameters,
such as coincident lines or circles. The check runs after equation numbering and
at completed position, static, and dynamics states. It does not enforce a fixed
world plane or opposing normals. Use `IntermittentCVCVContact` for lift-off,
touchdown, and optional impact response.

This version does not implement finite profile boundaries, trimmed geometry,
corners, multiple contact regions, arbitrary spatial wire contact, or automatic
switching between contact branches. Custom geometry should reject out-of-domain
parameters during evaluation; periodic geometry should accept unwrapped values.

## Verification

Build and run the focused tests from the repository root:

```powershell
cmake --build build-vs --config Release --target test_run --parallel 4
ctest --test-dir build-vs -C Release -R '^(ContactGeometry|ContactFrames|CVCVContact|CVCVPlanarAssembly|ASMTContact|ParameterizedDisplacement)\.' --output-on-failure
```

The tests compare against analytic derivatives, static weight support, the
centripetal reaction for two moving circles, equal-and-opposite forces and moment
balance, independent finite differences of the assembled Jacobian, and analytic
sliding/spinning motion at two maximum timesteps. They also exercise ground
parameters, surface-frame mixed derivatives, state restoration, failure cases,
and kinematic/static equation numbering. Displacement-specific tests check an
analytic off-contact K=I case, finite-difference first and second derivatives for
K=I, K=J, and independent K, distinct K on I's body, two-parameter frames, and
sharing through the existing scalar component wrapper. These are numerical verification cases;
they do not validate material contact behavior against experiments.
