# An inlined helper's shape decides how many RwError slots there are

Family: locals

**Symptom:** a RenderWare function with a helper inlined into it has a frame twice the size cl gives it (`sub esp, 0x10`
against `sub esp, 8`): the helper's two `RWERROR`s each have an `RwError` slot of their own in the original, and share one
in cl's. Seen in `_rwStreamInitialize` (#356), with Android's `StreamFileNameInitialize` `__forceinline`d into it (#438):
written with an early return (`if (!fp) { RWERROR((E_RW_BADOPEN, cpFile)); return NULL; } ... return stream;`), cl shares
the slot.

**Try:** end the helper with a `result` local set in both arms of an `if`/`else` (`if (fp) { ...; result = stream; } else
{ RWERROR(...); result = NULL; } return result;`). cl then gives each error its own slot, and with `result = NULL` where
the caller declares its own `result`, the frame, the registers and the branch layout all matched. The other shapes tried
(`result = NULL` before the `if`/`else` instead of in its `else`, or the test turned round to `if (!fp)`) kept the two
slots but had an `xor eax, eax; jmp` where the original's `default` drops straight into the `E_RW_BADOPEN` error.
