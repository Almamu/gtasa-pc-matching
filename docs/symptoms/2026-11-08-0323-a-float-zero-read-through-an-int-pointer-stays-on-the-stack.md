# A float zero read through an int pointer stays on the stack

Family: floats

**Symptom:** the original zeroes a run of script parameters through a stack slot, `mov dword ptr [esp + 0x10], 0`,
`mov eax, dword ptr [esp + 0x10]`, then `mov [ScriptParams + n], eax` for each, where ours stores immediates
(`mov dword ptr [ScriptParams + n], 0`) or keeps 0 in a saved register (`xor ebx, ebx`), whether the source writes
`ScriptParams[n] = 0`, `*(float *)&ScriptParams[n] = 0.0f` or copies a `float` local set to `0.0f`.

**Try:** read the float local's bits: `temp_float = 0.0f; ScriptParams[0] = *(Int32 *)&temp_float; ...`. Taking its address
keeps the zero in memory, and the slot is shared with whatever local is dead there (here `LatestCmpFlagResult`, which
the original then sets with `mov byte ptr [esp + 0x10], 0`). Seen in `CRunningScript::ProcessCommands1200To1299`'s
GET_CLOSEST_STRAIGHT_ROAD and GET_NTH_CLOSEST_CAR_NODE (48b590, #68), with Android's otherwise unused `temp_float`.
