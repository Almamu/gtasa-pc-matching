# RenderWare's compiler converts a float to an int in line

Family: floats

**Symptom:** a RenderWare function with a `(RwInt32)` cast of a float has `fstp`, `fnstcw word ptr [esp + N]`, `fld`,
`mov ax, word ptr [esp + N]`, `or ah, 0xc`, `fldcw`, `fistp dword ptr [...]`, `fldcw` where `cl` 13 calls `_ftol2`, and its
frame is bigger for the control words and the result. `RwImageSetGamma` (`803fe0`) does it twice per loop pass, and the
SDK's `baimage.obj` (48 build 9044) has the game's bytes (#367).

**Try:** nothing in the source changes how `cl` converts, so keep the function a draft with a comment saying so.
