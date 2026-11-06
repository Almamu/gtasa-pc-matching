# 2026-11-06: Per-object names for compiled constants

**Done:** main stopped linking after today's merges: `??_C@_02JDPG@rb?$AA@` ("rb") was defined by `bafsys.c`, `bastream.c`
and `ModelInfoAccel.cpp`, and `??_C@_00CNPNBAHC@?$AA@` ("") by `gridref.cpp` and `inifile.cpp`. `--nonmatching` broke the
same way on `__real@00000000`. String literals, float constants and vtables are external symbols in COMDAT sections, and
`ready_object()` turned those sections into `.unused` without the COMDAT flag, so each object's copy became one more
definition of the same global name. One global name also couldn't say where each file's copy is: "rb" is `mode` (859c6c)
in the game and `aRb_0` (8e2220) in RenderWare.

`ready_object()` now gives every symbol of a COMDAT data section the object's own name, `__local_<file>_<name>`, as it
does for statics, and `try-func.py` records and checks them under that name. The 36 alias rows on main for such symbols
were renamed to it. Drafts in `balight.c` and `bavector.c` used 17 constants with no alias row; they now have rows, each
the label of the same value in the original function's asm.

`coff.Object.save()` now puts the new names where the declared string table ends, as RenderWare's `#pragma comment`
strings come after it (the static-globals symptom and #404): `bastream.c`, `bavector.c` and `bafsys.c` didn't link
otherwise.

`try-func.py --all` no longer counts drafts' references in its "goes to X, and to Y from another function" check.

**Learned:** a draft's constant with no alias row was never reported as undefined, as its object defined the global name
itself, in a section the script discards. Now it is, and the link names what's missing.

**Next:** #404's `static` globals should link now. Static functions still need `functions()` to take them.
