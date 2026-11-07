# A call to a function defined earlier in the file can keep ecx

Family: calls

**Symptom:** the original has `mov ecx, esi` before a second call on `this` and yours doesn't, though nothing else differs.

**Try:** define the first callee after its caller. cl knows what a function it has already compiled leaves alone, and the addresses don't have
to follow the file. `CMonsterTruck::ExtendSuspension` is at `6c7d80`, before `ProcessControlCollisionCheck`, but Android has it after, and
moving it there brought the `mov ecx, esi` back in `ProcessControlCollisionCheck`.
