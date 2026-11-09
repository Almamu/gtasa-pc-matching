# Some RenderWare code was built with the game's compiler and flags

Family: tools

**Symptom:** a run of RenderWare driver functions sits among the game's objects (`4c9970`-`4cdddf`, after
`CWeaponModelInfo::SetClump`) and its bytes don't follow rwcore.lib's objects: `D3D9RasterClearGeneric` takes its
rectangle in `esi`, `rwD3D9RasterRenderGeneric` takes the raster in `eax`, and `_rwD3D9RasterPluginAttach` comes after
`rwD3D9RasterCtor` and `rwD3D9RasterDtor`, where the SDK's d3d9raster.obj has it first. The 9044 compiler never passes
a `static`'s arguments in registers; `cl` 13 does.

**Try:** compile it with the game's flags, not `RENDERWARE_FLAGS`: put the file outside `src/RenderWare`, as
`src/Game/RwStuff/d3d9raster.c` and `d3d9texdic.c` (#93) are. `_rwD3D9CubeRasterCreate` was 11 bytes off at `/O2 /G5
/d2inlS100` from a `src/RenderWare` path and matched at plain `/O2` once its `if` was written the other way. Then define
the functions in the order the game has them, statics before their callers, rather than the SDK object's order.
