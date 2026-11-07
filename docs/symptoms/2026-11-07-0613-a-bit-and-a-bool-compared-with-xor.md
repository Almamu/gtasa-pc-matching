# A bit and a bool compared with xor

Family: flow

**Symptom:** `shr dl, 6 / and dl, 1 / xor dl, al / jne` where yours has `cmp dl, al / jne`, with everything else the same.

**Try:** `if (!(m_nTrainFlags.bDirection ^ bDir))` for Android's `m_nTrainFlags.bDirection == bDir`, in
`CTrain::FindPositionOnTrackFromCoors` (`6f6cc0`). It's marked FAKEMATCH (#851), as the source may have been something else.
