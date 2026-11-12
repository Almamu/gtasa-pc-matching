# A for statement's increment orders VC6's counter and pointer updates

Family: loops

**Symptom:** a loop built with VC6 has the original's instructions but its counter's `inc` comes after the pointer's
`add` (or the other way round), and two strength-reduced pointers are bumped in the other order at the loop's end.
`_rwD3D9DecompressDXT3` (81ea70), with `DecodeColorBlock` and `DecodeAlphaExplicit` inlined: `r++` and
`pImPos += width - 4` (last statement of the body), and `pBlock++` at the end of the body, 27 bytes off.

**Try:** move the step into the for statement, after the counter: `for (r = 0; r < 4; r++, pImPos += width - 4)` and
`for (i = 0; i < xblocks; i++, pBlock++)` took it to 6 bytes. A `while` with `r++;` written before the pointer step gives
the same. Also seen: VC6 inlines a plain `static` where cl 13 needed `__forceinline` (both helpers gave the same bytes
without it), and `_rwD3D9SkinPrepareMatrixTransposed` (7ca850) needed its two `RwMatrix` temporaries declared once for
the three branches (each branch's own pair got the slots the other way round in the last one) and the node's LTM in a
local before `RwMatrixMultiply` (Android's x86matbl.c has an `ltm` local there too).
