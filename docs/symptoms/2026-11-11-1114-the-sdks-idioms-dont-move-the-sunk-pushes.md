# The SDK's own idioms don't move the pushes cl sinks past an early return

Family: locals

**Symptom:** the one in [2026-11-11-1048](2026-11-11-1048-cl-sinks-pushes-past-a-straight-early-return.md): the
original saves a register on entry that cl only saves past the first `if (!call(...)) return 0;`, and gives each return
its own epilogue in place. Tried on `RpClumpStreamGetSize` (`74a5e0`) and `_rpLightChunkInfoRead` (`752060`, with
`stream` copied into a local, which gets the original's frame as in `RpLightStreamRead`).

**Try:** nothing found. What was tried, from the SDK's macros and from how the 8 matching functions that save on entry
are shaped:

- The SDK's release `RWRETURN(value)` is `return(value)` and `RWFUNCTION(name)` is empty (`rpdbgerr.h`, outside
  `RWDEBUG`), so the release objects were compiled from plain returns. `return (0);` changes no byte, nor does
  `do { return NULL; } while (0)` for each return, nor the whole body in `do { ... } while (0)`.
- A `goto` to one `fail: return 0;` at the end merges the returns at the end (3 bytes shorter, 292 differ).
- The first test as `while (!call(...)) { return 0; }` or `for (;;) { if (!call(...)) return 0; break; }` gives cl's
  bytes unchanged.
- `if (call(...)) { } else { return 0; }` and `switch (!call(...)) { case 1: return 0; }` save all three registers on
  entry, as the original does, and the function comes out the original's size, but the failure then jumps (`je`) to an
  epilogue at the end, as the nesting in 1048 does. So cl saves on entry exactly when the return block isn't laid out in
  line after the test, and the original's compiler does both.

In `_rpLightChunkInfoRead` the original also pops `edi` straight after `RwStreamRead`, before testing its result, where cl
keeps it to each epilogue, which is another thing the same compiler does differently.
