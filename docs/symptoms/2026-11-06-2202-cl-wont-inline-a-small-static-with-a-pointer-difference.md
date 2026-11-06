# cl won't inline a small static helper that divides a pointer difference

Family: calls

**Symptom:** a RenderWare caller calls a `static` helper the original has inlined, though the helper is a dozen
instructions. `PipelineNode2Index` in `p2define.c` (`nodeIndex = node - pipeline->nodes`, the `imul 0x66666667` divide by
40, then `&pipeline->nodes[nodeIndex] == node && nodeIndex < pipeline->numNodes`) stayed a `call` in
`RxLockedPipeSetEntryPoint` and `RxLockedPipeAddPath` as a plain `static`, as `static __inline`, and written with one
return or two. The SDK's `p2define.obj` (48 build 9044, the game's bytes) inlines it into all four callers.

**Try:** `static __forceinline`: both callers then matched byte for byte. It's a FAKEMATCH (#476). cl still emits an
unused out-of-line copy of it, which `try-func.py` lists and the build leaves alone.
