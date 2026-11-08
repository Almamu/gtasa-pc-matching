# A call's result used as an argument goes through a local

Family: order

**Symptom:** the original calls `CollectNextParameterWithoutIncreasingPC()` and then pushes `0` and `eax` for
`GetActualScriptThingIndex(..., 0)`, where ours pushes the constant first and then calls.

**Try:** assign the inner call to a local first (`SphereIndex = CollectNextParameterWithoutIncreasingPC();
SphereIndex = CTheScripts::GetActualScriptThingIndex(SphereIndex, SCRIPT_THING_SPHERE);`). Seen in
`CRunningScript::ProcessCommands900To999`'s ADD_SPHERE (483bd0, #66).
