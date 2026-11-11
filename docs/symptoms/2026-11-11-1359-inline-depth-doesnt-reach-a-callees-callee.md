# #pragma inline_depth doesn't stop a callee's callee being inlined

Family: calls

**Symptom:** the SDK's compiler (48 build 9044) inlines a small function into a caller but leaves a call inside it out
of line, where cl inlines both, though elsewhere the same compiler inlines the inner one too. In
`MatFXMaterialCopy` (`810d20`, rpmatfx.c, #382) the getters are inlined but each calls `MatFXGetData`, while the
getters' own copies (`RpMatFXMaterialGetBumpMapFrame`, `812480`) have `MatFXGetData` inlined. In
`RpGeometryStreamRead` (`74d190`, #338) `RpGeometryDestroy` is inlined at every failure, `GeometryAnnihilate` at three
of four, and `RpGeometryLock` at none, where `RpGeometryDestroy`'s own copy (`74ccc0`) inlines both.

**Try:** nothing found. `#pragma inline_depth(1)` round the caller changed no byte of `MatFXMaterialCopy`, and
`inline_depth(0)` stopped all inlining there, so the pragma is read, but cl seems to inline bottom up: the getter
already has `MatFXGetData` in it when it's inlined, so it counts as one level. Neither `inline_depth(1)` nor `(2)`
stopped a `__forceinline` (`RpGeometryDestroy` and `GeometryAnnihilate`, #756). Without the `__forceinline`s cl at
`/d2inlS100` inlines `RpGeometryDestroy` and calls `GeometryAnnihilate` at all four, and at `/d2inlS200` inlines
everything.
