# A second inlined dot product summed with the y term first

Family: floats

**Symptom:** in `CRope::Update` (`557530`), Android's `DotProduct(Diff, WeightSpeed)` comes out summing the products z, y, x
(`fld [Diff.z]; fmul [WS.z]`, then the y term, then x), where the original sums z, x, y and loads `Diff.x` against a
`WeightSpeed.x` it keeps on the FPU stack. `DotProduct(WeightSpeed, Diff)` gives the same code as the original order.

**Try:** the products written out with the y term first, `WeightSpeed.y * Diff.y + WeightSpeed.x * Diff.x + WeightSpeed.z *
Diff.z`: that part of `Update` then matched (`Diff.y * WeightSpeed.y + ...` gets the order right but every operand the other
way round). It's the second function after `CColSphere::IntersectRay` (#454) to need it, which makes a header `DotProduct`
summed y, x, z likelier.
