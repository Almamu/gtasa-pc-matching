# A swap's own temporary gets its own frame slot

Family: locals

**Symptom:** a large switch's frame has the original's instructions but several floats in other `[esp + N]` slots, and
the original keeps the temporary of one case's min/max swaps in a different slot from another case's `temp_float`
(825 at 0x50, 845 at 0x3c), where ours puts both in one.

**Try:** give the swapping cases their own temporary instead of Android's shared `temp_float`. In
`CRunningScript::ProcessCommands800To899` (481300, #66) a `temp_swap` for 825 and 854 put every slot of the 9 KB
function where the original has it; declaration order of the locals changed nothing at all.
