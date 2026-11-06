# cl unrolls a loop of two iterations that RenderWare's compiler keeps

Family: loops

**Symptom:** a loop over RenderWare's two D3D9 vertex streams (`RWD3D9_MAX_VERTEX_STREAMS`) comes out as two copies of its
body, where the game keeps the loop: `lea ecx, [esi + 30h]`, `mov edx, 2` and `dec edx; jne` around one copy, with a
pointer to `vertexStream[0].stride`. Seen in `_rpGeometryNativeSize` and `_rpWorldSectorNativeSize` (`native.c`), whose
SDK object (`native.obj` in `rpworld.lib`, 48 build 9044) has the game's bytes. cl 13 at `/O2 /G5` unrolls it written as a
`for (n = 0; n < 2; n++)` or a `while (n < 2) { ...; n++; }`.

**Try:** `n = 0; do { ... } while (++n < RWD3D9_MAX_VERTEX_STREAMS);` with the body indexing `vertexStream[n]`: both
functions matched, as a FAKEMATCH (#440). A pointer with a count-down `while (n--)` isn't unrolled either, but the pointer
is then at the stream's start, so every offset in the loop differs.
