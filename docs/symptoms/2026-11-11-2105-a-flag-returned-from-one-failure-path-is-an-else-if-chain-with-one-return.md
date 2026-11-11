# A flag kept in a register for one failure path is an else-if chain with one return

Family: locals

**Symptom:** a `bool` function clears a callee-saved byte register (`xor bl, bl`) early and returns it (`mov al, bl`)
from one failure path only, with `xor al, al` and `mov al, 1` on the others. Android's form, `bool bReturn = false;`
returned early from two failure paths and `return true;` elsewhere, is folded to constants: no ebx, 0x12 bytes
short. Seen in `CTaskSimpleAffectSecondaryBehaviour::ProcessPed` (691320, TaskSecondary.cpp), whose original returns
bl when the urgent MakeAbortable fails and a constant false after the leisure one.

**Try:** turn the early returns into an else-if chain that assigns the flag, with one `return bReturn;` at the end,
and store the constant again on the path that returns its own constant (`bReturn = false;` after the leisure abort).
That matched. Without the second store it's 0xf bytes short; Android's early returns with or without a store before
them, `return false;` on the leisure path and an early `return true;` for the no-task case were 0xb to 0x12 bytes
short. It's the [2026-11-11-1708](2026-11-11-1708-a-result-set-to-null-again-before-a-break-keeps-its-register.md)
mechanism with `return`s where that has `break`s, tagged with its issue (#1751).
