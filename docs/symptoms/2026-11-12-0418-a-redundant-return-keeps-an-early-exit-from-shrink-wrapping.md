# A block's redundant `return false` stops an early exit getting its own short prologue

Family: flow

**Symptom:** the original pushes only `esi` before the first test and its first arm returns with its own short epilogue
(`pop esi; ret`), with `ebx`/`edi` pushed after it, ahead of the second test (`cmp eax, 1; push ebx; push edi; jne`).
Ours pushes all three up front, and the first arm's tail (`pPed->m_nPedFlags.bStuckUnderCar = false; return true;`) is
cross-jumped into the second arm's identical tail. `CTaskSimpleGetUp::MakeAbortable` (677fe0) was 229 bytes off.

**Try:** drop a `return false` that only repeats the function's final one, so the block falls through to it.
`if (IMMEDIATE) { ... return true; } else if (URGENT) { ...; return false; } return false;` became
`... else if (URGENT) { ... } return false;` and matched. Android's switch, the arms in the other order,
`if (iPriority != URGENT) return false;` and an un-nested urgent body all kept one of the two differences (the first
arm's short epilogue but a separate default exit, or the merged tail); the related 0241 symptom is the same lever
deciding which copy of a shared tail is kept.
