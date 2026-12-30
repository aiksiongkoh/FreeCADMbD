# High-accuracy dynamic integration

Enable the option after loading the assembly and before running the simulation.

```cpp
auto assembly = MbD::ASMTAssembly::assemblyFromFile(path);
assembly->simulationParameters->highAccuracy = true;
assembly->runScheduled(MbD::ScheduledAnalysis::Dynamic, MbD::ScalingMode::Automatic);
```

The option defaults to false and is a runtime setting. Loading an ASMT file
does not enable it. Code using the solver directly can set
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
