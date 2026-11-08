# A pointer returned as a bool through a ternary

Family: flow

**Symptom:** a `bool` function returns whether a call gave a pointer with `test eax, eax; setne al`, where Android's
`return f() != NULL;` gives `neg eax; sbb eax, eax; neg eax`. In the same function the last return builds 1 or 0 in the
whole of `eax` (`mov eax, 1` / `xor eax, eax`) after a `cmp`/`jne`. Seen in `CPedAttractorManager::HasQueueTailArrivedAtSlot`
(`5ebba0`, #235).

**Try:** `return f() ? true : false;` for the first (`!= 0` and a local tested with `!= NULL` don't), and
`return pTask && pTask->GetQueueSlot() == iTargetSlot;` in place of Android's `if (!pTask) return false; return ... == ...;`
for the second. Both together matched.
