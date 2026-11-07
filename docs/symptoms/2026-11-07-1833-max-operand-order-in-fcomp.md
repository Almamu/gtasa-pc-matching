# MAX's operand order shows in which value is loaded for the fcomp

Family: floats

**Symptom:** `fld [0.8]; fcomp st(1); test ah, 41h; jne keep; fstp st(0); fld [0.8]` where ours has
`fcom [0.8]; test ah, 41h; je keep; ...`: the constant is loaded and compared against the computed value, not the reverse.
Seen in `CTaskComplexDestroyCarArmed::CalculateSearchPositionAndRanges` (`628c80`, #254), from Android's
`MAX(m_fAttackRange * 0.9f, 0.8f)`.

**Try:** swap the operands, `MAX(0.8f, m_fAttackRange * 0.9f)`: it matched. `MAX(a, b)` is `a > b ? a : b`, so the
first operand is the one the compare loads.
