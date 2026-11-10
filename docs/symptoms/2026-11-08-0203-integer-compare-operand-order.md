# The order of an integer comparison picks cmp's operand order

Family: order

**Symptom:** the same loop with `cmp edx, dword ptr [eax]` (`3b 10`) in the original and `cmp dword ptr [eax], edx`
(`39 10`) in ours, or the other way round, and nothing else different.

**Try:** swap the comparison's sides: the operand written first is `cmp`'s first. In `CScriptedBrainTaskStore`
(`635850`, `6357f0`) `if (pPed == ms_entries[i].m_pPed)` gave the original's `cmp edx, [eax]`, while the inlined
`GetTask` (`6357c0`, `635b60`) has `cmp [eax], edx` from `ms_entries[i].m_pPed == pPed`, as Android writes both.
