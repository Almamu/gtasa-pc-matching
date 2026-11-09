# A multiply by an odd constant in the file's own .rdata is a divide

Family: floats

**Symptom:** `fmul dword ptr [unk_870950]` (4/PI, `3fa2f983`) where Android divides by `PI / 4.0f`, and the constant isn't
in the shared `__real` pool around 858000 but in the file's own `.rdata`, after its vtables, next to other one-file
constants (`unk_870944`/`unk_870948`, -80 and 80 degrees in radians, and `_?MaxDivingDepth`, which is just `-69.0f`).
Seen in `CTaskSimpleSwim::ProcessSwimmingResistance` (`68a1d0`, #264).

**Try:** write the divide: cl 13 at `/O2` turns `x / (PI / 4.0f)` into a multiply by a `__real` reciprocal, and a
`__real` only this file uses lands in its `.rdata`. Writing it as a named `static const float` gives a different load
order. cl also folds the reciprocal into a neighbouring constant factor: Android's `A / (PI / 4.0f) * 0.75f * (I - C)`
became one multiply by `0.75 * 4 / PI`; `(I - C) * (A / (PI / 4.0f)) * 0.75f + C` matched. `if (z < -69.0f) z =
-69.0f;` likewise loads the compare from memory and stores the literal as an immediate.
