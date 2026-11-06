# RenderWare's compiler inlines one level of a recursive function

Family: calls

**Symptom:** a RenderWare function that should call a static recursive helper instead has the helper's loop in its body, calling
the helper only for the level below, as `_rwFrameSyncHierarchyLTM` does with `FrameSyncHierarchyLTMRecurse`. The SDK's own
`basync.obj` in `rwcore.lib`, stamped `@comp.id` 0x302354 (48 build 9044), has the same bytes as the game, and its
`_rwFrameSyncDirty` does it twice more, to `FrameSyncHierarchyRecurse` and `FrameSyncHierarchyRecurseNoLTM`. cl 13.00.9466 at
`/O2 /G5` never inlines a recursive function into its caller: not as an extern, `static`, `__inline` or `static __inline`, nor
with `#pragma inline_recursion(on)` (that inlines it into itself, many levels deep) or `inline_depth(1)`.

**Try:** write the first level out by hand in the caller and mark it a FAKEMATCH (#418). Everything else about that compiler's
code was the same as cl's here: the helper itself, the `rep movsd` of `RwMatrixCopy`, and the flags kept in the argument's
stack slot all matched as they were, so RenderWare's C may match more often than the stamp suggested. To see what the SDK's
compiler made of a file, take its object out of `deps/rw36/.../lib/d3d9/release/rwcore.lib` (a short `ar` parser handles the
long names) and disassemble it.
