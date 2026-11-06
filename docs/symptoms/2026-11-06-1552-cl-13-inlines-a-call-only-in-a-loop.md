# cl 13 inlines a call only in a loop

Family: calls

**Symptom:** a function defined earlier in the same file is called where the original has its body inlined, as
`RwResourcesFreeResEntry` in `RwResourcesAllocateResEntry`: `call _RwResourcesFreeResEntry` twice, 0x130 bytes against the
original's 0x1f0 with two inlined copies. `RwResourcesEmptyArena`, in the same file, does get it inlined and matches.

**Try:** nothing natural has worked yet. With `/O2 /G5`, cl 13.00.9466 inlined the 0x70-byte `RwResourcesFreeResEntry` only
for a call in a loop body with no branch around it (`while (e) { Free(e); e = next; }`). It called it from a function that
does nothing else, from two calls in a row, from two calls in the arms of an `if` inside a loop (it merges them into one call
first), and in `_rwResourcesOpen` a `static` helper called once wasn't inlined either. The original's compiler inlined both calls in
`RwResourcesAllocateResEntry` (#375, `baresour.c`), so it stays a draft.
