# A big function of the same file is inlined where constant arguments fold its switches

Family: calls

**Symptom:** the original has no call to a long helper of the same file in most places, just the few instructions one of
its branches would run (`mov byte ptr [gString2], 0`, `push "%d"`, `call sprintf`, then the helper's tail), and calls it
in a few others. `CStats::ConstructStatLine` (`55a780`, #169) does this with the 0x310-byte `CStats::BuildStatLine`: every
one-number line has it inlined with its `switch (Type)` and `switch (bNumberIsFloat)` folded to one `sprintf`, and the
two-number lines with `Type` 1 (minutes and seconds) `call` it. `GetStatValue` and `SafeToShowThisStat` are inlined in
some places and called in others the same way.

**Try:** nothing special: write the calls as Android does (its `STAT_*_LINE` macros, with the number in a local whose
address is passed) and cl 13 at `/O2` makes the same choice at each call site. Don't write the inlined bodies out by
hand. ConstructStatLine matched with only PC's own differences changed (an inclusive `<=` for each hours bound, `lwt < 11`,
a gang loop to `< PEDTYPE_GANG9` with an unsigned count, no `FindPlayerPed` null tests).
