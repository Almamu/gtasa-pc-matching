# A copy of a member just stored reloads it when another store comes between

Family: order

**Symptom:** the original stores a float with `fstp [a]` and then copies it with `mov eax, [a]; mov [b], eax`, where cl gives
`fst [a]; fstp [b]` for `a = x; b = a;`. In `CPacketVehicleUpdate::Extract` (`45ba90`), two doors' `m_fAngle` and
`m_fPrevAngle`: written door by door, as a loop, or through `RetDoorAngle()`, cl kept forwarding the value.

**Try:** both stores first, then both copies: `Door[2].m_fAngle = ...; Door[3].m_fAngle = ...; Door[2].m_fPrevAngle =
Door[2].m_fAngle; Door[3].m_fPrevAngle = Door[3].m_fAngle;`. The scheduler moves the first copy back up between the two
stores, so it looks interleaved in the asm, and the function matched.
