# A static const table read in a switch case folds to a constant

Family: data

**Symptom:** each case of a `switch (type)` ends in `mov eax, N` where the original reads the table,
`mov eax, dword ptr [edx*4 + _D3D9VertexTypeSize]` after reloading `type`. Seen in the `_rpD3D9VertexDeclarationInstWeights`
draft (`752320`, #341): with `return D3D9VertexTypeSize[type];` in every case, cl knows `type` there and folds the
`static const` array's entry, so the function came out 0x90 bytes short.

**Try:** `break` out of each case to a single `return D3D9VertexTypeSize[type];` after the `switch`: cl then reads the
table, and still gives each case its own copy of the epilogue with the read, as the original has. In
`_rpD3D9VertexDeclarationInstIndices`, where each case had to `return`, the table wasn't folded, so it depends on the
case; check for a `mov eax, N` before the epilogues.
