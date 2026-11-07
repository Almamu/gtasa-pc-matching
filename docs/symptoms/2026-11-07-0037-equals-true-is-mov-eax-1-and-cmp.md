# A test against TRUE is `mov eax, 1` and `cmp`

Family: flow

**Symptom:** the original loads 1 into a register once (`mov eax, 1`) and tests flags with `cmp ecx, eax` / `jne`, where
yours has `test eax, eax` / `je`. Seen in `RtAnimInterpolatorBlendSubInterpolator` (`7cdcf0`, #354), on
`isSubInterpolator` twice.

**Try:** `if (outAnim->isSubInterpolator == TRUE)` and `else if (inAnim1->isSubInterpolator == TRUE)`, where Android
has a plain `if (x)`. cl 13 then gives the same `mov eax, 1`, kept for the second test. The function stays a draft for its
frame only.
