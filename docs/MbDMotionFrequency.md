# Characteristic angular frequency of a prescribed motion

**Single-axis and multi-axis queries implemented.** Each motion can report
one angular frequency directly. The [system query](MbDScaleSelection.md)
uses its own clock to collect one optional rate per motion. Automatic
preparation uses these rates to select a time scale. The query leaves
ASMT expressions and serialization unchanged.

## Message and ownership

C++ message on PrescribedMotion, with the clock supplied by the caller:

```cpp
virtual std::optional<double> characteristicAngularFrequency(const SymTime& clock) const;
```

The answer is a finite positive magnitude in rad/s. An empty optional means
there is no supported drive estimate. Each motion contributes at most one
sample to CharacteristicDimensions, regardless of how many
components share it. The selector combines frequencies from separate
motions by geometric mean and records coverage. Callers pass the clock explicitly
to prevent accepting a different system's time variable.

Query after the SI model is built and before global initialization. Read
[PrescribedMotion](../FreeCADMbD/PrescribedMotion.cpp)'s dispIJIBlks and
eulerAngleIJJBlks directly. The ASMT rotational, translational and general
motion builders already bind and simplify these expressions. Waiting for
initMotions() to install them on an end frame would be too late.

The motion chooses which components to inspect. The shared combinedFrequency
helper checks the selected blocks, continuing after unsupported components
so that malformed inputs on later axes still produce diagnostics. The base
implementation answers unknown.

| Motion | Components to inspect |
| --- | --- |
| ZRotation | Third Euler angle |
| ZTranslation | Third displacement |
| Orientation | All three Euler angles |
| Translation | All three displacements |
| FullMotion | All six components |
| AllowZRotation | None. Its temporary constraint is released after position initialization. |

## Read-only symbolic analysis

The [time-expression analyzer](../FreeCADMbD/TimeDependence.cpp) borrows a
clock for one query. It classifies existing nodes as constant, affine in
seconds, one sinusoid with affine phase, or unsupported. It returns numeric
coefficients by value. No node stores analysis state. Use the existing
concrete expression types and operands, with unknown as the default for an
unrecognized type. This keeps the frequency policy out of Symbolic and avoids
adding a virtual method to every expression class.

| Existing node | Supported interpretation |
| --- | --- |
| Constant | Current finite literal, including the parser's value for pi |
| The supplied SymTime | Affine with slope 1.0 and offset 0.0 |
| PhysicalTime | SI seconds for the exact bound solver clock. Motion and load parsers use this node. |
| ASMTTime | Independent user-model variable. It cannot identify an MbD clock. |
| Negative | Negate a supported form |
| Reciprocal | Invert a finite nonzero constant only |
| Sum | Combine affine terms, or add a constant offset to one sinusoid |
| Product | Multiply constants and at most one varying factor |
| Sine, Cosine | Recognize an affine phase. A constant phase yields a constant. |

Symbolic::isClock defaults to object identity. PhysicalTime overrides it
to recognize its own binding. Other ExpressionX subclasses
do not automatically qualify. The analyzer measures frequency with respect
to SI seconds before scale selection. Its unit slope is independent of the
chain rule used for solver derivatives in [PhysicalTime](MbDPhysicalTime.md).

Do not call createMbD(), simplify, differentiate, sample getValue() on live
nodes, change the clock or parse expression text. The existing integration
helpers may differentiate or evaluate expressions. Independence from one
variable alone cannot prove that a coefficient is a fixed literal. Use
scaled arithmetic for products and ratios and compensated sums for affine
coefficients where necessary. Keep traversal state local, distinguish shared
subexpressions from cycles, and recompute on every query after rebinding.

## Interpreting components

- A constant component contributes nothing. A nonzero affine **angle**
  contributes the absolute slope. A nonzero affine **displacement** provides
  no angular frequency.
- For a single sinusoid with nonzero amplitude, use the absolute phase slope
  for either component kind. A zero amplitude or phase slope gives no drive.
  The result is angular frequency. Its reciprocal is time per radian.
- With multiple varying components, accept matching sinusoidal frequencies
  once. Compare positive rates with a relative tolerance of 1.0e-12 and no
  absolute floor. Compare the minimum with the maximum and return the maximum
  to make the answer independent of component order. Multiple changing Euler
  angles with affine slopes do not establish a single rigid-body spin.
  Return unknown for those, mixed motion forms, distinct frequencies or any
  unsupported varying component. This conservative rule applies within one
  motion. Other independently recognized motions still contribute.
- Treat foreign or unbound time, live parameters, kinematic quantities,
  nonlinear phases, products of varying terms, piecewise functions, splines
  and integrals as unsupported. Never infer frequency from a node name.
  A malformed required block, cycle, nonfinite literal, zero constant divisor
  or unrepresentable positive result in a recognized form raises
  SimulationStoppingError with motion and component context. Leave the model
  and active scales intact.

## Automated verification before integration

Use direct symbolic constructions and parser-produced, bound ASMT expressions.
The following are analytical expectations with t in seconds.

| Physical input | Expected answer in rad/s |
| --- | --- |
| Angle 0.5 − 4.0 t | 4.0 |
| Displacement 0.5 − 4.0 t | Unknown |
| Displacement 0.5 + 0.3 sin(2.0 π t − π/2.0) | 2.0 π |
| Angle 0.2 cos(3.0 − 8.0 t) | 8.0 |
| Angle with constant phase or zero amplitude | Unknown |
| Two displacements in quadrature with phase rate 6.0 | 6.0 once |
| One motion with phase rates 2.0 and 8.0 | Unknown |
| Separate drives at 2.0 and 8.0 plus one unknown | Two recognized samples, candidate time 0.25 s |

Test exact clock identity, failed and successful rebinding, unsupported
expressions that throw on evaluation, repeated shared nodes, cancellation,
extreme finite coefficients and failure recovery. Verify constant rotation
and sinusoidal translation through the real ASMT builders. Snapshot the
clock, expression identities, active Units and selector counts. Check
forward and backward schedules, initial conditions only and different
output intervals. A failed query must preserve all snapshots.

The [motion tests](../tests/motion_frequency_test.cpp) cover direct expressions,
bound piston and backhoe models, and an in-memory general motion with known
rates on the robot model. The system query returns 1.0 / (2.0 π) seconds for
both piston and backhoe, and 1.0 / 6.0 seconds for the isolated robot drive.
See the [production contract](MbDNondimensionalization.md) for preparation and startup.
