# The first game object has LOCALE.H's `__dummy`, so it was built with `char` unsigned

Family: tools

**Symptom:** `sub_403DE0` (403de0, in Building.cpp's run of copies, between `CEntity::SetUsesCollision` and
`CPools::GetBuildingPool`) is `mov eax, [unk_8e2b68] / ret`, and 8e2b68 holds `0xFF` just ahead of `__fltused` (9875h)
and `__ldused` (9873h). In LIBCMT.LIB, `charmax.obj`'s whole `.data` is that `ff000000` (`__charmax`), and `fpinit.obj`'s
starts with `__fltused` and `__ldused`. VC7's LOCALE.H has, under `#ifdef _CHAR_UNSIGNED` (which `/J` defines),
`extern int _charmax; extern __inline int __dummy() { return _charmax; }`, and cl 13 emits it in every C++ file that
includes LOCALE.H at `/J`, used or not (`___dummy`, as it's `extern "C"`). With `#include <locale.h>` added to Building.cpp,
`try-func.py src/Game/Buildings/Building.cpp 403de0 --symbol ___dummy --flags /J` matches; without `/J` it isn't emitted.

**Try:** nothing in the source, as the build can't set flags per file. `try-func.py --all --flags /J` (2026-11-12) failed
11 functions, all RenderWare's (batextur.c, osintf.c, rwstring.c, which VC6 builds without it), and no game function,
so `/J` for every game file breaks no match. skeleton.cpp's `RwChar` widened with `movzx` (FAKEMATCH #859) is the other sign of
it. Whether the game was built that way is for the maintainer to decide; LOCALE.H comes in through XLOCINFO.H too, so any
file using the C++ library's headers would emit it.

**Since (uj1):** the game builds with `/J` (tools/build.py's `GAME_FLAGS`), Building.cpp includes `<locale.h>`, and 403de0
matches as `___dummy`. With it skeleton.cpp's two casts (#859) and 26 other functions' unsigned casts and locals came out as
Android has them (docs/journal/2026-11-12-2345-*).
