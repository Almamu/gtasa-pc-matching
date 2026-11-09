# Adding a multiple of a value to itself is folded unless the product is in parentheses

Family: floats

**Symptom:** `speed += speed * (m_speedBurstMult * 0.1f * burstRatio);` comes out as `speed *= x + 1.0f` (`fmul; fadd
[1.0]; fmulp st(2)`), where the original multiplies `mult * 0.1` by the ratio and the speed and adds that
(`fild; fmul [0.1]; fmul st(1); fmul st(2); faddp st(2)`). Seen in `WaterCreature_c::Update` (`6e4670`, #286). The other
orders of the operands and `speed = speed + ...` fold the same way.

**Try:** the whole product in parentheses, `speed += (speed * (m_speedBurstMult * 0.1f) * burstRatio);`, which matched. Moving
the product into a local of its own also stops the folding, but then cl moves the constant to the end of the product unless it
is written `speed * (m_speedBurstMult * 0.1f) * burstRatio`. Tagged as a FAKEMATCH (#1188).
