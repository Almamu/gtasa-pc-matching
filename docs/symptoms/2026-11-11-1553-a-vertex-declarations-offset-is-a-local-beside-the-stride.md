# A vertex declaration's offset is a local kept beside the stride

Family: locals

**Symptom:** while building a `D3DVERTEXELEMENT9` array, the original keeps the next element's offset in a register
(`edx`, `mov word ptr [esp + ecx*8 + 32h], dx`, `add edx, 8`) and adds to `vertexStream->stride` separately
(`add dword ptr [esi + 8], 8`), where cl, given `Offset = vertexStream->stride`, reloads the stride for each element.
Seen in `D3D9WorldSectorDefaultInstanceCallback` (`75e5e0`, #341).

**Try:** a local `offset`, set with the stride (`offset = sizeof(RwV3d); vertexStream->stride = sizeof(RwV3d);`), stored as
each element's `Offset` and incremented with the stride by the same size. The whole declaration part then matched,
including the normals' `mov edx, 10h` / `mov edx, 18h` that fold both sums into one constant.
