# A switch whose last case falls into the shared false

Family: flow

**Symptom:** the original's switch on a byte ends `dec eax; jne <true>`, falling into the `xor al, al` that the earlier
`return false`s jump to, with `mov al, 1` last. Android's switch written out in the function (`case RANDOM_CHAR: return
true; case MISSION_CHAR: return false; case REPLAY_CHAR: return false; default: return true;`) gives `je <false>` and
falls into `mov al, 1`, with or without a `default`, with the cases grouped, or with the early `if`s joined by `||`. Seen in
`CPed::CanBeDeleted` (`5df100`, #23), where the same switch is `CPed::CanBeDeletedEvenInVehicle` (`5df150`).

**Try:** call the helper that has the switch (`return CanBeDeletedEvenInVehicle();`) and let `cl` inline it, which gives the
original's layout. The helper has to return `bool`: Android's `Bool8` adds `test al, al; setne al` after each exit. Changing
its return type changes its decorated name, so the alias rows of other files that call it need the new name
(`config/aliases/Game/Renderer/streaming.csv`).
