# The group event responses return what they call

Family: game

**Symptom:** a `CGroupEventHandler` response compiled from Android ends with `xor eax, eax` or `mov eax, ebx` after a call
in a `switch` case, where the original's case returns straight after the call with the callee's `eax` (sometimes with a
dead `mov ebx, eax; pop ebx`). Android calls `ComputeFleePedResponse`, `ComputeMemberResponses` and the others and drops
their results, keeping only `ComputeKillThreatsBasicResponse`'s and `ComputeDrivebyResponse`'s.

**Try:** assign every case's call to the allocator: `pAllocator = ComputeFleePedResponse(...)`. That matched the
dispatcher `ComputeEventResponseTasks` and the PedThreat, SeenCop, GunAimedAt, ShotFired, DraggedOutCar, Damage,
VehicleDamage, PlayerCommand and Danger responses (#56). `ComputeKillPlayerBasicResponse` returns its flee call's result
the same way (`return ComputeFleePedResponse(...)`). PC's Damage and VehicleDamage also pass `true` for
`bDamageOriginator`, where Android passes `false`.
