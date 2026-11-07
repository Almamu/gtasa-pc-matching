# Without `<new>`, `new T[n]` calls plain `operator new`

Family: tools

**Symptom:** a function with `new T *[n]` or `delete[]` is accepted on its own, and then `try-func.py --all` fails it with
`??2@YAPAXI@Z goes to 821195, and to 82119a from another function`, or the non-matching link can't find `??2@YAPAXI@Z`. The binary has
separate `operator new` and `operator new[]`, at `_Znaj`, and `cl` only uses the array ones once they're declared.

**Try:** `#include <new>` in the source file, as in `src/Game/Effects/fxSystem.cpp`, and if the function's been accepted, change
its lines in `config/aliases/` to `??_U@YAPAXI@Z,_Znaj` and `??_V@YAXPAX@Z,_ZdaPv`.
