# Two divides by one value share a reciprocal

Family: floats

**Symptom:** `fld 1.0; fdiv t`, or `fild t; fdivr 1.0`, then only `fmul`s, where the source has several divides.

**Try:** It's two or more divides by the same value, which `cl` folds whether you like it or not. Measured on 13.00.9466 with
a small test, at `/O2 /Gy /GX /MT`. `fg = a / t;` alone is `fld a; fdiv t`, and `fg = a / t; fh = b / t;` already goes
through the reciprocal. Dividing an `int` is the same with `fild`, and `a / (float)t` written at each use gave the same bytes
as a shared `float total = (float)t;`, so a cast doesn't keep the `fdiv`s.
