# VC6: a flag stored from a call's result shares the returned eax, where stores in each path don't

Family: registers

**Symptom:** each exit of a case stores a constant in a global and returns the same constant, and the original does
it with the return register: `xor eax, eax; pop edi; pop esi; mov [SystemStarted], eax; pop ebp; ...; ret` on the
failure path and `mov eax, 1; ...; mov [SystemStarted], eax` on success. Written as `SystemStarted = FALSE; return
FALSE;` and `SystemStarted = TRUE; return TRUE;`, VC6 stores a zero register (ebp) or a 1 it keeps in edi, and moves it
to eax after. Seen in `D3D9System`'s `rwDEVICESYSTEMSTART` (d3d9device.c, 7f5f70).

**Try:** return the plain result from a helper and store it in the caller: `SystemStarted =
D3D9DeviceSystemStart(out, inOut, in); return SystemStarted;`. The helper is inlined, its `return`s become the
stores' value, and VC6 stores eax in both paths.

In the same case, `CurrentDepthStencilSurface = NULL;` followed by `memset(CurrentRenderSurface, 0,
sizeof(CurrentRenderSurface));` gives the original's `mov [CurrentDepthStencilSurface], ebp; xor eax, eax` and four
stores of eax, where four `CurrentRenderSurface[i] = NULL;` stores ebp each time. And `return FALSE;` in place of the
`break;` after `rwDEVICESYSTEMUSEMODE`'s `if` sent the case's last `return TRUE` epilogue the original's way: VC6
shares one epilogue between it and `rwDEVICESYSTEMSETSUBSYSTEM`'s, and with `break` it kept the later one.
