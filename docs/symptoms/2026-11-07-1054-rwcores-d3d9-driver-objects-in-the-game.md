# Where rwcore.lib's D3D9 driver objects are in the game

Family: game

**Symptom:** the `RenderWare/driver/d3d9` chunk (#341) lists 388 functions from `74e970` to `858000` under one unit,
with placeholders and some names that don't fit their bodies.

**Try:** byte for byte with relocations masked, `7f5500`-`7f5eef` is `d3d9vertexbuffer.obj` (13 functions),
`7f5ef0`-`7fae3f` `d3d9device.obj`, `7fb480`-`7fc1ff` `d3d92drend.obj` (7), `7fc200`-`7fed4f` `d3d9rendst.obj` (39)
and `7fed50`-`80197f` `d3d9convrt.obj` (46), all from rwcore.lib, in the objects' section order. In `d3d9device.obj`,
`sub_7f6b00`, `sub_7f6b40` and `sub_7f7100` are `D3D9ClearCacheShaders`, `D3D9ClearCacheMatrix` and
`D3D9DeviceSystemStop`, and the labels are one off at `7f8160`/`7f8300`: `sub_7f8160` is `_rwD3D9TestState` and the
label `rwD3D9TestState` is `_rwD3D9BeginScene`. The game has no `_rwD3D9IndexBuffer32bitsCreate`, which the SDK's
object has after `RwD3D9IndexBufferCreate`, and its `RwD3D9IndexBufferCreate` differs; the thirteen functions after it
are the SDK's again. `d3d9raster.obj`'s names are at `4c9ab0` onwards, filed under `WeaponModelInfo.cpp`, but those
aren't the SDK object's bytes (`rwD3D9RasterPluginAttach` differs in 113, and `4c9e80` is a `rwD3D9RasterGet` the
object doesn't have), so that part of the game's driver is another version.
