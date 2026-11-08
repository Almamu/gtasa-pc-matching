# Float sums are reordered whatever the source order

Family: floats

**Symptom:** in a sum of products like `V2 + (1.0f - AlongX) * (V1 - V2) + AlongY * (V3 - V2)`, the original evaluates
the terms in the other order than yours, and swapping the terms or the operands of each product changes nothing.

**Try:** `cl` canonicalises the tree: all 64 orders and operand forms of the three sums in the second branch of
`CWaterLevel::TestTriangleToGetWaterLevel` (`6e5e90`, #287) gave the same bytes. What did change it was a leaf: with
`float OneMinusAlongX = 1.0f - AlongX;` used in the height (and `(1.0f - AlongX)` left inline in the waves) the order came
out as the original's (FAKEMATCH #941). It also factors equal constants: `X * (TWOPI / 64.0f) + Y * (TWOPI / 64.0f)`
compiles to `(X + Y) * c` (`fild X / fild Y / fadd / fmul`), and so does a dot product with `CVector(0.577f, 0.577f,
0.577f)`, which is why `CalculateWavesForCoordinate`'s highlight, multiplied per component in the original, is still a draft.
