# Flag bits set with `add`/`inc`, not `or`

Family: order

**Symptom:** the original sets a bit in a local with `add dword ptr [esp+48h], 10h`, or `inc eax` and `add eax, 2`,
where yours has `or`. `CAutomobile::ProcessControl` (`6b1880`, #273: the taxi boost) and `PreRender` (`6aab50`: the
wheel particle flags).

**Try:** `+=` in place of Android's `|=` (`nCarFlags += 0x10;`, `nWheelParticleFlags += 1;`, `+= 2`). The bits are
clear when they're added, so it's the same value; cl keeps the operator.
