# A vector built by its constructor stays on the FPU stack

Family: floats

**Symptom:** the original calls `rand` three times, for z first, keeping each result scaled by 1/32767 in a slot, then
computes x, y and z (each times the matching `motion` and `scaleReaction` component) and keeps all three on the FPU stack
to negate and add, with a frame 12 bytes smaller than ours. Android's `CVector rDelta; rDelta.x = scaleReaction.x *
CGeneral::GetRandomNumberInRange(0.0f, motion.x); ...` stores rDelta. `CHandShaker::Process` (50d930), #26.

**Try:** one constructor call: `CVector rDelta(scaleReaction.x * CGeneral::GetRandomNumberInRange(0.0f, motion.x), ...)`.
Its arguments are evaluated right to left (z's `rand` first) and the vector never reaches memory. The negations are
`rDelta.x *= -1.0f` (`fmul [fMinusOne]`), not `-rDelta.x`.
