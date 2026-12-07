# 2026-11-24: FAKEMATCH tags accepted as readable, Game/Core and the small folders (fma)

**Done.** The maintainer's 2026-11-24 ruling (step 1, see the RenderWare entry of the same morning) for
`src/Game/Core` and the folders with a few tags each (Maths, SaveLoad, ModelInfo, Event, Animation, Interiors,
Ragdoll, Objects, Effects), comments only.

Accepted (39 sites): Camera.cpp's early returns, written-out operator+= and SetCamDirectlyBehind, other object
expression, initialiser, written-out DEGTORAD, IsWeaponFlagSet calls (sa_modern#2625), local types, literals and the movie
tool's named strings (sa_modern#3818, sa_modern#2524, sa_modern#3324, sa_modern#2216, sa_modern#3901, gtasa-windows-matching#17); Fire.cpp's written-out dot product (sa_modern#3473);
Init_overlay.cpp's Int16 (sa_modern#3324); Physical.cpp's product orders (sa_modern#2504); Ropes.cpp's written-out DotProduct (sa_modern#454);
Stats.cpp's return (sa_modern#3818); Wanted.cpp's local (sa_modern#3489); World.cpp's early return, declaration place and the four DiCo
lines' second bracket pair (sa_modern#3818, sa_modern#2933, sa_modern#1766); Maths.h's
public table and MultNorm's bracket (sa_modern#2968, sa_modern#2818); ClumpModelInfo.cpp's bracket (sa_modern#628); VehicleModelInfo.cpp's two
ifs (sa_modern#2238); Events.cpp's ternary returns (sa_modern#3464); AnimBlendSequence's bitfield (sa_modern#3258); and plain locals or types in
Interior.cpp, InteriorGroup.cpp, BoneNode.cpp, BreakObject.cpp and fxEmitter.cpp (sa_modern#3489, sa_modern#2012, sa_modern#2387).

Kept (unreadable): Pad.cpp's unused local (sa_modern#2518); Physical.cpp's three unused locals (sa_modern#1153) and dead
`CVector(0.0f, 0.0f, 0.0f);` statement (sa_modern#2116); Ropes.cpp's two dead debug blocks (sa_modern#2739). Kept as inlines outside
their own header (the maintainer's second ruling of the day): GenericGameStorage's inline bodies in
GenericGameStorage.cpp and PCSave.cpp, and the header's note on them (sa_modern#3382).
