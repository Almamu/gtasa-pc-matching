# 2026-11-24: yc, event.cpp makes the game's precompiled header (`/Yc`), its `.bss` from source (#3736)

**Job:** the maintainer's decision of 2026-11-24: src/Game/win/event.cpp is the game's "Create Precompiled Header"
unit (`/Yc`), in place of build.py's synthetic one. One project-wide setting, as a VS precompiled-header project has
exactly one create file; not a per-file flag. Then event.cpp's `.bss` from source, as fin measured (journal
2026-11-24-0530-fin-*, branch `fin-event-yc`).

**Done:**
- *build.py.* `PCH_CREATOR` is event.cpp. Its compile gets `/FI` of the header, `/Yc` with no name and
  `/Fpcreated.pch` in the folder cl runs in, through the `#pragma hdrstop` that is its first line; `compile_source`
  moves the `.pch` into build/pch (`install_pch`). When a `/Yu` unit needs a header that isn't made yet, `pch_flags`
  makes it by compiling event.cpp with the same flags (`make_pch`) and puts that object in the compile cache, so the
  build's event.obj is the compile that made the header. `PCH_UNIT` stays for the C header (a C file can't use C++'s;
  the header text is all `#ifdef __cplusplus`) and for bss-order.py; C's cache keys are what they were.
- *Cache key.* `pch_digest(".cpp")` is the header's text, what its includes reach, and event.cpp up to and including
  its `#pragma hdrstop` line (and what that part includes). build.py exits if event.cpp has no `#pragma hdrstop`.
  event.obj's own key has all of event.cpp, as every object's has.
- *src.* event.cpp starts with `#pragma hdrstop` and a comment; Android's `RwInt32 LastFiveKeyPresses[5]`
  (event.cpp:6) after the includes. asm/'s bss/00c8cdbc file, its config/link.txt line and event.csv's six `__local_`
  aliases are gone; config/data has a c8cdb8 row of 48 bytes (`?LastFiveKeyPresses@@3PAHA`, the whole of event.obj's
  `.bss`); WeaponInfo.cpp's room is 9488.
- *ide/.* gen-ide.py gives `src\Game\win\event.cpp` "Create Precompiled Header" (`UsePrecompiledHeader="1"`, no
  through-name, `$(IntDir)/gtasa.pch`) in vs2002's game.vcproj; ide/vs2002/precompiled.cpp is gone, precompiled_c.c
  stays the C header's. The NMake projects run build.py and follow it. ide/README.md says so.
- *bss-order.py* compiles event.cpp `/Yc` too, as the build does.
- Docs: docs/decompiling.md#linking-with-link-70, docs/data-left.md's two rows, ROADMAP.md's plan step 1.

**Learned:**
- *The header doesn't depend on what follows the pragma.* A `.pch` made from a unit with another body after
  `#pragma hdrstop` gives PedGroup.cpp, entryexits.cpp, ColStore.cpp, Camera.cpp, Clock.cpp, osw.cpp and Stats.cpp
  the build's sections, relocations and symbols. So the C++ header's key only needs event.cpp's text up to the pragma,
  and editing the rest of event.cpp recompiles event.cpp only. The `.pch` files themselves can't be compared: two
  compiles of the same text differ in most of their bytes.
- *event.obj's `.bss`* (bss-order.py): LastFiveKeyPresses, GA, MIN, 1_50, 100_3_6, GV, G_fGravity, the original's.
- *Under LINK* (`link7.py --emulate-order --emulate-copies --compare`): `.bss` 240 of 240 objects laid out as the
  original's, none displaced; the one drift point is MD5Init's first row; `.rdata` and `.data` 100% in place.
- `/Yc` opens the forced include, so bss-order.py needs its `/FI` path absolute there (under `/Yu` cl never opens it).

**Count windows** (count-windows.py, -8..+8, against origin/main's build in the same worktree, then this tree):
all 19 count-fragile functions match at 0, and every window is origin/main's (e5dd74bf3): Camera.cpp's 51a740 -6 +6,
Init_overlay.cpp's 5bd830 -0 +8, PedGroup.cpp's 5f8180 -1 +4, ControllerConfig.cpp's 52fe10 -1 +1, Stats.cpp's 55a780
-0 +1, StencilShadows.cpp's 710d50 -8 +4, the others -8 +8. Nothing was paid: the precompiled header is the same, so no
unit's symbol numbers move, and event.cpp isn't count-fragile.

**Next:** the plan's other steps before LINK replaces ld (the function order, the two copies, LIBCMT's 2 bytes).

**Gates:** see the pull request.
