# new char[] calls plain operator new

Family: calls

**Symptom:** the original calls `_Znwj` and `_ZdlPv` (plain `operator new` and `operator delete`) for what Android's source
writes as `new char[100]` and `delete[] buff`, in `CBugstarPC::ReadConfigData`, though this binary has `_Znaj` and `_ZdaPv`
elsewhere (`CIplStore::GetNewIplEntityIndexArray`, `sub_4049C0`).

**Try:** keep Android's `new char[100]` and `delete[]`. In a file that includes only `<stdio.h>`, `cl` compiled them to
`??2@YAPAXI@Z` and `??3@YAXPAX@Z`, which went to `_Znwj` and `_ZdlPv` and matched. Whether including `<new>` would turn them
into `operator new[]` and `operator delete[]` is untested.
