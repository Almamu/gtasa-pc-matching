# Inline copies come out at the head of the object, in the order they're defined

Family: calls

**Symptom:** a run of a file's inline copies sits before its first function, though the functions that use them come later,
and the order of the run isn't the order they're first used in. `PCSave.cpp` (#249) has `C_PcSave`'s constructor
(`619010`), `&ms_Slots[i]` (`619020`) and `ms_SlotFileName[i]` (`619030`) before `C_PcSave::SetSaveDirectory`, though only
`PopulateSlotInfo`, the file's last function, touches the slots.

**Try:** order the copies by where their bodies are defined: the headers' include order, then the order within a class.
With `pcsave.h` included before `GenericGameStorage.h`, `cl` put `??0C_PcSave` first, then `GetSlot` and
`GetSlotFileNamePC` in the order the class declares them, all ahead of `SetSaveDirectory`, though `PopulateSlotInfo` used
`GetSlot` first. Swapping the two declarations swapped the copies. That is Android's `GenericGameStorage.h` order, which
named the two placeholders.
