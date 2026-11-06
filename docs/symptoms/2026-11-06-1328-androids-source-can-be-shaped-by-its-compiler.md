# Android's source can be shaped by its compiler

Family: game

**Symptom:** code taken from Android has a comment saying its shape is a guess or a workaround, or the asm here does something
simpler. `CAEStreamTransformer::Initialise` on Android copies a table backwards, as a way to fit what LLVM vectorised, while
here it's a plain loop of `xor cl, al`, and the 16 bytes on the stack aren't Android's.

**Try:** let the asm here decide, as it wasn't optimised the same way and can show more of the source. `key[i] = temp[i] ^ i`
with the bytes from this asm matched straight away, and works out to the same key as Android's table, so it's the likelier
original of the two. Check that the data still comes out the same, and take names from Android, not its shape.
