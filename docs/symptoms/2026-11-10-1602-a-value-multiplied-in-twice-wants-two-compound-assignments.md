# A value multiplied in twice wants two compound assignments

Family: floats

**Symptom:** The original ends `fld d / fsub r / fxch st(1) / fmul st, st(1) / fmul st, st(1) / fxch st(1) / fstp st(0)`:
the difference stays on the stack until the end, and the sign it multiplies twice is on top. `return s * d * d` and every
grouping of it with a `d` local give `fld st(0) / fmul st(1) / fmulp st(2)` (6 bytes shorter), and `d -= r; return s * d *
d;` gives `fmul st(1) / fmulp st(1)`.

**Try:** `fDistance -= fRadius; fSign *= fDistance; fSign *= fDistance; return fSign;`. It matched in the two identical
statics `sub_711160` and `sub_7111f0` (signed squared distance from an entity's bounding sphere, #300).
