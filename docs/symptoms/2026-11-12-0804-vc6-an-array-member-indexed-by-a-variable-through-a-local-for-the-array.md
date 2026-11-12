# VC6: an array of structures in a structure, indexed by a variable, through a local for the array

Family: locals

**Symptom:** the original reaches `resEntryHeader->vertexStream[stream]` (16-byte elements at offset 0x10) by shifting
the index and reading the first field it needs with base plus index, then taking the element's address with a `lea`
that keeps the 0x10: `shl eax, 4` / `mov cx, [eax + edi + 0x18]` / `lea eax, [eax + edi + 0x10]` / `mov [eax + 8],
0xc`. Seen in `D3D9AtomicDefaultInstanceCallback` (7578c0, nodeD3D9AtomicAllInOne.c), where each vertex element's
stream is picked by a ternary. Written `resEntryHeader->vertexStream[stream].stride` at each use, VC6 gives `shl eax,
4` / `add eax, edi` and the fields at +0x18 and +0x1c; with `vertexStream = &resEntryHeader->vertexStream[stream]` and
the fields through it, it folds the 0x10 into the index (`inc eax` / `shl eax, 4` / `add eax, edi`); reading the
first field through resEntryHeader and the rest through that pointer gives both computations, one after the other.

**Try:** a local for the array, `RxD3D9VertexStream *vertexStreams = resEntryHeader->vertexStream;`, and
`vertexStreams[stream].stride` at each use. That gave the original's code for all five elements (the draft went from
58 to 20 differing runs of instructions). In the same function the original's loop over both streams, with the
counter in memory, folds the 0x10 into the index for a pointer (`lea esi, [eax + 1]` / `shl esi, 4` / `add esi,
edi`) but tests one field with base plus index (`shl eax, 4` / `cmp byte ptr [eax + edi + 0x1e], 0`): that came from
`vertexStream = &resEntryHeader->vertexStream[i]` with that one field, `managed`, written
`resEntryHeader->vertexStream[i].managed`. Every field through the pointer, or every field through resEntryHeader or
the array local, didn't give it.
