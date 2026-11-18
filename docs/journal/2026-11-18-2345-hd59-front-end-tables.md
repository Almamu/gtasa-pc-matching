# 2026-11-18: hd59, the front end's tables of `.data` from source (#2746)

**Done:**
- **Menus.cpp** (new, as Android's and the DWARF's: `Menus.cpp:34`) defines `aScreens`, the 44 menu screens (8ce008,
  0x26d8 bytes), with the values read from the original's `.data`, as PC's screens aren't Android's; the action, text
  kind and screen values are written with Menus.h's names. The unit has no code: `build.data_sources()` links a unit
  that has a file in `config/data/` (only its header line at first) for its data alone, and data-coverage.py and
  data-rows.py take it as a placed source.
- **Radar.cpp** defines `airstrip_table` and `RadarBlipSpriteFilenames` (Android's values and names, PC's spellings:
  `radar_hostpitaL`) before `CRadar::m_radarRect`, which the original's section has after them: its row moved by hand
  from 8d0920 to 8d06e0 (592 bytes), with its labels, and the strings' aliases written first.
- **Frontend.cpp** defines `FrontEndFilenames` (8cdf28, Android's). Its `bBriefHistoryAllowedToUpdate` is now a static
  of `PrintBrief`, the only function that reads it: the file's own `.data` is one section and function statics are
  COMDATs, so a global the original has between `PrintStats`'s statics and `DrawBackground`'s (8cdff9) can't be in the
  same section as `FrontEndFilenames`. As a global it made Frontend.cpp's section 201 bytes, which no row could place;
  as a static the code is the same (try-func.py --all 0 failed).
- `data-rows.py rdata` placed the strings these tables point to (109 sections, 0x780 bytes of `asm/rdata`), with the
  header-constant and `_rcsid` sections it found in other files; `data-rows.py data` placed 23 sections (0x2a51 bytes
  of `asm/data`), the three tables and 20 small sections of other files it already found (`_$S2` guards,
  `CReplay::bReplayEnabled`, streaming's memory values, rpuvanim's and baworobj's free list sizes).

`asm/data`: 0xe712 bytes in 110 files to 0xba81 in 98; `asm/rdata`: 0x6d54 in 141 to 0x65d4 in 125 (data-coverage.py).

**Learned:**
- data-coverage.py finds a table with string pointers as the original's while its strings are still in asm/, by their
  bytes, but the link sends the pointers to the object's own copies until `data-rows.py rdata` places them: run that
  before `data-rows.py data`, with a build between (docs/decompiling.md, "Moving data to source").

**Next:** AnimManagerData.cpp's descriptor arrays and `ms_aAnimAssocDefinitions` (8a7788-8ac0d8) with the animation
names (`aStdAnimations` is at 8d0f90, AnimManagerData_overlay.cpp's on Android), the bone positions, VehicleModelInfo's
lists.
