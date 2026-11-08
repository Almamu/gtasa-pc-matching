# A block with two entries was written twice

Family: flow

**Symptom:** every path of the original ends at one epilogue, and the cleanup before it is one block with two entry points,
one of them first zeroing the register the block uses (`xor ebx, ebx` then the block). Yours has the cleanup once, after
the `if`, and a second epilogue for an early `return`. Seen in `CAutomobile::DoHeliDustEffect` (`6b0690`, #273), where Android
returns from inside the dust branch and kills the effect after it.

**Try:** write the cleanup in both places it's reached from: `if (a) { ...; if (b) { ... } else { cleanup } } else
{ cleanup }`. cl merged the two copies into the original's block, and the function matched.
