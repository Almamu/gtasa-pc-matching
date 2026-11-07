# A draft that an accepted function inlines can stay outside #ifdef NONMATCHING

Family: tools

**Symptom:** a C++ function doesn't match (`CBuilding::operator delete`, one `lea` operand order off), but an accepted one
inlines it (`CBuilding`'s deleting destructor, `404130`), so inside `#ifdef NONMATCHING` the matching build would only see a
declaration and call it.

**Try:** leave it outside the `#ifdef`, with a comment saying it's a draft and why, and record it with `--draft`. The matching
build compiles it but doesn't link it, as it isn't accepted, and its decorated name (`??3CBuilding@@SAXPAX@Z`) isn't the asm's
label (`_ZN9CBuildingdlEPv`), so there's no `multiple definition` as there is in C (`*inline-a-function-whose-own-copy-cant-match*`).
`build.py`, `try-func.py --all`, `build.py --nonmatching` and `check-relocation.py` all passed with it (#3).
