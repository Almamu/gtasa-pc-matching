# A reference count stored back unchanged around a call

Family: order

**Symptom:** the original loads a 16-bit count, stores nothing, tests the count less one (`movsx ecx, ax`, `dec ecx`, `test
ecx, ecx`), calls something, then reads the count and writes the same value back (`mov dx, [esi + 0xe]`, `mov [esi + 0xe],
dx`) with no arithmetic. Seen in `RpGeometryDestroy` (`74ccc0`, #338).

**Try:** it's a decrement and an inlined increment cancelling out. `if (geometry->refCount - 1 <= 0) { ...;
geometry->refCount--; return GeometryAnnihilate(geometry); } geometry->refCount--;`, with the callee's first statement
`geometry->refCount++`, gave the game's bytes. `if (--geometry->refCount <= 0)` doesn't: it stores at once.
