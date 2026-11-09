# `cmp 1 / sbb / neg` is `< 1`, where `== 0` gives `neg / sbb / inc`

Family: flow

**Symptom:** a flag worked out from a field as `cmp ecx, 1; sbb eax, eax; neg eax`, where `field == 0` (and `!field`)
gives `neg; sbb; inc`. Seen in `CVehicle::ScanAndMarkTargetForHeatSeekingMissile` (`6e0400`), reading CPlane's 31-bit
`m_LastHSMissileLOSTime`; the store a few lines down is `now > 1`, the same `cmp` / `sbb` / `neg` with the operands turned
round.

**Try:** `field < 1`. There the variable also had to be set to 0 in an `else` (`uint32 iLastLosTime; if (plane) { ...
iLastLosTime = plane->m_LastHSMissileLOSTime < 1; } else iLastLosTime = 0;`) for the `xor eax, eax` to come after the
branch, as in the original.
