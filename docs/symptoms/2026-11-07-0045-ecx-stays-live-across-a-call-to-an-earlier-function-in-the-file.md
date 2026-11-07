# ecx stays live across a call to an earlier function in the file

Family: calls

**Symptom:** a member function calls two others on `this`, and the second call has no `mov ecx, esi` before it:
`mov esi, ecx; call sub_4dfb60; call LoadBankSlotFile`, where the code has `mov ecx, esi` before every other call.

**Try:** define the first callee earlier in the same source file. cl knows what a function it has already compiled does to
the registers, so it sees that `sub_4dfb60` leaves `ecx` alone. With the callee only declared, the same source reloads `ecx`.
That moved `CAEBankLoader::Initialise` (0x4E08F0) from `AEMP3BankLoader.cpp` to `AEBankLoader.cpp`, next to `sub_4dfb60`
(0x4DFB60), and it matched with no other change. So a missing register reload is also evidence of which functions shared a
file.
