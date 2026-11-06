# PC's native geometry streaming is native.c, not babinwor.c

Family: game

**Symptom:** `config/functions.csv` lists `rpGeometryNativeWrite`/`Read`/`Size` and `rpWorldSectorNativeWrite`/`Read`/`Size`
(`7637f0`..`764650`) under `RenderWare/world/babinwor.cpp`, after `_rpBinaryWorldClose` and `_rpBinaryWorldOpen`.
Android's versions are in `world/pipe/p2/mbr/native.cpp`, and are its OpenGL driver's.

**Try:** the SDK's `rpworld.lib` has them in their own object, `native.obj` (`C:/daily/rwsdk/world/pipe/p2/d3d9/native.c`),
with the game's bytes for all six, and `babinwor.obj` ends with `_rpBinaryWorldClose` and `_rpBinaryWorldOpen`. They went
to `src/RenderWare/world/pipe/p2/mbr/native.c`, next to `wrldpipe.c` (#421), with their bodies from the asm: they stream
the D3D9 instance data (`RxD3D9ResEntryHeader`, its vertex and index buffers, and the vertex declaration) through the
buffers' COM interfaces, which `d3d9.h` declares and which isn't on the include path, so the file declares what it calls (#348).
