# A default of 0 overwritten in an `if` is stored first

Family: flow

**Symptom:** the original stores 0 into a slot unconditionally and then overwrites it on one branch (`mov [esp+0Ch], esi`
with `esi` zero, `cmp [edi+30h], esi`, `jne`, then the store of the other value), with a `push ecx` frame; yours has an
`if`/`else` that stores each value on its own branch and a `jmp` between them. Seen in
`RtAnimInterpolatorAddSubInterpolator` (`7cdef0`, #354).

**Try:** write the default first and the `if` after it: `outOffset = 0; if (!outAnim->isSubInterpolator) outOffset =
subAnim->offsetInParent;` instead of Android's `if (x) outOffset = 0; else outOffset = ...;`. It matched.
