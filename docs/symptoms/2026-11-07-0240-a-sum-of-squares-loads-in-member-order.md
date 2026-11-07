# A sum of squares loads its differences in member order

Family: floats

**Symptom:** the original loads `y` before `x` for `dx * dx + dy * dy`, and yours loads `x` first whatever order the terms
are written in. In `CBirds::Update` (`712330`, #301) the range test `(Coors.x - CamPosn.x)^2 + (Coors.y - CamPosn.y)^2 >
Range * Range` came out `fld Coors.x / fsub / fld Coors.y / fsub` with the terms either way round, with `CMaths::Sqr`, with
a `CVector Diff = Coors - CamPosn`, with `CVector2D(dx, dy)` and with the comparison turned round. The squares after the
loads are the same bytes either way (`fld st(1) / fmul st(2) / fld st(3) / fmul st(4)`), so only the two loads show.

**Try:** two `float` locals, the `y` one declared first (`float DiffY = ...; float DiffX = ...;`), matched, and are
marked FAKEMATCH (#691). `(CVector2D(Coors) - CVector2D(CamPosn)).MagnitudeSqr()` also loads `y` first, but puts the
temporaries on the stack and grows the frame.
