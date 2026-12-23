# Characteristic dimensions in the ASMT collection

[Per-file results](ASMT-characteristic-dimensions.csv) cover all 287 tracked
`.asmt` files. The 169 files outside `testapp/ASMT/converted` are the primary
comparison group. Each of the other 118 files has a same-name counterpart.
Variants, debug snapshots and related mechanisms remain in the primary group.
Counts refer to files, not independent physical systems.

## Decisions supported by the data

**Mass.** Start with the geometric mean of positive moving masses. For a
candidate M, measure the largest factor away from unity as
max(maximum mass / M, M / minimum mass). Among 75 primary files with mass
spread greater than 1.0000001, the geometric mean reduces this factor versus
moving-mass RMS in 74. In `robot.asmt` it falls from 2616.72 to 213.67.
In `assembly2.asmt` it increases from 1.48 to 1.66.

If minimizing this particular worst factor is the sole objective, the
geometric midpoint of the extremes equalizes the two terms and is optimal.
The geometric mean instead minimizes the mean squared logarithm of scaled
masses and accounts for every body. Neither changes the mass ratio within a
mechanism. This test measures numerical magnitudes, not matrix conditioning.

**Length.** Keep a geometric fallback. In the primary group 149 files supply a
positive inertia radius. Of the remaining 20, moving marker arms supply a
length in 16, and all-endpoint RMS supplies one in three more. The last file,
`testapp/ASMT/Assembly1.asmt`, has no parts. The point pendulum
`pointPendulumRevJt_XY.asmt` has zero inertia and a 0.2 m pivot arm. Including
the ground endpoint reduces the RMS to 0.141421 m.

In 21 of 146 primary files with both positive estimates, all-endpoint RMS
exceeds the inertia radius by more than a factor of 10.0. In
`testapp/MBDyn/penduBeamdebug1.asmt` the estimates are 0.350028 m and
0.000411677 m. Its moving arm RMS is 0.0331296 m. Inspect inertia and geometry
in such cases before treating body size as the mechanism's travel scale.

**Time.** Keep separate candidates until trajectories can be tested. In
`piston.asmt` the drive gives 0.159155 s, gravity gives 0.199015 s and the
output interval is 0.04 s. In `planarbug.asmt` a stored speed near
5.59e-58 m/s implies 1.13e56 s. A positive rate alone is insufficient evidence
of meaningful motion. In 35 primary files no time candidate was identified
from the supported inputs. A mechanism may still move under forcing.

## Coverage and medians

Medians use available positive values in the primary group. Raw rate estimates
include tiny nonzero inputs. Candidate counts overlap.

| Quantity | Primary files | All files | Primary median |
| --- | ---: | ---: | ---: |
| Geometric mass | 160 | 269 | 0.77151 kg |
| Geometric inertia radius | 149 | 250 | 0.29450 m |
| Connector offset RMS | 165 | 282 | 0.42426 m |
| Trial length with fallbacks | 168 | 285 | 0.20000 m |
| Output interval | 169 | 287 | 0.030000 s |
| Gravity time | 123 | 213 | 0.14278 s |
| Linear time | 67 | 126 | 0.18238 s |
| Angular time | 66 | 122 | 0.47098 s |
| Spring time | 27 | 48 | 0.0044964 s |
| Drive time | 56 | 105 | 0.15915 s |

## Reading and reproducing the CSV

Read model inputs before animation and result histories. Blank cells denote
unavailable estimates. Zero represents a measured zero. Use SI throughout.

- Treat the assembly as ground. Follow FixedJoint links transitively from
  ground. The moving sample excludes that connected set and nonpositive
  masses. This structural approximation does not solve the constraints.
  `M_all_rms_kg` includes all serialized parts. Other mass statistics use
  the moving sample. `mass_ratio` divides moving RMS by geometric mass.
  `M_midrange_kg` is the geometric midpoint described above.
- For each eligible body compute sqrt(sum of principal moments / (2.0 mass)).
  Exclude zero trace, negative moments or a principal moment exceeding half
  the trace by a relative margin above 1.0e-10. Average positive radii
  geometrically. Zero inertia is legitimate for a point mass.
- Resolve serialized marker I/J references, following MotionJoint references
  to their joint. Count both endpoints per occurrence. Rotate each marker
  location into the part frame, add the reference point location and subtract
  the center of mass. Ground offsets are relative to the assembly origin.
  Use the reference curve origin for curve markers, flagged `curve-origin`.
  These are input geometry estimates. Runtime expansions of compound joints
  and moving contact points can differ. The original `CompoundPendulum.asmt`
  uses an inconsistent assembly path and marker indentation. Its connector
  estimate is blank. No value was copied from the converted file.
- `L_arm_rms_m` uses positive offsets on nonground, nonfixed endpoints,
  including massless parts. `L_trial_m` uses the radius, then this arm RMS,
  then positive all-endpoint RMS. `length_ratio` divides all-endpoint RMS by
  radius. No identity scale was inserted into missing samples.
- With trial length L and geometric mass M, compute sqrt(L / gravity magnitude),
  L / RMS initial center-of-mass speed and reciprocal RMS initial angular
  speed. Transform each center offset to world coordinates before adding
  angular velocity cross offset to the part origin velocity. Use the moving
  sample before initial-condition correction. Flag rate estimates above
  1.0e10 s for inspection only. `gravity_over_hout` divides gravity time by
  output interval.
- For explicit linear inline spring terms use sqrt(M / geometric mean of
  positive stiffness coefficients). For recognized constant rotations and
  simple sinusoidal drives use the reciprocal geometric mean angular frequency
  in rad/s. This is time per radian. Counts record recognized terms.
  Arbitrary expressions, force-derived accelerations, modal effective masses
  and contact stiffness require further analysis. Unclassified motion is
  flagged. A nonzero gravity vector can also be constrained out of the motion.

## Checks and next experiment

Checked all part counts and the mass midpoint bound, the point pendulum
offsets and gravity time, and the piston mass and drive time. The 118 converted
pairs agree on part count, geometric mass, radius and output interval within
1.0e-10 times the larger of 1.0 and the reference magnitude. All 117 pairs
with resolved connector geometry also agree on offset RMS within that bound.

Before changing runtime policy, compare identity and trial scales on the
point pendulum, piston, robot, assembly2 and penduBeamdebug1. Measure recovered
SI errors, iteration counts, rejected steps and a condition estimate of the
assembled equations at matched physical states. Vary output interval separately.
No solver runs or conditioning measurements were performed for this survey.
