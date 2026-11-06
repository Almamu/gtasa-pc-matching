# PC's RenderWare source isn't always Android's

Family: game

**Symptom:** a RenderWare function from Android's `RWMBR` source compiles to code that does less, or more, than the asm here,
and the SDK's own object in `deps/rw36/.../lib/d3d9/release/*.lib` has the game's version. In `bamateri.c` (#339):
`RpMaterialSetTexture` has no `material->texture != texture` test here, `RpMaterialClone` tests the surface properties'
pointer and destroys the clone if it's `NULL`, and `RpMaterialStreamRead` clears two globals before
`_rwPluginRegistryReadDataChunks` and calls `_rwPluginRegistryInvokeRights` with them afterwards when the first isn't 0,
which Android doesn't do for materials (its `baclump.cpp` does it for clumps).

**Try:** let the asm and the SDK object decide what the code does, and keep Android's names and shape where they agree.
Where Android has no name for a global, the label of the asm's migrated database may have one (`materialRightsPlugin` and
`materialRightsValue`, which `_rpReadMaterialRights` fills).
