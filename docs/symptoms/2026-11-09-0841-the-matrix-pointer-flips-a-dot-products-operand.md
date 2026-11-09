# Reading the matrix through m_pMat flips a dot product's operand

Family: floats

**Symptom:** the last product of `DotProduct(m_vecMoveSpeed, GetMatrix().GetForward())` loads the forward vector
first (`fld [eax]; fmul [esi+44h]`) where the original loads the speed first, the rest of the function matching.
`CAutomobile::ProcessSuspension` (`6afb10`, #273).

**Try:** `DotProduct(m_vecMoveSpeed, m_pMat->GetForward())`, as Android's carctrl.cpp reads it: the function matched.
Swapping the arguments, a local for the vector and writing it out all made it worse. It didn't help VehicleDamage's
dot product.
