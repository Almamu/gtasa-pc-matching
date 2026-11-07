# An unused local of a class changed how a float expression came out

Family: floats

**Symptom:** the spline blend in `FindSplinePathPositionVector` differed only in the last of its three lines, by an `fxch`:
`fld A; fmul m; fxch; fmul m2` against the original's `fmul m2; fld A; fmul m`. Rewriting the expression did nothing: seven
orders of its terms and brackets gave the same 118 differing bytes, as `cl` reassociates `+` and `*` at `/O2`. So when a float
expression won't move, stop rearranging it.

**Try:** the locals around it. Adding Android's unused `CVector VectorDiff;` made it match, as did declaring `VP3` before `VP2`.
The same local didn't help `FindSplinePathPositionFloat`, which is a draft, 12 bytes away, for the same kind of difference.
