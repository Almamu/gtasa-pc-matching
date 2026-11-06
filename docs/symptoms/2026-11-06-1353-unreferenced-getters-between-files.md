# Unreferenced getters between files

Family: game

**Symptom:** a placeholder function that's a whole member getter, such as `sub_53ED40` (`mov al, byte ptr [ecx]; ret`) and
`sub_53ED50` (`mov al, byte ptr [ecx + 1]; ret`), with nothing referencing it: `grep -rn _sub_53ED40 asm` finds only its own
file, in code and data alike. With no caller and no vtable there's nothing to name its class by. These two sit between
`TestModelIndices` and `CPad`'s destructor, so they went to `ModelIndices.cpp` only because they follow it.

**Try:** leave them unclaimed rather than invent a class. A one-argument `__fastcall` free function gives the same bytes, as
`ecx` carries the argument and there's nothing on the stack to pop, but it isn't what a `thiscall` getter was. That they're
inline getters emitted out of line and kept by a link without `/OPT:REF` is **unconfirmed**. More of them found next to a
known class's functions, or a reference turning up in the IDA database, would settle where they belong.
