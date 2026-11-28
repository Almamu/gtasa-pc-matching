# An IL line record takes one byte of line below line 128 and three from 128 on, so a .pch-gap hold depends on the file's line numbers, not only its order

Family: tools

**Symptom:** a definition order backed by libGTASA's DWARF and Android's text puts every copy of a unit in place but
one, and the one left is a precompiled inline whose `.pch` offset sits a few dozen bytes below its caller's `ex`
offset ([11-25-1428](2026-11-25-1428-a-precompiled-inline-holds-its-caller-when-its-offset-in-the-creators-il-is-past-the-callers-offset-in-the-units.md)).
plc met it in Placeable.cpp (#3750 [7240901153](https://github.com/Almamu/gtasa-pc-matching/issues/3750#issuecomment-7240901153)).
libGTASA's order (also Android's, and own18's trial t3) puts the destructor right after the constructor (libGTASA's
Placeable.cpp:387 and :394), where it waits on RemoveMatrix and comes out where the original has it. Ours has it last,
at src/Game/Core/Placeable.cpp:383. The destructor's 237 bytes of IL then come ahead of FreeStaticMatrix, whose key
goes from 18,594 to 18,831. That's past `CMatrix(float)`'s `.pch` offset of 18,771 (/O2 `.pch` 050705fc0f440dfa on
main 694d8103f; 6a2f24a0de574344 before #4332, at the same offset), so FreeStaticMatrix waits, and the pair
FreeStaticMatrix / `??0CMatrix@@QAE@M@Z` comes out reversed.

The bytes that decide it aren't all code. cl 13's IL has a line record before each statement, `4f 01` and then the
line: one byte below line 128 (`4f 01 0a`) and three bytes, `80` and a u16, from 128 on (`4f 01 80 71 01` for line
369). Whole records are 3 and 5 bytes. So blank lines, comments and brace style move every later key. Whitespace-only
scratch compiles of the DWARF order (inc5's `uc.py` against the /O2 `.pch`; plc's files `fm/plc/s/*.cpp`, with the
orders in `*.order`):

| text | lines | FreeStaticMatrix key | against CMatrix(float) at 18,771 | out of the original's order |
|-|-|-|-|-|
| b0, main | 391 | 18,594 | below | 2 (`~CPlaceable`, `??_G`) |
| d1, libGTASA's order | 391 | 18,831 | 60 above | 1 (`CMatrix(float)`) |
| x1, d1 with blank lines dropped | 367 | 18,801 | 30 above | 1 (`CMatrix(float)`) |
| x2, x1 with braces folded onto their lines | 310 | 18,596 | below | **0**: the whole object in order |

**Try:** when one pair stays reversed under a backed order, measure the gap with the unit's `ex` keys and the /O2
`.pch` (not the /Od one:
[the three `.pch` file](2026-11-28-1540-build-pch-keeps-three-pch-files-per-header-digest-and-the-od-one-is-written-last-so-name-the-o2-one-by-pch-path-and-read-waits-py-as-gaps.md)),
and count what of it is line records. A gap of a few dozen bytes can be all layout. x2 is a black box, not a fix: its
layout isn't house style and nothing backs it, so plc landed nothing. A layout chosen to hold an emission order is the
same kind as the invented constructs of the 12:43Z ruling (#4323). Three things follow:

- **own18's bound was 56 bytes off.** It put the original's `CMatrix(float)` above about 18.8k, reading 18,715 on the
  /Od `.pch`. On the /O2 `.pch` it's 18,771, a gap of 60, not 116 (#3751
  [7240901385](https://github.com/Almamu/gtasa-pc-matching/issues/3751#issuecomment-7240901385)). The original's
  `CMatrix(float)` sits at least 61 bytes later than ours, relative to the unit's own IL. With libGTASA's line numbers
  (its GetNumFree at :128, ours at :85) about 35 more records take 3 bytes, and the bound is roughly 18.9k.
- **It pulls against hld3's gaps.** fluff's CEscalator() (key 24, inlining `CMatrix()`) and IplStore's GetPosition
  (inlining GetTranslate) want matrix.h's bodies earlier, while Placeable wants `CMatrix(float)` later, and libGTASA
  has both constructors in the class (its matrix.h:67 and :74; ours has `CMatrix(float)` at
  src/Game/Maths/matrix.h:29). No single shift of matrix.h in the `.pch` fits all three, so at least one of them isn't
  a plain offset fact ([the 0x438 reserve file](2026-11-28-1157-fluffs-and-weaponinfos-first-records-sit-below-the-pchs-0x438-reserve-so-no-pch-that-holds-cvector-or-cmatrix-keeps-them-in-pass-1.md)).
- **Bounds from a unit's keys assume its line numbers.** Our files aren't laid out as the original's, and nothing in
  gta_sa.exe gives PC's line numbers, so a bound read off a pass-1 body is soft by the line records ahead of it.

lnr (zsrv's agents) is still measuring how much of the whole program's hold gaps line numbers explain, and whether
laying a file out at libGTASA's lines is evidence or steering, a question for the maintainer. Its results aren't in
yet.
