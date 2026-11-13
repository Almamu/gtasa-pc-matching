# Freed symbols wrap mod 64: aim header removals at a window, not at "as many as possible"

Family: tools

**Symptom:** dropping invented inline getters from a widely included header to buy count room (symptom
2026-11-12-2353) can leave a count-fragile function with LESS room than before. Each in-class getter is exactly 3
symbols (11 dropped from AnimBlendAssociation.h moved PedGroup's single matching bucket by exactly 33). Dropping all 20
invented getters in Camera.cpp's headers (60 symbols, CAnimBlendAssociation's twelve, CAnimBlendStaticAssociation's
three, CWeaponInfo's GetCanAim/GetOnlyFreeAim/GetFirstPerson/GetHeavy, CPedIntelligence::GetEventGroup) is -60 = +4 mod
64, so Process_DW_CamManCam (51b120) went from 6 symbols of upward room to 2. Also, ProcessArrestCamOne (518500) follows
several literals, so its matching set doesn't move as one block: at 33 symbols fewer it matched at N = 0-14,16,21,59-64,
not the base set (0-45,47,52,59-64) shifted.

**Try:** sweep a reserve first: insert N copies of a getter with `nsweep.py --file <header> --before <line> --decl
'    bool zzG{k}() {{ return m_bRunning; }}' --n 0-21` (the doubled braces are format escapes). That gives the room for every
"keep N getters" choice in one run (two or three minutes for Camera.cpp). Pick N inside the window every unpadded count-fragile
function shares, then re-tune the pads (PedGroup, Init_overlay) with plain sweeps. Here keeping 9 of the 20 (33 symbols
freed) took Camera.cpp from 6 up / 5 down to 14 up / 3 down, CTrain::AddNearbyPedAsRandomPassenger (6f8170) from 1 / 61
to 34 / 28 and ComputePotentialPedCollideResponse (4c2610) from 11 / 43 to 44 / 10. The nine kept getters are a
reserve: each one dropped (Android's form at its call sites already matches) pays for three new symbols.
