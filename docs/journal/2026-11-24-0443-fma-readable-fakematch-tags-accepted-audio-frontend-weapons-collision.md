# 2026-11-24: FAKEMATCH tags accepted as readable, Game/Audio, FrontEnd, Weapons and Collision (fma)

**Done.** The maintainer's 2026-11-24 ruling (step 1, see the RenderWare entry of the same morning) for
`src/Game/Audio`, `src/Game/FrontEnd`, `src/Game/Weapons` and `src/Game/Collision`, comments only. With this the step
is done for every folder.

Accepted (32 sites): plain locals and statement orders (sa_modern#3489, sa_modern#2335, sa_modern#2011, sa_modern#2808, sa_modern#2443), a plain location-backed
dead store (sa_modern#3547), SetSoundReference and Min calls (sa_modern#3473), single brackets and bracketed casts (sa_modern#2340, sa_modern#2302's
Apache line, sa_modern#2329, gtasa-windows-matching#14, sa_modern#2197/#1766, sa_modern#2344), a separate assignment, an if/else and an omitted unused local
(sa_modern#3818), do-whiles (gtasa-windows-matching#14), Radar.cpp's folded constants and declaration scope
(sa_modern#2504, sa_modern#2503), hud.cpp's store in each arm (sa_modern#2197), vecTestPos's plain copy (gtasa-windows-matching#10), a written-out Magnitude (sa_modern#1164)
and TempColModels.h's `__declspec(align(4))` (sa_modern#3377).

Kept (unreadable): AEPCBankLoader.cpp's dead block and dead store (gtasa-windows-matching#7); AEVehicleAudioEntity.cpp's seven-deep
bracket nest (sa_modern#2302); PrintMap's probe call (gtasa-windows-matching#14); ProjectileInfo.cpp's `if (1)` (gtasa-windows-matching#10); Collision.cpp's dead blocks
(gtasa-windows-matching#6); Frontend.cpp's GetSlot body, an inline outside its own header (sa_modern#3382).

**Next.** The issues: closed where every site is accepted, bodies cut to the kept sites otherwise.
