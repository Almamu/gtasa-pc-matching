# VC6 merges a cached-state setter written in each branch, loading the cache in each path

Family: calls

**Symptom:** where three branches pick a pixel shader for one `RwD3D9SetPixelShader`, the original loads
`_rwD3D9LastPixelShaderUsed` into a register in each path before they meet and compares registers, and VC6 (like cl 13)
compares the global in memory after they meet (`_rpMatFXD3D9VertexShaderAtomicBumpMapRender`, 8172f0, 9 instructions).

**Try:** call the setter in each branch with its own shader, `RwD3D9SetPixelShader(BumpEnvMapPixelShader);`, and drop the
local. VC6 merges the three expansions of `_rwD3D9SetPixelShaderMacro` into the original's code; it matched. The same
load placement is noted in `_rpMatFXD3D9AtomicMatFXBumpMapRender` (814460).
