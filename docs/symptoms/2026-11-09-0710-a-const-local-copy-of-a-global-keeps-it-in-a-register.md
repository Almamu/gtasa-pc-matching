# A const local copy of a global keeps it in a callee-saved register

Family: locals

**Symptom:** the original saves `esi` (or `esi` and `edi`) only to load a global and an argument into them before a
single call, where `cl` pushes them straight from memory: `push esi / mov esi, [esp + 8] / push esi` in
`_rwD3D9CheckValidTextureFormat` (`4cbde0`, #93), whose argument is used once.

**Try:** copy the global into a `const` local first, `const D3DFORMAT adapterFormat =
_RwD3D9AdapterInformation.mode.Format;`, and pass that. All ten of the D3D9 raster's `_rwD3D9CheckValid*Format` and
`_rwD3D9CheckAutoMipmapGen*Format` checks matched that way, the ones with two calls keeping the adapter's format in
`esi` and the argument in `edi`.
