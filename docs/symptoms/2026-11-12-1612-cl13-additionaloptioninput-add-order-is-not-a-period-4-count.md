# cl 13: AdditionalOptionInput's swapped x87 add doesn't follow a period-4 count: added code flips its other copy

Family: floats

**Symptom:** `CMenuManager::AdditionalOptionInput` (5773d0, 4 bytes): of its two inlined `CalculateMapLimits`, the first
adds `MAP_OFFSET_X + NEW_MAP_SCALE` as `fld [esi+0x64]; fadd [esi+0x68]` where the original loads 0x68 first; the second
copy, at the end, matches. 2026-11-12-1543-cl13-a-commutative-x87-loads-... put it with `CCheckpoints::Update`'s
period-4 count.

**Seen** (na12, in the real file): 1, 2, 3 or 4 stores to distinct globals, or 1 to 6 stores to distinct members of
`this`, all at the end of the `SCR_STATS` case, never give the first copy the original's order, and every one of them
turns the *second* copy round as well, so both come out 0x64-first. Single-use locals that compile to the same code (the
zoom blocks' `amount_to_adjust_x`/`_y` folded into the `-=`, `XAxis`/`YAxis` initialised at their declarations, an unused
float, the map limits declared before `DisplayingMap`) don't change either copy. With na8's finding that deleting both
blip-text loops of the space-bar menu gives the original's order, this looks like a size limit (more code, both copies
one way; less, the original's) rather than a count modulo 4. `CVector2D(m_field70, m_field74)` for the nineteen
`CVector2D(CVector(m_field70, m_field74, 0.0f))` changes the frame (4834 bytes).

**Try:** look for a construct in the draft that makes more IL than the original's code needs while compiling the same
(a temporary object, a duplicated expression, a getter called twice), and remove it, rather than adding statements.
