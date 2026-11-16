# RenderWare's libpng converts floats to int with rwplcore.h's int32fromreal

Family: tools

**Symptom:** libpng 1.0.12 built from its release with RenderWare's compiler and flags (VC6 SP5 + Processor Pack,
`/O2 /Gy /G5 /Ob2`) matches the exe in 327 of the 336 sections it links. The 9 that don't are each function that casts a
`double` to an integer: `png_set_gAMA` (7d1be0), `png_set_cHRM`, `png_set_sRGB_gAMA_and_cHRM`,
`png_set_filter_heuristics`, `png_set_rgb_to_gray`, `png_init_read_transformations`, `png_build_gamma_table`,
`png_write_gAMA` and `png_write_cHRM`. Where cl gives `call __ftol`, the exe stores the value as a float (`fstp dword
[esp]`), loads it again, and does `fnstcw`, `mov ax, ...; or ah, 0Ch`, `fldcw`, `fistp`, `fldcw`. That's
rwplcore.h's `int32fromreal(RwReal)` (`RwInt32FromRealMacro`), its `_asm` block line for line. RenderWare 3.6's rtpng.lib has
the same code, so RenderWare changed the casts in its own copy of libpng's source. `/Op`, `/QIfist` and both don't make it.

**Try:** nothing in the flags. The release has `(int)` casts there, so those functions stay in asm. To tell the two
apart in a library function, look for the `or ah, 0Ch` / `fldcw` pair around a `fistp` where cl would call `__ftol`.
Also, when you take a reference's label from ld's map, remember that the map shows a COFF name without its leading underscore.
`_free` is listed as `free`, so a symbol that's already the asm's own name (`_free`, `__setjmp3`) needs no reference row.
Pointing it at the map's spelling leaves it undefined.
