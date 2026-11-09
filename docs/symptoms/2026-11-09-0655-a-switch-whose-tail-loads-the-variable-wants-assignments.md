# A switch whose shared tail loads the variable wants assignments in the cases

Family: flow

**Symptom:** a float function's switch has one case returning a constant with `fld` straight away, another computing a
value that falls into a shared `fld [esp + 4]` / epilogue tail, and the default reloading the local from the frame. Returns
in the cases (a draft since #838) put the tail in the wrong place and constant-propagated the default.

**Try:** Android's form, every case assigning the local and `break`ing to one `return fPriority;`: cl still gives the
constant case its own `fld const; ret`. `CPlayerPed::FindTargetPriority` (`609de0`) matched that way, with PC's own values
(the vehicle case assigns `0.1f`, where Android has `0.03f`, and an object `0.0f`).
