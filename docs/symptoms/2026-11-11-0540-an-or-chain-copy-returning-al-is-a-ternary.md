# An inline's out-of-line copy that ends in `xor al, al` / `mov al, 1` is a `? true : false`

Family: calls

**Symptom:** the copy of a one-line `bool` inline that tests an `||` chain ends each path with the byte-wide
`xor al, al; ret` and `mov al, 1; ret`, where `return a || b;` gives `xor eax, eax` and `mov eax, 1`. Seen in
`CEntity::IsInCurrentArea` (407000, `m_areaCode == CGame::currArea || m_areaCode == 13`, copy from Renderer.cpp) and
`IsMIMagnet` (59f050, four model index compares, copy from Object.cpp).

**Try:** `return a || b ? true : false;` in the header. Both copies matched, and the whole build still matched, so
none of the matched functions that inline them minded the change. That's unlike
[`TreatAsPlayerForCollisions`](2026-11-11-0158-a-byte-wide-bool-copy-against-its-inlined-uses.md), a single `==`, where
an inlined use only matched with the plain form: run the full build after changing the inline.
