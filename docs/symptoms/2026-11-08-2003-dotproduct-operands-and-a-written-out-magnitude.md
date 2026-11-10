# DotProduct's operands and a written-out Magnitude

Family: floats

**Symptom:** a loop with `const float l = w.Magnitude(); w.Normalise(); ... const float t = DotProduct(vDiff, w);` sums
the dot product's products z, x, y where the original sums z, y, x (547 bytes from there on), and writing the dot product
out fixes it but swaps `w.Magnitude()`'s squares instead. In `CTaskComplexWanderGang::GetDistanceSqToNode` (669ff0) two
`(a - b).MagnitudeSqr()` written the same way sum their squares differently, the first z, x, y, the second z, y, x.

**Try:** `DotProduct(w, vDiff)` with `CMaths::Sqrt(w.MagnitudeSqr())` for `l`: `CTaskComplexFollowPointRoute::
CreateFirstSubTask` (66e320, #52) matched, of 66 combinations of written-out sums, operand orders and magnitude forms.
The same change didn't help `CTaskComplexFollowPatrolRoute::CreateFirstSubTask` (670e20), which has the loop too but
differs in its prologue. In `GetDistanceSqToNode`, writing out only the first sum moves the mismatch to the second: both
had to be a `CVector` local and `v.x * v.x + v.y * v.y + v.z * v.z`, a FAKEMATCH (#1131). Orders interact across a
function, so try a change to one expression with the others written both ways.
