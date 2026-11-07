# A long push of a small constant isn't cl's

Family: tools

**Symptom:** the asm has `db 068h,01h,00h,00h,00h ; push 1` (the five-byte `push imm32`) where cl gives `6a 01`, and the rest
of the function matches. Seen in `CdStreamGetStatus` (`4063e0`, `WaitForSingleObjectEx(h, 0, TRUE)`) and `CdStreamSync`
(`406460`, `GetOverlappedResult(..., TRUE)`), #8. `CdStreamSync`'s last `xor eax, eax` is `31 c0` too, where cl and ML give
`33 c0`, and it's the only `31 c0` in `asm/text`. Fifteen asm files have such a long push (`grep -rl "db 068h,0" asm/text`).

**Try:** nothing found: `TRUE`, `true`, a `bool`, `char`, `short` or `int` local, a `const` or `static const`, an enum
constant, `sizeof`, `1u`, `!FALSE` and `(BOOL)1` all give `6a 01`, and so did `/Os`, `/Ox`, `/G5`, `/G6`. The two encodings
no compiler here emits suggest bytes patched in the binary. Both were left as drafts.
