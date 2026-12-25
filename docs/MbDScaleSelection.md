# Selecting MbD characteristic dimensions

**Read-only system query implemented.** [System::candidateDimensions](../FreeCADMbD/System.cpp)
collects SI samples for [CharacteristicDimensions::select](../FreeCADMbD/CharacteristicDimensions.cpp)
and returns a candidate by value. Automatic preparation selects and installs
the scales before solving. [Motion frequency reporting](MbDMotionFrequency.md)
is available directly for single-axis and multi-axis motions.

The [mass and length survey](ASMT-characteristic-dimensions.md) and
[time survey](ASMT-time-scales.md) motivate these choices. The
[conversion contract](MbDNondimensionalization.md) describes the production
defaults and how to request identity scaling for comparison.

## Objects and messages

System asks each prescribed motion for a frequency using its own clock.
Each motion contributes one optional sample. Unrecognized drives count toward
the total and leave the geometric mean of the recognized drives unchanged.

| Receiver | Message | Responsibility |
| --- | --- | --- |
| System | candidateDimensions() | Coordinate the query on a complete SI model and return a value. |
| JointIJ | fixesRelativePose() | Answer false by default. FixedJoint answers true. |
| Part | massDistributionRadius() | Return the optional RMS distance from the center of mass using its own mass and principal moments. |
| EndFrame | inputMarkerOffset() | Report the optional local marker distance. The existing getPartFrame() identifies the supporting frame. |
| PrescribedMotion | characteristicAngularFrequency(clock) | Report an optional positive frequency in rad/s when the motion has a known rate or frequency. |
| CharacteristicDimensions | select() | Apply the sampling and fallback rules below to collected SI values and retain the chosen scales and their sources. |

The System query collects a CharacteristicDimensions::Samples value
as it traverses the model and passes it by const reference to select. No model
pointers, iterators or symbolic expressions survive the query. The returned
value exposes read-only scale and source queries, with counts of eligible
and omitted samples. Units remains responsible for deriving velocity,
inertia, force and torque scales from the four selected numbers. It has
no knowledge of parts, joints, drive expressions or selection policy.

This composition keeps traversal in System and gives the numerical rules
an independent test surface. It adds no base class. The legacy
calcCharacteristicTime/Mass/Length() queries remain available for comparison.
Scheduled identity runs prescribe unity scales through the same preparation
path. All modes sample the original SI geometry for position error reporting.

## When the query is valid

Use the state after externalSystem->preMbDrun(self) and SystemSolver's
schedule checks, before local or global initialization and initial-condition
correction. This is the current selection point in [System.cpp](../FreeCADMbD/System.cpp)
for kinematic, dynamic and quasi-static runs. During the first stage a test
constructs that state explicitly. Dragging currently bypasses selection and
continues to do so. Initial conditions alone use T = 1.0 s without reading hout.

[ASMTPart::createMbD](../FreeCADMbD/ASMTPart.cpp) already supplies center
velocity and angular velocity. Read them through Part and its PartFrame.
Do not apply a second center offset correction. Use the input marker position
relative to its owning frame, as supplied through MarkerFrame. The base
[EndFrame::rpep](../FreeCADMbD/EndFrame.cpp) returns an empty pointer. A
world-position cache or a moving point on a contact curve cannot supply a
reliable local marker position at this stage.

## Selection sequence

1. Start with the assembly frame. Follow fixed-pose joints in both directions
   until the connected set stops growing. Visit each part once. A fixed pair
   disconnected from ground can still move. Do not infer grounding from zero
   speed or the current rank of a constraint Jacobian.
2. For mass and rates, use positive-mass parts outside the grounded set.
   M is the geometric mean of their masses. Use 1.0 kg if there are none.
   Calculate each eligible radius as sqrt((Jxx + Jyy + Jzz) / (2.0 m)).
   A point mass contributes mass and rates but no positive radius.
3. L is the geometric mean of positive radii. If none exist, use RMS of
   positive marker arms on ungrounded bodies, including massless ones.
   Then try RMS of all known connector endpoint offsets, including zeros,
   then 1.0 m. Use System's connectorList and count each endpoint occurrence.
   Record omitted geometry. The last geometric fallback is sensitive to the
   ground origin. Inspect this source explicitly in translation tests.
4. For a scheduled run, use the reciprocal geometric mean of known drive
   angular frequencies. Count each recognized motion once. A constant rotary
   speed contributes its absolute value. A sinusoid contributes its phase
   frequency, independent of amplitude. A constant displacement or an
   unrecognized expression supplies no estimate. Record partial coverage.
5. Without a known drive, compute the magnitude g of the vector sum of
   constant gravity fields. Set Tg = sqrt(L/g) when g is positive. From the
   eligible parts compute u = hypot(RMS speed / L, RMS angular speed).
   If g is positive, take the shorter of Tg and 1.0/u when u is positive.
   Prefer gravity on ties. When g is zero, use 1.0/u only if u is positive
   and that time fits within abs(tend - tstart). Otherwise use 1.0 s.
   The duration cutoff is provisional. Hold output cadence independent of T.
6. Keep A = 1.0 rad. Record the selected source for each scale, including
   every identity fallback. Keep spring stiffness available for a separate
   step-size investigation. Never use output histories to choose live scales.

Use stable geometric means and scaled norms. Distinguish missing information
from corrupted data. Reject negative mass, nonfinite input used by a query,
invalid inertia or an unrepresentable required result with a diagnostic
identifying the object and quantity. For nonnegative moments, use the survey
triangle check 2.0 max(J) <= (1.0 + 1.0e-10) sum(J), evaluated after scaling
by the largest positive moment. Treat all-zero inertia separately. A failed
query must leave the SI model, active units and simulation state intact.

## Staged implementation and automated verification

**First stage.** The [selector tests](../tests/characteristic_dimensions_test.cpp)
supply SI samples directly. They pass already computed radii, center speeds,
angular speed magnitudes, ground membership, net gravity magnitude and optional
endpoint offsets and frequencies. Zero and missing radii or frequencies provide
no estimate. Zero offsets count in the all-endpoint RMS. The returned counts
give totals and eligible samples so callers can determine omissions.

**Part query.** [Part::massDistributionRadius](../FreeCADMbD/Part.cpp) reads
the current mass and principal moments without initializing the solver. A
massless part is ineligible and requires no inertia data for this query. For
positive mass, missing or malformed inertia is an error and three zero moments
denote a point mass. Both massless bodies and point masses return an empty
optional. Tests cover physical shapes and pass Part results to the selector.

**System query.** Manually assembled models exercise grounded and free fixed
chains, local marker distances, gravity cancellation, rate sampling, recovery
and preservation of active units. Missing marker geometry is omitted. A fixed
joint without two attached supports is an error because it prevents grounding
classification. Foreign supports and duplicate part frames are rejected.
The [motion tests](../tests/motion_frequency_test.cpp) verify that System
selects the same drive time for forward and backward schedules at different
output intervals. For initial conditions alone, the query reports frequency
coverage but keeps T = 1.0 s. A malformed motion raises a diagnostic before
the candidate is returned, leaving the clock and active units unchanged.

| Independent fixture | Expected result |
| --- | --- |
| Masses 2.0 kg and 8.0 kg with principal moments (4.0, 6.0, 6.0) and (64.0, 96.0, 96.0) kg·m² | M = 4.0 kg. Radii are 2.0 m and 4.0 m. L = sqrt(8.0) m. |
| Ground linked through two fixed joints, plus an ungrounded fixed pair | Only the free pair contributes mass, regardless of joint order or endpoint direction. |
| Point mass with one 0.2 m pivot arm and zero ground offset | L = 0.2 m. With g = 5.0 m/s² and zero rates, T = 0.2 s. |
| L = 2.0 m, RMS speed 6.0 m/s, RMS spin 4.0 rad/s | u = 5.0 per second. T = 0.2 s with a 1.0 s gravity time. |
| Drives at 2.0 and 8.0 rad/s plus an unknown drive | T = 0.25 s, two recognized drives and one omission. |
| No drive or gravity, u = 0.25 per second | T = 4.0 s at either direction of a 4.0 s span. T = 1.0 s for a 3.0 s span. |
| Empty model, static inputs or initial conditions only | Check fallback sources separately. Initial conditions force only the time scale to 1.0 s. |

Repeat each scheduled case with different valid hout values. Permute parts,
rotate the entire model and translate the assembly. Verify invariant local
samples and explicitly identify origin-dependent fallback cases. Check very
large and small finite inputs, malformed inputs, repeated queries and recovery
after a failed query. Compare simple analytical scales within 1.0e-12 relative
error for ordinary fixtures to allow logarithm and norm rounding. Check exact
source selections, input snapshots, active Units object identity and all
active scale values before and after each query.

For future selection changes, exercise the survey outliers and compare SI
errors, event timing and integration statistics against identity scaling.
See the [verification baseline](MbDVerification.md).
