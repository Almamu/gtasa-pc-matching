# One statement per case gives one jump table

Family: flow

**Symptom:** a switch over a dense enum compiles to a byte table indexing a dword table (`movzx eax, byte ptr [eax +
T1]; jmp [eax*4 + T2]`), where the original has one dword table with the same target repeated. Seen in
`CReplay::RecordThisFrame`'s first vehicle loop (`45e300`), written with the case labels that add the same size grouped.

**Try:** every case label with its own statement and `break`, even when they're the same. The blocks come out in the order of
each statement's first appearance, so order the cases so that the first of each distinct statement is where the original's
block is: `CAR, MONSTERTRUCK, QUADBIKE, BOAT, TRAILER, PLANE, HELI, BIKE, BMX, TRAIN` gave the original's `+0x34, +0x3c,
+0x38, +0x4c`.

Also seen in `CRunningScript::ProcessCommands1500To1599` (490db0, #69): Android lists 23 no-op commands (1503, 1504,
1505, 1507...) as labels on one `return 0;`, which gave the byte table. Each label with its own `return 0;` gave the
original's single 94-entry dword table; the 23 returns still merge into the one block at the end. The twelve angled-area
commands (1526-1537) on one `CharInAngledAreaCheckCommand(CurrCommand);` could stay grouped.
