# Functions filed under RenderWare/Unknown are rpanisot's and baclump's

Family: game

**Symptom:** `config/functions.csv` lists the 15 functions from `748f20` to `7491bf` under `RenderWare/Unknown`. Extracted
with `arx.py` and disassembled with relocations, the SDK's objects have every one of them with the game's bytes:
`748f20`-`7490ff` are the twelve functions of `rpanisot.lib`'s only object, `rpanisot.obj` (`c:/daily/rwsdk/plugin/anisot/rpanisot.c`,
in its order), and `749120`-`7491bf` are `_rpReadAtomicRights`, `_rpWriteAtomicRights` and `_rpSizeAtomicRights` of
`rpworld.lib`'s `baclump.obj`, right before `AtomicDefaultRenderCallBack` (`7491c0`, filed under `baclump.cpp`). The
plugin's bss is in the game's order too: `anisotModule` at `c92470` (the asm's `unk_c9246c + 4`), `anisotTextureOffset` at
`c92478`, `anisotTextureStreamOffset` at `c9247c`. baclump's statics `lastSeenExtraData` and `lastSeenRightsPluginId` are
the labels `atomicRightsValue` (`c92480`) and `atomicRightsPlugin` (`c924a8`), 0x28 apart as in the object's `.bss`.

**Try:** they're compiled in `src/RenderWare/plugin/anisot/rpanisot.c` and `src/RenderWare/world/baclump.c` (#336). Their rows
in `functions.csv` could move to `RenderWare/plugin/anisot/rpanisot.cpp` and `RenderWare/world/baclump.cpp`.
