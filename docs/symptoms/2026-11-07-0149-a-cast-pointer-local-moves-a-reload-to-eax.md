# A cast pointer local moves a reload into eax

Family: locals

**Symptom:** after a virtual call, the original reloads an array element into `eax` and loads a member through it, `mov eax,
dword ptr [esi]; mov ecx, dword ptr [eax + 0x10]`, where ours uses `ecx` for both (`mov ecx, dword ptr [esi]; mov ecx,
dword ptr [ecx + 0x10]`): two bytes. In `CEventGroup::HasScriptCommandOfTaskType` (`4ab840`, #86), with Android's `CTask
*pTask = ((CEventScriptCommand *)m_events[i])->GetTask(); if (pTask && pTask->GetTaskType() == iTaskType)`. Sixteen
combinations of comparison order, nesting and the `pTask` local didn't move it.

**Try:** a local for the cast pointer, used twice: `const CEventScriptCommand *pScriptCommand = (const CEventScriptCommand
*)m_events[i]; if (pScriptCommand->GetTask() && pScriptCommand->GetTask()->GetTaskType() == iTaskType)`. That matched;
the same local with a `pTask` local after it didn't.
