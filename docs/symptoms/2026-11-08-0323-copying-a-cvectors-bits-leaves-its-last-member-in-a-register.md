# Copying a CVector's bits leaves its last member in a register

Family: floats

**Symptom:** after `Temp = ThePaths.FindNodeCoorsForScript(Node2, &bSuccess)` the original stores `x` and `y` back into
`Temp` but keeps `z` in `eax`, and then writes `ScriptParams[5]` from `eax` before the other two. Ours stores all three
and reloads `z` after the `bSuccess` test, with `*(float *)&ScriptParams[3] = Temp.x` and the rest.

**Try:** copy the members as their bits, `ScriptParams[3] = *(Int32 *)&Temp.x;` (as Android's comment on
GET_NTH_CLOSEST_CAR_NODE says it does). In `CRunningScript::ProcessCommands1200To1299` (48b590, #68) that gave the
original's order and registers, `bSuccess` tested in `bl`, and brought the function to the original's size.

The same holds for a whole position copied out after a join (scr2, 2026-11-13). In GET_CHAR_COORDINATES the original picks
the vehicle's or the ped's position address in each arm, copies x, y and z once after the join into `TempCoors` and
stores `ScriptParams` straight from ecx/edx/eax; with `*(float *)&ScriptParams[0] = TempCoors.x;` cl copies on each path
and reloads (an if/else) or loads x into edx and reloads it (a ternary or a pointer). Android's if/else with
`ScriptParams[0] = *(Int32 *)&TempCoors.x;` gives the original's code, and GET_CAR_COORDINATES needed the same form for
the rest of the function's scratch registers to follow: `ProcessCommands100To199` (466de0) matched. GET_OBJECT_COORDINATES
(`TempCoors = pObj->GetPosition();` and integer copies) with Android's NewX, NewY, NewZ order in SET_OBJECT_COORDINATES
matched `ProcessCommands400To499` (47d210).
