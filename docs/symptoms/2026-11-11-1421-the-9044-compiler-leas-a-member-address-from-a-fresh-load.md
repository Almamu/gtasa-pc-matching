# The 9044 compiler takes a member's address with lea from a fresh load

Family: locals

**Symptom:** the original loads a pointer into a scratch register and takes the address of a member with `lea`
into the register it then walks or keeps (`mov eax, [esp + 20h]` / `lea ebp, [eax + 4]`), reading the first member
through the scratch register (`mov cl, [ecx + 4]`), where cl loads the pointer straight into the kept register and
adds (`mov ebp, [esp + 20h]` / `add ebp, 4`). The registers after it then differ. Seen in four drafts:
`_rpD3D9VertexDeclarationGetStride` (`7522f0`), `RpClumpGetNumLights` (`749910`), `RwEngineStop` and
`TriStripBinEntryArrayCreate` (`75a090`).

**Try:** nothing found. In `_rpD3D9VertexDeclarationGetStride` an index, a copy of the pointer, a pointer to the
member, the loop rotated by hand and a `for` loop gave cl's bytes; in `TriStripBinEntryArrayCreate` a copy of
`triList` changed nothing. The copy that fixed a walked destination in 2026-11-11-1414 doesn't reach this.
