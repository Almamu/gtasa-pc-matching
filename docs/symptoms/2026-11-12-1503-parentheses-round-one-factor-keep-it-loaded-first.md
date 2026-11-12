# Parentheses round one memory factor keep it loaded first

Family: floats

**Symptom:** a product of a local that's on the x87 stack and a value read through a pointer comes out as `fld st(5);
fmul [esi + ecx*4 + 4]` where the original has `fld [esi + ecx*4 + 4]; fmul st(6)`, the rest the same. In
`FindSplinePathPositionFloat` (5b2330, #212) it was the innermost product of the blend, `TimerFraction * TimerFraction *
TimerFraction * pPath[ArrayMarker + 1]`, which cl turns into Horner form (`((P1 * T + 3 P3 OMT) * T + ...) * T`, as
docs/symptoms 2026-11-07-0954 describes). The factor order in the source doesn't matter: in a scratch file, `T *
pPath[AM + 1]` and `pPath[AM + 1] * T` both give `fld T; fmul [mem]`, so cl sorts the variable first.

**Try:** parentheses round the memory factor alone, `T * T * T * (pPath[ArrayMarker + 1])`. It matched, and in scratch
files a local for the point (`float S4 = pPath[AM + 1];`, declared before or after T) gives `fld [mem]; fmul st(2)` too.
In FindSplinePathPositionFloat the local was 103 bytes off, so the parentheses stayed, as FAKEMATCH #1766. Parentheses
round each term, pair of terms and the whole sum had been tried there and don't do it: only the single factor does.
