# test al, al / ja is an unsigned <= 0 test's else

Family: flow

**Symptom:** `test al, al; ja L` where Android's `if (x == 0) A(); else B();` gives `test al, al; jne L`, with `B` at `L` in both. Seen in `CEntryExit::TransitionFinished` (`4404a0`, #28) on `ms_spawnPoint->extracol`, a `uint8`, before `StopExtraColour` and `StartExtraColour`.

**Try:** `if (ms_spawnPoint->extracol <= 0)`, which matched. `cl` keeps the unsigned `<= 0` as `ja` to the else, where `== 0` gives `jne`.
