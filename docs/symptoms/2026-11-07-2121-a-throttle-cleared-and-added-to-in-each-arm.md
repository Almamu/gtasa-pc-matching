# A throttle cleared and added to in each arm

Family: floats

**Symptom:** a store of a constant to a member just before a comparison (`mov dword ptr [esi + 0x998], 0`, or
`0x3e99999a` for 0.3), then `fmul [0.1]` in one arm and `fmul [0.2]` in the other, an `fadd` of the constant (none for
0) and the store. Android's `HeightDiff / (HeightDiff > 0.0f ? 10.0f : 5.0f) + 0.0f` gives an `fdiv` by the selected
divisor. Seen in the three height controls of the heli AI in carctrl.cpp (423940, 429a70, 42aeb0).

**Try:** `pHeli->m_fThrottleControl = 0.0f; if (HeightDiff > 0.0f) pHeli->m_fThrottleControl += HeightDiff / 10.0f;
else pHeli->m_fThrottleControl += HeightDiff / 5.0f;` (0.3f in `SteerAIHeliToKeepEntityInView`): `cl` turns each divide
by a constant into a multiply by its reciprocal and folds the stored constant into the add. In the same functions the
random term is `((CGeneral::GetRandomNumber() & 15) - 7.0f) * 0.002f`, a float subtract (`fild; fsub [7.0]`), where
Android subtracts the integer 7.
