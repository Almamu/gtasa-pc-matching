# An if and two returns store each arm into the caller's local

Family: floats

**Symptom:** `fHeading = pEntity->GetHeading()` with `GetHeading` as `m_pMat ? CMaths::ATan2(-m_pMat->xy, m_pMat->yy) :
m_transform.GetHeading()` keeps the result on the FPU stack and stores it once after the join, where the original stores
each arm into the local: `fpatan; fstp [esp+14]` on one side and `mov edx, [ebp+10]; mov [esp+14], edx` on the other
(`CProjectileInfo::AddProjectile`).

**Try:** write the inline as `if (m_pMat) return CMaths::ATan2(...); return m_transform.GetHeading();`, which gave both
stores and matched.
