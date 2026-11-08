# Copying a CVector's bits leaves its last member in a register

Family: floats

**Symptom:** after `Temp = ThePaths.FindNodeCoorsForScript(Node2, &bSuccess)` the original stores `x` and `y` back into
`Temp` but keeps `z` in `eax`, and then writes `ScriptParams[5]` from `eax` before the other two. Ours stores all three
and reloads `z` after the `bSuccess` test, with `*(float *)&ScriptParams[3] = Temp.x` and the rest.

**Try:** copy the members as their bits, `ScriptParams[3] = *(Int32 *)&Temp.x;` (as Android's comment on
GET_NTH_CLOSEST_CAR_NODE says it does). In `CRunningScript::ProcessCommands1200To1299` (48b590, #68) that gave the
original's order and registers, `bSuccess` tested in `bl`, and brought the function to the original's size.
