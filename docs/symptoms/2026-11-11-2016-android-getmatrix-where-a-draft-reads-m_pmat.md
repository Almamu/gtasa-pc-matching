# Android's GetMatrix() where a draft reads m_pMat

Family: calls

**Symptom:** a draft that reads `pEntity->m_pMat->GetForward()` (or `GetRight()`, `GetUp()`) where Android writes
`pEntity->GetMatrix().GetForward()` has the original's instructions but other registers round the matrix: the original
keeps the matrix pointer in one register and addresses the row from it (`[ecx + 0x18]`), cl keeps a pointer to the row,
or the entity and its argument swap registers.

**Try:** Android's `GetMatrix()` at each site, one subset at a time: the inlined allocation test changes cl's register
choice even where it's never taken. `CCarCtrl::FlyAIHeliInCertainDirection` (429a70) matched with it at five of its
seven sites (the heading's two reads stay `m_pMat`; GetMatrix there too is 4 bytes off), and
`CCarCtrl::PossiblyFireHSMissile` (429600) went from 122 bytes off to 5 with it at all four.
