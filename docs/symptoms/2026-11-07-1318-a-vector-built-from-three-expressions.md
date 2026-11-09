# A vector built from three expressions evaluates them in order

Family: order

**Symptom:** the original works out a look-at point's x, then y, then z, each with its own `GetPosition()` test, where
`CVector v(x, y, z)` evaluates its arguments right to left, z first (`CTaskSimpleAchieveHeading::SetUpIK`, `667f20`).

**Try:** declare the vector and assign `v.x`, `v.y` and `v.z` in turn. It matched.
