# fld, fstp on both arms of a max comes from a local

Family: floats

**Symptom:** both arms of a maximum load and store, `fld x; fstp x` and `fld 0.1; fstp x`, even when one arm stores the global to
itself. `x = MAX(x, 0.1f)` and `x = CMaths::Max(x, 0.1f)` drop the self-assignment and store the other arm with
`mov dword ptr [x], imm`.

**Try:** `float t = MAX(x, 0.1f); x = t;` in a block. It matched in `CPopCycle::UpdatePercentages`, marked as a FAKEMATCH (#616), as
Android assigns directly and the natural form isn't known.
