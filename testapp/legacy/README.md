# Legacy ASMT parser fixture

The 12 active TreePuller models live in [../ASMT](../ASMT) and use the
`FreeCADMbD` header. Use those files for simulations and numerical surveys.

This directory preserves the legacy askoh.com export of `TreePuller2.asmt`
for the `asmtLegacyTreePullerMatchesCanonicalModel` parser test. Keep the
legacy format and historical `errorTol = 1.0e-8` intact. This value differs
from the parser default, so the test can detect a skipped tolerance read.
The primary model uses `1.0e-6`. The test checks both values and their
derived tolerances before aligning the legacy setting in memory for the
full model comparison.

Older survey reports use `original` and `converted` for the two historical
file sets. Current TreePuller scripts retain the `original` result key for
the primary collection so those histories can still be compared.
