# A clamp that tests the bound first

Family: floats

**Symptom:** a clamp to [-1, 1] before `__CIasin` loads the bound and compares it with the value on the stack,
`fld [fMinusOne]; fcomp st(1); test ah, 41h; je`, then `fld [fOne]; fcomp st(1); test ah, 5; jp`, where Android's
`MIN(MAX(x, -1.0f), 1.0f)` and `CMaths::Clamp(x, -1.0f, 1.0f)` test `x` first (`fcom [..]; test ah, 5; jp` against a
stored copy), and come out 0x20 bytes longer or with other branches. Seen in `CTaskSimpleDead::ProcessPed` (`630600`),
for both slope angles.

**Try:** `MIN(1.0f, MAX(-1.0f, x))`, with the constants as the macros' first arguments: the comparisons and their block
order then match. `MAX(-1.0f, MIN(1.0f, x))` would test 1 first, which the original doesn't.
