# Recording a CPool constructor copy can rewrite a file's operator new alias

Family: tools

**Symptom:** after `try-func.py --equivalent` took `CPool<ColDef>`'s constructor (410f80) in ColStore.cpp, `build.py`
stopped matching by one byte, in `CColStore::Initialise`'s call to `new`. The record had changed the file's
`??2@YAPAXI@Z,_Znwj` alias row to `_Znaj`, as the pool constructor's copy calls the label `_Znaj` for the same decorated
`operator new` that Initialise's `new CQuadTreeNode` reaches as `_Znwj`. One alias per name and file can't hold both.

**Try:** leave such a copy unrecorded (it stays in asm) and put the alias row back; check `git diff config/aliases` after
every `--accept` or `--equivalent` for a changed row, not only added ones. In stuntjump.cpp the same constructor's array
`new` decorates as `??_U@YAPAXI@Z`, which had no row yet, so recording it there was harmless.

**Fixed:** `try-func.py` no longer changes a row: when a function's reference goes somewhere else than its file's row
says, it records nothing and prints `REFUSED`, with the row, both addresses and, for `??2@YAPAXI@Z` and `??3@YAXPAX@Z`,
that an array `new` or `delete[]` needs `#include <new>` (the cause, in `2026-11-09-1527-array-new-needs-new-header.md`).
With no row in the file, it warns that the other files have the name at another address.
