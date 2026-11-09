# An early return joins the switch's shared return

Family: flow

**Symptom:** in a big `ProcessCommands` switch, a case written `if (ZoneIndex >= 0) { ... } return 0;` jumps short to
its own `xor al, al; jmp` after the block when the test fails, where the original's `jl` is near and goes to the
switch's shared `return 0` (the block the empty commands use), 4 bytes longer.

**Try:** return early: `if (ZoneIndex < 0) return 0;` before the body (a `return 0;` inside the if did the same). That
matched SET_ZONE_NO_COPS and with it the whole of `CRunningScript::ProcessCommands2400To2499` (478000, #61).
