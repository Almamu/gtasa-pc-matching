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
