# VC6 inlines a helper the original calls when our body is a few statements smaller

Family: calls

**Symptom:** under VC6 `/O2 /G5 /Ob2` a function of the file inlines a helper (or a static is inlined into every caller
and dropped) where the original and the SDK's object call it, the file matches whole at `/Ob1`, and nothing else
differs. Seen in `d3d9vertexdeclaration.c` (`_rpD3D9FindFormatV2d` inlining `_rpD3D9GetMinMaxValuesV2d`) and
`d3d9vertexbuffer.c` (`D3D9DynamicVertexBufferManagerCreate` inlined into `_rwD3D9DynamicVertexBufferRestore` and
`_rwD3D9VertexBufferManagerOpen`).

**Try:** a form of the helper that's a little bigger in the source but compiles to the same bytes. VC6's `/Ob2` decides
on the body before optimising it, and doesn't take `/d2inlS` or `/d2inlT` (`C1007: unrecognized flag '-inlT10' in
'p2'`), so measure by padding: `D3D9DynamicVertexBufferManagerCreate` stayed inlined with two extra
`CurrentDynamicVertexBufferManager = 0;` lines and was kept with four. Definition order isn't it: VC6 inlines a function
or a static defined after its caller, and moving the helper above its callers changed nothing.

- `_rpD3D9GetMinMaxValuesV2d`: `min->x = src->x; min->y = src->y;` and the same for `max`, as
  `_rpD3D9GetMinMaxValuesV3d` beside it is written, in place of `*min = *src; *max = *src;`. The V3d one was never inlined.
- `D3D9DynamicVertexBufferManagerCreate`: `RwD3D9DynamicVertexBufferCreate(SizeDynamicVertexBufferManager[n], ...)`,
  the size just stored, in place of the constant `DYNAMIC_VERTEX_BUFFER_MANAGER_SIZE` again. VC6 still pushes `0x40000`.

Both files then matched whole under `/Ob2`, with four drafts written for cl 13 matching as they were.
