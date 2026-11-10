# An int8 tested against a float zero

Family: floats

**Symptom:** a test of a small integer member comes out as `movsx eax, cl; mov [esp+4], eax; fild dword ptr [esp+4];
fcomp fZero; fnstsw ax; test ah, 44h; jnp`, where Android's source reads `if (Details.DropAmount)`. Writing the plain
integer test gives a `test cl, cl` and a frame 4 bytes smaller (`push ecx` for `sub esp, 8`). Seen in `CFont::RenderString`
(`719b40`, #304) for `Details.DropAmount` and `Details.EdgeAmount`, both `int8`.

**Try:** compare it with a float, `if (Details.DropAmount != 0.0f)`, which gives the original's code and frame.
