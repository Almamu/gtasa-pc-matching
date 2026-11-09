# A function whose first instruction the crack patched can still match

Family: tools

**Symptom:** `config/rewritten.csv` lists a function as `patched` over its first 6 bytes, the base exe starts it with
`mov eax, fs:[0]` before `push -1; push <handler>` (the cracked exe has `nop; jmp` into `.HOODLUM` there), and it looks
like an `--equivalent` case.

**Try:** compile it and compare first: the base has the original's bytes put back, and cl 13 does emit `mov eax, fs:[0]`
first (with an argument's load scheduled before `mov fs:[0], esp`), so the function can `--accept` as it is.
`CWeapon::CheckForShootingVehicleOccupant` (`73f480`, patched `73f480-73f486`) matched once a local was declared where
it's first set (#39).
