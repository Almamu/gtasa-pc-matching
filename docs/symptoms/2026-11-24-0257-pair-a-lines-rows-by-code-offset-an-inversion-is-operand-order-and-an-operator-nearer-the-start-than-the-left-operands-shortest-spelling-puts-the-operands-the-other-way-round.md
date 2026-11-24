# Pair a line's rows by code offset: an inversion is operand order, and an operator nearer the start than the left operand's shortest spelling puts the operands the other way round

Family: order

**Symptom:** a function's exact r15c splice is byte-identical to libGTASA, but on some line the rows sit at other
columns than libGTASA's. Most such lines are spacing or a name of another length, and nothing in the bytes says which
lines are an operand order instead.

**Try:** the bytes are equal, so the rows pair one to one by code offset. Compare the pairs, not the two sets of
columns. Two tests prove an order:

- **An inversion.** Two rows of one line whose columns come in the other order in libGTASA can't come from spacing or
  a name's length, only from the operands' order. `CQuaternion::Set` (59c600) has `vldr s0, [r4]` at 83:12 and the
  `vmul` at 83:14: the member is loaded at :12, left of the multiply. Ours was `x = fSinRotation * pVec->x;`, which puts
  the load right of the `*`. `\tx = pVec->x * fSinRotation;` puts the `=` at :4, `x` at :12 and `*` at :14, as
  libGTASA has them (Quaternion.cpp:160-162, three lines).
- **lds21's rule (#4000), made exact by opx.** If libGTASA's operator sits fewer columns into the expression than the
  shortest spelling of our left operand (no whitespace, no `Class::`) plus 2 columns of slack, ours can't be the order.
  `CBike::SetUpWheelColModel` (6b67e0) has the `vmul` by the 0.5f constant at 4901:38 and 4915:38, four columns into the
  `Set(` argument that starts at :34 (`\tpColData->m_pSphereArray[0].Set(`, the load at :12 and the call at :30). Only
  `0.5f*` reaches :38; `pModelInfo->m_wheelScale * 0.5f` puts it near :59. All eight calls in Bike.cpp and
  Automobile.cpp are now `0.5f * pModelInfo->m_wheelScale(Rear)` (Bike.cpp:2832, 2845), and the splice's `*` at :39 is
  the space after `0.5f`. `CCarCtrl::FindIntersection2Lines` (4226f0) has the `vadd` at 8885:23 and the `vmul` at :31, 8
  columns after it. That fits `Center1X + Dir1X * AlongLine` (`*` at :31), and the 9-character `AlongLine` can't stand
  before it.

cl 13 gave the same bytes for every swap tried: `+` and `*` of floats, `|` with a shift, `==` with a constant, a
relational flip (`a - f() < 3.0f` to `3.0f > a - f()`) and two swaps in one sum of products. opo's rule still decides
which operand cl 13 evaluates first, and none of these hit a rank tie.

opx's filter (`~/.cache/gtasa-pc/fm/opx/kit/opxscan.py`, over rsw12's #3991 sweep) moves our columns through each
candidate rewrite of a line: one commutative swap, a relational flip, two swaps, a bracket added or dropped. A candidate
fits when every pair lands on libGTASA's column at one constant offset. It keeps a line only when exactly one candidate
fits, at the original's indentation, and ours is ruled out by an inversion or by the rule above. Over 9,348 lines with
row pairs it found 11 PROVEN, 27 by the rule and 43 relational flips; 203 lines are FIT-AMBIG, where a length change
also explains ours and a second anchor (a load column, the operand's own row) is needed. opx's #4020 (open when this was
written) changes the 50 statements it landed, among them carctrl.cpp:707-708 (FindIntersection2Lines) and
Quaternion.cpp:160-162 above. A per-line constant offset is spacing, and a line that more than one form fits stays as it
is. The off-pin fits (Matrix.cpp's RotateX/RotateZ at +28, birds.cpp at +16) and the FIT-AMBIG lines are leads in
`~/.cache/gtasa-pc/fm/opx/filter-out.txt`.

The same pairing settles a `!` against `== 0`
([11-24-0257](2026-11-24-0257-clang-puts-a-not-tests-compare-at-the-calls-column-and-an-equals-zero-tests-compare-at-the-equals.md)).
