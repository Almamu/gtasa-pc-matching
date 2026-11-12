# One copy of a tail two arms share is a flag the arms set and a test after them

Family: flow

**Symptom:** a RenderWare draft repeats the same few calls at the end of two arms of an `if`, and VC6 keeps a copy in
each, where the original has one copy that both arms jump to (the draft is the copy's size too big). Or the original's
blocks come in an order VC6 won't give with the code where it is: a success arm laid out after the failure path that
follows it in the source.

**Try:** a flag. Each arm sets it where it would have run the shared code, and one `if (flag)` after the arms runs it;
VC6 threads the flag's tests into direct jumps, so no store or test of it is left in the code.
- `_rwD3D9RasterShowRaster` (d3d9device.c, 7f99b0): both vsync arms set the presentation interval and then released,
  reset and restored the device; with `reset = TRUE` in each and the three calls under `if (reset)`, it matched (it
  was 0xc7 bytes, one inlined `D3D9RestoreVideoMemory`, too big).
- `RwD3D9ChangeVideoMode` (7f8640): the original lays out the way back to the old mode (with its own inlined restore)
  before the new mode's window changes. Written with `result = TRUE` where the restore succeeds, the way back under
  `if (!result)` and the window changes after it, VC6 gives that order; with the window changes in the restore's
  success arm it puts them first. 13 bytes are left (where edi is cleared).
