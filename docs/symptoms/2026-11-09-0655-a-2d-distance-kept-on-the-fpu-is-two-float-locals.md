# A 2D distance kept on the x87 stack is two float locals and a Sqrt

Family: floats

**Symptom:** the original subtracts x and then y (re-reading both positions for each), keeps both on the x87 stack and
does `fld st(0); fmul st(1); fld st(2); fmul st(3); faddp; fsqrt` without storing them. Android's
`CVector2D vec(a.x - b.x, a.y - b.y); vec.Magnitude()` stores the pair to the frame first, and
`(a - b).Magnitude2D()` loads all four position pointers up front.

**Try:** `float dx = a.x - b.x; float dy = a.y - b.y; float d = CMaths::Sqrt(dx * dx + dy * dy);`. It took the
`m_pEntLockOnTarget` test of `CPlayerPed::FindWeaponLockOnTarget` (`60dc50`) from 1862 differing bytes to 192, with the
frame and registers right after it as well.
