# A vehicle's matrix with no allocation check is CPhysical::GetMatrix

Family: classes

**Symptom:** the original reads `[vehicle+14h]` (`m_pMat`) directly where `CPlaceable::GetMatrix()` inlines its
`AllocateMatrix`/`UpdateMatrix` check; `*pVehicle->m_pMat` gives the right load but other registers all through.

**Try:** call `GetMatrix()` on a `CVehicle *` or `CPhysical *`: `CPhysical` declares its own unchecked
`GetMatrix() { return *m_pMat; }` (Physical.h), which hides `CPlaceable`'s. `CPed::SetPedPositionInCar` (5df910, #23)
matched with `CMatrix Matrix(m_pMyVehicle->GetMatrix());`, after a `(const CVehicle *)` cast had also matched. On a
`CEntity *` (`m_pAttachToEntity` in `CPed::PositionAttachedPed`) the checked one is right.
