# The same call twice in one condition

Family: flow

**Symptom:** the original calls the same function twice in a row on the same arguments (`push edi; call
IsAccInhibitedForLowSpeed; test al, al; jne X` twice, both to the same block), and a second `else if` with the same body
as the first gives the calls but tail-merges the first one's body with another identical arm (the no-throttle `else`),
so its `jne` goes elsewhere and a `mov ecx, esi` moves.

**Try:** one `else if (f(vp) || f(vp))`. In `CAEVehicleAudioEntity::ProcessPlayerVehicleEngine` (`4fbb10`, #137) every
state asks `IsAccInhibitedForLowSpeed` once more before the full-throttle test; in four states a second `else if` after
`if (IsAccInhibited(vp) || IsAccInhibitedForLowSpeed(vp))` matched, and in the full-acceleration state, where Android
already has `else if (IsAccInhibitedForLowSpeed(vp))`, only `else if (IsAccInhibitedForLowSpeed(vp) ||
IsAccInhibitedForLowSpeed(vp))` did (11 bytes off as two else-ifs).
