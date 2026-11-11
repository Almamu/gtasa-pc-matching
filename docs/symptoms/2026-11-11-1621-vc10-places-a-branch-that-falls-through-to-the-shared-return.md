# VC10 shows which branch falls through to the shared return

Family: flow

**Symptom:** a function recorded `equivalent` whose Steam pair is `certain`, with cl 13 already right, where VC10 lays the
`return true`/`return false` blocks out differently from Steam: Steam's empty-loop test and failed tests jump to the
function's last `return false`, and its loop exit falls into a duplicate of it, where VC10 from our source sends them to an
earlier one. cl 13 gives the same bytes for both sources, so only the dual check tells them apart.

**Try:** drop a branch's own `return false` that only repeats the function's last one, and put the code after an
`if`/`else if` chain in a final `else`. `IsValidModForVehicle` (49b010, #71) went dual with the wheel branch falling
through and the vehicle-upgrade loop in an `else`; each change alone, or the stereo branch's `return false` dropped too,
stayed off (cl 13 changed with some of them). Try every combination: a small script over the three choices took a minute.
