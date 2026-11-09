# Two AssocGroupId enumerators flipped the fragile collide-response function

Family: tools

**Symptom:** after adding `ANIM_ATTACK_PYTHON = 11` and `ANIM_ATTACK_SPRAYCAN = 31` to `AnimManager.h`'s `AssocGroupId`
(in place or at the end), the full build ended in the 4 bytes at `4c27d4`
(`CEventHandler::ComputePotentialPedCollideResponse`), as in the earlier files on it. Enumerators count too, not only
declarations of functions and members.

**Try:** add Android's whole run from `ANIM_ATTACK_PYTHON` to `ANIM_ATTACK_SPRAYCAN` (21 enumerators, from
AnimManagerData.h): the build matched again. The quick test (the original exe over `build/gta_sa.exe`, then `try-func`
on `src/Game/EventHandler/EventHandler.cpp 4c2610`) said so in seconds (#215).
