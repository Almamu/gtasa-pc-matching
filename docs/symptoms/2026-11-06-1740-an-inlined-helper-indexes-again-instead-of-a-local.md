# An inlined helper indexes the array again instead of using a local

Family: locals

**Symptom:** a struct copy from the last element of an array reads it twice through the index, `lea ebx, [ecx + 8*eax - 8]`,
`cmp ebx, edx`, then `mov ebx, [ecx + 8*eax - 8]` and `mov eax, [ecx + 8*eax - 4]`, where Android's source keeps a pointer
local (`rxHeapFreeBlock *last = &heap->freeBlocks[heap->entriesUsed - 1]; if (freeEntry != last) *freeEntry = *last;`) and cl
gives `[eax]`, `[eax + 4]`. Seen in `HeapFreeBlocksDeleteEntry`, inlined into `HeapAllocFrom` and `RxHeapFree` (#379).

**Try:** write the element out each time without the local, with the address on the left of the test:
`if (&heap->freeBlocks[heap->entriesUsed - 1] != freeEntry) { *freeEntry = heap->freeBlocks[heap->entriesUsed - 1]; ... }`.
With `freeEntry != &...` the operands of the `cmp` come out swapped. `HeapAllocFrom` matched with both.
