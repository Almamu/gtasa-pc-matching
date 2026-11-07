# An early NULL return is an xor where an if block falls through with the register

Family: flow

**Symptom:** a function ending in `return pTexture;` tests the pointer with `jne` past an `xor eax, eax / ret` block that
the earlier `return NULL`s share, where the build tests it with `je` straight to the epilogue, returning the (null)
register, and lays the early returns out elsewhere.

**Try:** an early `if (!pTexture) return NULL;` instead of wrapping the rest in `if (pTexture) { ... }`.
`RwTextureGtaStreamRead` (`730e60`, #322) matched that way; Android's has the `if` block.
