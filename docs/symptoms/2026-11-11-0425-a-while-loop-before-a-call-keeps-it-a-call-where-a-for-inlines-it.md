# A `while` loop before a call keeps it a call, where a `for` inlines it

Family: calls

**Symptom:** a call that comes straight after a small counted loop inlines, where the original calls it, and the loop's
own code is the same either way. `diPadInit` (7485c0, #335): `for (int i = 0; i < 2; i++) AllValidWinJoys.ClearJoyInfo(i);`
then `initPads();`, which the logging compiler scored `early=84 weighted=61` against `inlT=74`.

**Try:** the loop as a `while` (`int i = 0; while (i < 2) { ...; i++; }`) or a `do ... while (++i < 2)`: both scored
`weighted=84`, a call, and the function matched as a `while`, with the original's `jmp` over the loop head's padding.
`if (true) initPads();` after the `for` only reached 67. This is the `for`/`do` difference of
`FrameUpdateCallBackNonSkinned` (#662) for a `while` too; `PlayIdleAnimations` (TaskPlayer.cpp) is a case where the
`while` didn't help, so it only works when the loop is the last thing ahead of the call.

Also with a nested loop and a call between: in `CControllerConfigManager::LoadSettings` (`530530`, #841), Android's
`FileIsValid` flag inlined `MakeControllerActionsBlank` (weighted 67) after its checking loops, two `for`s, and a
`CFileMgr::Seek`. With both checking loops as `while`s, the flag and everything else as Android has it, the call stays a
call and the function matched. The outer loop alone as a `while` was 118 bytes off, the same as the two `for`s.
