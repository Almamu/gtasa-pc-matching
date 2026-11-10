# A callee defined earlier in the file that writes nothing keeps a loaded pointer live across the call

Family: calls

**Symptom:** a loop over an array whose address was passed to a call (`CEntity *ppResults[16]` filled by
`CWorld::FindObjectsInRange`) reloads `ppResults[i]` after every call in the original except one: after
`bIsLampPost(ppResults[i]->GetModelIndex())` it goes on using the entity in `edi`, where ours reloads it into `ecx`. No
local, order or form of the condition in `CCam::GetLookFromLampPostPos` (5161a0, #26) changed it.

**Try:** define the callee in the same file, above the caller. `bIsLampPost` (509a30) only reads the model index globals,
and once its body was compiled before `GetLookFromLampPostPos`, `cl` knew the call couldn't change `ppResults` and kept the
pointer, and the function matched at once. A declared-only callee in another unit always makes it reload.

Seen again in `CCarAI::UpdateCarAI` (41da30, #24): with `FindSwitchDistanceFar` (41bf70) only declared, every
`pTargetEntity` mission reloaded `AutoPilot.pTargetEntity` after the call, where the original keeps it in `edi`. Defining
it above `UpdateCarAI` took the draft from 1981 differing bytes to 139. Defining the other same-file callees
(`BackToCruisingIfNoWantedLevel`, `EntitiesGoHeadOn`, `MellowOutChaseSpeed`) changed nothing, as they write memory.
