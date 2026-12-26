# Physical time in MbD

**Independent ASMT and MbD clocks.** [System](../FreeCADMbD/System.cpp)
creates a [PhysicalTime](../FreeCADMbD/PhysicalTime.h) alongside its SymTime
in initialize() with a provisional T from mbdUnits->time (1.0 s in production).
Motion and load parsers bind to this node while assembling the SI graph.
Querying candidate dimensions leaves the clock provisional.
ASMT stores its own seconds and copies time from MbD at output points.
Isolated graphs can opt into [scaled preparation](MbDNondimensionalization.md#preparing-a-graph-without-solving).

## One independent variable within MbD

Each System owns one [SymTime](../FreeCADMbD/SymTime.h) and one PhysicalTime.
Use `tau` for dimensionless solver time, `t` for seconds and `T` for the
positive, finite characteristic time in seconds. The origin stays fixed.

| Quantity | Value |
| --- | --- |
| Physical time | t = T tau |
| First derivative with respect to tau | T |
| Second derivative with respect to tau | 0.0 |
| Derivative with respect to t as a formal coordinate | 1.0 |
| Derivative with respect to another system's independent clock | 0.0 |

Only SymTime stores a changing value. PhysicalTime holds the expression
`Constant(T) * tau`. It has no cached seconds, back pointer to System or
second integration history. Advancing or restoring tau immediately changes
the physical time observed by every consumer. A new System gets a new pair.

## Messages and integration plan

System is the sole production caller of finalizeScale(). The existing
SystemSolver time setters continue to use
[System::mbdTimeValue](../FreeCADMbD/System.cpp) in solver coordinates.

| Receiver and message | Contract |
| --- | --- |
| `PhysicalTime::With(clock)` | Require a non-null SymTime. Bind once to that instance at provisional T = 1.0 s. Return a fully initialized node. |
| `PhysicalTime::With(clock, T)` | Use a positive finite provisional T so systems with preconfigured units can read seconds immediately. |
| `System::physicalTime()` | Return the same node across solver updates and clear(). Reject an absent or replaced solver clock. A fresh initialize() creates a new pair. |
| `PhysicalTime::finalizeScale(T)` | System alone requests this once per prepared graph, including identity runs. Validate and build the product before replacing the provisional expression. Reject another finalization. |
| `PhysicalTime::getValue()` | Return seconds from the current product. Report an invalid binding or unrepresentable result before publishing SI output. |
| `PhysicalTime::differentiateWRT(variable)` | Use the inherited expression derivative and the formal-coordinate rule above. Generate solver derivatives only after finalization. |
| `PhysicalTime::simplifyUntil(...)`, `expandUntil(...)` | Return the same node even at identity scale. Prevent the provisional product from being copied into a parent expression. |
| `PhysicalTime::isClock(clock)` | Recognize only the exact originating SymTime during SI frequency analysis. Never infer identity from the name or current value. |
| `PhysicalTime::solverTimeFor(seconds)` | Use the same scale constant as the forward product. Reject nonfinite inputs, overflow and nonzero values rounded to zero. Leave the clock unchanged. |
| `System::setPhysicalTime(seconds)` | Validate the binding and convert seconds before writing tau = seconds / T. Preserve the old value on failure. PhysicalTime itself has no independent setter. |

### Inheritance and ownership

PhysicalTime inherits from [ExpressionX](../FreeCADMbD/ExpressionX.h).
Its [derivative implementation](../FreeCADMbD/ExpressionX.cpp) delegates to
the product except when the node itself is the formal variable. Its default
transformations copy the wrapper, so both identity overrides are essential.

There is an encapsulation limitation. [FunctionX](../FreeCADMbD/FunctionX.h)
exposes `xx`, and ExpressionX exposes `expression` and the nonvirtual
`xexpression()` mutator. PhysicalTime hides those members and checks both
binding pointers on finalization, clock recognition, value reads and
differentiateWRT(). Symbolic callers must still leave the product's internal
terms unchanged. If compile-time protection is required, review a Symbolic
subclass with a private composed product. That alternative
also requires reviewing [symbolic traversal](../FreeCADMbD/SymbolicEvaluation.cpp)
which currently recognizes ExpressionX wrappers.

## Expression construction at identity scale

[SymbolicParser::initVariables()](../FreeCADMbD/SymbolicParser.cpp) binds
`time` to the owning system's physicalTime(). General, rotational and
translational motions call this initializer. General and in-line forces and
torques share it through [ASMTForceTorque::functionParser()](../FreeCADMbD/ASMTForceTorque.cpp).
PhysicalTime::createMbD() checks the existing binding as the parser walks
the expression. It preserves both the node and the solver clock.

The resulting expressions keep their system's clock when ASMT time changes. A new construction uses its own system's physical node.
The [binding tests](../tests/physical_time_test.cpp) exercise backhoe motions,
the coastharbor2 general motion and torsion loads.

## Scale finalization

Scheduled runs finalize the existing physical clock in
`System::prepareDimensions()` after schedule conversion. Automatic mode
selects the time scale from SI inputs. Identity mode prescribes one second.
Direct initialization and dragging check the clock at the start of
`System::initializeLocally()`, before setting solver time from tstart and
before items construct derivatives. Subsequent passes check that the selected
time scale has stayed fixed. PhysicalTime rejects a second finalization.

## Preparation order for scaled runs

System::nondimensionalize() converts the schedule and movement limits
before finalizing the same physical clock and setting solver time to the
converted start. It leaves ASMTTime and the SI input schedule unchanged.

1. System creates the pair before building the SI graph. Bind the parser's
   `time` token to the same PhysicalTime for motions and loads. Preserve
   ASMT's original expression text and the shared binding described above.
2. Inspect the SI graph with [candidateDimensions()](MbDScaleSelection.md).
   [TimeDependence](../FreeCADMbD/TimeDependence.cpp) assigns a recognized
   clock unit slope. Here the independent coordinate of the *analysis* is
   seconds. Keep this query in the SI phase. Retain its selected frequency
   and source for diagnostics. Never use the unit-slope rule to compute
   derivatives with respect to tau.
3. After SI schedule validation, finalize T before scale-dependent evaluation,
   local initialization or derivative construction. If the initial time is
   2.0 s and T is 0.5 s, initialize tau to 4.0. Preserve the SI initial time
   explicitly when changing scale. Prepare both the product and converted
   clock value before publishing either. Discard failed preparation.
4. Convert the result of each SI law once. For displacement use
   `f(t) / L`. [EndFrameqt](../FreeCADMbD/EndFrameqt.cpp) and
   [EndFramet](../FreeCADMbD/EndFramet.cpp) differentiate the completed
   expression with respect to SymTime. The chain rule supplies T/L and
   T²/L. Never multiply the resulting derivatives by T again.
5. Keep both nodes and T fixed across repeated initialization passes,
   rejected steps and discontinuity restarts. A fresh run builds a new graph.
   Retain the last ASMT value on teardown. Old graphs must never follow the
   next system's clock.

Keeping node identity preserves existing references. A derivative already
reduced to a constant at provisional T will still contain that old constant.
Discard any provisional solver derivatives and rebuild them after selection.

### SI boundary and symbolic integration

[ASMTTime](../FreeCADMbD/ASMTTime.cpp) is an IndependentVariable in the
user model. Each assembly starts at 0.0 s and accepts finite SI seconds
before, during and after simulation. A model expression may use this variable
directly. It has no solver binding. Editing it changes neither the solver clock
nor the simulation schedule. The schedule's tstart remains the run start.

[ASMTAssembly::updateFromMbD()](../FreeCADMbD/ASMTAssembly.cpp) converts
solver time to seconds by multiplying by mbdUnits->time once. It uses the
same result for the model variable and history. Internal solver steps and
rollbacks do not update the model. Deleting the solver leaves the last
reported or user-assigned time available. Keep Units fixed during a run.
PhysicalTime takes its scale at initialization, while output reads that
scale from Units at each report.

For an SI primitive, keep the same physical node as the formal variable
in the integrand, integral and all branches. [Integral](../FreeCADMbD/Integral.cpp)
constructs its primitive during parsing. [PiecewiseFunction](../FreeCADMbD/PiecewiseFunction.cpp)
requires its stored variable for integration. Keep knots, transitions and
integration constants in SI. Differentiate the completed primitive with
respect to tau after selection. Leave direct piecewise integration against a
different variable unsupported.

## Piecewise-linear prescribed motion

During scheduled dynamics, `MotionSplineEvents` reads the SI displacement and
angle components of each prescribed motion. It handles direct degree-one
splines whose argument is the system's physical clock. A knot is a candidate
when the fitted slopes on its two sides differ. Cyclic tables repeat in
physical seconds. Coincident candidates share one solver boundary. Even
small differences in stored slopes can cause a restart. No slope threshold
is applied. Composed time expressions and higher-degree splines are outside
this detection path.

The integrator limits each trial to the next boundary before prediction,
including retries and the first step after startup. An earlier contact still
takes precedence. At a knot the incoming history ends, and the solver uses
the outgoing motion to recompute position, velocity, momentum and acceleration
before starting a fresh BDF history. The side follows the direction of
integration. A knot at the final time gets the same outgoing solution without
another integration step.

A scheduled sample at a knot reports the outgoing state. A knot between
samples adds no output and leaves the sampling grid unchanged. Acceleration
and force values describe the outgoing continuous equations. They do not
measure the impulse associated with an instantaneous velocity change.

## Verification cases

Use exact checks for the binary fractions below and object identity. For
trigonometric results use absolute error at most 1.0e-12 in the listed
coordinates. Calculate expected values independently of the symbolic graph.

| Case | Expected result |
| --- | --- |
| Identity and late selection | Build, simplify and expand `t + 1.0` before selection. At tau = 4.0 and final T = 0.5 s, every retained expression gives 3.0. All references identify the same physical node. |
| Assignment and rollback | At T = 0.5 s write −1.5 s and observe tau = −3.0. Advance to tau = 2.0 and restore −3.0. SI reads give 1.0 s and then −1.5 s. |
| Symbolic partials | Check every derivative in the first table after selection. Use a distinct SymTime with the same name and value for the unrelated clock. |
| Scaled motion | With T = 0.5 s and L = 2.0 m, use x = 6.0 sin(4.0 t) m. Solver displacement, velocity and acceleration at tau = 0.0 are 0.0, 6.0 and 0.0. At tau = π/4.0 they are 3.0, 0.0 and −12.0. SI frequency is 4.0 rad/s. |
| Primitive | With T = 0.5 s, integrate t with respect to t from 0.0 s. At tau = 4.0 expect 2.0 s². First and second solver derivatives are 1.0 and 0.25. |
| Piecewise and spline | Use an SI boundary at 1.0 s with T = 0.5 s. Check either side and the defined boundary value at tau = 2.0. Integrate a piecewise rate of 2.0 m/s before the boundary and 4.0 m/s afterwards from 0.0 s. At tau = 3.0 expect 4.0 m. |
| Invalid inputs | Reject null clock, zero, negative or nonfinite T, repeated finalization, nonfinite seconds and overflow or nonzero underflow in conversion. Check unchanged state after each failure. |
| Full graph | Exercise a motion and a time-dependent load sharing one clock, forward and backward runs, SI histories, teardown and rebinding to another System. Verify unchanged SI source text and no cross-system updates. |

Run existing clock assignment, frequency, wrapper, integration and chain-rule
tests alongside these cases. The [system tests](../tests/physical_time_test.cpp)
cover solver time updates, rollback, clearing, clock replacement and isolation
between systems. ASMT tests cover standalone expressions, model edits,
teardown and output at a nonidentity time scale in isolation. See also
[scheduled simulation verification](MbDVerification.md).
