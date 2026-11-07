# RenderWare's compiler adds a plugin extension's offset once

Family: locals

**Symptom:** a small RenderWare function that reaches a plugin's extension, `(RpWorldLightExt *)((RwUInt8 *)light +
lightExtOffset)`, compiles to `mov dword ptr [ecx + eax], 0` and `[ecx + eax + 4]`, where the game has `add ecx, eax`
once and then `[ecx]` and `[ecx + 4]`. The game's bytes are the SDK's own `baworobj.obj` (48 build 9044):
`WorldInitCameraExt`, `WorldInitAtomicExt`, `WorldInitClumpExt`, `WorldInitLightExt`, `RpWorldRemoveCamera` and
`WorldCameraBeginUpdate`/`EndUpdate` (#344).

**Try:** nothing found: putting the offset first in the macro (`lightExtOffset + (RwUInt8 *)light`) changed nothing, so
they're drafts. The same functions match wherever the extension's address is needed across a call or a loop
(`WorldDeInitAtomicExt`, `RpWorldAddAtomic`), as `cl` keeps the sum in a register there too.

**Also:** where the extension is cleared whole, a `memset` of its size gets the original's shape. `SkinAtomicConstructor`
in `rpskin.c` (#350) is `add ecx, eax` then `mov dword ptr [ecx], 0` in the game and the SDK's `rpskin.obj`; Android's
`atomicData->hierarchy = NULL` gave `[ecx + eax]`, and `memset(atomicData, 0, sizeof(SkinAtomicData))` matched. A
decompiler shows a 4-byte `memset` as the assignment, but that isn't proof, so it's a FAKEMATCH (#529). Worth trying on the
`baworobj.c` constructors.
