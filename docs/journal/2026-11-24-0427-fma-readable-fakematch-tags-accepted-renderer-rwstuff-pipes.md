# 2026-11-24: FAKEMATCH tags accepted as readable, Game/Renderer, RwStuff and Pipes (fma)

**Done.** The maintainer's 2026-11-24 ruling (step 1, see the RenderWare entry of the same morning) for
`src/Game/Renderer`, `src/Game/RwStuff` and `src/Game/Pipes`, comments only.

Accepted (19 sites): plain locals (Coronas.cpp, font.cpp sa_modern#2397; fluff.cpp, VisibilityPlugins.cpp sa_modern#3489;
CustomCarEnvMapPipeline.cpp sa_modern#2387), single brackets (Shadows.cpp sa_modern#3818 and sa_modern#2735, specialfx.cpp sa_modern#2206, worldscan.cpp
sa_modern#2749, PC_GrassRenderer.cpp sa_modern#3136), Shadows.cpp's functional cast and declaration place (sa_modern#2834), occlusion.cpp's three
if-arms (sa_modern#2244), d3d9raster.c's RwInt16 cast (sa_modern#2670), `== true` (sa_modern#1691) and the second copy of a write after an early
return (sa_modern#2390).

Kept (unreadable): CustomRoadsignMgr.cpp's 39 dummy floats (sa_modern#2671); Shadows.cpp's nest of four redundant bracket
pairs in the plane-z loop (sa_modern#2735: a bracket pad, not a bracket a person would write); skidmarks.cpp's dead block
(sa_modern#2732); d3d9raster.c's volatile read and goto (sa_modern#2726) and debug-flag join (sa_modern#2670). Kept as inlines outside their
own header, under the maintainer's second ruling of the day ("inlines outside of their own .h are most likely wrong
and will impact counts in the normal build"): GetViewMatrix's bodies in Sprite.cpp and occlusion.cpp (sa_modern#3962),
RemoveTxd/RequestTxd (sa_modern#3258) and rwD3D9RasterGetTopRaster (gtasa-windows-matching#13).
