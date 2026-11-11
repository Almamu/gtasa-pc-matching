# A `(float)` on an int divisor moves the scheduling of what follows

Family: floats

**Symptom:** `float I = ((float)(SplitX - MinX)) / (MaxX - MinX);` gives the original's `fild`/`fidiv`, but the stores
of the inlined `CRenPar::Interpolate`s after it are scheduled differently, and the argument copies for a later call come
out with `add esp` a few instructions early (`SplitWaterRectangleAlongXLine` 6e73a0, 276 bytes; `...AlongYLine` 6ed6d0,
213 bytes).

**Try:** cast the divisor too, `(float)(SplitX - MinX) / (float)(MaxX - MinX)`: still `fidiv`, and both functions
matched (#287). In the triangle splitters (6ecf00, 6ee5a0) it changed little, so it's one to try, not a rule.
