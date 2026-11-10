# A post-increment in the call keeps a pool slot's NULL

Family: loops

**Symptom:** in a loop clearing a flag in each used pool slot, the original materialises `GetSlot`'s result (`xor eax,
eax; jmp`, or the slot's address) and tests it for NULL after the loop's `inc` and `add`, where cl threads the free-slot
test straight to the next iteration. `CColStore::HasCollisionLoaded` (`410ce0`, #5), with
`for (; i < 255; i++) { pColDef = ms_pColPool->GetSlot(i); if (pColDef) pColDef->required = false; }`.

**Try:** `while (i < 255) { pColDef = ms_pColPool->GetSlot(i++); if (pColDef) ... }`, which matched.
