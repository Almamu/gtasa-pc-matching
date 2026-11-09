# Which joins cl tail-duplicates moves with unrelated cases

Family: flow

**Symptom:** in a big `ProcessCommands` switch, a `pTask = new X(...); GivePedScriptedTask(...); return 0;` case
comes out with the join copied into both the null and the constructed path (no `jmp +2; xor eax, eax`), where the
original keeps one join; other cases of the same shape stay joined, and tails the original cross-jumps aren't merged
(or the reverse). Changing the case itself (its locals, a direct `new` argument, a block or not, a dead store) changed
nothing, and neither did the case order.

**Try:** look elsewhere: in `CRunningScript::ProcessCommands1900To1999` (46b460, #29) the 1906 join stayed joined only
when 1917 or 1952 was removed, and removing 1952's `SetProgress` moved the duplication to 1952 instead, as if cl had a
budget for the whole function. A `default: return -1;` inside the switch also stopped it, but changed many other merges.
Nothing that keeps every case's code found the original's choice; the function is a draft.
