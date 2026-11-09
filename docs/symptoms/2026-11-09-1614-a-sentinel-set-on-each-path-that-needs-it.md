# A -1 set on each path that needs it, not up front

Family: locals

**Symptom:** a sound ID that Android sets to -1 up front (`AttackedSoundID = -1;`) and overwrites in most cases of a
switch comes out in a stack slot, where the original keeps it in `ebx` and has no `or ebx, -1` at the top: `ebx` holds
another constant across the switch instead (`mov ebx, 3` for `ENTITY_TYPE_PED`'s compare, reused as a bank slot in one
case), and `or ebx, -1` shows up only in the paths that play nothing (a `default:` of the inner switch, one weapon's
case, before the other branch's switch). One of those paths reloaded garbage from a spill slot once the top-level -1 was
gone, until it got its own -1 too. Seen in `CAEPedAudioEntity::HandlePedHit` (`4e1cc0`, #124).

**Try:** drop the initialiser and set the -1 on exactly the paths where the original has `or ebx, -1` (here a `default:`
added to the switch, the flowers case, an `else` after the chainsaw's bank test, and before the second switch). Together
with the case blocks in the original's order and each offset set before its sound, it matched.
