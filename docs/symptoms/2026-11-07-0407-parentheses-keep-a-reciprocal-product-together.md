# Parentheses keep a reciprocal's product together

Family: floats

**Symptom:** with a divisor used more than once, `cl` multiplies by its reciprocal, and then reorders the product:
`UpVec.x / UpLength * T` came out as `fld r; fmul st(1); fmul UpVec.x` where the original has `fld r; fmul UpVec.x;
fmul st(1)` (`CGlass::GeneratePanesForWindow`, 71b620).

**Try:** `(UpVec.x / UpLength) * T`, which made it match. `UpVec.x * T / UpLength` and other orders were further off. The
same function's `SideVec.x * SideScale / SideLength` (Android's) gives the original's `fld r; fmul SideVec.x; fmul SideScale`.
