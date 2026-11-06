# A static that only drafts call is dropped

Family: tools

**Symptom:** after putting `static` on an accepted function, `build.py` stops with a traceback ending in
`KeyError: '_countTexturesInDictionary'` in `ready_object`. The function's only caller is under `#ifdef NONMATCHING`, or in
`#if 0`, so in the matching build nothing calls it and `cl` drops the static: the object has no such symbol. Seen with
`countTexturesInDictionary`, `destroyTexture`, `WorldClose`, `HeapAllocFrom` and the three `PluginDefault` functions.

**Try:** give both the declaration and the definition `#ifdef NONMATCHING` / `static` / `#endif`, so it's external in the
matching build only, and take that away once the caller is accepted. The same goes for a draft that matching code refers
to: it stays external in the matching build, for the reference to reach the asm's label, as a `static` with no definition
doesn't compile. A caller in `#if 0` isn't there in `--nonmatching` either, so `HeapAllocFrom` stays external in both.
