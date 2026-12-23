# Choosing a characteristic time for MbD

The [per-file comparison](ASMT-time-scales.csv) uses the [ASMT input survey](ASMT-characteristic-dimensions.md)
and existing PartSeries records. No solver settings changed. This is an
exploratory comparison of motion magnitudes. The best choice for conditioning,
integration error or runtime remains open.

## Candidate to test

Select a constant T in seconds from SI inputs once per run. Retain 1.0 s
for initial conditions alone. For integration, use the first applicable rule.

1. For a recognized prescribed drive use the reciprocal of its angular
   frequency. Use the geometric mean frequency for multiple recognized drives.
2. Otherwise, when gravity is nonzero, use the shorter of the gravity time
   sqrt(L / |g|) and any available initial motion time.
3. Without gravity, use the initial motion time only when it fits within the
   requested duration. This screens out tiny residual rates. It also makes the
   selection sensitive to run duration, which needs testing on slow mechanisms.
4. Otherwise retain 1.0 s and record that a physical scale was unavailable.

The initial motion time is the reciprocal of
hypot(RMS center-of-mass speed / L, RMS angular speed), using the moving
sample and trial length L from the input survey. Zero rate supplies no estimate.
All calculations use the serialized input before initial-condition correction.
The trial never uses the output interval or future results for selection.
For a solver implementation, the motion objects should supply any known
frequencies. The limited expression matching in the survey is for analysis only.

## Results on the 102 eligible primary files

For each file, compare the candidate T with a time H derived from its stored
rates. The factor max(T/H, H/T) measures how far the resulting dimensionless
RMS rate lies from 1.0. Smaller is better for this criterion.

| Choice | Median factor | Within 2.0 | Within 10.0 |
| --- | ---: | ---: | ---: |
| Identity, 1.0 s | 9.644 | 17 | 78 |
| Output interval | 5.184 | 6 | 67 |
| Drive, then gravity, then 1.0 s | 1.579 | 65 | 92 |
| Trial including initial motion | 1.579 | 67 | 93 |

The trial was closer than the output interval in 91 files. It was closer
than identity in 76, farther in 19 and tied in seven. It chose a drive in 46,
gravity in 43, initial motion in six and identity in seven. Excluding files
with TreePuller in their names left 80 wins over the output interval in 91 files.

- **Starting from rest.** In 39 histories both initial rates were zero.
  Gravity supplied 28 scales and drives supplied four. The other seven need
  better drive or load information. They include `assembly2.asmt`, where
  the 1.0 s fallback compares poorly with H = 0.07220 s.
- **Initial spin.** In `gyro.asmt`, the spin gives 0.0159155 s versus
  H = 0.0158224 s. Gravity alone gives 0.214877 s.
- **Drive amplitude.** In `dxfmotion.asmt`, the drive gives 0.1592 s and
  H is 3.364 s. A drive's frequency alone cannot predict the magnitude of
  the resulting velocities. Small oscillations can have high frequencies.
- **Springs.** On the 20 files with recognized inline stiffness, the median
  factor was 45.23 for sqrt(M / k), 23.75 for the output interval and 2.477
  for the trial. Keep stiffness as a separate diagnostic. The global mass
  estimate need not equal a spring's effective mass, and sampled output can
  miss fast modes. These results cannot establish a safe step size.

## Method and limits

Of 169 files outside the converted directory, 49 lacked histories, seven
had no elapsed history time, six lacked an eligible moving mass or length,
and five had negligible recorded motion. The CSV includes these files and
all 118 converted files, with exclusions marked in the status column.

For each eligible part and output sample, exclude the Input column and form
the world center offset d using the stored Bryant rotation Rx Ry Rz. Recover
center velocity as v + omega × d and center acceleration as
a + alpha × d + omega × (omega × d). The history rate time H is the reciprocal
RMS of hypot(|center velocity| / L, |omega|) over all eligible part-sample
pairs. Weight each pair equally. The excursion column is elapsed span divided
by H. Exclude excursions below 1.0e-6 to avoid scoring effectively static data.
The acceleration time uses the inverse square root of the analogous RMS
with center acceleration and alpha. Its median trial factor was 1.281.
Near-zero acceleration can give arbitrarily large acceleration times.

The stored histories are sampled, include related models and were used to
explore the selection rule. They are not an independent validation set.
The rate metric favors rules based on rates. It cannot measure Jacobian
conditioning, resolve unrecorded transients or distinguish physical accuracy
from solver error.

## Next verification

Keep identity scaling active. First verify selection on controlled inputs
for zero motion, spin, gravity, prescribed motion, changing output cadence
and a stiff spring with slow bulk motion. Include a slow gravity-free model
whose requested duration crosses the initial-time cutoff. Before enabling
scaling, compare recovered SI errors, matrix conditioning, accepted and
rejected steps and event times under the [MbD contract](MbDNondimensionalization.md).
Review first-step selection separately.
