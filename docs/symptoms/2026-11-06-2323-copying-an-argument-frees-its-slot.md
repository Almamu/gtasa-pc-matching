# Copying an argument into a local frees its slot

Family: locals

**Symptom:** the original keeps a local in the stack slot of an argument it already has in a register (`lea eax, [esp + N]` of
the argument's own home, with no `push ecx`), where `cl` gives the local a slot of its own, so the frame is 4 bytes bigger
and every stack offset is off. This is the frame difference of `docs/symptoms/*keeps-locals-in-argument-slots*`, which said
nothing helps, and `cl` does the same for an argument that feeds an expression (`*keeps-a-local-in-an-argument-slot*`).

**Try:** rename the parameter and copy it at the top of the function: `RwStream *stream = streamArg;`. The copy makes no code,
the local takes the register, and the home is then free. A block around the local isn't needed, and a block without the copy
did nothing. `RwRasterLockPalette`, `RpLightStreamRead`, `RwCameraStreamRead`, `addNativeTextureSize`,
`_rwPluginRegistryReadDataChunks` (both arguments) and `RxPipelineInsertDebugNode` went from 20 to 72 bytes differing to
matching at once. It's a FAKEMATCH. It fixes the frame only: `RwCameraChunkInfoRead` and the other `ChunkInfoRead`s get their frame
and still save `esi` late, and writing them as one `return` puts the push on entry but moves the first failure's `pop`s
and `ret` to the end.
