# A result local and a break zero the return before the loop

Family: flow

**Symptom:** a search loop zeroes `eax` (or `al`) before testing the count, `xor eax, eax; xor esi, esi; test ecx, ecx;
jle end`, where `end` is the shared `pop`s and `ret`, and the loop running out has its own `xor eax, eax` and epilogue.
Android's `for (...) if (...) return m_events[i]; return NULL;` tests the count first and has no zeroing before the loop.
Seen in `CEventGroup::GetEventOfType` (`4ab650`) and `HasScriptCommandOfTaskType` (`4ab840`, `xor al, al`), #86.

**Try:** a result local set before the loop and a `break`: `CEvent *pEvent = NULL; for (...) { if (iEventType ==
m_events[i]->GetEventType()) { pEvent = m_events[i]; break; } } return pEvent;`. Both matched (with `bool bHas = false`
for the second). The comparison also had to be written `iEventType == ...` to get `cmp ebp, eax`.
