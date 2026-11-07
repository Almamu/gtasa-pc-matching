# A new[] that the original sends to `_Znaj` needs `<new>`

Family: calls

**Symptom:** the original calls `_Znaj` and `_ZdaPv` (`operator new[]` and `delete[]`) for `new int32[64]` and `delete[]`, as in
`CColAccel::startCache` and `endCache` (#213), and `cl` calls `??2@YAPAXI@Z` and `??3@YAXPAX@Z`, the scalar ones. Accepting it
then writes `??2@YAPAXI@Z,_Znaj` and `??3@YAXPAX@Z,_ZdaPv` to `config/aliases/`, which clash with the other files' `_Znwj`
and `_ZdlPv`: `try-func.py --all` fails on the function and the non-matching link loses `??2@YAPAXI@Z` elsewhere
(`stuntjump.cpp`).

**Try:** `#include <new>` in the file. `cl` then calls `??_U@YAPAXI@Z` and `??_V@YAXPAX@Z`, which go to `_Znaj` and `_ZdaPv`,
and both functions matched. Delete the clashing rows by hand. The files whose original calls `_Znwj` for a `new[]` (see
[new-array-of-pod-calls-scalar-new](2026-11-06-1449-new-array-of-pod-calls-scalar-new.md)) mustn't include it.
