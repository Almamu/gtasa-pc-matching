# IsValidSlot and GetTxd test the slot pointer with lea and test

Family: flow

**Symptom:** a pool loop computes the slot with `mov edx, [pool]; lea eax, [edi + edx]; test eax, eax; je` before
reading its first member, where ours has `add eax, edi; je` (the flags of the add). `CStreaming::sub_40D270` (40d270)
had `TxdDef *pDef = ms_pTxdPool->GetSlot(i); if (pDef && pDef->pTxd && ...)`.

**Try:** the two inlines, `CTxdStore::IsValidSlot(i) && CTxdStore::GetTxd(i)`: both call `GetSlot`, cl merges them and
keeps the separate test. Matched.
