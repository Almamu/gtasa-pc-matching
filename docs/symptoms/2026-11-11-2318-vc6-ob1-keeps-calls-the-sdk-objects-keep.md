# Some RenderWare files match whole at VC6 `/Ob1`, not `/Ob2`

Family: tools

**Symptom:** under VC6 `/O2 /G5 /Ob2`, a function of the same file is inlined where the original calls it, or a static
helper is inlined into every caller and dropped, while the SDK's own object for the file keeps the call. In
`d3d9vertexdeclaration.c`, `_rpD3D9FindFormatV2d` (755aa0) inlines `_rpD3D9GetMinMaxValuesV2d`, defined just above it, as
the SDK's `d3d9vertexdeclaration.obj` doesn't. In `d3d9vertexbuffer.c`, `D3D9DynamicVertexBufferManagerCreate` (7f5940) is
dropped, and `_rwD3D9DynamicVertexBufferRestore` and `_rwD3D9VertexBufferManagerOpen` differ.

**Try:** `try-func.py <file> --flags /Ob1` (the later flag wins). Every matched function of `d3d9vertexdeclaration.c`,
`d3d9vertexbuffer.c` and `babinwor.c` matches at `/Ob1`, with no source changed, and `_WorldSectorStreamGetSizeActual`
comes back in `babinwor.c`. It isn't the whole SDK: `/Ob1` makes `d3d9device.c` (11 failed), `rpmatfx.c` (24),
`rpskin.c` (7), `bageomet.c` (4) and `baframe.c` (2) worse. So these files look built at `/Ob1`, which takes a per-file flag
in `tools/build.py`; until then they stay on `config/renderware-cl13.txt`.
