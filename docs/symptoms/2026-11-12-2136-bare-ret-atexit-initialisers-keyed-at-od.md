# An atexit-only initialiser whose atexit function is a bare `ret` gets its key from an `/Od` compile

Family: tools

**Symptom:** a `.text$yc` initialiser that is only `push offset nullsub_N; call _atexit; pop ecx; ret`, and its
`.text$yd` function a bare `ret` (13 pairs, `84c1a0`/`8562e0` to `855fc0`/`856c80`). Neither refers to data, so
`coff.Object.initialiser_keys` has no `_$E[global]` for them, and only the fragile `_$E<n>` named them. They come from a
global whose constructor is empty or constant and whose destructor is empty and inline: `CRGBA gColourTop;` (Main.cpp),
`CClouds::ms_colourTop`/`ms_colourBottom`, `CFont::Details`/`RenderState` (structs with `CRGBA` members),
`AEAmbienceTrackManager`, `AERadioTrackManager`, `AECutsceneTrackManager` and `userTracksStuff` (constant constructors,
which cl writes into the global's data instead of the initialiser: `AECutsceneTrackManager`'s -1 is in `.data`),
`CTaskComplexFollowPointRoute::ms_pointRoute`, and `g_surfaceInfos` with Android's empty `SurfaceInfos_c()` and
`~SurfaceInfos_c()` defined out of line in SurfaceTable.cpp (`/O2` inlines both, and nothing keeps their copies).
`gamma` (osw.cpp, PC only) needed an empty `~CGamma() {}`: nothing else gives the bare `ret`.

**Try:** the tools now compile such a file a second time at `/Od` (`build.keyed_object`, into `build/src-od`), where the
`atexit` function calls the destructor on the global, and take the key from there. The front end numbers `_$E<n>`, so the
numbers are the same at any `/O`: over the 288 files with initialiser rows, all 1766 names keyed at `/O2` have the same key
at `/O2` and `/Od`, and `/Od` keys exactly the 6 names `/O2` couldn't. Accept as usual:
`try-func.py src/Game/Core/Main.cpp 84e0f0 --symbol '_$E[?gColourTop@@3VCRGBA@@A]' --accept`, then `_$Ed[...]` at the
`ret`. Two such globals in one file are byte-identical, so take them in definition order (it is the address order). Each
new atexit global moves the file's function-static guards up by 3 (clouds.cpp's `$S13` became `$S19`): re-point their
`__local_` alias rows, which only `build.py --nonmatching` shows.
