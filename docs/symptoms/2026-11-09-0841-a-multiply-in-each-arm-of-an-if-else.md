# A constant multiplied in each arm of an if/else

Family: floats

**Symptom:** the original multiplies by a constant from memory in each arm (`fmul [LOWRIDER]` / `fmul [NORMAL]`, then a
join), where yours loads the constant in each arm and multiplies once after the join (`fld [K1]` / `fld [K2]`, then
`fmul st(1)` and an extra `fstp st(0)`). `CAutomobile::HydraulicControl` (`6a07a0`, #273), from Android's
`fStdLength = fStdUpper - fStdLower; if (...) fStdLength *= K1; else fStdLength *= K2;`.

**Try:** the whole expression in each arm, `fStdLength = (fStdUpper - fStdLower) * K1;` (cl still computes the
difference once before the test). `fStdLength = fStdLength * K1` in each arm, and `?:`, both keep the select.
