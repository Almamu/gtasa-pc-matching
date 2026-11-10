# CPlaceable::GetRight inlined where this build calls it

Family: calls

**Symptom:** the original has GetRight's body inline: the matrix test, a copy of `m_pMat`'s right vector, and otherwise `(cos(heading), sin(heading), 0)`, with the matrix branch first, as GetForward comes out. Ours calls it instead, because `Placeable.h` declares `CPlaceable::GetRight` out of line (41cc70, 50e420). Seen in `CEntitySeekPosCalculatorVehicleId::ComputeEntitySeekPos` (6958f0).

**Try:** a file-local inline shaped like GetForward matched: `if (p.m_pMat) return p.m_pMat->GetRight(); return p.m_transform.GetRight();`. It's a FAKEMATCH (#1078), as Android calls `entity.GetRight()`. The other spellings fail:
- `m_pMat ? m_pMat->GetRight() : m_transform.GetRight()` puts the matrix branch second.
- An `if`/`else` assigning into a local copies through a temporary.
