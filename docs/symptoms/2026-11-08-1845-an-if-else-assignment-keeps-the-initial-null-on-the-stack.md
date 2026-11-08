# An if/else assignment keeps the initial NULL on the stack

Family: locals

**Symptom:** a pointer initialised to `NULL` is stored to the stack and reloaded (`mov eax, [esp + 1ch]`) where you'd
expect a `xor`, and another value of the block, here `&CWorld::Players[OtherPlayer]`, sits in a callee-saved register
that yours spills, as in `CPlayerInfo::Process`'s two-player block (`5708b1` to `57096e`).

**Try:** assign each variable in its own arm instead of assigning one and moving it: `if (pVehicle->pDriver == pOtherPed)
pDriver = pVehicle; else pPassenger = pVehicle;`, not Android's `pPassenger = pVehicle; if (...) { pDriver = pPassenger;
pPassenger = NULL; }`. That fixed the whole block's registers.
