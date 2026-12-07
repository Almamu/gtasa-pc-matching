# FAKEMATCH cleanup, fmA list from the bottom (fmc)

Worked `cleanup` FAKEMATCH issues on game code from the bottom of the list up, a cheap check (Android's form on current
main) for each, then a few minutes of variants on the close ones.

- Closed: sa_modern#534 (FindOrientationForTrafficLightType: Android's one expression in brackets round the whole product), sa_modern#721
  (LoadAdhesiveLimits no longer needs the empty CSurfaceData subclass; 21 alias files follow the global's decorated name),
  sa_modern#751 (TaskSeekEntity's class constants where Android defines them; symptom 2026-11-12-1411).
- Partly: sa_modern#616 (PedIsAcceptableInCurrentZone as Android), sa_modern#729 (PointGunAtPosition and PitchForSlope through
  `GetMatrix()`, brief sa_modern#1817's lever), sa_modern#786 (GetComponentWorldPosition as Android in boat and bike), sa_modern#836 (vx/vy go with
  sa_modern#1988's bracketed DotProduct; infoPos goes as `m_pInteriorInfo->pos - GetPosition()`), sa_modern#871 (rear rotor step local),
  sa_modern#877 (CBoat's drag through GAME_AIR_RESISTANCE_MASS, as the other vehicle files).
- sa_modern#410 and sa_modern#687's shininess were done the same way by fma in sa_modern#1990, so they're dropped here.
- Leads left in issue comments: sa_modern#973 (Red, Green, Blue declaration order matches GetLightingFromCol now, but moves
  ApplySoftCollision by 2 bytes); sa_modern#917 (a create flag gets the branches, 18 bytes off in the x87 schedule above).
- The float-local-for-a-clamp family (sa_modern#616 UpdatePercentages, sa_modern#695, sa_modern#871 GenerateHeli) still resists every MAX/Min form.
