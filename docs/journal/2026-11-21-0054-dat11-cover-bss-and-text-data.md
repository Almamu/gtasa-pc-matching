# 2026-11-21: dat11, cover.cpp's `.bss` and text.cpp's `.data` (#2746)

**cover.cpp** (c197a4-c1a2c0, 0xb1c bytes):
- **The order.** The original's section is `m_NumPoints`, two dwords nothing on PC reads (c197a8, c197ac), the six
  header constants, `m_aPoints` and `m_ListOfProcessedBuildings`. Android's definitions in its order give it under
  the precompiled header, as Stats.cpp's and gamelogic.cpp's do: the plain ones last defined first, then the `= 0`
  ones in definition order. So the two dwords are Android's `LastTimeRecorded` and `SlowestTimeRecorded`, with zero
  initialisers (class K, #3296), in that order.
- **What isn't defined.** Android's `bRenderCoverPoints` isn't defined: nothing on PC reads it, and the section has
  no room for it.
- **cover.h and the precompiled header.** data-map.md's lead was "header inlines touch
  `CCover::m_ListOfProcessedBuildings` first". By pchbss's rule (docs/decompiling.md#a-real-precompiled-header), a
  header was precompiled if its inlines' statics aren't at the end of a file's plain globals. cover.h's one inline,
  `CleanUpForShutdown`, reads only `m_ListOfProcessedBuildings`, and that isn't a plain global: it has a constructor
  and a destructor, so it comes out with the constructed ones after the header constants, whatever touches it first.
  The original's order therefore says nothing either way about cover.h, and it isn't added to precompiled.h.
- **Placed.** bss-order.py gives the original's offset for every symbol, `data-rows.py bss` placed the section, and
  asm/bss/00c197a4_ZN6CCover11m_NumPointsE.asm is gone.

**text.cpp** (8d3038-8d3138, 0x100 bytes):
- **The order.** The file's own `.data` is its two case tables, with `UpperCaseTable` first. cl 13 writes them in
  definition order (our object had French at 0), and Android and libGTASA have `FrenchUpperCaseTable` first. So
  `UpperCaseTable` is defined first, tagged FAKEMATCH (#3644).
- **The alternative.** Both tables as function-local statics of `GetUpperCase` would give the same order, since such
  statics come in reverse order of their first reference. But libGTASA has the tables at file scope, so that form is
  no better backed. #3644 has both.
- **Not placed.** The 0x38 bytes of colours at 8d3000, in front of the tables, have no label and no reader, and
  aren't text.cpp's.

**Counts:** neither file is count-fragile, no header changes, and definitions and `= 0` cost no window.
