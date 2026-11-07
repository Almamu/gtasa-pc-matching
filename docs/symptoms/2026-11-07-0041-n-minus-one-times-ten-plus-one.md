# `dec` before a `lea` with `+ 1` is `(n - 1) * k + 1`

Family: order

**Symptom:** the original has `dec eax; lea ecx, [eax + eax*4]; lea edx, [ecx + ecx + 1]`, and yours
`lea ecx, [eax + eax*4]; lea edx, [ecx + ecx - 9]`, for Android's `n * 10 - 9`.

**Try:** `(n - 1) * 10 + 1`: `cl` keeps the `- 1` and the `+ 1` apart rather than folding them into `- 9`. With a multiplier
of 4, `n * 4 - 3` and `(n - 1) * 4 + 1` both give `lea [eax*4 - 3]` (`CCam::Process_FlyBy`'s last-point markers, 5b25f0).
