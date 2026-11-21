# A count-fragile function sees only the symbols ahead of it, so pads after it do nothing and moving a declaration past it is a lever

Family: tools

**Symptom:** a change removes or moves declarations in a file with a count-fragile function
([count-fragile functions](../decompiling.md#count-fragile-functions)) and the function goes out of its window, and a
pad to pay it back at the end of the file changes nothing. stw (#3665): Stats.cpp's 18 `extern` TweakFloat
declarations at the top became `static TweakFloat X = v;` definitions before their users, and
`CStats::ConstructStatLine` (55a780) went 1 byte off (at +8b3). Its window then needed +2..+7 or -1 symbols ahead of
it; pads appended at the end of Stats.cpp left it as it was, while one or two just before it moved it as a
top-of-file pad does.

**Try:** count only what's declared ahead of the function, and pay there. stw paid -1 by moving the PC-only
`bHideStatUpdateMessages` (no DWARF, no Android text) from the top of the file to just before its first user, after
55a780, which leaves the room at -2..0 (crO's map agrees,
[11-21-0444](2026-11-21-0444-a-diffs-count-cost-per-fragile-unit-is-predicted-from-one-logging-compile-per-unit-and-a-64-shift-map.md)):

```cpp
// PC only: CheckForStatsMessage and DisplayScriptStatUpdateMessage show nothing while it's set (as in Draw.cpp). There's
// no DWARF for it, so where the original declared it is unknown; it's declared here, ahead of its first user. At the top of
// the file it would put ConstructStatLine one symbol out of its window (above)
// real name unknown: named from its use in CStats::CheckForStatsMessage (was unk_b6f065)
extern "C" bool bHideStatUpdateMessages;
```

Nothing backs that position, so it is a count lever like a pad: #3667 is its FAKEMATCH issue. The pay-off it waits
for is a declaration libGTASA's DWARF has and no unit defines, +2..+7 of them in a header Stats.cpp reads ahead of
55a780. One lead costs it +1: libGTASA defines the eight stats lists in Core/StatsDisplayList.h (lines 21-313,
external), and moving them there costs 55a780 the include's symbol, so the window then needs +1..+6 (or -2..-4 with
the declaration moved); no backed payment was found (a `gString` redeclaration and loadingscreen.h are free under the
precompiled header, and every CStats member and local static is declared already).
