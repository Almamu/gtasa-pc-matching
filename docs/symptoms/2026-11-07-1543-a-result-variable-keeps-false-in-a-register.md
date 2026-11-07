# A result variable keeps FALSE in a register for the 9044 compiler's shared zero

Family: locals

**Symptom:** the original keeps 0 in a callee-saved register from the start (`push esi` / `xor esi, esi`), pushes it for a
0 argument and returns it (`mov eax, esi`) or zeroes `eax` up front, where `cl` pushes `0` and has `xor eax, eax` at the
return. Seen in `RwD3D9DeviceSupportsDXTTexture` and `RwD3D9CameraAttachWindow` (#341).

**Try:** `RwBool result = FALSE;`, `result = TRUE;` where it succeeds, and one `return result;` at the end, in place of
`return TRUE;` and `return FALSE;`: both matched.
