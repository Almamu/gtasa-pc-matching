# Including <new> gets operator new[]

Family: calls

**Symptom:** the original's `new T[n]` calls `_Znaj` and its `delete[]` calls `_ZdaPv` (`CAESoundManager::Initialise`, all
three of its `new[]`s, one for a class with a constructor). Compiled without `<new>`, cl calls `??2@YAPAXI@Z` and
`??3@YAXPAX@Z`, the same names as plain `new` and `delete`. These are aliased to `_Znwj` and `_ZdlPv` in other files, so
accepting the function aliased `??2` to `_Znaj` as well, and the build stopped matching.

**Try:** `#include <new>`. cl then calls `??_U@YAPAXI@Z` and `??_V@YAXPAX@Z`, which go to `_Znaj` and `_ZdaPv`, and nothing
clashes. This answers the open question in `2026-11-06-1444-new-char-array-calls-plain-operator-new.md`: where the original
calls `_Znaj`, include `<new>`, and where it calls `_Znwj`, leave it out.
