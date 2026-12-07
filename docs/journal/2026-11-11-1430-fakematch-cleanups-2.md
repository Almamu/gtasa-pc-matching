# FAKEMATCH cleanups, second batch

## Done

- sa_modern#899: `numRequests = MAX(10, 2 * ms_numModelsRequested);`. Android's operand order, `MAX(2 * n, 10)`, is 9 bytes off.
- sa_modern#964, sa_modern#903, sa_modern#627, and IsInTunnel of sa_modern#851: a byte-sized flag result (`shr al, 4 / and al, 1`, `mov al, [flags] / and al, 1`,
  `test al, al / setne al`) comes from an `if (x & bit) return true; return false;` (or the matching `if`/`else`
  assignment), with no casts. In isCurrentModeFullscreen, which returns RwUInt8, `return (flags & bit) != 0;` matches too.
  The other twelve CCullZones getters, whose flags aren't in the low byte, match in the same form, so they're all
  written that way now.
- sa_modern#657: Android has the two strength locals the tag said it didn't. It matches with PlayerStrength declared first and
  `PlayerStrength >= TotalEnemyStrength`.
- sa_modern#879: test `m_nNoOfTriangles` itself before copying it into the int32.

## Left

- sa_modern#851's `^` (`==` forms are 1 or 2 bytes off), sa_modern#616, sa_modern#871, sa_modern#917, sa_modern#942, sa_modern#814, sa_modern#884, sa_modern#738, sa_modern#878: tried and commented on.
