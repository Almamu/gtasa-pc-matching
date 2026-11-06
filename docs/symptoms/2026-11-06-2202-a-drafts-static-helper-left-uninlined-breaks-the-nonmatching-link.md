# A draft's static helper that cl doesn't inline breaks the non-matching link

Family: tools

**Symptom:** `build.py --nonmatching --link-only` fails with `undefined reference to
'_local_src_RenderWare_src_pipe_p2_p2define__CalcUnlockPersistentMemSize'` from the draft's `.f805f40`
(`RxLockedPipeUnlock`). The original inlines the `static` helper, so it has no asm label to be placed at, and cl kept a call
to it: a compiled `static` that the original doesn't have has nowhere to go. Forcing one helper inline can push out another
that was inlined before (`PipelineTallyInputs`, inlined into `PipelineUnlockTopSort`, came out next).

**Try:** `__forceinline` on every such helper of the draft, inside its `#ifdef NONMATCHING` (#373: `CalcNodesOutputsCompactedMemSize`,
`CalcUnlockPersistentMemSize`, `PipelineTallyInputs` and `PipelineUnlockTopSort`), with a comment saying why.
