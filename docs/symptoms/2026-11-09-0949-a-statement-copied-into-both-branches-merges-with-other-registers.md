# A statement copied into both branches merges, with other registers

Family: flow

**Symptom:** a join block after an `if`/`else` (or after an `if` with no `else`) has the right instructions but other
registers than the original: in `CAnimBlendAssocGroup::CreateAssociations(const char *)` (4ce220) the
`m_numAssociations++` after the `if (pModelInfo)` loads into `eax` where the original uses `edi` (the register the `if`
body had `pClump` in), and in the four-argument overload with a clump (4ce6e0) the `SetAnimGrp(m_grpId)` after the `if`/`else`
takes `ecx`/`dx` where the original takes `eax`/`cx`, and the `else` branch `eax` where the original has `edx`.

**Try:** write the statement at the end of each branch (adding an `else` for it when there's none). `cl` merges the two
copies into one block, so the code is still one join, but its registers then come from the branch it was generated
in, and both functions matched. Unlike the `else if` case in the flow table (`CCam::Process_FlyBy`), a plain `else` was
enough here and the function didn't grow. Both are FAKEMATCHes (#1212), as Android has the statement once.

**Update (2026-11-13, m1s1):** no longer tagged. Registers are allocated before cross-jumping merges the copies
(2026-11-13-1204-a-register-priority-*), and only the two-copy count matches in each (once after the `if`: 3 and 6
bytes), so the bytes decide it, as with 45de40. In 4ce220 the inverted test and `if (!pModelInfo) { count; continue; }`
match too, both with two copies.
