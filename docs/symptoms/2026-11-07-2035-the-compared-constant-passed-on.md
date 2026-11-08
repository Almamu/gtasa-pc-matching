# The compared constant passed on instead of the parameter

Family: calls

**Symptom:** after `if (iPriority == ABORT_PRIORITY_IMMEDIATE)`, the original's call pushes `2` where ours pushes the
register holding `iPriority`, loads `iPriority` (`mov eax, [esp + 8]`) before anything else, and has no `xor bl, bl` for a
result local; ours keeps `iPriority` in `ebp` for the whole function.

**Try:** pass the constant (`m_pSubTask->MakeAbortable(pPed, ABORT_PRIORITY_IMMEDIATE, pEvent)`) and return from each
branch instead of through Android's `rt`. `CTaskComplexUseMobilePhone::MakeAbortable` (`634930`) went from 238 differing
bytes to a match with both, once its two flag clears were in the asm's order too.
