# A bool set in an if isn't a sete

Family: flow

**Symptom:** the original has `xor cl, cl; cmp eax, edi; jne next; mov cl, 1` where yours has `sete cl` (and the loads
around it move by an instruction). `CTickCounter::Tick`, inlined in `CEntityScanner::ScanForEntitiesInRange` (5FFA20, #55),
had `bool bTicked = m_iCount == 0;` in our header.

**Try:** Android's form, `bool bReturnValue = false; if (m_iCount == 0) bReturnValue = true;`, gave the original's bytes.
