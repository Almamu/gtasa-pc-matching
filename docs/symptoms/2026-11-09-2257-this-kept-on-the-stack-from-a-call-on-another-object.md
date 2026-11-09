# this kept in a stack slot, from a call made on the wrong object

Family: locals

**Symptom:** the original's frame is 4 bytes bigger. It stores `this` (`mov [esp + 0x10], ebp`) straight after the prologue, uses `ebp` for other values later, and reloads `this` from the slot. Yours keeps `this` in `ebp` throughout, has other values in other registers or slots, and differs by register through most of the function. Seen in `CEntryExit::TransitionFinished` (`4404a0`, #28), where Android calls `FindValidTeleportPoint(spawn)` on `this`, and the original has `mov ecx, [ms_spawnPoint]` before that call.

**Try:** check the receiver of each member call. `ms_spawnPoint->FindValidTeleportPoint(spawn)` matched the whole function at once, with `this` free for most of it. A slot for `this` that the function doesn't seem to need suggests a call that Android makes on `this` and the original doesn't.
