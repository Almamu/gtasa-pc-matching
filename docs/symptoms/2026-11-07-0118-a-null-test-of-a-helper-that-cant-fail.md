# A NULL test of a helper that can't fail

Family: game

**Symptom:** Android's code tests a static helper's result for `NULL` though the helper always returns its argument, and the
game's function has error paths the Android one doesn't. `_rwResourcesOpen` (`807c90`, #374) does
`if (!ResourcesInit(&RWRESOURCESGLOBAL(res), arenaSize)) return NULL;`, and PC's makes the arena's heap with `RwMalloc` and
`_rwResHeapInit`, with an `RwError` for each failure, in two slots of their own (`sub esp, 0x10`).

**Try:** put PC's extra code in the helper and keep the caller as Android has it: the inlined helper's early `return NULL`s
gave the two `RwError` slots and the game's bytes at once, where the same code written in `_rwResourcesOpen` itself shared
one slot (`sub esp, 8`).
