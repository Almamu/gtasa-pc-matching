# A static function that only a draft calls isn't compiled

Family: tools

**Symptom:** `try-func.py` says `_FrameSyncHierarchyRecurse isn't in src/RenderWare/src/basync.c`, although the function
is there and compiles to the SDK object's bytes. It's `static`, and its only caller besides itself, `_rwFrameSyncDirty`, is
in `#ifdef NONMATCHING`, so cl drops it from the matching build as unreferenced (#377).

**Try:** leave `static` to the draft build (`#ifdef NONMATCHING` `static` `#endif` before the definition) so the matching
build has it external, and mark it as a FAKEMATCH (#495). Or keep it a draft with its caller.
