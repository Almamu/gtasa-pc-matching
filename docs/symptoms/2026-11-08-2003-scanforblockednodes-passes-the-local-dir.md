# ScanForBlockedNodes passes the local iDir

Family: game

**Symptom:** `CTaskComplexWander::ScanForBlockedNodes` (674560) stores `m_NextNode` into the argument slot, `m_iDir` into a
byte local and `m_LastNode` into the other, and its stack slots come out different from Android's
`UpdatePathNodes(pPed, m_iDir, lastNode, nextNode, iDir)`: 83 bytes, with every order of the three declarations.

**Try:** read what is pushed. The original pushes the dword at `iDir`'s slot (`mov edx, [esp + 0x18]; push edx`) as the
second argument, so PC passes the local: `UpdatePathNodes(pPed, iDir, lastNode, nextNode, iDir)` matched with Android's
declarations as they are (#52). A by-value argument loaded from a local's slot rather than the member names the local.
