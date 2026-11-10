# A constant at a join is an assignment in that branch

Family: locals

**Symptom:** the original has `xor ebx, ebx` at the end of one branch before a join that stores `ebx` to a local, and no
store of 0 at the top of the loop; ours, with the local set to NULL at the top of the loop, stores it there
(`mov [esp+1Ch], esi`) and reloads it in that branch. Seen with `pMainString` in `CMenuManager::DrawStandardMenus`
(`5794a0`, #181), in the mission pack branch that leaves no string.

**Try:** keep the NULL at the top (another path relies on it: cl jumps straight past a `pMainString == NULL` test on it)
and assign it again in that branch, `pMainString = NULL;`. The top's value is then only used where cl can propagate it,
so it isn't stored, and the branch's own assignment is the `xor`.

The other way round: when the original stores the constant early, before a call the branches depend on
(`mov dword ptr [esp + 0Ch], 447A0000h` just before `call dword ptr [eax + 4]`, `GetEventType`), and the branches
overwrite it, the local is initialised at its declaration. `CEvent::GetSoundLevel` (`4b2850`, #36) matched with
`float fRange = 1000.0f;` and two `if`s, where Android's source has the 1000 in a final `else`.
