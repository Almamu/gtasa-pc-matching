# A pointer local into a block takes a slot and changes base and index

Family: locals

**Symptom:** in `bamemory.c` (#366), Android's `heap = (RwUInt8 *)link + sizeof(RwLLLink)` local changes more than its
uses. In `RwFreeListForAllUsed` cl kept `heap` in a stack slot of its own and swapped `ebx` and `ebp`, where the original
computes everything from `link` again; in `RwFreeListPurge` it decided the order of `heap[i]`'s address: written straight
into the inlined `FreeListBlockIsEmpty` call it came out `[eax + ecx + 8]` (link first), with a `heap` local declared at
the top of the loop `[ecx + eax + 8]` (index first), as the original. A `RwUInt8 mask = (RwUInt8)(0x80 >> j)` local turned
`test edx, eax` into the original's `test dl, al`.

**Try:** with a pointer to the middle of a block, try it both as a local and written out from the block's pointer. In
`_rwFreeListFreeReal` no form moved `heap[heapElement]` from `[edx + esi + 8]` to the original's `[esi + edx + 8]`, so it
stays a draft.
