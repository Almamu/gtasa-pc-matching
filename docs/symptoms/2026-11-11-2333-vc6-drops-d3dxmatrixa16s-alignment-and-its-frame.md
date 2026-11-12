# VC6 drops D3DXMATRIXA16's alignment, and with it the original's ebp frame

Family: locals

**Symptom:** a D3D9 driver function built with VC6 has no `push ebp; mov ebp, esp` where the original has one, even a
trivial one with no locals (`_rwD3D9VSGetWorldViewTransposedMatrix`, 764730: two `D3DXMatrix*` calls), or no
`and esp, 0xfffffff0` for its matrix locals. 11 of the 16 functions of `d3d9vertexshaderutils.c` and
`_rpD3D9VertexShaderSetEnvMatrix` / `SetBumpMatrix` of `d3d9vertexshader.c` keep a frame in the SDK's objects: the ones
that read, write or take the address of a 16-byte aligned matrix. `d3dx9math.h` (DirectX 9.0b) defines `D3DX_ALIGN16` as
`__declspec(align(16))` only for `_MSC_VER >= 1300`, so under VC6 `D3DXMATRIXA16` isn't aligned and VC6 gives no frame.
cl 13 got the frame from `D3DXMATRIXA16` as it is.

**Try:** spell the alignment out: `extern __declspec(align(16)) D3DXMATRIX D3D9Transform;` for the globals and
`__declspec(align(16)) D3DXMATRIX result;` for locals, as `d3d9device.c`'s `IdentityMatrix` already is. VC6 (with the
Processor Pack) then gives every function the original's frame: both files matched whole, and three
`d3d9vertexshaderutils.c` drafts with them.
