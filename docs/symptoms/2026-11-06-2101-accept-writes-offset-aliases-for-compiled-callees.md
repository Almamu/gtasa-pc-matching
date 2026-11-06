# Accepting writes offset aliases for callees that are compiled

Family: tools

**Symptom:** after a `build.py --link-only` that ended in `matches`, accepting `bacamera.c`'s functions (#359) one after
another wrote rows like `__rwPluginRegistryDeInitObject,loc_80868a + 182` and
`__rwObjectHasFrameReleaseFrame,__rwObjectHasFrameSetFrame + 80` to `config/aliases/`, for functions `batkreg.c` and
`batypehf.c` already compile under those names, and `_CameraUpdateZShiftScale,_loc_7ee1f8 + 8` for a function of the same
file accepted just before. The next link failed with `undefined reference to 'loc_80868a + 182'` and
`undefined symbol '_loc_7ee1f8'`. The listing had shown them the same way (`-> 808740 loc_80868a + 182`).

**Try:** delete the rows: a callee that's compiled, here or in another file, needs no alias. `build.py --link-only` then
matched.
