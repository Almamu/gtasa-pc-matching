# Parentheses keep a chain of float constants apart

Family: floats

**Symptom:** the original multiplies by two constants in a row (`fild [RsGlobal.screenWidth]`, `fmul 1/640`, `fmul 100.0`),
where ours has one `fmul` by their product (0.15625). `RsGlobal.screenWidth / 640.0f * 100.0f` and
`CStats::GetStatValue(i) / 1000.0f * 100.0f` both came out folded like that in `CMenuManager::PrintStats` (`574900`, #181).

**Try:** parentheses: `(RsGlobal.screenWidth / 640.0f) * 100.0f` and `100.0f * (RsGlobal.screenWidth / 640.0f)` both
kept the two multiplies, and the function matched. cl folds a left-to-right chain of constants but not across written
parentheses. Splitting the expression over a local (`float Value = x / 1000.0f; ... Value * 100.0f`) keeps them apart too.
