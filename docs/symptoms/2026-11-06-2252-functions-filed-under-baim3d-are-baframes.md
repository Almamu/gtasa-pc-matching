# Functions filed under baim3d.cpp are baframe's, with two labels swapped

Family: game

**Symptom:** `config/functions.csv` lists `RwFrameSetFreeListCreateParams` to `rwFrameInternalInit` (`7efed0`-`7f040f`)
under `RenderWare/src/pipe/p2/baim3d.cpp`, and the asm labels `7f0360` `_rwFrameInternalInit` and `7f0450` `__rwFrameInit`.
The SDK's `baframe.obj` (rwcore.lib) has them as its first ten functions, with the game's bytes: `7f0360` is
`_rwFrameInit` (decorated `__rwFrameInit`) and `7f0450` is `RwFrameInit` (`_RwFrameInit`), so the C name of the first
collides with the second's label.

**Try:** they're compiled in `src/RenderWare/src/baframe.c` (#360). The labels were renamed across `asm/` (`007f0360`,
`007f0410` `RwFrameCreate`, `007f0450`): `__rwFrameInit` at `7f0450` to `_RwFrameInit`, then `_rwFrameInternalInit` to
`__rwFrameInit`.
