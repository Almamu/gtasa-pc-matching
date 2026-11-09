# A load and store back of the same byte is a clamp of an unsigned value that folds away

Family: order

**Symptom:** the original reloads a pointer and copies a byte member onto itself, `mov eax, [p]; mov cl, [eax + 1];
mov [eax + 1], cl`, with no comparison. A plain self-assignment leaves nothing, and `MAX(x, 0)` adds a compare. Seen in
`CGangWars::MakeEnemyGainInfluenceInZone` (`445fd0`, #42), after `aGangStrengths[Gang] += Points`.

**Try:** `MAX(0, x)` on the `UInt8`: `0 > x` is always false for an unsigned byte, so cl folds the test but keeps the
store. `pZoneInfoToFightOver->aGangStrengths[1] = MAX(0, pZoneInfoToFightOver->aGangStrengths[1]);` matched. In the same
chunk `MAX(0, x)` (not `MAX(x, 0)`) also gave the original's `setl`/`sets` forms of signed clamps (`CGangWars::Update`,
`CGameLogic::Update`).
