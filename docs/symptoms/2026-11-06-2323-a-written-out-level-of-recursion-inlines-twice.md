# A written-out level of recursion inlines twice

Family: calls

**Symptom:** a RenderWare draft is too big, with one level of a helper more than the original. `_rwFrameSyncDirty` was 0x268
bytes against 0x1b0: its `FrameSyncHierarchy` had a level of each recursion written out by hand, from when `cl` wouldn't
inline it, and at `/d2inlS100` `cl` inlines one more level of the call left inside.

**Try:** after a change of limits, put Android's plain call back in drafts as well as in matching code, and read
`tools/logging-cl.py` with `/D__forceinline=`, which gives the score of each forced call. Here that left 24 bytes of register
differences. The same run showed `CameraBuildPerspViewMatrix`, `MatrixInvertOrthoNormalized`, `CalcNodesOutputsCompactedMemSize`,
`CalcUnlockPersistentMemSize` and `PipelineTallyInputs` no longer need `__forceinline`, while `PipelineUnlockTopSort` misses
by one (early 106 against 105) and `FrameSyncHierarchy` by 13 (early 118).
