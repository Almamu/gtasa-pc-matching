# Locals scoped to the blocks that use them can shrink the frame

Family: locals

**Symptom:** yours is right but for the frame: `sub esp, 70h` against the original's `68h`, with every stack offset
after the first local 8 bytes off. `rwD3D9RasterRenderQuad` (`4ca5a0`, #93) declared the saved render states and, for
the copy back from the back buffer, a surface, two `RECT`s and a filter, all at the top of the function.

**Try:** declare each group in the block that uses it (the render states inside `if (_rwD3D9BeginScene())`, the
surface and rectangles inside `if (!renderTargetSet)`): `cl` then shares slots between the two groups and the whole
function matched. Here the original reuses the top raster's extension slot for the surface, too.
