# new char[] calls plain operator new

Family: calls

**Symptom:** the original calls `_Znwj` and `_ZdlPv` (plain `operator new` and `operator delete`) for what Android's source
writes as `new char[100]` and `delete[] buff`, in `CBugstarPC::ReadConfigData`, though this binary has `_Znaj` and `_ZdaPv`
elsewhere (`CIplStore::GetNewIplEntityIndexArray`, `sub_4049C0`).

**Try:** keep Android's `new char[100]` and `delete[]`. In a file that includes only `<stdio.h>`, `cl` compiled them to
`??2@YAPAXI@Z` and `??3@YAXPAX@Z`, which went to `_Znwj` and `_ZdlPv` and matched. Including `<new>` does turn
`new T[n]` into `operator new[]`: `CWeather::RenderRainStreaks` (#87) calls `_Znaj` for its `new RwInt32[32]`, and without
`<new>` its `??2@YAPAXI@Z` went to `_Znaj` while every other file's goes to `_Znwj`, which `try-func.py --all` reports
(`??2@YAPAXI@Z goes to 821195, and to 82119a from another function`). With `#include <new>` first it's `??_U@YAPAXI@Z`.
