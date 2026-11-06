# A stack read with no write is an uninitialised local

Family: locals

**Symptom:** a `push ecx` at the start of a function that keeps no state, and later a read of that slot with nothing written to
it. `CPlaceName::Display` has `mov eax, [esp]` on the path with no zone, where Android sets the value to `NULL`.

**Try:** remove the initialisation: the original can have a real bug that Android fixed. `if (pNavZone) DisplayName = ...;` with
no `else` matched at once. Leave a comment saying it's the original's bug, so that nobody fixes it, as that would stop it
matching.
