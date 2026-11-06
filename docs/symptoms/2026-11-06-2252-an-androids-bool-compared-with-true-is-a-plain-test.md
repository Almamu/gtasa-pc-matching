# Android's bool compared with true is a plain test here

Family: flow

**Symptom:** `CCutsceneMgr::DeleteCutsceneData` (`4d5ed0`, #105) differs at `cmp al, 1 / jne`, where the original has
`test al, al / je`. Android's source has `if (bEverythingRemoved == true)` on a `static bool`.

**Try:** `if (bEverythingRemoved)`, which matched, as did `RemoveEverythingBecauseCutsceneDoesntFitInMemory`'s test of it
written the same way. `cl` keeps the comparison with 1 for a `bool`, so Android's `== true` doesn't carry over here.
`*a-failure-return-at-the-end*` has the same for an `int` compared with `TRUE` in RenderWare.
