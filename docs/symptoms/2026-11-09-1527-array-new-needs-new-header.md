# An array `new` decorates as `??2` unless `<new>` is included

Family: tools

**Symptom:** a template copy (here `CPool<ColDef>`'s constructor, 410f80) calls `_Znaj` in the original, but recording it
rewrites the file's `??2@YAPAXI@Z,_Znwj` alias row to `_Znaj`, breaking another function's plain `new`.

**Cause:** with no `operator new[]` declared, cl 13.00 compiles `new uint8[n]` as a call to `??2@YAPAXI@Z`, the same
symbol a scalar `new` uses. Once `<new>` is included, the same source calls `??_U@YAPAXI@Z`.

**Fix:** `#include <new>` in the file (stuntjump.cpp and ColStore.cpp do), then record the copy: it adds a
`??_U@YAPAXI@Z,_Znaj` row and leaves `??2` alone. Check `git diff config/aliases` afterwards.

`try-func.py` now refuses to record such a copy while the row is `_Znwj`, and says to include `<new>`, rather than
rewriting the row.
