# RenderWare's compiler threads away a flag set in branches

Family: flow

**Symptom:** a flag set to `FALSE`, then to `TRUE` in some branches of an `if`/`else` and tested after it, is in a register
in `cl`'s code (`xor esi, esi`, `mov esi, 1`, `test esi, esi`), while the original has no flag at all: each branch jumps
straight into the guarded block or past it. `RpHAnimHierarchyUpdateMatrices`'s `needHierarchyLTM` (#349): the SDK's
`rphanim.obj` (48 build 9044) has the game's bytes, with one copy of the hierarchy LTM code entered from three places. The
extra register moves the registers and slots of the rest of the function.

**Try:** nothing found. Writing the guarded block out in each branch (a macro) doesn't get it either: `cl` keeps the three
copies rather than merging them, and the function grows from 0x9b0 to 0xad0 bytes. The function stays a draft.
