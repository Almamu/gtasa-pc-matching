# A pointer the original reloads from a parameter's slot on one path is an uninitialised local

Family: locals

**Symptom:** a loop variable lives in the register that held a parameter earlier, and on the path where the loop runs zero
times the original reloads the parameter from its stack slot into that register (`loc_60e76d: mov ebp, [esp + 60h]`), so
code after the loop gets the parameter. Android's `CPed *pPed = NULL;` gives an `xor` and other registers everywhere after.
Seen in `CPlayerPed::FindNextWeaponLockOnTarget` (`60e530`), whose object and vehicle loops pass the ped loop's `pPed` to
`TargetWeaponRangeMultiplier`.

**Try:** declare the local without an initialiser (`CPed *pPed;`). cl then shares the parameter's register with it and the
function matched; the extra `xor` and the 0x15-byte shift went.
