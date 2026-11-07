# A constant times a bracketed division keeps both multiplications

Family: floats

**Symptom:** the original has `fild i; fmul 1/32; fmul 64.0f; fsubr 64.0f`, and Android's `64.0f - i / 32.0f * 64.0f`
compiles to `fild i; fadd st(0), st(0); fsubr 64.0f`: `cl` folds `/ 32.0f * 64.0f` into a doubling.

**Try:** put the constant first and bracket the division: `64.0f - 64.0f * (i / 32.0f)` keeps both multiplications, in the
original's order (`CWaterCannon::Render`, 728da0, #313). Compare `2026-11-07-0041-a-constant-times-an-inlines-division-folds-from-either-side.md`,
where the division came from an inline and this didn't help.
