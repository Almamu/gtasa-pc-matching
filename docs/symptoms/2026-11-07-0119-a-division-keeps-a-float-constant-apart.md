# A division keeps two float constants from folding

Family: floats

**Symptom:** `x * 180.0f / PI` folds into one `fmul` of 57.29, where `BoneNode_c`'s conversions have `fmul 180.0`, `fmul 1/pi`,
two multiplications by constants next to each other, and `x * PI * (1.0f / 180.0f) * 0.5f` folds the last two.

**Try:** brackets around the first multiplication with a division after them: `((x) * 180.0f) / PI` and `((x) * PI) / 180.0f`
keep their constants apart, and a later `* 0.5f` stays separate as well. `(x * 180.0f) * (1.0f / PI)` folds. So brackets can matter:
this is the division, as `cl` folds `*` chains whichever way they're bracketed.
