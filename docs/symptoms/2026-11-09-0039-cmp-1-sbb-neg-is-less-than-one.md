# cmp 1, sbb, neg is a test for less than one

Family: order

**Symptom:** the original turns an unsigned value into 0 or 1 with `cmp edx, 1; sbb edx, edx; neg edx`, where `x == 0`
(and `!x`) give `neg edx; sbb edx, edx; inc edx`. `CCam::Process_Rocket` (511b50, #26) has it on a 31-bit field in
`now - (m_LastHSMissileLOSTime == 0) > 1000`, as Android writes it.

**Try:** `m_LastHSMissileLOSTime < 1`, the same for an unsigned value. `x > 1` on the next line gives the mirror form
(`mov edx, 1; cmp edx, ecx; sbb ecx, ecx; neg ecx`).
