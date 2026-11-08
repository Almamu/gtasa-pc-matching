# A bit field set before a status store takes another register

Family: order

**Symptom:** setting a ped flag and the entity status next to each other, the original loads the flags into `ecx`, ors
and stores them, then loads `m_pMat` into `ecx` for `SetUnity`, where yours loads `m_pMat` first and uses `ebx` for the
flags (`CReplay::DealWithNewPedPacket`, `45cfee`).

**Try:** swap the two statements: `pPed->SetStatus(...)` first, then `pPed->m_nPedFlags.bUnknown117 = true`. The
scheduler then keeps the flag store ahead of the `m_pMat` load, as the original does.
