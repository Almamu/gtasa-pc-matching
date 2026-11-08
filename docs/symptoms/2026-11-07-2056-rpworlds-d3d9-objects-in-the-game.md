# rpworld.lib's D3D9 pipeline objects are in the game, with the SDK's bytes

Family: game

**Symptom:** #341 (`RenderWare/driver/d3d9`) lists functions from many SDK objects, not only rwcore.lib's driver. Their
names don't say which, and Android has only the OpenGL versions.

**Try:** compare each SDK object's functions with the game's `.text`, relocations masked (`arx.py`, then a regex over the
compact exe). Exact, from rpworld.lib: `wrldpipe.obj` 74e970-74ec00 (not `rpCreate/DestroyPlatformMaterialPipelines`),
`baworld.obj` 74eca0-74f590, `d3d9vertexdeclaration.obj` 7522e0-755aa0, `D3D9lights.obj` 755b90-756600, `D3D9pipe.obj`
756710-7573f0 (its `_rwD3D9ResourceEntryInstanceDataDestroy` is Rockstar's, at 4c9990), `nodeD3D9AtomicAllInOne.obj`
757400-7582f0, `d3d9usage.obj` 7587d0-758900, `nodeD3D9WorldSectorAllInOne.obj` 75e3f0-75ea00, `d3d9vertexshader.obj`
75edd0-761b70 (not `_rpD3D9GenerateVertexShader` or `_rpD3D9VertexShaderUpdateFogData`), `d3d9vertexshaderutils.obj`
764650-764f60. From rpskin.lib, `skind3d9*`, `ssematbl` and `x86matbl` 7c78a0-7cb6a0; rpmatfx.lib's `effectPipesD3D9.obj`
812ac0-8172f0; rwcore.lib's `nodeD3D9SubmitNoLight.obj` 80dfb0-80e9a0 and `d3d9dxttex.obj` 81e720-820c90 (not 81f360,
`RwD3D9RasterStreamReadDDS`). The node definitions' function statics (`?nodeD3D9AtomicAllInOneCSL@?1??RxNodeDefinitionGet...@@9@9`)
compile to the same names and data in C, and match as written.
