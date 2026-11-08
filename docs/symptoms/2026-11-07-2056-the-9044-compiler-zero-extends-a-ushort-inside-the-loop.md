# The 9044 compiler zero-extends a ushort inside the loop

Family: locals

**Symptom:** a RenderWare loop over 16-bit indices whose SDK object (48 build 9044) has the game's bytes loads each one
with `mov ax, word ptr [esi]` / `and eax, 0FFFFh` inside the loop, where cl 13 hoists an `xor eax, eax` out of it and
keeps only the `mov ax` in the loop. Seen in #341: `_rwD3D9MeshGetNumVerticesMinIndex` (`D3D9pipe.c`, 756710), and the
copy of it `_rxD3D9Instance` inlines (756960). The same function also keeps its minimum in `ecx` and its maximum in `edx`,
which cl swaps. `SortTriangles` in the same object loads its six indices with `xor reg, reg` / `mov reg16`, like cl,
as nothing there loops.

**Try:** nothing found: `index <= minVert` instead of `minVert >= index`, and the locals declared and set apart, only moved
the compares. Both functions are drafts.
