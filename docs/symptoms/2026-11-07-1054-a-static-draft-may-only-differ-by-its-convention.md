# A static that differs everywhere may only differ by its calling convention

Family: calls

**Symptom:** a `static` RenderWare function reports hundreds of differing bytes from its first instruction on (`mov eax,
dword ptr [ebx]` where the original has `mov ecx, dword ptr [_RwD3D9RasterExtOffset]`), which reads like the 9044
compiler's registers throughout. `D3D9Image32GetFromD3D9Raster` (`7ff8c0`, #341) had 497 bytes differ.

**Try:** make it external first, as in [static functions getting registers](2026-11-06-2056-cl-gives-a-static-function-registers-for-arguments.md),
and only then read the diff: here one byte was left, in a switch's byte table (depth 24 went to the error, not the
32-bit loop, as the SDK object's table says). With that fixed it matched, a FAKEMATCH under #457. The same change did
nothing for `D3D9Image32GetFromRaster`, `D3D9RasterPalletizedSetFromImage` or `D3D9Raster24_32LinearSetFromImage`.
