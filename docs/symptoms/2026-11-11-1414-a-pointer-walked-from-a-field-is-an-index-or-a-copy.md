# A pointer the original walks from one of its fields is an index, or a copy

Family: loops

**Symptom:** in a loop over an array, the original steps a register that points into the element (`add eax, 3`
ahead of the loop, then `[eax - 3]`, `[eax]`, `[eax - 5]`), or a destination register that points two bytes in
(`add ecx, 2`, then `[ecx - 2]` to `[ecx + 1]`), where cl steps a pointer to the element's start. The original also
saves the destination's register first, on entry. Seen in d3d9vertexdeclaration.c's `_rpD3D9VertexDeclarationInstColor`
(`754ae0`), `_rpD3D9VertexDeclarationInstIndices` (`754b40`) and `_rpD3D9VertexDeclarationInstIndicesRemap`
(`754c80`), #341: all three were drafts written as `color++` / `mem += stride` loops.

**Try:** for the source array, index it: `color[i].alpha` and so on, with no `color++`, gave the `color + 3` base.
For the destination, walk a copy of the argument: `RwUInt8 *mem = memArg;` at the top (InstColor, where it also
moved `push esi` to the entry), or `dst = mem;` ahead of each loop of a `switch` (the two InstIndices, where a copy at
the top was loaded on entry instead of the source). In the `switch`, each case also had to `return` its size, as the
original gives each its own epilogue. The copies are tagged FAKEMATCH (#563), as nothing shows the SDK had them.
Neither got `_rpD3D9VertexDeclarationGetStride` (`7522f0`), whose original reads the first `Type` through the argument
(`lea edx, [ecx + 4]`, `mov cl, [ecx + 4]`), nor `RpClumpGetNumLights`'s same pattern.
