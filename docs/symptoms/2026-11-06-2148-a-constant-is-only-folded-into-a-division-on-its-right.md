# `x / c * k` folds into one constant

Family: floats

**Symptom:** yours multiplies by one constant, and the original by two: `fmul 1/2pi; fmul 8.0f`. The comparison says the data at that address differs.

**Try:** put the second constant on the left, around a parenthesised division: `8.0f * (fHeading / TWOPI)` matches in `CGeneral::GetNodeHeadingFromVector`, where `fHeading / TWOPI * 8.0f`, `8.0f * fHeading / TWOPI`, `fHeading * 8.0f / TWOPI` and `fHeading * (1.0f / TWOPI) * 8.0f` all fold.
