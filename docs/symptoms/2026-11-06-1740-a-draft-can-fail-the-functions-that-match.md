# A draft can fail the functions that match

Family: tools

**Symptom:** `try-func.py --all` fails functions that matched when they were accepted, with `_HeapSuperBlockReset goes to
809bf0, and to 81660d from another function`. `--all` keeps one target per name across every row, drafts included, and takes
the first it sees. A draft's code is laid out differently from the original's, so the bytes it reads at a draft's relocation
are the original's at the wrong place: `RxHeapAlloc`'s draft (`809aa0`) sent `_HeapSuperBlockReset` to `81660d`, and as it
comes before `_rxHeapReset` and `RxHeapCreate` by address, both then failed. `RxHeapFree`'s draft did the same to
`HeapSuperBlockReset` through `_HeapFreeBlocksNewEntry`. As the check runs over all sources, a draft's wrong `_rwerror` or
`_RwErrorSet` could fail a later file's functions too.

**Try:** record with `--draft` only a draft whose listing shows right targets (`HeapFreeBlocksNewEntry`, whose code differs
only in registers), and leave the others unrecorded, with a comment saying why (#379). An unrecorded draft can't stay under
`NONMATCHING` if its C name is its asm label's (`RxHeapAlloc`), as `build.py --nonmatching` then fails with `multiple
definition`, so `p2heap.c` has them in `#if 0`. Check `--all` after every `--draft`. In `try-func.py` the fix would be to
leave drafts out of the shared targets.
