# The 9044 compiler compares memory with a dword loop, and gives the D3DMATRIX functions an ebp frame

Family: calls

**Symptom:** a RenderWare function whose SDK object (48 build 9044) has the game's bytes compares two blocks with
`mov edi, [ecx+eax]` / `cmp edi, [eax]` / `jne` / `add eax, 4` / `dec` counter / `jne`, where `memcmp` with cl 13 is
`repe cmpsb`. Seen in `d3d9device.c` (#341): `RwD3D9SetTransform`, `RwD3D9SetTransformWorld` (16 dwords) and
`RwD3D9CreateVertexDeclaration` (`numElements * 8 / 4`). The same three, and `RwD3D9GetTransform`, which only copies,
have a `push ebp` / `mov ebp, esp` frame that `cl` doesn't make at `/O2`; `RwD3D9GetLight`, which copies a `D3DLIGHT9`
the same way, has none.

**Try:** nothing matched: they're drafts. `#pragma optimize("y", off)` gives `RwD3D9GetTransform` its frame, but then
`cl` saves `esi` later than the original. A hand-written dword loop wasn't tried, and would be a FAKEMATCH.
