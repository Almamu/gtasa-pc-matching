# PC's save slots are eight, with a byte a character

Family: game

**Symptom:** code taken from Android's `GenericGameStorage.cpp` indexes `ms_SlotSaveDate` or `ms_SlotFileName` with the
wrong stride. Android has `GxtChar ms_SlotSaveDate[9][70]` and `GxtChar ms_SlotFileName[9][260]`, and `dma.h` here makes
`GxtChar` a `Char16`, but `GetSavedGameDateAndTime` multiplies the slot by `46h` (70 bytes), as `GetNameOfSavedGame` does by
`104h` (260 bytes), and `asm/bss` gives them 560 and 2080 bytes: 8 rows of one-byte characters each.

**Try:** declare them `char [8][70]` and `char [8][260]`, and return `char *` (#248). `CDate::PopulateDateFields` reads its
byte arguments with `movzx`, so they're unsigned there: `const UInt8 &` matched where Android has `const char &`, which is
signed here. `ms_Slots`' label sits on 4 bytes with `unk_c16ebc`'s 32 after it, and what counts as a slot there hasn't been
worked out.
