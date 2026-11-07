# `mov / not / test dl, 1` is a complement and a mask

Family: flow

**Symptom:** the original tests a flag with `mov edx, [x + 10h]` / `not edx` / `test dl, 1` / `je`, where cl gives
`test byte ptr [x + 10h], 1` / `jne` for `!(x->flags & 1)` and for `(x->flags & 1) == 0`. Seen in `resmem.c` (#381): every
"is this block free" test of `_rwResHeapFree`, `splitBlock` and `_rwResHeapRealloc`.

**Try:** `(~x->flags & 1)`. All of them matched, as a FAKEMATCH (#821), as Android has `!(flags & rwRESHEAP_BLOCKUSED)`.
