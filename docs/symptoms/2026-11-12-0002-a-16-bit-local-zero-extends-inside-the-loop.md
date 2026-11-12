# A 16-bit local is what zero-extends inside the loop

Family: locals

**Symptom:** a RenderWare loop over 16-bit indices loads each one with `mov ax, word ptr [esi]` / `and eax, 0FFFFh`
inside the loop, where VC6 (#1832), like cl 13, hoists an `xor eax, eax` out of it and keeps only the `mov ax`, and the
registers of what the loop compares it with are swapped. This is
docs/symptoms/2026-11-07-2056-the-9044-compiler-zero-extends-a-ushort-inside-the-loop.md, which found no form under cl 13.

**Try:** load the index into a local of the index's own 16-bit type (`RxVertexIndex index = *indices;`), not a
`RwUInt32`: each use then widens it with the `and`. Under VC6 that matched `_rwD3D9MeshGetNumVerticesMinIndex`
(`756710`, D3D9pipe.c) and brought the copy `_rxD3D9Instance` (`756960`) inlines from 453 bytes off to 6. The rest of
that one was the order of three stores (`vertexShader` before `vertexAlpha`, as the original stores them) and the
subtracting copy's pointers stepped in their own statements (`*indexDst = ...; indexSrc++; indexDst++;`), which gives the
original's registers where `*indexDst++ = *indexSrc++ - ...` swaps them.
