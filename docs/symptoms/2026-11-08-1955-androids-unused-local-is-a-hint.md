# A local Android declares and never uses can be what the original used

Family: order

**Symptom:** `CWorld::Players[i].Score += x` comes out as `mov ecx, [eax + Score]; lea eax, [eax + Score]; add ecx,
edx; mov [eax], ecx`, where the original has `add eax, offset CWorld::Players; add [eax + 0xb8], edx`.

**Try:** the local Android declares but doesn't use: `pPlayer = &CWorld::Players[ScriptParams[0]]; pPlayer->Score +=
ScriptParams[1];` matched ADD_SCORE in `CRunningScript::ProcessCommands200To299` (469390, #57).
