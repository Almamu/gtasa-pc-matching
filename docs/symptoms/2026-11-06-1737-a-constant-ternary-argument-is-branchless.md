# A choice of two constants for an argument is branchless in cl

Family: flow

**Symptom:** where the game branches to push one of two constants (`test al, al`, `je`, `push 800h`, `jmp`, `push 2800h`)
before one call, cl computes the argument without branches (`neg dl`, `sbb edx, edx`, `and edx, 0FFFFE000h`,
`add edx, 2800h`). Seen in `_rpGeometryNativeRead`'s vertex buffer lock, written as
`Lock(..., vertexStream->managed ? D3DLOCK_NOSYSLOCK : D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK)`.

**Try:** an `if`/`else` with the whole call in each arm. cl merges the two calls' common tail and leaves the game's
branches around the pushes (#348).
