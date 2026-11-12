# A flag and a `?:` put an arm after the function's returns

Family: flow

**Symptom:** under VC6 a draft has the original's instructions, but the original puts one arm of an early test after the
function's first return and jumps back from it, where VC6 lays the arm out in line. `RwImageAllocatePixels` (8027a0):
the palette arm (`ebp = 1; edx = 1 << depth << 2`) of `if (depth == 4 || depth == 8) {...} else {...}`, 98 bytes; a
switch, an inverted test and setting the arms before the test didn't move it.

**Try:** compute the flag on its own and the value with `?:`:
`hasPalette = (image->depth == 4 || image->depth == 8); paletteSize = hasPalette ? (1 << image->depth) * sizeof(RwRGBA) : 0;`
(8027a0 matched). VC6 places the `?:` arm out of line.
