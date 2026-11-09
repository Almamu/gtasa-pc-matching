# Testing the entry in place moves the loop pointer

Family: loops

**Symptom:** A strength-reduced loop over an array of `{ CEntity *pEntity; Int16 ScriptBrainIndex; }` walks a pointer
to the second member (`mov edi, arr + 4`, then `mov esi, [edi - 4]` and `movsx eax, word ptr [edi]`), where the original's
points at the first (`mov edi, arr`, `mov esi, [edi]`, `movsx eax, word ptr [edi + 4]`). Everything else matched. Seen in
`CTheScripts::ProcessWaitingForScriptBrainArray` (46cf00), written as Android has it:
`pEntity = EntitiesWaitingForScriptBrain[loop].pEntity; if (pEntity) { ... EntitiesWaitingForScriptBrain[loop].ScriptBrainIndex ... }`.

**Try:** Test the member in place and copy it inside the `if`:
`if (EntitiesWaitingForScriptBrain[loop].pEntity) { pEntity = EntitiesWaitingForScriptBrain[loop].pEntity; ...`. That
moved the pointer to `pEntity` and the function matched. Another case for the "strength-reduced loop pointer sits at
another member's offset" row: which member the pointer lands on follows how the members are read, not only the loop.
