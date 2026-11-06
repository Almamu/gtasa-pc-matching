# PC's world objects keep a frame count of their own

Family: game

**Symptom:** a `baworobj.c` function from Android's source touches offsets Android's structures don't have: `WorldObjectOpen`
clears a third word of the module's globals (`[RwEngineInstance + offset + 8]`, `RwEngineRegisterPlugin`'s size is 12), and
`WorldInitClumpExt` and `RpWorldAddClump` copy it into a second word of the clump's extension (`RpClumpRegisterPlugin`'s
size is 8). `RwCameraForAllClumpsInFrustum` steps that word and compares the clump's copy with it, rather than
`RWSRCGLOBAL(renderFrame)` and `camera->renderFrame`, and doesn't check the camera's in a world.

**Try:** give `rpWorldObjGlobals` and `RpWorldClumpExt` a placeholder member each (`unk8`, `unk4`, #344). PC's file also
has a `RwCameraForAllAtomicsInFrustum` Android hasn't (the same loop, keeping the count in `atomic->renderFrame`), registers
the material's rights in `_rpWorldObjRegisterExtensions`, calls `stdFunc[rwSTANDARDHINTRENDERF2B]` at the end of
`WorldSyncCamera` (loaded into a local at its start), has no `noCollAtomicsInWorldSector` list (so
`RpWorldSectorForAllAtomics` is `RpWorldSectorForAllCollisionAtomics`), doesn't check the clump in `RpWorldAddClump`, and
doesn't free the sector list in `RpWorldRemoveCamera`. The SDK's own `baworobj.obj` has every one of these, with the
game's bytes.
