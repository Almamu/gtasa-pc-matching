# PC's rpmatfx differs from Android's in four places

Family: game

**Symptom:** functions of `rpmatfx.c` written as Android has them come out with a test or a case too few, or return the
wrong register: `MatFXMaterialDataClean` ends in `mov eax, ebp` (its argument) where Android returns NULL,
`RpMatFXMaterialSetEffects`'s jump table has six cases, not five, `RpMatFXMaterialSetupEnvMap` and
`RpMatFXMaterialSetupDualTexture` test `material` after their first inlined setter, and `RpMatFXMaterialSetBumpMapTexture`
tests the bump texture's width before the material's texture. The SDK's `rpmatfx.obj` (48 build 9044) has the game's
bytes for all of them (#382).

**Try:** what the game does: `return materialData;`; a `case rpMATFXEFFECTDUALUVTRANSFORM:` that sets the second pass to
`rpMATFXEFFECTUVTRANSFORM`, the third to `rpMATFXEFFECTDUAL` and the dual blend modes to `rwBLENDSRCALPHA` /
`rwBLENDINVSRCALPHA`; `if (!RpMatFXMaterialSet...(...)) return NULL;` around each setter of the `Setup` functions (as
`RpMatFXMaterialSetupBumpMap` already is on Android); and `dummyTextures` worked out before `RpMaterialGetTexture`, tested
as `if (!dummyTextures && baseTexture)`. `RpMatFXMaterialSetBumpMapTexture` then matched once its reference was added
through the field just stored, `RwTextureAddRef(bumpMapData->bumpTexture)`, which moves the raster's load after the
`refCount` store.
