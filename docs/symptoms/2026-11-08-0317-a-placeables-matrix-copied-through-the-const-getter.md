# A placeable's matrix copied through the const GetMatrix keeps the original's registers

Family: locals

**Symptom:** `CMatrix Old(*pEntity->m_pMat);` before `Old.ScaleAll(1 - t); New.ScaleAll(t); Old += New; *m_pMat = Old;` gives
the right instructions with `eax`, `ecx` and `edx` rotated from the copy constructor on (`mov ecx, [esi + 14h]` for the
original's `mov eax`). Seen in `CPacketVehicleUpdate::Extract` (`45ba90`) and `CReplay::ProcessPedUpdate` (`45ca70`).

**Try:** `CMatrix Old(((const CPed *)pPed)->GetMatrix());`, the const getter, which returns `*m_pMat` with no allocation
check: both matched. The cast is a FAKEMATCH (#1066), as the original surely had an accessor that does this itself.
