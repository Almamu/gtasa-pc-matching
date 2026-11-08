# Where a copy goes moves every register

Family: locals

**Symptom:** a whole function has other registers than the original, with the same instructions: in
`CAEVehicleAudioEntity::RequestBankSlot` (`4f4d10`, #137) the original keeps `BankId` in `ebp` and the free slot in `ebx`
and pushes `esi`/`edi` only for its second loop, where Android's code got `ebx`/`edi` and hoisted the divisor 10 into
`ebp` (92 bytes). Declaration order and initialising at the declaration changed nothing.

**Try:** move the statement that copies one variable into another. `FreeSlot = Slot;` after the two updates in the found
branch, instead of before them, matched. The same family of fixes closed three neighbours: `DemandBankSlot` (`4f4e60`,
`ecx`/`edx` swapped) matched with `return RequestBankSlot(BankId);` in the `if` instead of assigning `FreeSlot` and
returning it after; `UpdateVehicleEngineSound` (`4f56d0`) with the volume computed before the sound pointer is loaded; and
`GetFrequencyForDummyRev` (`4f54f0`, whose last multiplication was duplicated into the `if` before it) with
`fFrequency *= fFadeFreq; return fFrequency;` for `return fFadeFreq * fFrequency;`.
