# An aligned global gives an ebp frame

Family: locals

**Symptom:** a small RenderWare function with no locals starts with `push ebp` / `mov ebp, esp` and reads its arguments
from `[ebp + 8]`, where cl gives it no frame. In the D3D9 driver these are the functions that write a 16-byte-aligned
matrix (a `D3DXMATRIXA16`, which in C is `__declspec(align(16)) D3DXMATRIX`) or keep its address in a variable, as
`_rwD3D9VSSetActiveWorldMatrix` (764650) and `_rwD3D9VSGetComposedTransformMatrix` (7646e0) in #341. The matrices are at
16-byte-aligned addresses (`D3D9Transform` 8d7390, d3d9device's `IdentityMatrix` 8847a0).

**Try:** declare the global `__declspec(align(16))` (`extern D3DXMATRIXA16 D3D9Transform;` with d3dx9math.h). cl 13 then
gives the same frame: measured with a small test, a function writing an aligned global, or putting its address in a
local, got `push ebp` / `mov ebp, esp`, while one that only reads it, or passes its address straight to a call, didn't.
That matched six functions of `d3d9vertexshaderutils.c` with no other change, and gave d3d9device's `RwD3D9SetTransform`,
`RwD3D9GetTransform` and `RwD3D9SetTransformWorld` drafts their frames, without `#pragma optimize("y", off)`. An aligned
local (`D3DXMATRIXA16 m;`) gives `and esp, 0FFFFFFF0h` and an ebp frame as well, and its `lea eax, [esp]` keeps the
4-byte form `8D 44 24 00`, so that form isn't a sign of patched bytes there.
