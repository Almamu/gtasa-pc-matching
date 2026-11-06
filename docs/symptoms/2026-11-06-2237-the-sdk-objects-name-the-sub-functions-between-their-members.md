# The SDK's objects name the sub_ functions between their members

Family: tools

**Symptom:** a chunk has placeholders (`sub_809230`, `sub_8092f0`...) between named RenderWare functions, and Android's
source file has functions at those spots.

**Try:** list the SDK object's functions in order (`llvm-objdump -d` of the member `arx.py` extracts: one COMDAT section
each, in source order) and compare each one's bytes with the game's at the placeholder's address, masking relocations.
For `balist.obj` (#377) all fifteen were the same, so the seven placeholders took the SDK's and Android's names in order:
`_rwSListEmpty`, `GetNewEntries`, `DestroyEntry`, `GetArray`, `ReleaseArray`, `DestroyArray` and `ToArray`. The same check
shows which functions of a chunk belong to which SDK file: all 36 of #377's others were byte for byte the SDK objects'.
