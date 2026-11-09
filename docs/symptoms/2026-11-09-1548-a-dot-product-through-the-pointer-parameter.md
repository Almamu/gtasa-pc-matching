# A dot product with a member reads it through a pointer that holds its address

Family: floats

**Symptom:** one term of `DotProduct(GetMatrix().GetForward(), m_vecDamageNormal)` loads its operands the other way round
(`fld [ebp]; fmul [eax+10h]` against the original's `fld [eax+10h]; fmul [ebp]`), with ebp the address of the member,
and neither argument order fixes it.

**Try:** the original reads it through the parameter that was set to the member's address on that path:
`DotProduct(*pVecDamageNormal, GetMatrix().GetForward())` (`pVecDamageNormal = &m_vecDamageNormal` earlier) fixed all
three products in `CAutomobile::VehicleDamage` (6a7650, #273).
