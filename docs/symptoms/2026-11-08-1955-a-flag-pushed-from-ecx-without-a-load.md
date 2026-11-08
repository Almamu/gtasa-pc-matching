# The original pushes ecx for a flag it has just stored, without loading it

Family: game

**Symptom:** the original stores a compare into the flag's slot and then pushes ecx, which still holds something else,
as UpdateCompareFlag's argument: `setg al; mov byte ptr [esp + 0x50], al; push ecx; mov ecx, esi; call
UpdateCompareFlag` in IS_WANTED_LEVEL_GREATER, and `setne al` (or `mov byte ptr [esp + 0x50], 0`) then `push ecx` in
IS_PLAYER_PRESSING_HORN (`CRunningScript::ProcessCommands200To299`, 469390). The game passes the low byte of a
script parameter or a pad pointer, not the result. cl reloads the slot (`mov ecx, [esp + 0x50]; push ecx`) for an
if/else, an assignment of the compare, and passes the register for Android's direct `UpdateCompareFlag(x > y)`.

**Try:** unconfirmed: nothing tried gives it. It looks like the original's compiler dropped the reload; finding the source
form that leads cl to do the same would close it.
