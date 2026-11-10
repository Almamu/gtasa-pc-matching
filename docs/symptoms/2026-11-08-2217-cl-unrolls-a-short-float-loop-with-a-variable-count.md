# cl unrolls a short float loop with a variable count four times

Family: loops

**Symptom:** a loop over a function argument's count (`for (i = 0; i < numVertices; i++)`) comes out four times over,
with `cmp ebp, 4` / `jl` to a remainder loop, and the function three or four times the original's size. Seen in
rpskin's `_rpD3D9SkinGenericMatrixBlend2Weights` (`7ca410`, #341): 0xc31 bytes against 0x2b0. The bigger
`_rpD3D9SkinGenericMatrixBlend` next to it, the same loop with a longer body, isn't unrolled.

**Try:** `if (numVertices > 0) { i = 0; do { ... } while (++i < numVertices); }` keeps one copy (0x29d bytes, with the
original's `test` / `jle` before the loop and `inc` / `cmp` / `jl` after it). The function stays a draft for its float
order.
