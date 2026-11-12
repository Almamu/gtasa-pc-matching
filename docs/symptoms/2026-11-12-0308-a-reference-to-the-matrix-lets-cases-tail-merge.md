# A reference to the matrix in each case lets cl tail-merge the cases

Family: locals

**Symptom:** A switch whose cases copy a matrix row (`GetRight()`/`GetForward()`) into a local: the original loads the
matrix pointer into the register the object was in (`mov esi, [esi + 14h]`), reads the row into `ecx`, `edx`, `eax`
and jumps between cases into a shared tail (cases merged in pairs), where cl puts the pointer in `ecx`, overwrites it
with the last load, and merges nothing.

**Try:** Read the row through a block-scoped `const CMatrix &mat = *pVehicle->m_pMat;` in each case (or a const
`GetMatrix()`): `CTaskComplexHitPedWithCar::ComputeEvasiveStepMoveDir` (653b40) matched in the draft's case order
(1, 2, 3, 0). It's a FAKEMATCH (#1897): Android reads `pVehicle->m_pMat->GetRight()` directly.
