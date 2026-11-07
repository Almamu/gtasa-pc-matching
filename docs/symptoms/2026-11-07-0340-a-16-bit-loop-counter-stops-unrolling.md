# A 16-bit counter keeps a loop over an array from unrolling

Family: loops

**Symptom:** `CFireManager::GetNumOfNonScriptFires` (`538f10`) comes out unrolled, six copies at a time with `mov esi, 6`, where the
original has one body, `mov esi, 0x3c` and `dec esi`. Walking a pointer doesn't help on its own.

**Try:** walk a pointer and count with `UInt16`: `for (UInt16 i = 0; i < 60; i++)`. With `int32` it unrolls. `CFireManager::Init` next
to it is unrolled in the original too, so check each loop in the asm.
