# VC6 gives an early `return NULL` its own epilogue, where one at the end is shared

Family: flow

**Symptom:** a RenderWare function built with VC6 (not on `config/renderware-cl13.txt`) has `jne` over a `pop; ret` (or
`xor eax, eax; ret`) right after its first test, where the original has `je` to one failure tail shared with a later
failure path (`xor eax, eax; pop esi; ret`), the success code placed after it. cl 13 gave the original's layout from
Android's form, `if (!x) return NULL; ...; if (!f()) { free; return NULL; } ...; return x;`, so the function matched until
the file moved to VC6. Seen in `RwRasterCreate` (7fb230, 98 bytes off) and `_rxPipelineOpen` (804fe0, 113 bytes off).

**Try:** test for success and nest the rest inside, so the first failure falls through to the function's last `return`:
`if (raster) { ...; if (!f()) { free; return NULL; } init; return raster; } return NULL;`. Both matched that way under VC6,
with the inner failure keeping its own `return` (with it in the `if` and success after, not the reverse: putting success in
the `if` moved it before the failure tail). `RwRasterSubRaster`, just before `RwRasterCreate` in `baraster.c`, already
has that shape.
