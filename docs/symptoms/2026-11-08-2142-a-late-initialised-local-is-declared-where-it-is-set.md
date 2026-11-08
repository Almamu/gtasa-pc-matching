# A local initialised after a call is declared there

Family: locals

**Symptom:** the original stores a float local's initial value (`mov [esp+N], 461C4000h`, 10000.0f) after the first
call rather than in the prologue's block with the other initialisers, and the other locals' stack slots move with it.

**Try:** declare the local where it's first needed (`float BestDist = 10000.0f;` just before the loop) instead of with
the declarations at the top, as Android has it. Fixed `CWeapon::DoDriveByAutoAiming` (73d720) and the slots of
`DoDoomAiming` (73cdc0), #39.
