# 2026-11-21: dat11, Stats.cpp's lists and `.bss` (#2746)

The maintainer lifted the ruling that kept Stats.cpp's lists in asm, so they and the file's `.bss` are placed now.

**The lists** (8cd8a0-8cde56, 0x5b6 bytes): PC's eight `sStatStruct` lists are Android's, entry for entry (checked
by decoding asm/'s bytes against Android's text with Stats.h's enumerators), so they're Android's definitions, copied
from its Stats.cpp. They're C++ globals as Android has them, not the `extern "C"` names the asm's labels gave, and only
Stats.cpp reads them, so their eight alias rows went. Each array is 8-aligned (all are 64 bytes or more but
StatsWeaponList's 36, which the next one's alignment pads): the gaps after StatsPlayerList (2 bytes), StatsWeaponList
(4) and StatsMissionList (6, the zero entry after its -99) are cl's. They come ahead of `bShowUpdateStats` in the
file's `.data`, as in Android's file, so `data-rows.py --grow` moved the row from 8cde56 to 8cd8a0, and
asm/data/008cd8a0_StatsPlayerList.asm is gone. tools/data-map.py no longer leaves it out of its count.

**The `.bss`** (b78200-b79530, 0x1330 bytes): with the precompiled header the section is the definitions reversed
(bss-order.py), so they're defined in the reverse of the original's order. That isn't Android's: the original has
the stats arrays first in Android's order reversed (`StatMessage` to `StatTypesFloat`, `DebugStatValue`), then
`m_ThisStatIsABarChart`, `TotalNumStatMessages`, `m_byteB794D4` and the sixteen counters in Android's order, then the
six header constants. Android's `usingSexCheat` and `usingRespectCheat` aren't defined: nothing on PC reads them and
the section has no room for them (they stay declared in Stats.h, which the count-fragile units read). bss-order.py
then gives the original's offset for every symbol, and `data-rows.py bss` placed it:
asm/bss/00b78200_ZN6CStats11StatMessageE.asm is gone.

**Counts:** plain definitions cost no symbol numbers (symptom 2026-11-20-1814), and the eight list definitions in place
of the eight externs left ConstructStatLine (55a780) matching: count-windows.py on Stats.cpp, under the precompiled
header, gives `.##.#.##.` for -4..+4, a match at 0. No pad.

**Left in Stats.cpp's data:** nothing.
