# VC6 pushes an argument both arms pass ahead of the test, if both arms compute it the same way

Family: order

**Symptom:** the original pushes a value before a conditional jump, and both the taken path and the fall-through call
something with it as their last argument: `push eax` (an array's size) before `je` to a shared `RWERROR((E_RW_NOMEM,
size))`, the fall-through reading `size` bytes. Ours tests first and then pushes in each arm, or recomputes the size
in the error arm and jumps to one RWERROR block. Seen in `WorldSectorStreamRead` (762f30, babinwor.c), five times.

**Try:** compute the value once into a local before the test, as Android does (`RwInt32 vertexSize = sizeof(RwV3d) *
as.numVertices;`), and the allocation through Android's inline helper (`BinaryWorldMalloc(memory, vertexSize)`)
rather than a macro written for cl 13 that repeats `ws.numVertices * sizeof(RwV3d)` in each use. VC6 hoists the push
only when the two arms' first instructions are identical, register included: in `PlaneSectorStreamRead` (763310) the
original pushes the `NULL, &version` both `RwStreamFindChunk` calls share ahead of the world-or-plane test, and VC6
doesn't because it loads `&version` into eax in one arm and edx in the other (not solved).
