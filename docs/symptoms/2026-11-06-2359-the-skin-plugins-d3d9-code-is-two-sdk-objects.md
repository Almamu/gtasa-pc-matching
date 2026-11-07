# The skin plugin's D3D9 code is two SDK objects

Family: game

**Symptom:** `config/functions.csv` files `rpSkinInitialize` to `rpSkinPipelinesAttach` (`7c8740`-`7c89bf`) under
`RenderWare/plugin/skin2/mbr/skinmbr.cpp`, and the functions around them (`rpSkinPipelinesDestroy` `7c86f0`,
`BonesUsedSort` `7c8720`, `rwD3D9SkinNeedsAManagedVertexBuffer` `7c89c0`, `rwD3D9SkinUseVertexShader` `7c8a00`) under
`RenderWare/driver/d3d9`. Android's `mbr/skinmbr.cpp` and `skinmbrmatfx.cpp` are its OpenGL driver's.

**Try:** `rpskin.lib` has them in two objects, both with the game's bytes: `skind3d9.obj`
(`c:/daily/rwsdk/plugin/skin2/d3d9/`, which defines `_rpSkinGlobals`: `_rpSkinPipelinesDestroy`, `BonesUsedSort`,
`_rpSkinInitialize`, `_rpSkinDeinitialize`, `_rpSkinGeometryNativeSize`/`Write`/`Read`) and `skind3d9plain.obj`
(`_rpSkinPipelinesCreate`, `_rpSkinPipelinesAttach`, `_rwD3D9SkinNeedsAManagedVertexBuffer`, `_rwD3D9SkinUseVertexShader`).
They're `src/RenderWare/plugin/skin2/d3d9/skind3d9.c` and `skind3d9plain.c` (#351). The platform globals start with
`RxPipeline *pipelines[rpSKIND3D9PIPELINEMAX - 1]` (`c978c4`, the four `_rpSkinPipelinesDestroy` clears), and only the
first, the plain pipeline, is ever created or attached. The game's bodies differ from Android's: `_rpSkinInitialize` only
sorts each vertex's weights (no `maxWeights`, no `rpGEOMETRYNATIVE` test) and then `qsort`s `usedBoneList` with
`BonesUsedSort`, reading it even when the geometry has no skin; `_rpSkinGeometryNativeSize` returns 0, though `Write`
writes a header, `rwID_PCD3D9` and `numBones`; and `Read` reads only those back into a cleared `RpSkin`.
