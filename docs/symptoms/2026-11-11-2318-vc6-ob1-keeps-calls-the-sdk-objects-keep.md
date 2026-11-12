# Some RenderWare files match whole at VC6 `/Ob1`, not `/Ob2`

Family: tools

**Symptom:** under VC6 `/O2 /G5 /Ob2`, a function of the same file is inlined where the original calls it, or a static
helper is inlined into every caller and dropped, while the SDK's own object for the file keeps the call. In
`d3d9vertexdeclaration.c`, `_rpD3D9FindFormatV2d` (755aa0) inlines `_rpD3D9GetMinMaxValuesV2d`, defined just above it, as
the SDK's `d3d9vertexdeclaration.obj` doesn't. In `d3d9vertexbuffer.c`, `D3D9DynamicVertexBufferManagerCreate` (7f5940) is
dropped, and `_rwD3D9DynamicVertexBufferRestore` and `_rwD3D9VertexBufferManagerOpen` differ.

**Try:** `try-func.py <file> --flags /Ob1` (the later flag wins). Every matched function of `d3d9vertexdeclaration.c` and
`d3d9vertexbuffer.c` matches at `/Ob1`, with no source changed. Neither file has a `__forceinline`, `__inline` or
`auto_inline` pragma, so nothing in their SDK objects is inlined across functions, which is what `/Ob1` gives. It isn't
the whole SDK: `/Ob1` makes `d3d9device.c` (11 failed), `rpmatfx.c` (24), `rpskin.c` (7), `bageomet.c` (4) and
`baframe.c` (2) worse. `/Ob1` is only a clue, not the fix: the build has no per-file flags. Both files came off the list at `/Ob2` with a
helper written a little bigger in the source
([2026-11-12-0018](2026-11-12-0018-vc6-inlines-a-helper-whose-body-is-a-few-statements-smaller.md)).

`babinwor.c` also has no failures at `/Ob1`, but only because its one failure at `/Ob2` is a draft's
(`WorldSectorStreamGetSizeActual`, which VC6 inlines away): its notes say the SDK's object inlines that static into
`RpWorldStreamWrite`, which `/Ob1` wouldn't, so it's no evidence for `/Ob1` there.
