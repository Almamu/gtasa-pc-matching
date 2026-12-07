# 2026-11-24: FAKEMATCH tags accepted as readable, Game/Task and Game/Peds (fma)

**Done.** The maintainer's 2026-11-24 ruling (step 1, see the RenderWare entry of the same morning) for `src/Game/Task`
and `src/Game/Peds`, comments only.

Accepted (30 sites): TaskAttack.cpp's brackets (sa_modern#2055), static square (gtasa-windows-matching#17), hoisted currentCombo and doubled reset
(sa_modern#3008) and written-out GetRandomTrueFalse (sa_modern#3473); TaskBasic.cpp's operator- (sa_modern#3473); TaskCar.cpp's else (sa_modern#983);
TaskCollisionResponse.cpp's missing locals (sa_modern#3818) and written-out cases (sa_modern#3675); TaskGoTo.cpp's reference local
(sa_modern#2264); the IsWeaponFlagSet tests (sa_modern#2625); TaskPlayer.cpp's members for getters (sa_modern#2193, sa_modern#3818) and overwritten store
(sa_modern#3759); Ped.cpp's and PedGroup.cpp's forms (sa_modern#3818), PedGeometryAnalyser.cpp's locals (sa_modern#2151, sa_modern#2387), PedGroup.cpp's
written-out loop and PedIK.cpp's locals (sa_modern#3489), pEntity's scope (sa_modern#1067) and the written-out Magnitude (sa_modern#4006).

Kept (unreadable): TaskAttack.cpp's goto (gtasa-windows-matching#5); Ped.cpp's always-true tests (gtasa-windows-matching#2); PedFight.cpp's pad (sa_modern#2518);
PedIntelligence.cpp's dead pEntity store (sa_modern#1067) and nested do-while(0)s (gtasa-windows-matching#4); PlayerPed.cpp's always-true tests
(sa_modern#2356, sa_modern#1208).
