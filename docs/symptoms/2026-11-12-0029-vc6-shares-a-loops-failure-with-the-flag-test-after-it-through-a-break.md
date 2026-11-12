# VC6 shares a loop's failure with the flag test after it when the loop breaks

Family: flow

**Symptom:** a RenderWare function built with VC6 (#1832) has a loop whose early failure (`destroy; return NULL;`) and a
`failed` flag tested after the loop end in the same cleanup. The original has one copy of that cleanup, which the
loop's failure jumps into (`jne` straight to the block after the flag's `test`/`je`); VC6 gives it a second copy, with
the other register for the pointer it pushes, and the function is about 0x18 bytes longer. Seen in native.c's
`_rpGeometryNativeRead` (763a80) and `_rpWorldSectorNativeRead` (7641c0), where reading a vertex stream's header can
fail inside the stream loop and `failed` is tested after it.

**Try:** in the loop, set the flag and leave: `if (RwStreamRead(...) != size) { failed = TRUE; break; }`. VC6 threads
the jump past the flag's test into the cleanup, which the original's layout is. `_rpWorldSectorNativeRead` matched that
way, with nrw3's index-read form (`if (bytesRead == indicesSize) { size -= bytesRead; } else { destroy; return NULL; }`)
for the index buffer, and `_rpGeometryNativeRead` came to 12 bytes, four stack slots.

The same file's `#440` do/whiles (two-stream loops written as `n = 0; do ... while (++n < 2)` for cl 13) are plain
`for` loops under VC6, as nrw2 found: VC6 keeps a two-iteration `for` as a loop
(docs/symptoms/2026-11-11-2325-vc6-keeps-a-two-iteration-for-loop.md). With that, `_rpGeometryNativeWrite` (7637f0) and
`_rpWorldSectorNativeWrite` (763f20) matched: the product-order difference rw16 saw was the do/while's.
