# VC6: a member read once into a local sets which induction pointers a loop over two arrays gets

Family: loops

**Symptom:** a RenderWare loop that walks two arrays with the same index (`streams[n]` and a file static
`LastVertexStreamUsed[n]`) gets one induction pointer and three loop-invariant differences from VC6 (`[edi + esi]`,
`[esi + ebp]`, `[eax + esi]`), where the original has a pointer for each array (`add esi, 0x10` / `add edi, 0x10`), one
difference for the static's other fields (`[esi + ebp]`), its first field's value in eax all through, and a separate
call in each arm instead of one shared tail. Seen in `_rwD3D9SetStreams` (7fa090, d3d9device.c, 172 instructions off).
Pointer locals for either array, incremented or taken in the loop, came no closer than 104.

**Try:** read the field the loop tests first into a local at the top of the body, `void *vertexBuffer =
streams[n].vertexBuffer;`, and use it in the test, the compare, the store and the call. That alone matched both loops.
