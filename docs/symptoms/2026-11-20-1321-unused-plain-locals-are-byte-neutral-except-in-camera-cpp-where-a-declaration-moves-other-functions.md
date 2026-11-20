# Unused plain locals are byte-neutral, except in Camera.cpp, where a declaration moves other functions

Family: locals

**Symptom:** libGTASA's DWARF has a local our text lacks, with no location and its DIE after the parameters (so not a
function-local static,
[11-20-0715](2026-11-20-0715-a-no-location-dwarf-variable-listed-before-the-parameters-is-a-function-local-static-whose-scope-the-dwarf-cant-show.md)),
and unused in Android's text too. You want to know whether adding it can change anything.

**Try:** add it as a plain declaration at the DWARF's line and scope. nol (#3587) added 85 of them in 52 functions in
31 files (scalars, pointers, CVector/CVector2D/RwV3d, CColPoint, a pointer array) and got the same bytes everywhere
outside Camera.cpp: `CFireManager::Update`'s `CVector vecLocation;`, `CFileLoader::StartLoadClumpFile`'s
`RpClump *pClump;`, the four ClothesBuilder `uint32 format`s, the World.cpp sector-list scans' `pEntity`, `ObTest` and
`pFoundEntity`, and the rest.

In Camera.cpp some were neutral and some weren't, and the ones that weren't moved OTHER functions' bytes, later in the
file:

| added | in | what moved |
|-|-|-|
| `CVector debugSource, debugFront, debugUp` | Process_AttachedCam (512b10) | Process_DW_HeliChaseCam (51a740) swaps two loads, 4 bytes |
| `CVehicle *pVehicle` | IsTimeToExitThisDWCineyCamMode (517400) | Process_DW_BirdyCam (51b850), its static map |
| `CColPoint colPoint` | Process_1rstPersonPedOnPC (50eb70) | Process_DW_BirdyCam (51b850) |
| `CVector TestTarget, TempSource` | LookBehind (520690) | LookBehind's own commute order (+541, 2 bytes) and BirdyCam's static map |

In LookBehind, three floats (`scaleOfCollision`, `zColModSrc`, `zColModDst`) were neutral where the CVectors weren't.
The neutral Camera.cpp ones landed (`UpdateSoundDistances`' `TempVec`, `LookRight`'s `VehicleWidth`,
`CCamera::Process`'s `DebugFinal*`, `FudgedTargetCoors` and `TempDistanceVec`, BirdyCam's `pFoundEntity[2]`); the
others are noted on #3403 as cl needing ours. Why a declaration in one Camera.cpp function reaches another hasn't been
measured: 51a740 and 51b850 are two of its count-fragile functions
([Camera binds](2026-11-20-1317-under-the-real-precompiled-header-camera-cpp-is-the-binding-count-fragile-unit-and-a-header-move-it-reads-costs-about-57.md)),
but these declarations are inside function bodies, not ahead of the keys. So in Camera.cpp, run try-func on the whole
file after each added local, not just on the function.
