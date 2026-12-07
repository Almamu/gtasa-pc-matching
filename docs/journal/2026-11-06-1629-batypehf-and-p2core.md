# 2026-11-06: batypehf, and p2core's first 22 functions

**Done:** sa_modern#371. The chunk is two files: `_rwObjectHasFrameSetFrame` and `_rwObjectHasFrameReleaseFrame` are Android's
`batypehf.cpp` and the SDK's `batypehf.obj`, and the other 22 (`_rxPipelineClose` to `RxClusterSetAttributes`) are
Android's `p2core.cpp` and the first 22 functions of the SDK's `p2core.obj`, so they went in
`src/RenderWare/src/pipe/p2/p2core.c` with their rows under `config/*/RenderWare/src/pipe/p2/p2core.csv`, as sa_modern#425 did for
babintex. `config/functions.csv` is unchanged. 22 of 24 match; `PipelineNodeDestroy` and
`RxPipelineNodeForAllConnectedOutputs` are drafts.

**Learned:**
- Both SDK objects in `rwcore.lib` have the game's bytes for all 24 functions (relocations aside), and their relocations
  name the `unk_` globals: `unk_c9a6ac` is `RxPipelineInstanced`, `unk_c9a6b0` `_rxHeapGlobal`, `unk_c9a688`
  `_rxPipesFreeList`, `unk_c9bc60` `_rxPipelineGlobalsOffset`, `unk_c9bc40` `_rxExecCtxGlobal`.
- Android's chained assignments and if/else result locals don't give `cl` the game's code; two statements and an
  initialised local do (symptoms).
- `RxClusterLockWrite` inlines `RxClusterInitializeData`, which `cl` only does with `__forceinline` (sa_modern#430, as sa_modern#423 and sa_modern#424).
- The two drafts differ only where the 9044 compiler saves `ebp` (and, in `PipelineNodeDestroy`, two register choices),
  as in sa_modern#425.
- A static global in a RenderWare file breaks the link (sa_modern#404), and a definition with the asm label's own name links twice,
  so `_rxHeapInitialSize`, `_rxPipelineMaxNodes` and the two freelist parameters are only declared.
- `check-relocation.py` reports 590 bytes in the run of compiled functions that it can't map; the moved code is right
  (symptom).

**Next:** sa_modern#372 (the rest of p2core) can build on `p2core.c`.
