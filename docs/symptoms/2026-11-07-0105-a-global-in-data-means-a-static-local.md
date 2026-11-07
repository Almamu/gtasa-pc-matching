# A plain float constant in `.data` is a static local

Family: data

**Symptom:** `BreakObject_c::DoCollisionResponse` loads 0.85, 0.05 and 0.8 from placeholders in `.data` (`unk_8d0a18`, `unk_8d0a14`,
`unk_8d0a10`), where Android has them as `float` locals, while the same function's `origLen < error` compares with a literal in
`.rdata`.

**Try:** `static float bounce = 0.85f;` and so on for the three, in Android's order: their addresses run the other way, last
declared first, and `if (origLen < 0.05f)` for the comparison. `SetBreakInfo`'s three `lastNonFXAmb` statics do the same.
