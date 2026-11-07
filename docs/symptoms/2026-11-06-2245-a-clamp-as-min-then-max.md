# A clamp written as MIN then MAX

Family: floats

**Symptom:** a clamp to [0, 1] has `fld x; fcomp 1.0; test ah, 5; jnp` for its first test and `test ah, 0x41; je` for its
second, with a store and `ret` after each test (1, then 0, then `x`). Android's `if (x > 1.0f) x = 1.0f; if (x < 0.0f) x = 0.0f;`
gives `test ah, 0x41; jne` for the first, `x >= 1.0f` gives `test ah, 1`, and `!(x < 1.0f)` matches the first but turns
the second into `test ah, 5`. `MAX(MIN(x, 1.0f), 0.0f)` in one expression and `CMaths::Max(CMaths::Min(...))` don't match either.

**Try:** two statements with Maths.h's macros, `x = MIN(x, 1.0f); x = MAX(x, 0.0f);`, matched `CMBlur::SetDrunkBlur` (#307).
