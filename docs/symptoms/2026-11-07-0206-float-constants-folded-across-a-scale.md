# Two float constants that won't stay apart

Family: floats

**Symptom:** `Render2dStuff` (`53e230`) has `fild screenHeight; fmul 1/448; fmul 180`, two constants in a row, and `cl` folds
`RsGlobal.screenHeight * (1.0f / 448.0f) * 180.0f` into one constant `0.4017`.

**Try:** nothing found yet. `screenHeight / 448.0f * 180.0f` and a local `float` for the 180 fold just the same.
