# Reading a global again in both arms lays the else out last

Family: flow

**Symptom:** a fade like `if (Dist >= Max * 0.75f) Strength = Strength * (...)` comes out with `test ah, 5; jnp` over an
inline block, where the original has `test ah, 5; jp` to a block after the join, and only pops the x87 stack on the way
through (`CShadows::StoreShadowForVehicle`, with the strength from `CTimeCycle::GetShadowStrength()` in `esi`).

**Try:** write both arms as Android's `StoreRealTimeShadow` does: `if (Dist < Max * 0.75f) Strength = CTimeCycle::GetShadowStrength();
else Strength = CTimeCycle::GetShadowStrength() * (...);`. `cl` reuses the register it loaded the global into earlier, so
the then-arm is empty, and the block order is the original's. `!(Dist < ...)`, `>=`, an empty then-block and a ternary
didn't give it.
