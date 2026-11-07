# Parentheses keep a float sum's order

Family: floats

**Symptom:** a sum of four floats is added in another order than the original's, and writing its terms in any other order
changes nothing. In `CClumpModelInfo::SetClump` (`4c4f70`, #91) the original adds a vertex's bone weights as w1, w0, w2, w3
(`fld [eax+ebx+4]`, `fadd [eax+ebx]`, `fadd [eax+8]`, `fadd [eax+0Ch]`). Android's `pW->w0 + pW->w1 + pW->w2 + pW->w3` came
out as w2, w0, w3, w1, and so did all 24 orders of the four terms. Which order cl picks moves with the code around it: before
`RpGeometryGetNum2dEffects` was changed earlier in the function, the same sum came out as w3, w1, w0, w2.

**Try:** parentheses, which cl keeps. `(pW->w0 + pW->w1 + pW->w2) + pW->w3` matched (and so does w1 first inside them);
`(w0 + w1) + w2 + w3`, `((w0 + w1) + w2) + w3`, `w0 + (w1 + w2) + w3`, `w0 + w1 + (w2 + w3)` and `w0 + (w1 + w2 + w3)`
didn't. It's a FAKEMATCH (#628), as the parentheses mean nothing to C++.
