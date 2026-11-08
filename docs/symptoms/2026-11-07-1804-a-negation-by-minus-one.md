# A negation that is a multiply by -1

Family: floats

**Symptom:** `fmul dword ptr [fMinusOne]` where cl emits `fchs`, in a branch that flips a float's sign. Seen in
`CTaskComplexEnterCar::GetCameraStickModifier` (`63a380`, #31), where Android writes `fTargetBeta = -fTargetBeta;` four times.

**Try:** `fTargetBeta *= -1.0f;`. cl keeps the multiply, and the four copies merged into one block as in the original.
