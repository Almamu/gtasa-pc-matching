# A bool array set in a loop is one dword store

Family: data

**Symptom:** five consecutive byte flags are set by `mov ecx, 01010101h / mov [esi+45h], ecx / mov [esi+49h], cl`, where
five assignments to separate members come out as five byte stores, and earlier in the block. `CMenuManager::SetDefaultPreferences`
(573ae0) does that for the radar legend's groups at 0x45..0x49.

**Try:** an array and a loop, `for (i = 0; i < 5; i++) m_field45[i] = true;`, which cl turns into the `memset` pattern. The
members became `bool8 m_field45[5]`, and Radar.cpp's readers index it.
