# A `delete` with no `if` round it tests the pointer in eax before copying it

Family: calls

**Symptom:** a global pointer to an object with an inlined destructor is loaded into eax, tested, and only then copied
into the register the destructor works with (`mov eax, [p]; test eax, eax; push esi; mov esi, eax; je`), and the
destructor's first reads go through eax. Ours loads it straight into esi and tests that. Seen in `CTxdStore::Shutdown`
(732000), Android's `if (ms_pTxdPool) delete ms_pTxdPool;`, with CPool's destructor and Flush inlined.

**Try:** drop the `if`: `delete ms_pTxdPool;` matched, its own null test giving the copy. Setting the pointer to NULL
after, or calling Flush first, didn't.
