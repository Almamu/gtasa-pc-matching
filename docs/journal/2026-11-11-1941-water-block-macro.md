# Water block macro, and DotProduct's return

## Done

- sa_modern#1679: `CWaterLevel::ScanThroughBlocks` (6e6d10) matches with a macro for the water block formula,
  `WATER_BLOCK_COORD(a)`, in place of its doubled parentheses. `TestLineAgainstWater` (6e61b0) and
  `GetWaterLevelNoWaves` (6e8580) take it too and still match.

## Learned

- DotProduct's return in parentheses (Vector.h) matches the five `(DotProduct(...))` FAKEMATCHes and RayPolyPOP with
  no parentheses at the calls, but flips ProcessBikeWheel (a y/z term swap), IsPointBehindOccluder,
  CAutomobile::ProcessControl and ProcessSuspension. Commented on sa_modern#1092, sa_modern#1713, sa_modern#1719, sa_modern#1763, sa_modern#1776 and sa_modern#1782.
- No single RenderWare inline limit fits baframe.c (sa_modern#1752): at /d2inlS300 RwFrameCreate and RwFrameInit break.

## Left

- The other cleanup issues tried are commented on.
