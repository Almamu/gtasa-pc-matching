# A weapon flag tested as shr / test dl, 1

Family: flow

**Symptom:** `mov edx, [eax + 18h]; shr edx, 8; test dl, 1` where `GetWeaponInfo(...)->m_nFlags & WEAPONINFO_THROW` (or
a bit-field, or `(m_nFlags >> 8) & 1`) gives `test ch, 1`. Seen in `ProcessCommands1600To1699`'s TASK_SHOOT_AT_COORD
(493fe0, #70).

**Try:** `->IsWeaponFlagSet(WEAPONINFO_THROW)`. The inline's `(m_nFlags & flag) != 0` compiles to the shift and test, and
the function came out at the original's size at once.
