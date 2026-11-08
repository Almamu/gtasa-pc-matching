# One statement per case gives one jump table

Family: flow

**Symptom:** a switch over a dense enum compiles to a byte table indexing a dword table (`movzx eax, byte ptr [eax +
T1]; jmp [eax*4 + T2]`), where the original has one dword table with the same target repeated. Seen in
`CReplay::RecordThisFrame`'s first vehicle loop (`45e300`), written with the case labels that add the same size grouped.

**Try:** every case label with its own statement and `break`, even when they're the same. The blocks come out in the order of
each statement's first appearance, so order the cases so that the first of each distinct statement is where the original's
block is: `CAR, MONSTERTRUCK, QUADBIKE, BOAT, TRAILER, PLANE, HELI, BIKE, BMX, TRAIN` gave the original's `+0x34, +0x3c,
+0x38, +0x4c`.
