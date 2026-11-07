# A constant folds into an inline float's unless the result goes through a local

Family: floats

**Symptom:** the data check says a constant holds `6.25` (`0000c840`) where the original's holds `0.125`: yours has one `fmul`, the
original `fmul 0.125` and `fmul 50`. Seen in `D3D9GetTransScaleVector` (`5d84c0`, #225), from
`pEnvMatData->GetfEnvTransSclX() * 50.0f`, where the getter ends in a multiplication by 0.125.

**Try:** `float fTransSclX = pEnvMatData->GetfEnvTransSclX();` and then the multiplication. The folding only happens inside one expression.
