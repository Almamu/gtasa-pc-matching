# An inlined clamp stores its constants straight into the caller's local

Family: floats

**Symptom:** a function inlined twice in a caller (one copy per arm of an `if`) ends in a clamp, and the caller's copies
store the result as `mov dword ptr [esp+N], 0` / `mov dword ptr [esp+N], 437F0000h` in each clamp arm, with the arm's
other stores duplicated after each, where the original has `fld fZero` / `fld 255.0` in the arms and a single
`fstp dword ptr [esp+N]` after they all join (0x11 bytes longer). `CHud::DrawWanted` (`58d9a0`, #185) inlining
`CHud::DrawFadeState(DS_WANTED, true/false)`, whose `return CMaths::Clamp(alpha, 0.0f, 255.0f);` (a `?:`) did this.
Android's `alpha = MAX(alpha, 0.0f); alpha = MIN(alpha, 255.0f);` came out 4 to 8 bytes off in both functions.

**Try:** clamp with an `if`/`else if` on the local and return it:
`if (alpha < 0.0f) alpha = 0.0f; else if (alpha > 255.0f) alpha = 255.0f; return alpha;`. The inlined copies then keep
the value on the x87 stack to the join, and the out-of-line `DrawFadeState` (`58d580`) still matches. A clamp that
stores constants in the caller where the original loads them is worth trying in this form.
