# A float local stops two constants folding

Family: floats

**Symptom:** the original has two `fmul`s of constants in a row, as with `fmul 0.0001; fmul 0.3`, and yours has one, of their product.

**Try:** put the first product in a float local. `(rand() % 10000) * 0.0001f * (hi - lo) + lo` folds, even in an inline with `lo`
and `hi` as parameters, and `float num = (rand() % 10000) * 0.0001f; return num * (hi - lo) + lo;` keeps both. To stop the `+ lo` moving
past what's added to the result, give the sum a local too. Seen in `Fx_c::AddDebris` and the rest of `fx.cpp` (FAKEMATCH #777).
