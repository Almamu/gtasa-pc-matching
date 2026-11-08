# Two calls, not one with a ternary argument

Family: flow

**Symptom:** the original pushes one constant on each side of a branch and jumps from one side into the other's call
(`push 0F8h` falling into `lea ecx, [eax + 4]; call`, and `push 0F7h; jmp` back to it), where a ternary argument gives
`xor ecx, ecx; test dl, dl; setne cl; add ecx, 0F7h; push ecx` and one call.

**Try:** an `if`/`else` with a whole call in each branch, as Android has it: `cl` merges their tails itself. In
`CTaskComplexUsePairedAttractor::ControlSubTask` (`638bd0`) `if (m_bIsLeader) { if (Find(WAIT)) Abort(); } else { if
(Find(USE_PARTNER)) Abort(); }` matched, and Android's comment there ("two calls merged into one with the task type
selected") describes the binary, not the source.
