# A clamp that tests the bound first

Family: floats

**Symptom:** a clamp to [-1, 1] before `__CIasin` loads the bound and compares it with the value on the stack,
`fld [fMinusOne]; fcomp st(1); test ah, 41h; je`, then `fld [fOne]; fcomp st(1); test ah, 5; jp`, where Android's
`MIN(MAX(x, -1.0f), 1.0f)` and `CMaths::Clamp(x, -1.0f, 1.0f)` test `x` first (`fcom [..]; test ah, 5; jp` against a
stored copy), and come out 0x20 bytes longer or with other branches. Seen in `CTaskSimpleDead::ProcessPed` (`630600`),
for both slope angles.

**Try:** `MIN(1.0f, MAX(-1.0f, x))`, with the constants as the macros' first arguments: the comparisons and their block
order then match. `MAX(-1.0f, MIN(1.0f, x))` would test 1 first, which the original doesn't.

The same holds for `CMaths::Min`/`Max` (2026-11-12, gd2): `CClouds::RenderSkyPolys` (714650) stores its height ratio and
tests `fld [fOne]; fcomp [esp+10h]; test ah, 5; jp`, then `fld [fZero]; fcomp [esp+10h]; test ah, 41h; jne`. Android's
`CMaths::Max(CMaths::Min(x, 1.0f), 0.0f)` keeps `x` on the stack (`fst`) and compares it with the constants;
`CMaths::Max(0.0f, CMaths::Min(1.0f, x))` gives the original's compares and blocks.
