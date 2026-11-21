# protCheck.cpp's header constants come out in the original's order only without the precompiled header

Family: data

**Symptom:**
- **The original's layout.** protCheck.cpp's `.bss` in the original (c8cdbc-c8cf68) has its six Camera.h and
  handlingMgr.h constants ahead of `trapDisplay` and `triggerDisplay`, in this order:
  `GAME_ACCELERATION_CONST` (c8cdcc), `MIN_HORIZONTAL_ACCEL`, `HEADER_CONST_1_50`, `HEADER_CONST_100_3_6`,
  `GAME_VELOCITY_CONST`, `G_fGravity` (c8cde0).
- **Under the precompiled header**, as build.py compiles it, bss-order.py gives the usual order: the arrays first, then
  `MIN_HORIZONTAL_ACCEL`, `HEADER_CONST_1_50`, `HEADER_CONST_100_3_6`, `GAME_ACCELERATION_CONST`, `G_fGravity`,
  `GAME_VELOCITY_CONST`.
- **Without it** (`bss-order.py --no-pch`), the six come out exactly in the original's order, still after the arrays.
- **Elsewhere:** cover.cpp's constants come out in the original's order only with the precompiled header.

**Try:** take protCheck.cpp (the SecuROM display file) as a lead that the original compiled it without the precompiled
header. A per-file flag isn't the fix (no per-file flags), and where the arrays and the 0x10 bytes at c8cdbc go is
still open. Libgtasa's unit also defines Android's 32 `g_protCheck_*` dwords, the 0x80 bytes after `triggerDisplay`.
Also, `bss-order.py` on a C file of src/Game (d3d9raster.c) fails with C1853 under the precompiled header, as the
header is C++; `--no-pch` works, and is how the build compiles C files.
