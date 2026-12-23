# Harmonic sums in the complete MbD pendulum

The harmonic sum H_(k+1) predicts the **median** ratio of position error
to Approach B's estimate closely in these two pendulums. Multiplying the
entire DAE estimate by that factor gave 377 false alarms, up from 35.
The most promising variant increased only the estimated error along the
joint's permitted motion. The [mass and constraint projection](bdf-tangent-split.md)
reproduces this geometry-specific calculation from the assembled DAE blocks.

## What was measured

The [test-only observer](../tests/characteristic_dimensions_test.cpp) uses
the [numerical history experiment](bdf-numerical-history.md) on the original
0.2 kg point bob and a second model with principal inertias of 0.004 kg m²
in all three directions. Both have a 0.2 m arm and start at rest horizontally.
The second model has spin inertia equal to half the orbital inertia.
Both retain the full momentum, quaternion, revolute joint, gravity and
constraint equations. Every observed normal trial was paired with the
unmodified solver sequence. No estimate was fed back.

The reference restarts each trial from the numerical orientation and the
angular velocity obtained by projecting momentum onto rigid rotation about
the pivot. For mass m, radius R and spin inertia J, the pivot inertia is
I = m R² + J. In solver units the independent equation for angle from
horizontal is I φ'' = −m g R cos φ. Reconstruct the quaternion on the
starting branch and its generalized momentum as
2 J φ' (cos(φ/2), −sin(φ/2)) in the active components with the same sign.
The largest change between 32 and 64 RK4 substeps was below 2.24e-7 in
weighted RMS units. This is an interval error relative to a physically
consistent restart. It includes the influence of earlier numerical errors.

The two runs reproduced all 11,553 HARM records at printed precision.
The completed cases contain 9,700 normal trials including 147 retries.
The order-1 caps reached the original minimum step in both scaling modes
with and without the observer. Point-bob stops occurred at 0.151948 s and
0.069415 s, finite-inertia stops at 0.229003 s and 0.100323 s (identity,
automatic). Only the order-1 rows below and in the CSV include those
1,853 partial trials.

## Which components follow the harmonic sum?

Entries are medians of reference error magnitude divided by the unscaled
Approach B component estimate. Each pair gives point bob / finite inertia,
pooling identity and automatic scaling. Order 5 uses the original schedule.

| Order | H_(k+1) | Position | Quaternion | Radial momentum | Tangential momentum |
|---|---:|---:|---:|---:|---:|
| 1 (partial) | 1.500 | 1.500 / 1.500 | 1.500 / 1.500 | 1.005 / 1.004 | 2.520 / 1.839 |
| 2 | 1.833 | 1.831 / 1.833 | 1.831 / 1.833 | 1.000 / 1.000 | 2.566 / 1.053 |
| 3 | 2.083 | 2.107 / 2.097 | 2.107 / 2.097 | 1.000 / 1.000 | 2.556 / 1.158 |
| 4 | 2.283 | 2.284 / 2.273 | 2.284 / 2.273 | 1.038 / 1.015 | 2.720 / 1.245 |
| 5 | 2.450 | 2.448 / 2.450 | 2.448 / 2.450 | 1.159 / 1.115 | 3.095 / 1.425 |

Position and quaternion measure the same rotational degree of freedom.
For a small angular displacement their changes have magnitudes R |δφ| and
|δφ|/2. Their close agreement is expected. For the finite-inertia model
at order 5 the generalized spin momentum ratio was 1.137 and the projected
pivot angular momentum ratio was 2.906. Neither follows the position rule.

On the original fifth-order schedule the median position ratio after
harmonic scaling was 1.000. The 10th and 90th percentiles were 0.443 and
2.070. At a 0.005 s maximum step those percentiles narrowed to 0.798 and
1.253. The scalar [linear drift argument](bdf-numerical-history.md) explains
why the factor can appear but does not give an error bound for a DAE.

## Estimator comparisons

The following variants use the same [Jacobian correction](mbd-pendulum-bdf.md)
and integration weights. H is the sum of reciprocal integers through k+1.
S is h times the actual higher-order endpoint derivative coefficient. Each
S was checked against the sum of h/(t_new − t_j) over k+1 previous nodes.

* **B** uses the original correction.
* **All H** and **All S** multiply the complete weighted RMS estimate.
* **Position H** multiplies the translation and quaternion correction by H
  and retains the momentum estimate.
* **Tangent H** also scales the momentum component corresponding to rotation
  about the pivot. At the trial endpoint, let t be the unit circle tangent
  and u the active quaternion tangent (cos(φ/2), −sin(φ/2)) on that branch.
  Calculate δω = (R t · δp_X + u · δp_E / 2)/I. Add (H−1) times
  (m R t δω, 2 J u δω) to the momentum correction. This uses only the
  numerical endpoint and model parameters. No reference data enter this
  calculation. The algebraic multiplier slots stay excluded from the norm.

Of 9,700 completed-case trials, 7,147 had reference error above 1.0.
A miss means the estimate stayed at or below 1.0 in such a trial.
A false alarm means it exceeded 1.0 when the reference did not.

| Variant | Misses | False alarms | Within a factor of 2.0 | Largest reference error missed |
|---|---:|---:|---:|---:|
| B | 119 | 35 | 9431 | 3.566 |
| All H | 5 | 377 | 5808 | 1.297 |
| All S | 5 | 381 | 5677 | 1.297 |
| Position H | 98 | 39 | 9600 | 1.526 |
| Tangent H | 61 | 43 | 9632 | 1.357 |

Among the 909 trials with reference error from 0.5 through 2.0, Tangent H
missed 61 and produced 43 false alarms, versus 109 and 35 for B. Equal
weighting of mistakes favors Tangent H here. A priority on minimizing
misses alone would give a different ranking. No global accuracy or
integration cost conclusion follows from these hypothetical decisions.

For 645 nonuniform histories, H gave a position estimate within 20% of
the reference on 336 trials, versus 327 for S and 40 for unscaled B.
An equal history requires every normalized node distance to agree with its
integer index within 1.0e-8. The 147 retries all exceeded the reference
limit. Both B and Tangent H flagged all of them.

## Reproduction

Run from the repository root in PowerShell.

```powershell
$env:_CL_='/MP4'
cmake --build build-vs --config Release --target test_run --parallel 1 -- /nr:false
Push-Location build-vs/tests
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.DISABLED_HarmonicHistory' *> ../harmonic.log
./Release/test_run.exe --gtest_also_run_disabled_tests '--gtest_filter=PendulumDynamics.*:BdfEstimator.*' *> ../harmonic-repeat.log
./Release/test_run.exe *> ../harmonic-full.log
Pop-Location
node tests/harmonic_history.mjs build-vs/harmonic.log docs/harmonic-history.csv
node tests/harmonic_history.mjs build-vs/harmonic-repeat.log build-vs/harmonic-repeat.csv
```

The [summary](harmonic-history.csv) uses inertia 0 for point and 1 for
finite inertia, scaling 0 for identity and 1 for automatic. Scenarios 1–5
cap order at the indicated value. Scenarios 6 and 7 cap order at 5 and
step size at 0.01 s and 0.005 s respectively. The aggregated groups
overlap. The [analysis script](../tests/harmonic_history.mjs) leaves H blank
for mixed orders and spin blank where it is zero or the models are pooled.
