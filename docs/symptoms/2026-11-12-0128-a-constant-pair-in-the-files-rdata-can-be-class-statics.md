# A constant pair in the file's own .rdata can be the class's static consts

Family: data

**Symptom:** the original squares a constant by loading it from the file's own `.rdata` twice (`fld dword ptr [unk_85ab0c]`
/ `fmul dword ptr [unk_85ab0c]`), where the draft's literal `8.0f * 8.0f` folds to one `fcomp` of 64. Seen in
`CEventDeadPed::AffectsPed` (`4b4830`, #36).

**Try:** look for Android's named constants first: `CEventDeadPed::ms_fNoticeDeadPedRange` and
`ms_fNoticeStealthDeadPedRange` (`const float` class statics defined in Events.cpp, 20 and 8) are those two addresses, in
declaration order, and `--accept` aliases them to the labels. The same draft then needed the dot-product test before the
range test and `pPed == m_pDeadPed` with the operands that way round (a 1-byte `cmp` difference).
