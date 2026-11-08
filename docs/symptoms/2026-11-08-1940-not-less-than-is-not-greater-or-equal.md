# `!(x < c)` and `x >= c` test different flags

Family: floats

**Symptom:** after `fcomp [250.0]`, the original has `test ah, 5` / `jnp` (to the branch taken when the health is below 250)
where `m_nHealth >= 250.0f && ...` gives `test ah, 1` / `jne`. Seen in `CVehicle::AddDamagedVehicleParticles` (`6d2a80`),
where Android has `if (m_nHealth >= 250.0f && !m_nPhysicalFlags.bIsInWater)`.

**Try:** `if (!(m_nHealth < 250.0f) && ...)` matched. The two differ for a NaN, so the test is the original's `<` taken the
other way round (an `else` or an early exit), not a `>=`.
