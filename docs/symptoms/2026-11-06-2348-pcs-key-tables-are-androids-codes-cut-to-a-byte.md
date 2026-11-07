# PC's key tables are Android's key codes cut to a byte

Family: game

**Symptom:** `_KeysNormal` and `_KeysShifted` (`8d2c00`, `8d2d00`) are 256 bytes each, full of `20h` and `e9h`..`feh`,
and `RsKeyFromScanCode` reads them a byte at a time, where Android's `skeleton.cpp` has `RwUInt16` tables of
`RsKeyCodes` (`rsESC = 1000`, ... `rsNULL`).

**Try:** declare them `static RwUInt8 [256]` with Android's initialisers as they are: each code keeps its low byte
(`rsNULL` is 1056, `420h`, so `20h`; `rsF1` is 1001, `3e9h`, so `e9h`), and the data compares equal (#249).

PC's `CSimpleVariablesSaveStructure` also has a `SYSTEMTIME` at `11eh`, read by `C_PcSave::PopulateSlotInfo` for the slot's
date, which Android's has no field for.
