# Plane tests add a negated distance

Family: floats

**Symptom:** a test of a point against a plane has an `fchs` after the plane's dot product, and an `fadd` where Android's
source subtracts the distance (`DotProduct(n, p) - fPlaneDist < x` gives `fsub` and no `fchs`). Seen in
`CInterestingEvents::Add` (`602590`) and `CVehiclePotentialCollisionScanner::ScanForVehiclePotentialCollisionEvents`
(`603720`).

**Try:** the plane-equation form: `float d = -DotProduct(n, p0);` then `DotProduct(n, p) + d < x`. In `Add` the entity's
position also had to be a `const CVector &` local for the second dot product's x term to load the view vector first; in
`603720` `down_vec` is `mat.GetUp() * -1.0f`, not `up_vec * -1.0f` (the original reads the matrix again).
