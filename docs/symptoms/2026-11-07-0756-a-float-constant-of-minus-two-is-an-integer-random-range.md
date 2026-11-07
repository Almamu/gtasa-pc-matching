# fmul by a stored -2.0 is GetRandomNumberInRange(0, 2)

Family: floats

**Symptom:** `GetDefaultCabDriverModel` has `fmul [0x858b14]`, `fmul [0x858b18]`, then `__ftol2`, where this source gives
`fadd st(0), st(0)`. The second constant looks like 2.0 from Android's `GetRandomNumberInRange(0, 2)`, and it's -2.0.

cl turns a multiply by 2.0 into that `fadd`, and doesn't for -2.0. PC's integer `GetRandomNumberInRange` is
`min - (int32)(num * (min - max))`, so its constant is `min - max`, and its result is negated. Subtracting the call from the rest
of the expression folded the negation away.

**Try:** read the constant's value before guessing at it, and add the call instead of subtracting it:
`lastCabbie = level * 2 + CGeneral::GetRandomNumberInRange(0, 2) - 2;` matched.
