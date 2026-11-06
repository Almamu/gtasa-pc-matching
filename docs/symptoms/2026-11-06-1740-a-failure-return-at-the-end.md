# A failure return placed at the end of the function

Family: flow

**Symptom:** the original tests a call's result with `je` to an `xor eax, eax / pop esi / ret` after the function's last
`ret`, where Android's early `if (freeEntry == NULL) return FALSE;` gives `jne` over that epilogue, in line. Seen in
`HeapSuperBlockReset` (`809bf0`, #379), whose SDK object (48 build 9044) has the game's bytes.

**Try:** put the work inside the test and the failure after it: `if (freeEntry != NULL) { ...; return TRUE; } return FALSE;`.
That matched with cl 13 straight away, so this one isn't a 9044-only difference. Also `if (mergeBack == TRUE)` on a value
that's only ever 0 or 1 gives `cmp edi, 1`, where the original has `test edi, edi`: `if (mergeBack)` gives the `test`.
