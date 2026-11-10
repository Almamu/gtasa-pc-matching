# A "rewritten" form that Steam's VC10 build has too is the source's

Family: tools

**Symptom:** a draft in a moved function whose comment blames the crack for a form cl can give, here `mov al, [edx + esi]`
/ `shr al, 1` / `and al, 1` against cl's `xor eax, eax` / `movzx` / `shr eax, 1` / `and eax, 1` in
`CPathFind::TestForPedTrafficLight` and `TestCrossesRoad` (44d480, 44d790).

**Try:** `tools/dual.py`. If Steam's function has the same form, it's in the source: VC10 doesn't copy SecuROM's
encodings. Here it was a bitfield: reading the flag as a 1-bit member of a byte struct, rather than `& ANFLAG_...`,
gives both compilers the byte form, and both functions became dual, with only the `lea esp, [esp]` padding and the junk
after the `ret` left to the crack.
