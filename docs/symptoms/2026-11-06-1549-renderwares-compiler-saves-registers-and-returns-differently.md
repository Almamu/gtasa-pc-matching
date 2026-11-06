# RenderWare's compiler saves registers and returns differently

Family: locals

**Symptom:** a RenderWare function from Android's source compiles to the right instructions, but the pushes, frame and
epilogues are placed differently from the game's, which has the same bytes as the SDK's own object in `rwcore.lib` (stamped
48 build 9044). Three of `baimras`/`babintex`'s functions (#369):

- `RwRasterReadMaskedRaster`: the game pushes `esi` and `edi` on entry, before the first `return NULL`; `cl` pushes `edi` only
  after it.
- `RwRasterRead`: the game pushes `esi`/`edi` on entry and `ebx`/`ebp` only around `width` and `height`, popping them before
  the test of `raster`, and keeps one of the locals in `filename`'s argument slot (a `0x38` frame). `cl` pushes `edi` on entry,
  the other three after the first return, and gives the local a slot of its own (`0x3c`).
- `RwTextureStreamWrite`: the game has a separate `pop`s-and-`ret` after each failed call, returning the 0 left in `eax`; `cl`
  keeps one epilogue with an `xor eax, eax` and jumps back to it from the later failures.

**Try:** nesting the rest of the function in `if (ipImage)` makes `cl` push both registers on entry, but moves the first
return to the end. Returning the failed call's result drops the `xor` but moves the shared epilogue to the end. Nothing
tried matched, so they were left as drafts. Smaller functions of the same files (and their inlined copies) matched as they
were.
