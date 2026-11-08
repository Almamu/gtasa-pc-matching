# A NULL store before an if gives a case its own zero

Family: flow

**Symptom:** in a `CreateSubTask` switch whose result starts as `NULL`, the original's `TASK_FINISHED` case loads the ped,
does its own `xor eax, eax` before testing it, and ends the `if`'s body with an epilogue of its own, where ours jumps to the
switch's shared `xor eax, eax` and epilogue: 9 bytes short, with every later jump off by a few bytes. Seen in
`CTaskComplexStealCar::CreateSubTask` (`640f30`, #31), whose case is `if (pPed && !bInVehicle) pPed->SetUsesCollision(true);
pSubTask = NULL; break;` in Android.

**Try:** move the store above the test (`pSubTask = NULL; if (pPed && ...) ...; break;`). Without the store at all it was
closer but still shared the epilogue; with it first, it matched.
