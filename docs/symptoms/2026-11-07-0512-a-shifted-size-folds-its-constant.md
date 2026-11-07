# A size written as a shift of `sizeof` folds the constant

Family: order

**Symptom:** the original computes a palette size as `mov edx, 1` / `shl edx, cl` / `shl edx, 2`, and ours has
`mov edx, 4` / `shl edx, cl`. `sizeof(RwRGBA) << image->depth` folds the 4 into the shifted value in `cl` 13.

**Try:** `(1 << image->depth) * sizeof(RwRGBA)`, which keeps the two shifts: `RwImageResize` matched with it (#367), and
`RwImageAllocatePixels` did too on a branch that wasn't opened. In `RwImageResize` the 1 even comes from the register
already holding `imagePalette`'s `TRUE`.
