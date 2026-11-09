# An eight-byte struct local aligns the frame too

Family: locals

**Symptom:** yours starts `push ebp / mov ebp, esp / and esp, 0FFFFFFF8h` and the original has a plain `sub esp, 28h`,
in `_rwD3D9NativeTextureGetSize` (`4cd360`, #93), whose locals are a `D3DSURFACE_DESC` and a `D3DLOCKED_RECT`, an `INT`
and a pointer. A `POINT`, also 8 bytes, in `rwD3D9RasterCopyQuad` didn't do it.

**Try:** nothing found yet; it stays a draft. This extends the eight-byte `char` array of
[2026-11-07-0756](2026-11-07-0756-an-eight-byte-char-array-aligns-the-frame.md) to a struct holding a pointer.
