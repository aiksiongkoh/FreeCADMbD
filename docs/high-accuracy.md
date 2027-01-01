# High-accuracy dynamic integration

Enable the option after loading the assembly and before running the simulation.

```cpp
auto assembly = MbD::ASMTAssembly::assemblyFromFile(path);
assembly->simulationParameters->highAccuracy = true;
assembly->runScheduled(MbD::ScheduledAnalysis::Dynamic, MbD::ScalingMode::Automatic);
```

The option defaults to false. Saving an assembly with high accuracy enabled
records the setting in [SimulationParameters](ASMT-round-trip.md#simulation-settings).
Reloading restores it. Code using the solver directly can set
`SystemSolver::highAccuracy` before dynamic integration.

Use this mode when accuracy of the dynamic trajectory or joint reactions
justifies additional integration steps. Check sensitive quantities against a
refined solution. Smaller steps can amplify differentiation noise, especially
in accelerations and reactions.

## Step selection

After startup, when the step count exceeds the maximum order and the current
order is at least three, the normal BDF integrator tries a local error target
of 0.005 instead of 0.5. For the standard raw proposal H0, the candidate is
H0 times 0.01 raised to the power 1/r. The estimator order r is the current
order when reducing order and one higher otherwise. Acceptance tests, retries,
event handling, user step limits and scheduled output times remain in force.

The standard controller holds the step size when the proposed increase is
at most twofold. With the tighter target, rounding noise can keep the proposal
in this range for many consecutive steps. After two full history windows of
consecutive holds at the same step size, high-accuracy mode allows the next
proposed increase within this range. This rule applies only to first attempts.
The two-window delay is a controller heuristic, separate from the roundoff
estimate below.

For the current stencil, let L be the first derivative row's absolute sum
times h, and D the estimator row's absolute sum times h^r/r!. Both sums
include the present node. For each active state component, e is half machine
epsilon times its largest absolute value on the stencil. R denotes the RMS
norm weighted by the configured absolute and relative integration tolerances.

* A = R(D e) estimates sensitivity to rounding stored state values.
* B = R(D L |M| e_q) propagates coordinate rounding through differentiation
  and the current mass blocks. Use entrywise absolute values and place the
  result in momentum rows, with zero in all other rows.

With a fixed stencil shape and locally constant mass matrix the noise estimate
at step H is A + B/H. The algorithm limits the extra reduction to keep H at
least B/(0.005 - A), capped at H0. It retains H0 when A reaches the target
or the estimate is unusable. This local estimate excludes changes in the
stencil and mass matrix, nonlinear solver errors and accumulated trajectory
error. It provides no guaranteed improvement factor for output histories.

## Scheduled dynamic output in both accuracy modes

Componentwise BDF interpolation can move a quaternion off the unit sphere
and separate coincident joint markers. At each scheduled sample the square
kinematic case still solves position, velocity and acceleration directly.
For systems with free motion, the dynamic integrator normalizes the
interpolated quaternion and differentiates that normalization twice. It
then projects the temporary coordinates onto the active constraints.

Each position iteration solves `J D z = -g` for the minimum Euclidean norm
of `z`, then adds `D z` to the coordinates. In solver units, D is one on
translations and contact parameters and one half on quaternion components.
This gives a tangent quaternion increment the weight of its small rotation
angle. The residual target for row i is
`16 epsilon max(1, sum_j |J_ij x_j|)`. This local roundoff test is separate
from the user tolerances controlling integration. A deficient projection,
a scaled correction component above 0.01 or failure to converge after six
updates stops reconstruction before publication.

The velocity solver corrects the interpolated rates with minimum
inertia-weighted change subject to all active velocity equations. Acceleration
and reaction recovery follows at that pose and velocity. The integrator
restores the accepted step after output. Contact queries and restart
interpolation remain separate. Constraint consistency alone cannot establish
trajectory phase or load accuracy. Check those by tolerance refinement.
