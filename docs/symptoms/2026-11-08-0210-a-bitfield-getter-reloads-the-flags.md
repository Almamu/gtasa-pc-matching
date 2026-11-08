# A bitfield getter reloads the flags

Family: locals

**Symptom:** the original tests a flag with a fresh memory operand (`test byte ptr [esi + 1Ch], 1`) or with
`mov ecx, edx; shr ecx, 17h; test cl, 1`, where cl reuses the flags word it already holds (`test cl, 1`) or tests it in
place (`test edx, 800000h`). Seen in `CWorld::TriggerExplosionSectorList` (`567750`) for `bUsesCollision` and
`bIgnoresExplosions`, and `CWorld::Process` (`5684a0`) for `bIsInSafePosition` (`shr eax, 5; test al, 1`).

**Try:** read it through Android's `bool` getter (`GetUsesCollision()`, `GetIgnoresExplosions()`,
`GetIsInSafePosition()`) instead of the bitfield member: both functions matched that way, and the member read was what
differed.
