# The label named ms_Slots is one word early

Family: game

**Symptom:** a read of `CGenericGameStorage::ms_Slots` goes to `_ZN19CGenericGameStorage8ms_SlotsE` (c16eb8) in one function and
to `unk_c16ebc` in another, and `config/aliases/` ends up with two rows for one symbol. `C_PcSave::PopulateSlotInfo`
(PCSave.cpp) writes the eight slots from `c16ebc`.

**Try:** `ms_Slots` starts at `c16ebc`: a read from the label named after it is `GetSlot(i - 1)`. `CMenuManager::ProcessUserInput`
reads the slot for the highlighted option as `GetSlot(CurrentOption - 1)`, and `ProcessMenuOptions` as `GetSlot(m_field15f)`
with `m_field15f = CurrentOption - 1`; both now alias it to `unk_c16ebc`, as PCSave.cpp does.
