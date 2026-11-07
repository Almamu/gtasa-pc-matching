# An uninitialised return local lives in a dead argument's slot

Family: game

**Symptom:** one path of `CTaskComplexMedicTreatInjuredPed::CreateDealWithNextAccidentTask` (`65a020`) ends in `call
CreateSubTask` and then `mov eax, dword ptr [esp + 0Ch]`, which is the function's first argument, so it drops the task it made and
returns `pMedicPed` as a `CTask *`. Android's source starts with `pReturnTask = NULL` and a comment saying NULL comes back.

**Try:** declare the local with no initial value, `CTask *pReturnTask;`, and assign it on the other paths only. `cl` gave the local
the slot of an argument that's no longer used, and the function matched at once. That read is the game's own bug, so keep it.
