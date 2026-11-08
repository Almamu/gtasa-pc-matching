# A ternary between two float members is an integer copy

Family: floats

**Symptom:** the original multiplies by one of two members in a branch (`test bl, bl; je; fmul [esi + 34h]; jmp; fmul
[esi + 38h]`), where Android's `(...) * (slowing ? m_SpeedDecreaseAmt : m_SpeedIncreaseAmt)` copies the chosen member to a
stack slot with integer moves first, and the rest of the function spills its floats around it
(`CTaskComplexFollowPointRoute::CalcBlendRatio`, `66e710`).

**Try:** `if (slowing) m *= m_SpeedDecreaseAmt; else m *= m_SpeedIncreaseAmt;`. Both `CalcBlendRatio`s matched with it.
