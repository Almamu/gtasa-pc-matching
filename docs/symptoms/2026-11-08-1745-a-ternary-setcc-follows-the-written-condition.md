# A two-value ternary's setcc follows the written condition

Family: flow

**Symptom:** the same value from a different branchless sequence: the original's `cmp al, 9; sete cl; dec ecx; and ecx,
0Ah; add ecx, 14h` against ours `setne cl; dec ecx; and ecx, -0Ah; add ecx, 1Eh`, from `type == TI_MPACK ? 20 : 30`
(the same with if/else). Seen in `CMenuManager::DrawStandardMenus` (`5794a0`, #181).

**Try:** cl computes `c ? T : F` as `(set(!c) - 1) & (T - F) + F`, so the setcc is the negation of the condition written.
`sete` means the condition was `!=`: `type != TI_MPACK ? 30 : 20` matched.
