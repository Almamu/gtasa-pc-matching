# A global array's definition emits its class's generated constructor

Family: classes

**Symptom:** a lone `mov eax, ecx / ret` (or a run of them) sits right before one of a file's functions, with no references,
and the file's object emits nothing there. `736830` before `CExplosion::ClearAllExplosions`, `460de0` before
`CRoadBlocks::RegisterScriptRoadBlock`, `6ffb30` before `CPointLights::Init`, `555db0` before `CRopes::Init`; Shadows.cpp
(`706c90`-`706cc0`) and specialfx.cpp (`720f20`-`720fa0`) have the same, four and three at a time.

**Try:** define the file's global arrays of classes with `CVector` members (or anything else with a constructor) where
Android does: `static CExplosion gaExplosion[16];`, `CScriptRoadBlock CRoadBlocks::aScriptRoadBlocks[16];`,
`CRegisteredPointLight CPointLights::aLights[32];`, `CRope CRopes::aRopes[8];`. cl writes the class's compiler-generated
constructor (`mov eax, ecx / ret`) just before the next function it compiles after the definition, one per array in
definition order, and constant-folds the initialisation itself (no `_$E` appears), so the asm's data stays what's linked. An
explicitly declared inline constructor (`C3dMarker() {}`) goes to the head run instead (symptom 0517). Defining a global
whose inline constructor calls a member defined in the file (`CAEAmbienceTrackManager AEAmbienceTrackManager;`, whose
constructor calls `Reset()`) folded the constructor away entirely: only the explicit `~CAEAmbienceTrackManager() {}` came
out (`4d6c90`), and the constructor's copy at `4d6c70` still has no emitter.
