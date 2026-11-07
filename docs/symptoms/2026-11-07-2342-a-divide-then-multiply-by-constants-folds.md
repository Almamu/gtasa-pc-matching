# A divide then a multiply by constants folds into one constant

Family: floats

**Symptom:** the original multiplies by two constants in a row (`fmul [0.025]`, `fmul [0.7]`, then `fadd [0.3]`) where
Android's `fShootRate * m_fAttackFreq / 40.0f * 0.7f + 0.3f` compiles to one `fmul` by a folded constant (0.0175), so the
function is 6 bytes short and one `__real@` is missing. Seen in `CTaskSimpleFightingControl::ProcessPed` (`62a0a0`, #254).

**Try:** put the second constant on the left of a parenthesised product: `0.7f * (fShootRate * m_fAttackFreq / 40.0f) +
0.3f` keeps both multiplies in the original's order and matched. A float local for the inner product didn't: it moved the
product before the `rand()` call.
