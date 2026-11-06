# A float left on the stack past its last use can be a common subexpression

Family: floats

**Symptom:** a value stays on the x87 stack through its last use, with `fld const / fmul st(0), st(1)` where ours has
`fmul const`, and it's popped with `fstp st(0)` after the `if` rather than at the start of the `else`. Seen in
`cTransmission::InitGearRatios`, where Android's `float fIntermediate` used twice is 2 bytes short (`0xce` against `0xd0`).

**Try:** no local, with the expression written out at both uses, which `cl` turns into a common subexpression: the
function gets the original's size and instruction shape. It still has `edi` and `esi` swapped there (32 bytes), and 32 ways
of writing `pGearRatio1` and `m_GearRatio[i]` didn't fix that, so it's a draft.
