# A sector clamp that calls floor twice

Family: calls

**Symptom:** each sector bound calls `floor` and `__ftol2`, tests the result against 0 or 119, and on one side calls
`floor` again on the same stored argument (`fst [esp+N]` before the first call, `fld [esp+N]` before the second), and
there may be bare `floor` calls whose result is popped with `fstp st(0)`. In streaming.cpp (`InstanceLoadedModels`
4084f0, `AddModelsToRequestList` 40d3f0) ours called `floor` once per bound and dropped the unused ones, as cl folds
identical calls when the clamp is written on a local.

**Try:** the macros, so the call is written twice: `nLeft = MAX((Int32)CMaths::Floor(MinX / 50.0f + 60.0f), 0);` and
`MIN(..., 119)`, as glass.cpp has them. The popped calls are Android's unused `nMiddleX = CMaths::Floor(posn.x / 50.0f +
60.0f)` and `nMiddleY`: keep them. Both functions matched. Without a call inside (`AddLodsToRequestList` 40c520,
`MAX((Int32)(MinX / 200.0f + 15.0f), 0)`), the same macros compile branch-free, as the original has them.
