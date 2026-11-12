# VC6: a find-or-append stored at the search's index, and a NULL declared first in the loop body

Family: registers

**Symptom:** a RenderWare loop that looks up a value in a small list and appends it when it isn't there keeps the
list's count in a register under VC6 (`test di, di` / `cmp bx, di`, `inc edi; mov [esp+28h], edi`), where the
original keeps every count in its own stack slot (`cmp di, word ptr [esp+10h]`, `mov eax, [esp+10h]; inc eax;
mov [esp+10h], eax`) and indexes the store with the search's own counter (`mov edx, edi; and edx, 0FFFFh;
mov [eax+edx*4], ecx`). Registers, the frame (0x28 against 0x24) and saves differ from the function's second
instruction on. Seen in `RpGeometryUnlock` (74c800, bageomet.c) and in `RpWorldUnlock` (74f210, baworld.c), each with
three such lists (textures, rasters, pipelines). With the counts fixed, the one difference left was a pointer local
initialised to NULL: the original zeroes its register (`xor ebp, ebp`) at the top of the loop body, ahead of the
material lookup's call; VC6 kept it in eax and stored it after the call.

**Try:** store at the index the search ended on, and count apart:

    if (textureIndex == numTextures)
    {
        textures[textureIndex] = texture;
        numTextures++;
    }

(not `textures[numTextures++] = texture;`), and make the NULL-initialised local the loop body's first declaration
(`RwRaster *raster = NULL;` ahead of `RpTriangle *triangle = ...`, not after the texture). Both functions matched
with the two together, from 448 and about 300 bytes off. So under VC6 where an initialised declaration sits does
decide registers, even though moving uninitialised declarations doesn't (2026-11-12-0911).
