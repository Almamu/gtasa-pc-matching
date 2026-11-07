# Static guards are renumbered in the non-matching build

Family: tools

**Symptom:** `build.py --nonmatching` stops at an undefined
`__local_<file>_?$S2@?1??ProcessCollisionSectorList_SimpleCar@...@4IA`, though the matching build links and has an alias
row for `?$S1@...` of the same function.

**Try:** the guard of a function-local `static` with a constructor is numbered per file, so a draft above it that has one
too (`ProcessCollisionSectorList`'s `aColPoints`) shifts it from `$S1` to `$S2` when drafts are compiled. Add a row for
each name, both pointing at the guard's label (`unk_b74218`), plus the draft's own guard and array (#6, part 2).
