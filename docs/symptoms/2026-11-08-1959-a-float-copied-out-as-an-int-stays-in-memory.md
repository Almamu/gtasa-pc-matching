# A float copied out as an int stays in memory

Family: floats

**Symptom:** a float local that goes through two clamps before it's stored into `ScriptParams` is `fst [esp + N]`,
`fld [esp + N]; fadd; fstp [esp + N]` at each step and `mov edx, [esp + N]; mov [ScriptParams], edx` at the end in the
original, where ours keeps it on the x87 stack (`fcom`, `fadd`, `fsub`, then `fstp [ScriptParams]`).

**Try:** store it as an int, `ScriptParams[0] = *(Int32 *)&temp_float;`, not `*(float *)&ScriptParams[0] = temp_float;`:
that matched `CRunningScript::ProcessCommands1900To1999`'s GET_CAR_PITCH (46b460, #29) exactly. Renaming the local or
removing the clamps changed nothing.
