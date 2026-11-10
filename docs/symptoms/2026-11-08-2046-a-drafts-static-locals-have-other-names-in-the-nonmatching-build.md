# A draft's static locals have other names in the non-matching build

Family: tools

**Symptom:** `build.py --nonmatching` stops at an undefined `__local_<file>_?$S3@?N@??Process_DW_PlaneCam3...` for a
function that's matching and whose `?$S1@?N@...` row is in `config/aliases/`, or at a draft's `?timeoutPlaneCam1@?BG@...`.
`cl` numbers the guard words of function statics (`$S1`, `$S2`...) across the whole file, so every draft above a
matching function with a guarded static shifts its name in the non-matching build (Camera.cpp, #26: PlaneSpotterCam,
PlaneCam1 and PlaneCam2's drafts made PlaneCam3's guard `$S4`).

**Try:** give the non-matching name its own row beside the matching one, and take the names from the object rather than
working them out: `llvm-objdump -t build/src-nonmatching/src_<unit>.ready.obj | grep __local_`. Statics the draft
initialises link silently to the draft's own copy without a row, so check every `__local_` and `__real@` it lists has
one, not just the ones the link reports.
