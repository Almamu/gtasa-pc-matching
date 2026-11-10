# Two fabs in float locals give the double fxch

Family: floats

**Symptom:** the original compares two absolute values with `fild; fabs; fild; fabs; fxch st(1); fxch st(1); fcompp`,
two exchanges that cancel out. `if (fabs((float)a) > fabs((float)b))` gives the same code without them, in either order.
Seen in `CPad::AimWeaponLeftRight` and `AimWeaponUpDown` (541040, 5410c0, #38).

**Try:** put each in a float local first, `float fLeft = fabs((float)LeftStick); float fRight = fabs((float)RightStick);
if (fLeft > fRight)`. Both matched. `CPad::SniperModeLookLeftRight` already had them with `CMaths::Abs`, which returns
through an inline function.

A float whose original tests it against 0 and negates it on a branch (`fcomp [0.0]; ...; jp; fchs; fcomp [100.0]`) is
Maths.h's `ABS` macro, not `fabs`: `CPad::LookAroundLeftRight` (540e80) matched with `ABS(StickX) > 100.0f`. With an
`Int16`, `LookAroundUpDown` (540f80) matched with `ABS(nAxis)` written out in both tests, as the original computes it
twice; an `Int32 nAbsAxis` local kept it in a register and cost one more.
