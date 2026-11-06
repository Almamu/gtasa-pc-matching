# One return for both arms keeps a push in the prologue

Family: flow

**Symptom:** the original pushes a callee-saved register in the prologue and pops it early on a short path that never uses
it, while cl pushes it only on the long path (shrink-wrapping). `_rpMaterialListAppendMaterial` pushes `edi` before testing
whether the list has room; Android's version, with a `return` at the end of the fast path and another at the end of the
growing one, got `push edi` after the branch, and `push edi` and `test eax, eax` the other way round.

**Try:** write the two paths as an `if`/`else` with one `return` after them. cl then duplicates the shared tail into each
arm, so there are still two epilogues, but the push stays in the prologue. That matched at once (#340).
